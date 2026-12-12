#pragma once
#include "Core.hpp"
#include "SocksProxy.hpp"
#include "ProxyPolicy.hpp"
#include "CurlRequestReuse.hpp"
#include <curl/curl.h>
#include <ws2tcpip.h>
#include <sstream>
#include <thread>
#include <set>

namespace udm {
// Shared with WinHTTP. Defined out of line so the release identity has one
// implementation and explicit transport preferences keep their precedence.
std::string httpUserAgent(const Json&);
// Preserve explicit loopback, encrypted proxy and local-DNS SOCKS routes.
// WinHTTP and its SOCKS bridge cannot represent all three without changing routing.
// A dropped established connection is separate from PAC route-establishment failure.
struct CurlResponseDisconnect:std::runtime_error {
 DWORD code;
 explicit CurlResponseDisconnect(std::string message,DWORD error=ERROR_WINHTTP_CONNECTION_ERROR):runtime_error(std::move(message)),code(error){}
};
struct CurlBodyDisconnect:std::runtime_error {using std::runtime_error::runtime_error;};
struct CurlPostReplayBlocked:CurlResponseDisconnect {
 CurlPostReplayBlocked():CurlResponseDisconnect("The request may already have been submitted. Start this download explicitly to submit it again."){}
};
// Keep the established Basic/Digest/NTLM preference. A completed challenge that
// offers only Negotiate gets one explicit-identity retry below. POST requires
// a rejected HTTPS CONNECT before any upload; mixed NTLM preference is retained.
inline long proxyAuthSchemes(){long schemes=CURLAUTH_BASIC|CURLAUTH_DIGEST;auto info=curl_version_info(CURLVERSION_NOW);if(info&&(info->features&CURL_VERSION_NTLM))schemes|=CURLAUTH_NTLM;return schemes;}

inline long proxyAuthSchemes(const Json& prefs){
 const auto mode=proxyAuthMode(prefs);if(mode=="Automatic")return proxyAuthSchemes();
 const auto* info=curl_version_info(CURLVERSION_NOW);
 if(mode=="Negotiate"){if(!info||!(info->features&CURL_VERSION_SPNEGO))throw std::runtime_error("This build does not support Negotiate proxy authentication.");return CURLAUTH_NEGOTIATE;}
 if(mode=="NTLM"){if(!info||!(info->features&CURL_VERSION_NTLM))throw std::runtime_error("This build does not support NTLM proxy authentication.");return CURLAUTH_NTLM;}
 return mode=="Digest"?CURLAUTH_DIGEST:CURLAUTH_BASIC;
}
struct CurlConnectionFailure:std::runtime_error {DWORD code;CurlConnectionFailure(const char* message,DWORD value):runtime_error(message),code(value){}};
inline bool curlDirectRoute(const Url& url,const Json& prefs){
 const auto mode=str(prefs,"ProxyMode");
 return mode=="Connect directly"||((mode=="Use a proxy server"||isSocksProxy(prefs))&&socksBypass(url,str(prefs,"ProxyBypass")));
}
inline bool needsExplicitProxyTransport(const Url& url,const Json& prefs){
 const auto mode=str(prefs,"ProxyMode");
 // WinHTTP cannot connect to mapped IPv6 literals on the qualified Windows host.
 // Curl retains the original URL/Host and TLS identity while opening the socket.
 if(curlDirectRoute(url,prefs)){auto host=url.host;if(host.size()>1&&host.front()=='['&&host.back()==']')host=host.substr(1,host.size()-2);IN6_ADDR address{};return InetPtonA(AF_INET6,host.c_str(),&address)==1&&IN6_IS_ADDR_V4MAPPED(&address);}
 if(mode!="Use a proxy server"&&!isSocksProxy(prefs))return false;
 if(socksBypass(url,str(prefs,"ProxyBypass")))return false;
 // Authenticated HTTP proxies use the challenge-capable transport on every host.
 if(mode=="Use a proxy server"&&!str(prefs,"ProxyUser").empty())return true;
 if(str(prefs,"ResolvedPacProxyScheme")=="https"||(isSocksProxy(prefs)&&prefs.contains("CapturedProxyDNS")&&!yes(prefs,"CapturedProxyDNS")))return true;
 auto host=lower(url.host);if(host.size()>1&&host.front()=='['&&host.back()==']')host=host.substr(1,host.size()-2);
 if(!host.empty()&&host.back()=='.')host.pop_back();
 if(host=="localhost"||host=="loopback"||hostIs(host,"localhost"))return true;
 IN_ADDR v4{};IN6_ADDR v6{};
 if(InetPtonA(AF_INET,host.c_str(),&v4)==1&&(ntohl(v4.s_addr)>>24)==127)return true;
 const auto legacy=inet_addr(host.c_str());if(legacy!=INADDR_NONE&&(ntohl(legacy)>>24)==127)return true;
 if(InetPtonA(AF_INET6,host.c_str(),&v6)==1){static const IN6_ADDR local=IN6ADDR_LOOPBACK_INIT;return memcmp(&v6,&local,sizeof(v6))==0||(IN6_IS_ADDR_V4MAPPED(&v6)&&v6.u.Byte[12]==127);}
 return false;
}

class CurlSession;
struct CurlRequestState {
  CURL* easy=nullptr;CurlSession* owner=nullptr;curl_slist* outgoing=nullptr;
  bool attached=false,complete=false,paused=false,ready=false,headersComplete=false,digest=false,proxyAuth=false,submission=false,requestIssued=false;
  CURLcode result=CURLE_OK;DWORD status=0;size_t headerBytes=0,offset=0;
  Bytes buffer,postBody;std::vector<std::pair<std::string,std::string>> response;
  std::vector<std::string> cookies;std::exception_ptr callbackError;
  std::string reuseIdentity;
  ~CurlRequestState();
  template<class T>void set(CURLoption option,T value){auto code=curl_easy_setopt(easy,option,value);if(code!=CURLE_OK)throw std::runtime_error("HTTP proxy configuration (option "+std::to_string(option)+"): "+curl_easy_strerror(code));}
  void append(const std::string& header){auto* next=curl_slist_append(outgoing,header.c_str());if(!next)throw std::bad_alloc();outgoing=next;}
  static int prerequest(void* opaque,char*,char*,int,int)noexcept{
   auto& self=*static_cast<CurlRequestState*>(opaque);
   try{
    if(self.callbackError)return CURL_PREREQFUNC_ABORT;
    if(!self.submission)return CURL_PREREQFUNC_OK;
    const bool rejected=(self.proxyAuth&&self.status==407)||(self.digest&&self.status==401);
    if(self.requestIssued&&!rejected){self.callbackError=std::make_exception_ptr(CurlPostReplayBlocked());return CURL_PREREQFUNC_ABORT;}
    self.requestIssued=true;
    // An authentication rejection permits one continuation, not a later
    // blind replay after that continuation loses its response. Empty POSTs
    // also submit a request, so this does not depend on upload byte counts.
    self.status=0;self.ready=false;self.headersComplete=false;self.response.clear();
    return CURL_PREREQFUNC_OK;
   }catch(...){self.callbackError=std::current_exception();return CURL_PREREQFUNC_ABORT;}
  }
  static size_t body(char* data,size_t size,size_t count,void* opaque)noexcept{
   auto& self=*static_cast<CurlRequestState*>(opaque);
   try{
    if(size&&count>SIZE_MAX/size)return 0;const auto bytes=size*count;
    if((self.digest&&self.status==401)||(self.proxyAuth&&self.status==407))return bytes;
    if(!self.buffer.empty()){self.paused=true;return CURL_WRITEFUNC_PAUSE;}
    if(bytes>CURL_MAX_WRITE_SIZE)throw std::runtime_error("HTTP response block exceeds the permitted size.");
    self.buffer.assign(data,data+bytes);self.offset=0;return bytes;
   }catch(...){self.callbackError=std::current_exception();return 0;}
  }
  static size_t header(char* data,size_t size,size_t count,void* opaque)noexcept{
   auto& self=*static_cast<CurlRequestState*>(opaque);
   try{
    if(size&&count>SIZE_MAX/size)return 0;const auto bytes=size*count;
    if(bytes>196608||self.headerBytes>196608-bytes)throw std::runtime_error("HTTP response headers exceed the permitted size.");
    self.headerBytes+=bytes;std::string line(data,bytes);
    if(line.rfind("HTTP/",0)==0){
     std::istringstream input(line);std::string version;unsigned code=0;input>>version>>code;
     if(code<100||code>599)throw std::runtime_error("Invalid HTTP response status.");
     self.status=code;self.ready=false;self.headersComplete=false;self.response.clear();
    }else if(line=="\r\n"||line=="\n"){
     // Digest may require a challenge exchange on this connection. Wait for its
     // final response or completion instead of exposing the intermediate 401.
     self.headersComplete=self.status>=200;self.ready=self.headersComplete&&!((self.digest&&self.status==401)||(self.proxyAuth&&self.status==407));
    }else{
     auto colon=line.find(':');if(colon==std::string::npos||self.response.size()>=512)throw std::runtime_error("Invalid HTTP response headers.");
     auto name=lower(trim(line.substr(0,colon))),value=trim(line.substr(colon+1));
     self.response.emplace_back(name,value);if(name=="set-cookie"&&self.status!=407)self.cookies.push_back(value);
    }
    return bytes;
   }catch(...){self.callbackError=std::current_exception();return 0;}
  }
  void check(){
   if(callbackError)std::rethrow_exception(callbackError);
   if(complete&&result!=CURLE_OK){
    // Only connection failures before an HTTP response qualify for PAC failover.
    // TLS, authentication, malformed responses and partial bodies do not qualify for PAC failover.
    const bool challengeOnly=headersComplete&&!ready&&((proxyAuth&&status==407)||(digest&&status==401));
    if(challengeOnly&&result==CURLE_OPERATION_TIMEDOUT)
     throw CurlResponseDisconnect("HTTP authentication response timed out.",ERROR_WINHTTP_TIMEOUT);
    if(challengeOnly&&(result==CURLE_GOT_NOTHING||result==CURLE_SEND_ERROR||result==CURLE_RECV_ERROR||result==CURLE_HTTP2_STREAM))
     throw CurlResponseDisconnect(std::string("HTTP connection closed before authentication completed: ")+curl_easy_strerror(result)+".");
    if(headersComplete&&(result==CURLE_PARTIAL_FILE||result==CURLE_RECV_ERROR||result==CURLE_HTTP2_STREAM||result==CURLE_OPERATION_TIMEDOUT))
     throw CurlBodyDisconnect(std::string("HTTP response body was interrupted: ")+curl_easy_strerror(result)+".");
    if(!headersComplete&&(result==CURLE_GOT_NOTHING||result==CURLE_SEND_ERROR||result==CURLE_RECV_ERROR||result==CURLE_HTTP2_STREAM))
     throw CurlResponseDisconnect(std::string("HTTP connection closed before complete response headers: ")+curl_easy_strerror(result)+".");
    DWORD code=0;if(!status){
     if(result==CURLE_COULDNT_CONNECT)code=ERROR_WINHTTP_CANNOT_CONNECT;
     else if(result==CURLE_COULDNT_RESOLVE_PROXY||result==CURLE_COULDNT_RESOLVE_HOST)code=ERROR_WINHTTP_NAME_NOT_RESOLVED;
     else if(result==CURLE_OPERATION_TIMEDOUT)code=ERROR_WINHTTP_TIMEOUT;
    }
    if(code)throw CurlConnectionFailure("HTTP proxy connection failed.",code);
    throw std::runtime_error(std::string("HTTP proxy request failed: ")+curl_easy_strerror(result)+".");
   }
  }
 };
// Workers cooperatively drive one multi handle. Every operation on attached
// handles and their callback state is serialized, including destruction.
class CurlSession {
 friend class CurlHttp;
 friend struct CurlRequestState;
 CURLM* multi=nullptr;
 std::mutex mutex;
 std::set<CurlRequestState*> requests;
 std::multimap<std::string,CURL*> reusable;
 std::exception_ptr failure;
 CURL* takeReusable(const std::string& key){
  std::lock_guard<std::mutex> lock(mutex);if(!key.empty()){auto found=reusable.find(key);if(found!=reusable.end()){auto* easy=found->second;reusable.erase(found);return easy;}}
  return curl_easy_init();
 }
 void require(CURLMcode code){
  if(code==CURLM_OK)return;
  try{throw std::runtime_error(std::string("HTTP connection pool failed: ")+curl_multi_strerror(code));}catch(...){failure=std::current_exception();}
  for(auto* request:requests)request->callbackError=failure;
  std::rethrow_exception(failure);
 }
 void pump(){
  if(failure)std::rethrow_exception(failure);
  int running=0;require(curl_multi_perform(multi,&running));
  int remaining=0;while(auto* message=curl_multi_info_read(multi,&remaining))if(message->msg==CURLMSG_DONE){
   CurlRequestState* request=nullptr;curl_easy_getinfo(message->easy_handle,CURLINFO_PRIVATE,&request);
   if(request){request->complete=true;request->result=message->data.result;}
  }
 }
 bool wait(std::unique_lock<std::mutex>& lock,const Cancel& cancel,ULONGLONG deadline){
  cancel.check();if(GetTickCount64()>=deadline)return false;
  require(curl_multi_poll(multi,nullptr,0,25,nullptr));pump();
  // Release ownership between polls so other workers can attach, consume or
  // cancel their streams, even when this request's server remains silent.
  lock.unlock();std::this_thread::yield();lock.lock();cancel.check();return true;
 }
public:
 static void initialize(){static const auto result=curl_global_init(CURL_GLOBAL_DEFAULT);if(result!=CURLE_OK)throw std::runtime_error("HTTP proxy transport initialization failed.");}
 CurlSession(){
  initialize();multi=curl_multi_init();if(!multi)throw std::bad_alloc();
  try{
   require(curl_multi_setopt(multi,CURLMOPT_PIPELINING,(long)CURLPIPE_MULTIPLEX));
   require(curl_multi_setopt(multi,CURLMOPT_MAXCONNECTS,32L));
   require(curl_multi_setopt(multi,CURLMOPT_MAX_TOTAL_CONNECTIONS,32L));
   require(curl_multi_setopt(multi,CURLMOPT_MAX_HOST_CONNECTIONS,32L));
   require(curl_multi_setopt(multi,CURLMOPT_MAX_CONCURRENT_STREAMS,32L));
  }catch(...){curl_multi_cleanup(multi);multi=nullptr;throw;}
 }
 ~CurlSession(){for(auto& entry:reusable)curl_easy_cleanup(entry.second);if(multi)curl_multi_cleanup(multi);}
 CurlSession(const CurlSession&)=delete;CurlSession& operator=(const CurlSession&)=delete;
};
inline CurlRequestState::~CurlRequestState(){
 // owner outlives this state, including constructor exceptions.
 std::unique_lock<std::mutex> lock;if(owner)lock=std::unique_lock<std::mutex>(owner->mutex);
 const bool removed=!attached||curl_multi_remove_handle(owner->multi,easy)==CURLM_OK;if(owner)owner->requests.erase(this);
 // Only fully consumed successful GETs can lend their authentication state.
 // Failed, partial, paused, cancelled and submitted requests are discarded.
 if(easy&&owner&&removed&&!owner->failure&&!reuseIdentity.empty()&&complete&&result==CURLE_OK&&!callbackError&&!submission&&!paused&&buffer.empty()&&status>=200&&status<400&&owner->reusable.size()<16){
  if(curl_easy_setopt(easy,CURLOPT_HTTPHEADER,static_cast<curl_slist*>(nullptr))==CURLE_OK&&curl_easy_setopt(easy,CURLOPT_PRIVATE,static_cast<void*>(nullptr))==CURLE_OK&&curl_easy_setopt(easy,CURLOPT_HEADERDATA,static_cast<void*>(nullptr))==CURLE_OK&&curl_easy_setopt(easy,CURLOPT_WRITEDATA,static_cast<void*>(nullptr))==CURLE_OK){
   try{owner->reusable.emplace(std::move(reuseIdentity),easy);easy=nullptr;}catch(...){/* Cache allocation cannot make destruction fail. */}
  }
 }
 if(easy)curl_easy_cleanup(easy);if(outgoing)curl_slist_free_all(outgoing);
}
class CurlHttp {
 using State=CurlRequestState;
 std::shared_ptr<CurlSession> session;
 std::unique_ptr<State> state=std::make_unique<State>();
 const int responseTimeout;
public:
 CurlHttp(const std::string& address,const std::wstring& rawHeaders,const Json& prefs,const Cancel& cancel,const Bytes* body,bool head,const std::pair<std::string,std::string>& digest={},std::shared_ptr<CurlSession> shared={} ):session(body||!shared?std::make_shared<CurlSession>():std::move(shared)),responseTimeout(serverResponseSeconds(prefs)*1000){
  auto& s=*state;s.owner=session.get();s.reuseIdentity=curlRequestReuseIdentity(address,rawHeaders,prefs,curlDirectRoute(Url(address),prefs),body!=nullptr,head,!digest.first.empty());s.easy=session->takeReusable(s.reuseIdentity);if(!s.easy)throw std::bad_alloc();
  // A previous successful Negotiate fallback may have forced a fresh socket.
  // That request-local retry flag must not follow a retained easy handle.
  s.set(CURLOPT_FRESH_CONNECT,0L);
  s.set(CURLOPT_PRIVATE,&s);s.set(CURLOPT_PIPEWAIT,body?0L:1L);
  s.digest=!digest.first.empty();
  s.set(CURLOPT_URL,address.c_str());s.set(CURLOPT_PROTOCOLS_STR,"http,https");s.set(CURLOPT_FOLLOWLOCATION,0L);
  s.set(CURLOPT_NOSIGNAL,1L); // NETRC support is excluded from this static build.
  s.set(CURLOPT_CONNECTTIMEOUT_MS,15000L);s.set(CURLOPT_HTTP_VERSION,yes(prefs,"DisableHttp2")?(long)CURL_HTTP_VERSION_1_1:(long)CURL_HTTP_VERSION_2TLS);
  s.set(CURLOPT_HTTP_CONTENT_DECODING,0L);s.set(CURLOPT_SUPPRESS_CONNECT_HEADERS,1L);
  s.set(CURLOPT_SSL_VERIFYPEER,1L);s.set(CURLOPT_SSL_VERIFYHOST,2L);
  s.set(CURLOPT_SSLVERSION,(long)(CURL_SSLVERSION_TLSv1_2|(yes(prefs,"UseTls13",true)?CURL_SSLVERSION_MAX_DEFAULT:CURL_SSLVERSION_MAX_TLSv1_2)));
  s.set(CURLOPT_PROXY_SSL_VERIFYPEER,1L);s.set(CURLOPT_PROXY_SSL_VERIFYHOST,2L);
  s.set(CURLOPT_PROXY_SSLVERSION,(long)CURL_SSLVERSION_TLSv1_2);
  s.set(CURLOPT_SSL_OPTIONS,0L); // Do not opt into automatic client-certificate selection.
  s.set(CURLOPT_NOPROXY,""); // The caller already resolved the explicit bypass policy.
  const auto mode=str(prefs,"ProxyMode");
  std::string scheme=mode=="Use a SOCKS5 proxy"?(yes(prefs,"CapturedProxyDNS",true)?"socks5h":"socks5"):mode=="Use a SOCKS4 / 4a proxy"?(yes(prefs,"CapturedProxyDNS",true)?"socks4a":"socks4"):str(prefs,"ResolvedPacProxyScheme","http");
  const bool direct=curlDirectRoute(Url(address),prefs);auto proxy=direct?std::string{}:scheme+"://"+str(prefs,"Proxy");s.set(CURLOPT_PROXY,proxy.c_str());
  auto proxyUser=str(prefs,"ProxyUser"),proxySecret=reveal(str(prefs,"ProxySecret"));
  if(!direct&&!proxyUser.empty()){s.proxyAuth=true;s.set(CURLOPT_PROXYUSERNAME,proxyUser.c_str());s.set(CURLOPT_PROXYPASSWORD,proxySecret.c_str());s.set(CURLOPT_PROXYAUTH,proxyAuthSchemes(prefs));}
  auto userAgent=httpUserAgent(prefs);s.set(CURLOPT_USERAGENT,userAgent.c_str());
  std::istringstream input(utf8(rawHeaders));std::string line;
  while(std::getline(input,line)){
   if(!line.empty()&&line.back()=='\r')line.pop_back();if(line.empty())continue;
   if(s.digest&&lower(line).rfind("authorization:",0)==0)continue;
   s.append(line);
  }
  // Headers belonging to the origin must never be placed on HTTPS CONNECT.
  s.set(CURLOPT_HEADEROPT,(long)CURLHEADER_SEPARATE);
  if(body){s.submission=true;s.postBody=*body;s.set(CURLOPT_POSTFIELDSIZE_LARGE,(curl_off_t)s.postBody.size());s.set(CURLOPT_POSTFIELDS,s.postBody.empty()?"":reinterpret_cast<const char*>(s.postBody.data()));s.set(CURLOPT_PREREQFUNCTION,State::prerequest);s.set(CURLOPT_PREREQDATA,&s);s.append("Expect:");}
  if(head)s.set(CURLOPT_NOBODY,1L);
  if(s.digest){s.set(CURLOPT_HTTPAUTH,(long)CURLAUTH_DIGEST);s.set(CURLOPT_USERNAME,digest.first.c_str());s.set(CURLOPT_PASSWORD,digest.second.c_str());}
  s.set(CURLOPT_HTTPHEADER,s.outgoing);s.set(CURLOPT_HEADERFUNCTION,State::header);s.set(CURLOPT_HEADERDATA,&s);
  s.set(CURLOPT_WRITEFUNCTION,State::body);s.set(CURLOPT_WRITEDATA,&s);
  std::unique_lock<std::mutex> lock(session->mutex);if(session->failure)std::rethrow_exception(session->failure);
  session->requests.insert(&s);
  if(curl_multi_add_handle(session->multi,s.easy)!=CURLM_OK){session->requests.erase(&s);throw std::runtime_error("HTTP proxy transfer initialization failed.");}s.attached=true;
  // Expose complete headers before reporting a body interruption. Callers must
  // validate terminal statuses and ranges before deciding whether a GET can retry.
  bool negotiateAttempted=false;
  auto retryNegotiate=[&]{
   if(negotiateAttempted||!s.proxyAuth||!s.complete||s.callbackError||proxyAuthMode(prefs)!="Automatic")return false;
   long connectStatus=0,available=0;
   const bool tunnelRejected=curl_easy_getinfo(s.easy,CURLINFO_HTTP_CONNECTCODE,&connectStatus)==CURLE_OK&&s.status==0&&connectStatus==407;
   if(body){
    // Zero uploaded body bytes alone does not prove a POST was not submitted
    // (an empty form still sends a request). Require a rejected HTTPS tunnel,
    // so no origin request could have crossed it, as well as zero upload bytes.
    curl_off_t uploaded=-1;
    if(!tunnelRejected||Url(address).scheme!="https"||curl_easy_getinfo(s.easy,CURLINFO_SIZE_UPLOAD_T,&uploaded)!=CURLE_OK||uploaded!=0)return false;
   }
   if(s.status!=407&&!tunnelRejected)return false;
   if(s.result!=CURLE_OK&&s.result!=CURLE_LOGIN_DENIED&&s.result!=CURLE_HTTP_RETURNED_ERROR&&!(tunnelRejected&&s.result==CURLE_RECV_ERROR))return false;
   const auto* features=curl_version_info(CURLVERSION_NOW);
   if(!features||!(features->features&CURL_VERSION_SPNEGO))return false;
   if(curl_easy_getinfo(s.easy,CURLINFO_PROXYAUTH_AVAIL,&available)!=CURLE_OK||!(available&CURLAUTH_NEGOTIATE)||(available&proxyAuthSchemes()))return false;
   // Only a terminal proxy rejection can enter here; never restart after an
   // origin response, an ambiguous network failure or a sent upload. Keep the same
   // explicit credentials, request headers, cancellation and overall deadline.
   negotiateAttempted=true;cancel.check();
   session->require(curl_multi_remove_handle(session->multi,s.easy));s.attached=false;
   s.set(CURLOPT_PROXYAUTH,(long)CURLAUTH_NEGOTIATE);
   s.set(CURLOPT_FRESH_CONNECT,1L);
   s.complete=false;s.result=CURLE_OK;s.status=0;s.ready=false;s.headersComplete=false;
   if(body)s.requestIssued=false; // The rejected CONNECT proved no origin request crossed the tunnel.
   s.paused=false;s.offset=0;s.buffer.clear();s.response.clear();s.cookies.clear();
   // Retain cumulative headerBytes to bound the entire authentication exchange.
   session->require(curl_multi_add_handle(session->multi,s.easy));s.attached=true;
   return true;
  };
  auto checkHeaders=[&]{if(retryNegotiate())return;try{s.check();}catch(const CurlBodyDisconnect&){if(!s.headersComplete)throw;}};
  const auto deadline=GetTickCount64()+responseTimeout;cancel.check();session->pump();cancel.check();checkHeaders();
  while(!s.ready&&!s.complete){
   // A response wait can expire after the request has already been sent.
   // Report a receive failure so it does not trigger proxy-route failover.
   if(!session->wait(lock,cancel,deadline))throw CurlResponseDisconnect("HTTP proxy timed out waiting for response headers.",ERROR_WINHTTP_TIMEOUT);
   checkHeaders();
  }
  if(s.status<100)throw std::runtime_error("The proxy returned no HTTP response.");
 }
 DWORD status()const{std::lock_guard<std::mutex> lock(session->mutex);return state->status;}
 std::string protocol()const{std::lock_guard<std::mutex> lock(session->mutex);long version=0;if(curl_easy_getinfo(state->easy,CURLINFO_HTTP_VERSION,&version)!=CURLE_OK)return {};if(version==CURL_HTTP_VERSION_2_0)return "HTTP/2";if(version==CURL_HTTP_VERSION_1_1)return "HTTP/1.1";if(version==CURL_HTTP_VERSION_1_0)return "HTTP/1.0";return {};}
 static bool supportsHttp2(){CurlSession::initialize();const auto* version=curl_version_info(CURLVERSION_NOW);return version&&(version->features&CURL_VERSION_HTTP2)!=0;}
 std::vector<std::string> headers(const wchar_t* name)const{std::lock_guard<std::mutex> lock(session->mutex);std::vector<std::string> values;const auto key=lower(utf8(name));for(const auto& entry:state->response)if(entry.first==key)values.push_back(entry.second);return values;}
 std::string header(const wchar_t* name)const{const auto values=headers(name);return values.empty()?"":values.front();}
 std::vector<std::string> receivedCookies()const{std::lock_guard<std::mutex> lock(session->mutex);return state->cookies;}
 size_t read(void* destination,size_t size,const Cancel& cancel){
  cancel.check();if(!size)return 0;std::unique_lock<std::mutex> lock(session->mutex);cancel.check();auto& s=*state;const auto deadline=GetTickCount64()+responseTimeout;
  while(s.buffer.empty()){
   s.check();if(s.complete)return 0;
   if(s.paused){s.paused=false;auto code=curl_easy_pause(s.easy,CURLPAUSE_CONT);if(code!=CURLE_OK)throw std::runtime_error("HTTP proxy resume failed.");s.check();if(!s.buffer.empty())break;}
   if(!session->wait(lock,cancel,deadline))throw CurlBodyDisconnect("HTTP proxy timed out waiting for response data.");
  }
  const auto count=std::min(size,s.buffer.size()-s.offset);memcpy(destination,s.buffer.data()+s.offset,count);s.offset+=count;
  if(s.offset==s.buffer.size()){s.buffer.clear();s.offset=0;}return count;
 }
};
}
