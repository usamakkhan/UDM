#include "RestartTestCatalog.hpp"
#include "QueueCompletion.hpp"
#include "QueueStop.hpp"
#include "MediaStorage.hpp"
#include "Core.hpp"
#include "CurlHttp.hpp"
#include "GuiModels.hpp"
#include "StreamProgress.hpp"
#include "BrowserSettings.hpp"
#include "OptionsModel.hpp"
#include "Catalog.hpp"
#include "ZipPreview.hpp"
#include "Streaming.hpp"
#include "Launch.hpp"
#include <ws2tcpip.h>
#include <iostream>
#include <fstream>
#include <regex>
#include <future>
using namespace udm;
static int passed=0,failed=0;
static void check(bool ok,const std::string& name){if(!ok){++failed;std::cerr<<"FAIL "<<name<<std::endl;}else{++passed;std::cout<<"PASS "<<name<<std::endl;}}
template<class F>void rejects(F f,const std::string& name){try{f();check(false,name);}catch(...){check(true,name);}}
#include "MediaChecks.hpp"
#include "ParallelMediaChecks.hpp"
#include "AudioStreamingChecks.hpp"
#include "StreamRecoveryChecks.hpp"
#include "DialogChecks.hpp"
#include "CompletionPlanChecks.hpp"
#include "BridgeChecks.hpp"
class Fixture {
 SOCKET listener=INVALID_SOCKET;std::thread server;std::vector<std::thread> clients;std::atomic_bool stop{false};
 static void sendAll(SOCKET s,const std::string& text){size_t at=0;while(at<text.size()){int n=::send(s,text.data()+at,(int)std::min<size_t>(65536,text.size()-at),0);if(n<=0)return;at+=n;}}
 void serve(SOCKET s){try{DWORD timeout=3000;setsockopt(s,SOL_SOCKET,SO_RCVTIMEO,(const char*)&timeout,sizeof(timeout));std::string req;char b[4096];while(req.find("\r\n\r\n")==std::string::npos&&req.size()<32768){int n=recv(s,b,sizeof(b),0);if(n<=0)break;req.append(b,n);}auto first=req.find(' '),last=req.find(' ',first+1);std::string path=req.substr(first+1,last-first-1);std::smatch match;bool range=std::regex_search(req,match,std::regex("Range: bytes=([0-9]+)-([0-9]*)",std::regex::icase));i64 start=range?std::stoll(match[1]):0,end=range&&!match[2].str().empty()?std::stoll(match[2]):(i64)payload.size()-1;bool probe=range&&start==0&&end==0;requests++;if(req.find("If-Match: \"fixture-v1\"")!=std::string::npos)++adaptiveMatches;if(req.find("If-Unmodified-Since: Wed, 21 Oct 2015 07:28:00 GMT")!=std::string::npos)++adaptiveDates;if(range&&start==262144-64)resumedPrefix=true;
 if(path=="/stall-headers"||path=="/stall-body"){++stalled;if(path=="/stall-body")sendAll(s,"HTTP/1.1 200 OK\r\nContent-Length: 100\r\n\r\n");// Keep the stalled response alive until cancellation or fixture shutdown.
  // The request-parser timeout must not masquerade as a transfer restart.
  while(!stop){fd_set readable;FD_ZERO(&readable);FD_SET(s,&readable);timeval wait{0,100000};if(select(0,&readable,nullptr,nullptr,&wait)>0){char hold;if(recv(s,&hold,1,0)<=0)break;}}
 }
 else if(path=="/redirect"){sendAll(s,"HTTP/1.1 302 Found\r\nLocation: http://localhost:"+std::to_string(port)+"/sensitive\r\nContent-Length: 0\r\nConnection: close\r\n\r\n");}
 else if(path=="/sensitive"){sensitiveSeen=req.find("Cookie:")!=std::string::npos||req.find("Authorization:")!=std::string::npos||req.find("Referer:")!=std::string::npos;sendAll(s,"HTTP/1.1 200 OK\r\nContent-Length: 2\r\nConnection: close\r\n\r\nok");}
 else if(path=="/expired-after-stall"){for(int i=0;i<200&&stalled.load()<failureGate.load();++i)Sleep(10);sendAll(s,"HTTP/1.1 403 Forbidden\r\nContent-Length: 0\r\nConnection: close\r\n\r\n");}
 else if(path=="/expired")sendAll(s,"HTTP/1.1 403 Forbidden\r\nContent-Length: 0\r\nConnection: close\r\n\r\n");
 else if((path=="/busy-probe"&&probe&&++busyProbe==1)||(path=="/busy-worker"&&!probe&&++busyWorker==1))sendAll(s,"HTTP/1.1 503 Service Unavailable\r\nRetry-After: 1\r\nContent-Length: 0\r\nConnection: close\r\n\r\n");
 else if(path=="/forbidden-worker"&&!probe){++forbiddenWorker;sendAll(s,"HTTP/1.1 403 Forbidden\r\nContent-Length: 0\r\nConnection: close\r\n\r\n");}
 else if(path=="/always-busy"&&probe){++alwaysBusy;sendAll(s,"HTTP/1.1 503 Service Unavailable\r\nRetry-After: 0\r\nContent-Length: 0\r\nConnection: close\r\n\r\n");}
 else if(path=="/long-wait"&&probe){++longWait;sendAll(s,"HTTP/1.1 429 Too Many Requests\r\nRetry-After: 9999999999999999999\r\nContent-Length: 0\r\nConnection: close\r\n\r\n");}
 else if(path=="/cancel-retry"&&probe){++cancelRetry;sendAll(s,"HTTP/1.1 429 Too Many Requests\r\nRetry-After: 60\r\nContent-Length: 0\r\nConnection: close\r\n\r\n");}
 else if(path=="/cancel-worker"&&!probe){++cancelWorker;sendAll(s,"HTTP/1.1 429 Too Many Requests\r\nRetry-After: 60\r\nContent-Length: 0\r\nConnection: close\r\n\r\n");}
 else if(path=="/empty")sendAll(s,"HTTP/1.1 416 Range Not Satisfiable\r\nContent-Range: bytes */0\r\nContent-Length: 0\r\nConnection: close\r\n\r\n");
 else if(path=="/unknown")sendAll(s,"HTTP/1.1 200 OK\r\nConnection: close\r\n\r\nunknown-size-body");
 else if(path=="/html")sendAll(s,"HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n<a href='/file.zip'>file</a><a href='https://example.invalid/escape.zip'>external</a><a href='/child.html'>child</a>");
 else if(path=="/child.html")sendAll(s,"HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n<a href='/second.pdf'>pdf</a>");
 else{bool ranged=range&&path!="/plain";if(!ranged){start=0;end=(i64)payload.size()-1;}std::string header=ranged?"HTTP/1.1 206 Partial Content\r\n":"HTTP/1.1 200 OK\r\n";i64 realStart=start;const bool malformed=path=="/bad-range"&&!probe&&ranged;if(malformed){++badReplies;++start;}header+="ETag: \"fixture-v1\"\r\n";if(path=="/dated")header+="Last-Modified: Wed, 21 Oct 2015 07:28:00 GMT\r\n";if(ranged)header+="Content-Range: bytes "+std::to_string(start)+"-"+std::to_string(end)+"/"+std::to_string(payload.size())+"\r\n";header+="Content-Length: "+std::to_string(end-realStart+1)+"\r\nConnection: close\r\n\r\n";sendAll(s,header);if(!ranged&&payload.size()>4*1024*1024)Sleep(250);auto body=payload.substr((size_t)realStart,(size_t)(end-realStart+1));if(malformed)body.assign(body.size(),char(0));if(path=="/truncate"&&!probe&&body.size()>10)body.resize(body.size()/2);if(path=="/slow"&&!probe){for(size_t at=0;at<body.size();at+=16384){sendAll(s,body.substr(at,16384));Sleep(8);}}else sendAll(s,body);}
 }catch(...){}shutdown(s,SD_BOTH);closesocket(s);}
public:std::atomic_int badReplies{0},adaptiveMatches{0},adaptiveDates{0};unsigned short port=0;std::string payload;std::atomic_int requests{0},stalled{0},failureGate{0},busyProbe{0},busyWorker{0},forbiddenWorker{0},alwaysBusy{0},longWait{0},cancelRetry{0},cancelWorker{0};std::atomic_bool sensitiveSeen{false},resumedPrefix{false};
 Fixture(size_t bytes=3*1024*1024+731){payload.resize(bytes);for(size_t i=0;i<payload.size();++i)payload[i]=(char)((i*31+7)%251);listener=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);if(listener==INVALID_SOCKET)throw std::runtime_error("Fixture socket failed.");sockaddr_in a{};a.sin_family=AF_INET;a.sin_addr.s_addr=htonl(INADDR_LOOPBACK);if(bind(listener,(sockaddr*)&a,sizeof(a))||listen(listener,32))throw std::runtime_error("Fixture bind failed.");int n=sizeof(a);getsockname(listener,(sockaddr*)&a,&n);port=ntohs(a.sin_port);server=std::thread([this]{while(!stop){fd_set set;FD_ZERO(&set);FD_SET(listener,&set);timeval wait{0,100000};if(select(0,&set,nullptr,nullptr,&wait)>0){auto s=accept(listener,nullptr,nullptr);if(s!=INVALID_SOCKET)clients.emplace_back([this,s]{serve(s);});}}});}
 ~Fixture(){stop=true;if(server.joinable())server.join();closesocket(listener);for(auto& t:clients)if(t.joinable())t.join();}
 std::string url(const char* path)const{return "http://127.0.0.1:"+std::to_string(port)+path;}
};
#include "AuthenticationChecks.hpp"
#include "PlayerChecks.hpp"
#include "AdaptiveChecks.hpp"
#include "DirectMediaRefreshChecks.hpp"
#include "TransferChecks.hpp"
#include "RecoveryChecks.hpp"
#include "WorkflowChecks.hpp"
#include "QuotaChecks.hpp"
#include "DuplicateChecks.hpp"
#include "OverwriteChecks.hpp"
#include "HlsPlaylistChecks.hpp"
#include "HlsRecordingChecks.hpp"
#include "LiveHlsChecks.hpp"
#include "LiveHlsTracksChecks.hpp"
#include "ReliabilityChecks.hpp"
#include "CheckpointChecks.hpp"
#include "SchedulerChecks.hpp"
#include "GuiChecks.hpp"
#include "QueueChecks.hpp"
#include "WakeChecks.hpp"
#include "CatalogChecks.hpp"
#include "ZipPreviewChecks.hpp"
#include "ToolbarChecks.hpp"
#include "StartupExportChecks.hpp"
#include "PostChecks.hpp"
#include "IdmExportChecks.hpp"
#include "CaptureReceiptChecks.hpp"
#include "CaptureLegacyChecks.hpp"
#include "CaptureTransactionChecks.hpp"
#include "CaptureAtomicChecks.hpp"
#include "CapturePresentationChecks.hpp"
#include "CaptureReviewChecks.hpp"
#include "CaptureExclusionChecks.hpp"
#include "OfflineChecks.hpp"
#include "OfflineArchiveChecks.hpp"
#include "GrabberChecks.hpp"
#include "GrabberFilterChecks.hpp"
#include "GrabberActionChecks.hpp"
#include "GrabberLinkChecks.hpp"
#include "GrabberContextChecks.hpp"
#include "GrabberSessionChecks.hpp"
#include "BrowserCookieChecks.hpp"
#include "CookieResumeChecks.hpp"
#include "DownloadSessionChecks.hpp"
#include "ConnectionChecks.hpp"
#include "ProxyPolicyChecks.hpp"
#include "BrowserProxyChecks.hpp"
#include "PreviewChecks.hpp"
#include "ScannerChecks.hpp"
#include "OptionsChecks.hpp"
#include "ContentSniffChecks.hpp"
#include "UpdateChecks.hpp"
#include "ContentSniffCorpusChecks.hpp"
#include "CaptureRulesChecks.hpp"
#include "ProtocolFallbackChecks.hpp"
#include "WindowsLoginChecks.hpp"
#include "FtpChecks.hpp"
#include "ProxyLoginChecks.hpp"
#include "PacChecks.hpp"
#include "NetworkRecord.hpp"
static void protocolChecks(Fixture& fixture){
 check(CurlHttp::supportsHttp2(),"Bundled explicit-proxy transport includes HTTP/2 support");
 auto prefs=defaultSettings();prefs["ProxyMode"]="Connect directly";Cancel cancel;Http response(fixture.url("/file"),{},prefs,cancel);
 check(response.protocol()=="HTTP/1.1","Negotiated protocol reports the HTTP/1.1 origin response");
 auto data=response.all(4*1024*1024,cancel);check(std::string(data.begin(),data.end())==fixture.payload,"Protocol reporting leaves the response stream intact");
}
#include "DialCredentialChecks.hpp"
#include "MediaAdmissionChecks.hpp"
int main(int argc,char** argv){if(argc>=3&&std::string(argv[1])=="--scanner-fixture")return scannerFixture();WSADATA winsock{};WSAStartup(MAKEWORD(2,2),&winsock);CoInitializeEx(nullptr,COINIT_MULTITHREADED);if(argc==3&&std::string(argv[1])=="--grabber-session-spec"){auto result=grabberSessionFeatureSpec(fs::path(wide(argv[2])));CoUninitialize();WSACleanup();return result;}if(argc==3&&std::string(argv[1])=="--feature-spec"){auto result=offlineFeatureSpec(fs::path(wide(argv[2])));CoUninitialize();WSACleanup();return result;}if(argc==3&&std::string(argv[1])=="--grabber-link-spec"){auto result=grabberLinkFeatureSpec(fs::path(wide(argv[2])));CoUninitialize();WSACleanup();return result;}if(argc==4&&std::string(argv[1])=="--media-crash-fixture")return mediaCrashChild(fs::path(wide(argv[2])),argv[3]);if(argc==4&&std::string(argv[1])=="--capture-crash-fixture")return captureAtomicCrashChild(fs::path(wide(argv[2])),argv[3]);auto testBase=argc==3&&std::string(argv[1])=="--test-root"?fs::absolute(fs::path(wide(argv[2]))):appDir()/L"test-output";auto root=testBase/wide(guid());fs::create_directories(root);monitorRecordPath()=root/L"network-helper.json";try{
 if(argc==2&&std::string(argv[1])=="--queue-action-checks"){
  Fixture fixture;queueChecks(root,fixture);schedulerChecks(root,fixture);catalogChecks(root);
  Manager m(root/L"combined-actions");auto prefs=m.state["Settings"];prefs["DownloadFolder"]=utf8((root/L"combined-files").wstring());prefs["CategoryFolders"]=false;m.setSettings(prefs);auto q=defaultQueue();setQueueCompletionSteps(q,{"Exit UDM","Disconnect dial-up / VPN"},false);m.setQueue(q);auto job=m.add(fixture.url("/range"),"","combined.bin");m.queueRun("Main queue",true);
  for(int i=0;i<1000;++i){m.tick();if(str(job->snapshot(),"Status")=="Complete"&&!m.isActive(job))break;Sleep(10);}m.tick();auto events=m.takeQueueCompletions();check(events.size()==1&&queueEventSteps(events[0])==std::vector<std::string>{"Disconnect dial-up / VPN","Exit UDM"},"Actual successful transfer emits the complete ordered queue plan");m.tick();check(m.takeQueueCompletions().empty(),"Combined queue plan emits only once");m.stop();
  std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;
 }
 if(argc==2&&std::string(argv[1])=="--media-receipt-checks"){mediaAdmissionChecks(root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--live-hls-stop-checks"){for(int trial=0;trial<8;++trial){auto trialRoot=root/wide(std::to_string(trial));fs::create_directories(trialRoot);liveHlsChecks(trialRoot,true);}std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--dial-credential-checks"){dialCredentialChecks();dialCredentialOsChecks(root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--capture-review-checks"){captureReviewChecks(root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==5&&std::string(argv[1])=="--verify-manifest"){
  // --verify-manifest <latest.json> <public key, 128 hex> <installed version>: prints ok/error for the PowerShell signing test.
  try{auto hex=std::string(argv[3]);if(hex.size()!=128)throw std::runtime_error("The public key is 64 bytes in hex.");unsigned char key[64];for(int i=0;i<64;++i)key[i]=(unsigned char)std::stoul(hex.substr(2*i,2),nullptr,16);
   auto manifest=parseUpdateManifest(readText(fs::path(wide(argv[2])),65536),key,argv[4]);std::cout<<"ok version="<<manifest.version<<" newer="<<(manifest.newer?1:0)<<" setup="<<updateSetupFileName(manifest)<<" sha256="<<manifest.setupSha256<<std::endl;CoUninitialize();WSACleanup();return 0;}
  catch(const std::exception& e){std::cout<<"error: "<<e.what()<<std::endl;CoUninitialize();WSACleanup();return 1;}
 }
 if(argc==2&&std::string(argv[1])=="--update-checks"){updateChecks(root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--post-checks"){postChecks(root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--legacy-http-resume-checks"){legacyHttpResumeChecks(root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--transfer-checks"){transferChecks(root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--deferred-date-range-checks"){deferredDateRangeChecks(root);savedRangeChecks(root,true);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--saved-etag-range-checks"){savedRangeChecks(root,false);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--capture-presentation-checks"){capturePresentationChecks(root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--capture-atomic-checks"){captureAtomicChecks(root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--capture-transaction-checks"){captureReceiptChecks(root);captureLegacyChecks(root);captureTransactionChecks(root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc>=2&&std::string(argv[1])=="--capture-exclusion-checks"){auto output=argc==3?fs::path(wide(argv[2])):root;fs::create_directories(output);captureExclusionChecks(output);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--idm-export-checks"){Fixture fixture;individualStartChecks(root,fixture);idmExportChecks(root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--startup-export-checks"){Fixture fixture;startupExportChecks(root,fixture);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--toolbar-checks"){toolbarChecks(root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==3&&std::string(argv[1])=="--toolbar-skin-check"){auto skin=loadToolbarSkin(fs::absolute(fs::path(wide(argv[2]))));Json images=Json::object();for(const auto& image:skin.images)images[image.first]={{"width",image.second.width},{"height",image.second.height}};std::cout<<Json{{"name",skin.name},{"images",images}}.dump()<<std::endl;CoUninitialize();WSACleanup();return 0;}
 if(argc==2&&std::string(argv[1])=="--proxy-login-checks"){proxyLoginChecks(root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--pac-checks"){pacChecks(root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--browser-proxy-checks"){Fixture fixture;browserProxyChecks(root,fixture);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--ftp-checks"){ftpChecks(root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--windows-login-checks"){windowsLoginChecks(root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--protocol-fallback-checks"){Fixture fixture;protocolFallbackChecks(root,fixture);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--capture-rules-checks"){captureRulesChecks();std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==3&&std::string(argv[1])=="--sniff-corpus"){contentSniffCorpusChecks(fs::path(wide(argv[2])));std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--content-sniff-checks"){contentSniffChecks(root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--zip-checks"){zipChecks(root);remoteZipModelChecks(root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--offline-layout-checks"){offlineArchiveChecks(root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--direct-refresh-checks"){
  Cancel c;execute(appDir()/L"tools"/L"ffmpeg.exe",{L"-hide_banner",L"-loglevel",L"error",L"-nostdin",L"-y",L"-f",L"lavfi",L"-i",L"color=c=blue:s=1280x720:r=10:d=1",L"-c:v",L"libx264",L"-preset",L"ultrafast",L"-pix_fmt",L"yuv420p",(root/L"generated-video.mp4").wstring()},30,c);
  execute(appDir()/L"tools"/L"ffmpeg.exe",{L"-hide_banner",L"-loglevel",L"error",L"-nostdin",L"-y",L"-f",L"lavfi",L"-i",L"sine=frequency=440:duration=1",L"-c:a",L"aac",(root/L"generated-audio.mp4").wstring()},30,c);
  directMediaRefreshChecks(root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;
 }

 if(argc==2&&std::string(argv[1])=="--adaptive-refresh-checks"){
  Cancel c;execute(appDir()/L"tools"/L"ffmpeg.exe",{L"-hide_banner",L"-loglevel",L"error",L"-nostdin",L"-y",L"-f",L"lavfi",L"-i",L"color=c=blue:s=1280x720:r=10:d=1",L"-f",L"lavfi",L"-i",L"sine=frequency=440:duration=1",L"-c:v",L"libx264",L"-preset",L"ultrafast",L"-pix_fmt",L"yuv420p",L"-c:a",L"aac",(root/L"adaptive-source.mp4").wstring()},30,c);
  adaptiveRefreshChecks(root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;
 }

 if(argc==2&&std::string(argv[1])=="--cookie-checks"){browserCookieChecks(root);cookieResumeChecks(root);downloadSessionChecks(root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--grabber-checks"){Fixture fixture;grabberChecks(root,fixture);grabberFilterChecks(root);grabberActionChecks(root);grabberLinkChecks(root);grabberContextChecks(root);grabberSessionChecks(root);browserCookieChecks(root);cookieResumeChecks(root);downloadSessionChecks(root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--quota-checks"){Fixture fixture;quotaChecks(root,fixture);duplicateChecks(root,fixture);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--overwrite-checks"){Fixture fixture;overwriteChecks(root,fixture);duplicateChecks(root,fixture);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--media-prefetch-network"){
  Fixture fixture;Manager manager(root/L"prefetch-network");manager.state["Settings"]["DownloadFolder"]=utf8((root/L"downloads").wstring());manager.state["Settings"]["PrefetchFileInfo"]=true;
  auto make=[&](const char* endpoint,const char* name){auto job=manager.add("https://www.youtube.com/watch?v=abcdefghijk","",name);job->data["SourceUrl"]="https://www.youtube.com/watch?v=abcdefghijk";setStreams(manager,job,"https://r1.googlevideo.com/videoplayback","https://r1.googlevideo.com/videoplayback");job->video->data["Url"]=fixture.url(endpoint);job->audio->data["Url"]=fixture.url(endpoint);return job;};
  auto job=make("/range","network-prefetch.mp4");manager.beginPrefetch(job);bool ready=false;
  for(int i=0;i<1000;++i){Sleep(10);Lock lock(manager.mutex);if(!manager.isActive(job)){ready=true;break;}}
  {Lock lock(manager.mutex);check(ready&&num(job->video->data,"Received")>0&&num(job->audio->data,"Received")>0&&!fs::exists(job->target()),"Video prefetch receives real HTTP bytes without publishing invalid media");}
  check(str(job->data,"Status")=="Failed"&&!job->data.contains("PrefetchedFinalSize"),"Invalid prefetched tracks never claim an exact final size");
  manager.endPrefetch(job);check(!manager.isActive(job)&&!fs::exists(job->target())&&fs::exists(job->video->target())&&fs::exists(job->audio->target()),"Cancel retains both HTTP-prefetched tracks without a final file");
  for(bool audioFails:{false,true}){
   auto rejected=make("/stall-body",audioFails?"audio-rejected.mp4":"video-rejected.mp4");
   (audioFails?rejected->audio:rejected->video)->data["Url"]=fixture.url("/expired-after-stall");
   const auto stallsBefore=fixture.stalled.load();fixture.failureGate=stallsBefore+1;
   auto cancel=std::make_shared<Cancel>();auto started=GetTickCount64();bool originalError=false;
   try{mediaTransfer(manager,rejected,cancel);}catch(const HttpRejected& error){originalError=error.status==403;}catch(...){}
   check(originalError,audioFails?"Audio HTTP rejection survives companion cancellation":"Video HTTP rejection survives companion cancellation");
   check(fixture.stalled.load()>stallsBefore&&GetTickCount64()-started<2000&&!cancel->cancelled()&&!fs::exists(rejected->target())&&!rejected->data.contains("PrefetchedFinalSize"),"Track failure promptly joins its stalled companion without publishing or cancelling caller");
  }
  std::atomic_int earlyProgress{0};manager.event=[&](JobPtr,bool complete){if(!complete)++earlyProgress;};
  auto early=make("/stall-body","early-confirmation.mp4");const auto initialStalls=fixture.stalled.load();manager.beginPrefetch(early);
  for(int i=0;i<200&&fixture.stalled.load()<initialStalls+2;++i)Sleep(10);
  check(fixture.stalled.load()==initialStalls+2,"Both prefetched HTTP tracks are in flight before early confirmation");
  Sleep(3100);
  check(manager.isActive(early)&&fixture.stalled.load()==initialStalls+2,"Stalled prefetch requests survive beyond the request-parser timeout");
  bool invalidEdit=false;try{manager.confirmPrefetchedMedia(early,{{"Folder","relative"}});}catch(...){invalidEdit=true;}
  check(invalidEdit&&yes(early->data,"ConfirmationPending"),"Invalid early destination preserves the confirmation gate");
  {Handle held(CreateFileW((manager.root/L"state.json").c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr));
   bool saveFailed=false;try{manager.confirmPrefetchedMedia(early,{{"FileName","save-failed.mp4"}});}catch(...){saveFailed=true;}
   check(held&&saveFailed&&yes(early->data,"ConfirmationPending")&&str(early->data,"FileName")=="early-confirmation.mp4","Failed early confirmation save restores destination and gate");
  }
  const auto inFlight=fixture.stalled.load();check(manager.confirmPrefetchedMedia(early,{{"Folder",utf8((root/L"early-moved").wstring())},{"FileName","changed-while-fetching.mp4"}}),"Start changes destination without cancelling unfinished prefetch");Sleep(150);
  {Lock lock(manager.mutex);check(manager.isActive(early)&&!yes(early->data,"ConfirmationPending")&&yes(early->data,"ContinuedMediaPrefetch")&&!yes(early->data,"ReusedPrefetchedOutput")&&!early->data.contains("PrefetchedFinalSize")&&fixture.stalled.load()==inFlight&&earlyProgress==1,"Early Start keeps the same HTTP requests and does not invent a verified output size");}
  auto pauseAt=GetTickCount64();manager.pause(early);while(manager.isActive(early)&&GetTickCount64()-pauseAt<2000)Sleep(10);
  check(!manager.isActive(early)&&!fs::exists(early->target()),"Pause still cancels a confirmed in-flight prefetch without publishing");manager.event={};
  std::atomic_int immediateProgress{0};manager.event=[&](JobPtr,bool complete){if(!complete)++immediateProgress;};
  auto immediate=make("/stall-body","immediate-confirmation.mp4");const auto immediateStalls=fixture.stalled.load();
  {Lock lock(manager.mutex);manager.beginPrefetch(immediate);check(manager.confirmPrefetchedMedia(immediate,Json::object()),"Start can confirm immediately after launching prefetch");}
  for(int i=0;i<200&&fixture.stalled.load()<immediateStalls+2;++i)Sleep(10);
  check(fixture.stalled.load()==immediateStalls+2&&immediateProgress==1,"Immediate confirmation requests one progress window regardless of worker scheduling");
  manager.pause(immediate);for(int i=0;i<200&&manager.isActive(immediate);++i)Sleep(10);
  check(!manager.isActive(immediate)&&!fs::exists(immediate->target()),"Immediate-confirmation transfer remains cancellable");manager.event={};
  auto stalled=make("/stall-body","stalled-media-prefetch.mp4");manager.beginPrefetch(stalled);Sleep(150);auto before=GetTickCount64();manager.endPrefetch(stalled);check(GetTickCount64()-before<2000&&!manager.isActive(stalled),"Cancel interrupts stalled video prefetch promptly");
  std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;
 }
 if(argc==2&&std::string(argv[1])=="--schedule-seconds-checks"){
  Fixture fixture;queueChecks(root,fixture);wakeChecks(root);
  {TestTimeZone zone("UTC0");auto utc=[](const char* value){return parseDate(Json(value));};auto now=utc("2026-09-28T09:00:00.000Z");auto q=defaultQueue();q["Scheduled"]=true;q["WakeComputer"]=true;q["StartMinute"]=540;q["StartSecond"]=15;q["StopMinute"]=540;q["StopSecond"]=45;
   check(!inWindow(q,now+14999)&&inWindow(q,now+15000)&&inWindow(q,now+44999)&&!inWindow(q,now+45000),"Second-resolution window includes its start and excludes its stop");
   check(nextQueueWake(q,now+5000)==now+15000,"Wake finds a second boundary later in the current minute");
   check(nextQueueWake(q,now+20000)==now+86400000+15000,"Wake skips an already active short window");
   q["StartMinute"]=1439;q["StartSecond"]=50;q["StopMinute"]=0;q["StopSecond"]=10;q["Days"]=1<<1;
   auto midnight=utc("2026-09-29T00:00:00.000Z");check(inWindow(q,midnight+9999)&&!inWindow(q,midnight+10000),"Overnight second window belongs to its selected start day");
   check(nextIndependentStop(540,now+10000,25)==now+25000,"Independent stop can occur later in the current minute");
   check(nextIndependentStop(540,now+25000,25)==now+86400000+25000,"Independent stop does not rearm an elapsed instant");
   auto stop=defaultQueue();stop["StopWithoutStartEnabled"]=true;stop["StopWithoutStartMinute"]=540;stop["StopWithoutStartSecond"]=25;armIndependentStop(stop,Json::object(),now);auto previous=stop;stop["StopWithoutStartSecond"]=35;armIndependentStop(stop,previous,now);
   check(parseDate(stop["StopWithoutStartUtc"])==now+35000,"Changing only stop seconds rearms the independent deadline");
   q=defaultQueue();q["Scheduled"]=true;q["StopMinute"]=540;q["StopSecond"]=25;armDailyManualStop(q,Json::object(),now,true);previous=q;q["StopSecond"]=35;armDailyManualStop(q,previous,now,true);
   check(parseDate(q["ManualDailyStopUtc"])==now+35000,"Changing only seconds rearms a manually started daily stop");
   Manager saved(root/L"second-queue-state");q["StartSecond"]=12;q["StopSecond"]=35;saved.setQueue(q);
   for(const auto* key:{"StartSecond","StopSecond","StopWithoutStartSecond"})for(auto invalid:Json::array({-1,60,1.5,"15"})){auto bad=q;bad[key]=invalid;rejects([&]{saved.setQueue(bad);},"Invalid schedule seconds rejected atomically");}
   auto bad=q;bad["StopMinute"]=1440;rejects([&]{saved.setQueue(bad);},"End-of-day boundary rejects nonzero seconds");
   {Manager restored(udm::test::savedClassicCatalog(saved));auto restoredQueue=restored.state["Queues"][0];check(num(restoredQueue,"StartSecond")==12&&num(restoredQueue,"StopSecond")==35,"Second fields survive catalog reload");}
   auto old=defaultQueue();old["Scheduled"]=true;old["StartMinute"]=540;old["StopMinute"]=600;check(inWindow(old,now)&&!inWindow(old,now-1),"Legacy minute-only queues retain zero-second behavior");
  }
  {TestTimeZone zone("PST8PDT");auto now=parseDate(Json("2026-03-08T09:00:00.000Z"));check(nextIndependentStop(150,now,25)==parseDate(Json("2026-03-08T10:00:00.000Z")),"Second-resolution stop in a spring gap uses the first valid instant");
   auto q=defaultQueue();q["Scheduled"]=true;q["WakeComputer"]=true;q["StartMinute"]=90;q["StartSecond"]=25;q["StopMinute"]=105;q["StopSecond"]=40;
   check(nextQueueWake(q,parseDate(Json("2026-11-01T08:50:00.000Z")))==parseDate(Json("2026-11-01T09:30:25.000Z")),"Second-resolution wake finds the second autumn occurrence");
  }
  {DYNAMIC_TIME_ZONE_INFORMATION zone{};bool found=false;for(DWORD i=0;;++i){auto status=EnumDynamicTimeZoneInformation(i,&zone);if(status==ERROR_NO_MORE_ITEMS)break;if(status!=ERROR_SUCCESS)throw std::runtime_error("Cannot enumerate time-zone fixture");if(std::wstring(zone.TimeZoneKeyName)==L"Pacific Standard Time"){found=true;break;}}check(found,"Seconds ambiguity test has its Windows time-zone fixture");if(found){
   zone.DynamicDaylightTimeDisabled=FALSE;auto late=parseDate(Json("2026-11-01T09:30:15.123Z"));auto local=localScheduleTime(late,&zone);
   check(editedScheduleSecond(local,date(late),&zone)==late,"Unchanged seconds preserve the saved autumn occurrence and milliseconds");local.wSecond=25;
   check(editedScheduleSecond(local,date(late),&zone)==parseDate(Json("2026-11-01T08:30:25.000Z")),"Editing seconds selects the documented first autumn occurrence");
  }}
  std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;
 }
 if(argc==2&&std::string(argv[1])=="--adaptive-prefetch-checks"){
  Manager manager(root/L"adaptive-prefetch-state");manager.state["Settings"]["CategoryFolders"]=false;manager.state["Settings"]["DownloadFolder"]=utf8((root/L"downloads").wstring());mediaChecks(manager,root);adaptiveChecks(manager,root);
  for(bool cancel:{false,true}){
   const std::string source="https://www.youtube.com/watch?v=abcdefghijk";
   auto job=manager.add(source,"",cancel?"media-clock-cancel.mp4":"media-clock-confirm.mp4");job->data["SourceUrl"]=source;
   setStreams(manager,job,"https://r1.googlevideo.com/videoplayback?id=fixture","https://r1.googlevideo.com/videoplayback?id=fixture");
   for(auto child:{job->video,job->audio}){fs::create_directories(child->target().parent_path());fs::copy_file(root/(child==job->video?L"generated-video.mp4":L"generated-audio.mp4"),child->target());child->data["Status"]="Complete";}
   const auto began=std::chrono::steady_clock::now();manager.beginPrefetch(job);bool ready=false;i64 exact=-1;double network=0;
   for(int i=0;i<3000;++i){Sleep(10);Lock lock(manager.mutex);exact=num(job->data,"PrefetchedFinalSize",-1);ready=exact>0;if(ready){network=real(job->data,"TransferSeconds");break;}if(!manager.isActive(job))break;}
   check(ready,"Regular media reaches exact-size confirmation gate");if(!ready){manager.endPrefetch(job);continue;}
   Sleep(2000);
   if(cancel)manager.endPrefetch(job,true);else check(manager.confirmPrefetchedDownload(job,Json::object()),"Regular media confirmation reuses prefetch");
   for(int i=0;i<3000&&manager.isActive(job);++i)Sleep(10);
   const double wall=std::chrono::duration<double>(std::chrono::steady_clock::now()-began).count();Lock lock(manager.mutex);
   check(!manager.isActive(job)&&wall-real(job->data,"ElapsedSeconds")>=1.8,"Regular media excludes confirmation idle time");
   check(real(job->data,"TransferSeconds")==network,"Regular media retains measured network time after confirmation or cancellation");
   check(cancel?(str(job->data,"MediaPhase")=="Paused"&&!job->data.contains("PrefetchedFinalSize")&&!fs::exists(job->target())):(str(job->data,"MediaPhase")=="Complete"&&(i64)fs::file_size(job->target())==exact),"Regular media reports final phase and preserves exact-size publication");
   if(cancel){
    const auto receipt=job->data.value("RetainedMediaOutput",Json::object());
    const auto staged=fs::path(wide(str(receipt,"Path")));
    check(num(receipt,"Size")==exact&&fs::is_regular_file(staged)&&fileHash(staged)==str(receipt,"Sha256"),
          "Closing File Info retains its verified assembly for Resume");
   }
  }
  bool phases=true;for(auto job:manager.jobs)if(str(job->data,"Status")=="Complete"&&!str(job->data,"ProtectedAdaptive").empty())phases&=str(job->data,"MediaPhase")=="Complete";
  check(phases,"Completed adaptive outputs do not retain a waiting or merging phase");
  Fixture timing;timing.payload=readText(root/L"adaptive-source.mp4");
  Json plan={{"type","hls"},{"height",720},{"audioExpected",true},{"tracks",Json::array({{{"kind","video"},{"segments",Json::array({{{"url",timing.url("/range")}}})}}})}};
  for(bool cancel:{false,true}){
   auto job=manager.receive({{"action","adaptive"},{"url",timing.url("/player")},{"filename",cancel?"timing-cancel":"timing-confirm"},{"plan",plan}});
   const auto began=std::chrono::steady_clock::now();manager.beginPrefetch(job);bool ready=false;
   for(int i=0;i<3000;++i){Sleep(10);Lock lock(manager.mutex);ready=num(job->data,"PrefetchedFinalSize",-1)>0;if(ready||!manager.isActive(job))break;}
   check(ready,"Timing fixture reaches verified confirmation gate");if(!ready){manager.endPrefetch(job);continue;}
   double network;{Lock lock(manager.mutex);network=real(job->data,"TransferSeconds");}
   Sleep(2000);
   if(cancel)manager.endPrefetch(job);else check(manager.confirmPrefetchedDownload(job,Json::object()),"Timing fixture confirms the existing prefetch");
   for(int i=0;i<3000&&manager.isActive(job);++i)Sleep(10);
   const double wall=std::chrono::duration<double>(std::chrono::steady_clock::now()-began).count();
   Lock lock(manager.mutex);
   check(!manager.isActive(job)&&wall-real(job->data,"ElapsedSeconds")>=1.8,"Confirmation idle time is excluded from adaptive elapsed time");
   check(real(job->data,"TransferSeconds")==network,"Confirmation and cancellation preserve measured network time");
   check(cancel?(str(job->data,"Status")=="Paused"&&str(job->data,"MediaPhase")=="Paused"&&!job->data.contains("PrefetchedFinalSize")):str(job->data,"MediaPhase")=="Complete","Timing fixture finishes in the correct user-visible state");
  }
  auto badPlan=plan;badPlan["height"]=1080;
  auto bad=manager.receive({{"action","adaptive"},{"url",timing.url("/player")},{"filename","phase-invalid-quality"},{"plan",badPlan}});
  manager.beginPrefetch(bad);for(int i=0;i<3000&&manager.isActive(bad);++i)Sleep(10);
  {Lock lock(manager.mutex);check(str(bad->data,"Status")=="Failed"&&str(bad->data,"MediaPhase")=="Failed"&&!bad->data.contains("PrefetchedFinalSize"),"Failed adaptive prefetch clears its exact-size claim and reports Failed");}
  for(const auto& kind:{"adaptive","video","audio"}){
   const auto recoveryRoot=root/wide(std::string(kind)+"-phase-recovery");std::vector<std::string> statuses={"Downloading","Merging","Paused","Failed","Complete","Awaiting confirmation","Queued"};std::vector<std::string> retained;
   {
    Manager saved(recoveryRoot);saved.state["Settings"]["CategoryFolders"]=false;
    for(const auto& status:statuses){
     auto job=saved.add(timing.url("/range"),utf8((root/L"recovery-downloads").wstring()),std::string(kind)+status+".mp4","Main queue",true);
     if(std::string(kind)=="adaptive")job->data["ProtectedAdaptive"]=protect(plan.dump());
     else{job->data["SourceUrl"]="https://www.youtube.com/watch?v=abcdefghijk";setStreams(saved,job,"https://r1.googlevideo.com/videoplayback?id=fixture","https://r1.googlevideo.com/videoplayback?id=fixture");if(std::string(kind)=="audio"){job->video.reset();job->data.erase("Video");job->data["MediaOutput"]="audio";}
      for(auto child:{job->video,job->audio})if(child){fs::create_directories(child->target().parent_path());writeBytes(child->target(),Bytes{'k','e','e','p'});child->data["Status"]="Complete";retained.push_back(utf8(child->target().wstring()));}
     }
     job->data["Status"]=status;job->data["MediaPhase"]="Waiting for confirmation";job->data["ConfirmationPending"]=true;job->data["PrefetchedFinalSize"]=123;
    }
    fs::create_directories(recoveryRoot/L"media");writeBytes(recoveryRoot/L"media"/L"retained.part",Bytes{'k','e','e','p'});saved.save();
   }
   {
    Manager restored(recoveryRoot);
    for(size_t i=0;i<statuses.size();++i){auto job=restored.jobs.at(i);const auto expected=statuses[i]=="Complete"?"Complete":statuses[i]=="Failed"?"Failed":statuses[i]=="Queued"?"Queued":"Paused";
     check(str(job->data,"Status")==expected&&str(job->data,"MediaPhase")==expected&&!yes(job->data,"ConfirmationPending")&&(statuses[i]=="Complete"||!job->data.contains("PrefetchedFinalSize")),"Restart normalizes "+std::string(kind)+" phase and invalidates unconfirmed size: "+expected);
    }
    bool intact=readText(recoveryRoot/L"media"/L"retained.part")=="keep";for(const auto& path:retained)intact&=readText(fs::path(wide(path)))=="keep";
    check(intact,"Media recovery preserves retained download bytes: "+std::string(kind));
   }
  }
  std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;
 }
 if(argc==2&&std::string(argv[1])=="--media-checks"){Manager manager(root/L"media-state");manager.state["Settings"]["CategoryFolders"]=false;manager.state["Settings"]["DownloadFolder"]=utf8((root/L"downloads").wstring());mediaChecks(manager,root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--parallel-media-checks"){Manager manager(root/L"parallel-state");manager.state["Settings"]["CategoryFolders"]=false;manager.state["Settings"]["DownloadFolder"]=utf8((root/L"downloads").wstring());parallelMediaChecks(manager);parallelMediaChecks(manager,true);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--live-hls-track-checks"){liveHlsTracksChecks(root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 hlsPlaylistChecks();
 hlsRecordingChecks(root);
 if(argc==2&&std::string(argv[1])=="--hls-playlist-checks"){std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 liveHlsChecks(root);
 liveHlsTracksChecks(root);
 if(argc==2&&std::string(argv[1])=="--live-hls-checks"){std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 optionsChecks(root);captureRulesChecks();
 if(argc==2&&std::string(argv[1])=="--options-checks"){std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--dialog-checks"){dialogChecks(root);completionPlanChecks(root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 dialogChecks(root);
 completionPlanChecks(root);
 if(argc==2&&std::string(argv[1])=="--media-recovery-checks"){streamRecoveryChecks(root);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 if(argc==2&&std::string(argv[1])=="--scanner-checks"){Fixture fixture;scannerChecks(root,fixture);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}

 if(argc==2&&std::string(argv[1])=="--connection-checks"){Fixture fixture;protocolChecks(fixture);connectionChecks(root);proxyPolicyChecks(root);browserProxyChecks(root,fixture);std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
 {
  SpeedMeter meter;check(meter.update(1000,1,true)==1000,"Speed meter uses transferred bytes and real elapsed time");
  check(meter.update(1000,1,true)==500,"Speed meter smooths a short zero-byte interval");
  meter.update(5000,3,true);check(meter.update(5000,5,true)==0,"Speed falls to zero after a full stalled window");
  check(meter.update(9000,.2,false)==0,"Paused transfer clears the display window");
  check(meter.update(10000,2,true)==500,"Resume excludes retained bytes and paused time");
  meter.reset();meter.update(4000,4,true);check(meter.update(5000,2,true)==800,"Irregular updates trim the oldest interval by elapsed time");
  check(meter.update(0,1,true)==0,"Counter reset cannot create a negative speed");
 }
 previewChecks();
 check(utf8(wide("日本語—UDM🙂"))=="日本語—UDM🙂","UTF-8 and UTF-16 round trip");check(safeName("../../CON.txt")=="_CON.txt","Windows reserved filename normalization");check(safeName("a:b?.mp4")=="a_b_.mp4","Unsafe filename characters");rejects([]{Url u("https://user:secret@example.com/file");},"Embedded URL credentials rejected");rejects([]{Url u("file:///C:/Windows/test");},"Non-network URL rejected");check(expand("https://example.com/[001-003].zip").size()==3,"Numeric URL expansion");check(expand("https://example.com/[a-c].zip")[2]=="https://example.com/c.zip","Alphabetic URL expansion");rejects([]{expand("https://example.com/[1-1001].zip");},"Batch bounds");check(hostIs("r1.googlevideo.com","googlevideo.com")&&!hostIs("evilgooglevideo.com","googlevideo.com"),"Exact media host suffix");rejects([]{validateStream("https://googlevideo.com.evil.invalid/videoplayback");},"Deceptive capture host rejected");check(parseDate(date(1700000000000LL))==1700000000000LL,"Legacy DateTime serialization");check(dictionary(Json::array({{{"Key","Archives"},{"Value","C:\\files"}}}))["Archives"]=="C:\\files","Legacy dictionary deserialization");auto secret=protect("cookies=秘密🙂");check(reveal(secret)=="cookies=秘密🙂","DPAPI current-user encryption round trip");check(secret.find("cookies")==std::string::npos,"Secrets encrypted at rest");rejects([]{validateHeaders({{"Cookie","x\r\nInjected: y"}});},"Header injection rejected");auto q=defaultQueue();q["Scheduled"]=true;q["StartMinute"]=1380;q["StopMinute"]=60;q["Days"]=1<<1;SYSTEMTIME t{};t.wYear=2026;t.wMonth=9;t.wDay=22;t.wHour=0;t.wMinute=30;check(inWindow(q,utcScheduleTime(t)),"Overnight queue belongs to start day");q["Enabled"]=false;check(!inWindow(q,0,true),"Disabled queue overrides manual run");
 auto proto=Proto().set(1,123ULL).set(5,std::string("opaque")).floating(35,1.0f).set(99,Bytes{0,1,2,255});check(Proto::parse(proto.encode()).encode()==proto.encode(),"Protobuf unknown fields preserved");rejects([]{Proto::parse(Bytes{0x08,0x80});},"Truncated protobuf rejected");check(umpInteger(Bytes{0x7f})==127&&umpInteger(Bytes{0x80,1})==64&&umpInteger(Bytes{0xf0,0x78,0x56,0x34,0x12})==0x12345678,"UMP variable integers");auto id=formatIdentity({{"id","137"},{"lastModified","12345"},{"xtags","x"}});check(sameFormat(id,id),"Full stream identity equality");check(!sameFormat(id,formatIdentity({{"id","137"},{"lastModified","12346"},{"xtags","x"}})),"Stale stream identity rejected");
 {
  const auto addresses=expand("https://example.com/[01-02]/part-[a-c].zip");
  check(addresses==std::vector<std::string>{
   "https://example.com/01/part-a.zip","https://example.com/01/part-b.zip","https://example.com/01/part-c.zip",
   "https://example.com/02/part-a.zip","https://example.com/02/part-b.zip","https://example.com/02/part-c.zip"},
   "Multiple URL ranges expand in stable Cartesian order with numeric padding");
  check(expand("https://example.com/[1-2]/[a-b].zip\nhttps://example.com/1/a.zip").size()==4,
   "Repeated batch addresses remain deduplicated");
  rejects([]{expand("https://example.com/[001-040]/[001-030].zip");},
   "Combined URL ranges cannot exceed the batch limit");
  rejects([]{expand("https://example.com/[1-c].zip");},
   "Mixed numeric and alphabetic range endpoints are rejected");
 }
 playerChecks();
 Fixture fixture;grabberChecks(root,fixture);grabberFilterChecks(root);grabberActionChecks(root);grabberLinkChecks(root);grabberContextChecks(root);grabberSessionChecks(root);browserCookieChecks(root);cookieResumeChecks(root);downloadSessionChecks(root);Manager manager(root/L"state");manager.state["Settings"]["CategoryFolders"]=false;manager.state["Settings"]["DownloadFolder"]=utf8((root/L"downloads").wstring());manager.state["Settings"]["Retries"]=0;auto run=[&](const char* path,const char* name){auto job=manager.add(fixture.url(path),"",name);transfer(manager,job,std::make_shared<Cancel>());return job;};auto expected=root/L"expected.bin";writeBytes(expected,Bytes(fixture.payload.begin(),fixture.payload.end()));auto hash=fileHash(expected);Fixture large(6*1024*1024+731);auto ranged=manager.add(large.url("/range"),"","range.bin");transfer(manager,ranged,std::make_shared<Cancel>());check(readText(ranged->target(),8*1024*1024)==large.payload,"Parallel range download matches every byte");check(yes(ranged->data,"RangeSupported")&&ranged->data["Segments"].size()>1,"Validated parallel range plan");check(fs::exists(ranged->target().wstring()+L":Zone.Identifier"),"Internet zone marking");auto plain=run("/plain","plain.bin");check(fileHash(plain->target())==hash&&!yes(plain->data,"RangeSupported"),"No-range server fallback");auto empty=run("/empty","empty.bin");check(fs::file_size(empty->target())==0,"Empty resource download");auto unknown=run("/unknown","unknown.bin");check(readText(unknown->target())=="unknown-size-body","Unknown-length resource download");auto mismatch=manager.add(fixture.url("/range"),"","mismatch.bin","Main queue",true,{},std::string(64,'0'));rejects([&]{transfer(manager,mismatch,std::make_shared<Cancel>());},"SHA mismatch blocks publication");check(!fs::exists(mismatch->target()),"Mismatched hash output absent");auto bad=manager.add(large.url("/bad-range"),"","bad.bin");transfer(manager,bad,std::make_shared<Cancel>());check(large.badReplies>0&&bad->data["Segments"].size()==1,"Incorrect helper Content-Range rejected");check(readText(bad->target(),8*1024*1024)==large.payload,"Only the valid full response is published after a corrupt helper reply");auto trunc=manager.add(fixture.url("/truncate"),"","truncate.bin");rejects([&]{transfer(manager,trunc,std::make_shared<Cancel>());},"Truncated response rejected");check(!fs::exists(trunc->target()),"Truncated output absent");auto collision=manager.add(fixture.url("/range"),"","collision.bin");writeBytes(collision->target(),Bytes{'k','e','e','p'});rejects([&]{transfer(manager,collision,std::make_shared<Cancel>());},"Existing destination not overwritten");check(readText(collision->target())=="keep","Existing file preserved");
 auto slow=manager.add(fixture.url("/slow"),"","resume.bin");auto cancel=std::make_shared<Cancel>();auto future=std::async(std::launch::async,[&]{try{transfer(manager,slow,cancel);}catch(const Cancelled&){};});for(int i=0;i<100;++i){Sleep(10);Lock l(manager.mutex);if(num(slow->data,"Received")>65536)break;}cancel->stop=true;future.get();check(num(slow->data,"Received")>0&&!fs::exists(slow->target()),"Pause preserves parts without publishing output");transfer(manager,slow,std::make_shared<Cancel>());check(fileHash(slow->target())==hash,"Resume assembles exact original bytes");Cancel c;Http redirect(fixture.url("/redirect"),{{"Cookie","secret"},{"Authorization","Basic private"},{"Referer","private"}},manager.state["Settings"],c);auto body=redirect.all(10,c);check(std::string(body.begin(),body.end())=="ok"&&!fixture.sensitiveSeen,"Cross-origin redirect strips sensitive headers");
 auto p=Json{{"Id",guid()},{"Name","Fixture project"},{"StartUrl",fixture.url("/html")},{"Extensions","zip pdf"},{"Depth",1},{"MaxPages",5},{"Links",Json::array()}};p=explore(p,manager.state["Settings"],c);check(p["Links"].size()==2,"Grabber depth and same-origin restriction");manager.saveProject(p);check(manager.addProject(p,"Main queue",true)==2&&manager.addProject(p,"Main queue",true)==0,"Saved grabber project deduplication");auto snapshot=manager.snapshot();manager.save();{auto copy=udm::test::savedClassicCatalog(manager);auto savedBytes=readText(copy/L"state.json");Manager reopened(copy);check(reopened.snapshot()["Downloads"].size()==snapshot["Downloads"].size(),"Download history reload");check(readText(copy/L"state.before-native.json")==savedBytes,"Migration backup retained");}check(fs::exists(root/L"state"/L"state.json.bak"),"Atomic state backup");rejects([&]{manager.receive({{"action","media"},{"url","https://www.youtube.com/watch?v=abcdefghijk"},{"height",1080}});},"Browser handoff without captured stream rejected");auto incoming=manager.receive({{"action","add"},{"url",fixture.url("/browser-new")},{"filename","from-browser.bin"}});check(str(incoming->data,"Status")=="Awaiting confirmation","Browser handoff waits for confirmation");check(manager.receive({{"action","add"},{"url",fixture.url("/browser-new")},{"filename","from-browser.bin"}})->id()==incoming->id(),"Duplicate browser handoff returns same record");
 for(const char* route:{"/stall-headers","/stall-body"}){
  auto cancellation=std::make_shared<Cancel>();auto before=fixture.stalled.load();
  auto pending=std::async(std::launch::async,[&]{try{Http response(fixture.url(route),{},manager.state["Settings"],*cancellation);response.all(100,*cancellation);return false;}catch(const Cancelled&){return true;}catch(...){return false;}});
  for(int i=0;i<200&&fixture.stalled.load()==before;++i)Sleep(5);
  auto start=GetTickCount64();cancellation->stop=true;bool stopped=pending.get();
  check(stopped&&fixture.stalled.load()>before&&GetTickCount64()-start<1500,route==std::string("/stall-headers")?"Pause cancels pending HTTP headers promptly":"Pause cancels stalled HTTP body promptly");
 }
 {
  auto p=defaultSettings();auto basic=browserPreferences(p);
  check(str(basic,"forceKey")=="Ctrl"&&str(basic,"bypassKey")=="Alt","Default browser keys match the reference convention");
  check(yes(basic,"forceClick")&&yes(basic,"forceSkipWeb")&&!yes(basic,"captureWebPlayers"),"Browser capture defaults require an intentional click");
  check(basic["panelTypes"]["mp4"]==true&&basic["contextMenu"]["All"]==true,"Default panel types and browser menus remain enabled");
  validatePanelHosts("* a *.example.test");check(true,"Panel exceptions accept wildcard-all and short host patterns");
  auto custom=p;custom["CaptureForceKey"]="Alt+Ctrl+Shift+Ins";custom["CaptureBypassKey"]="Del";custom["CaptureForceClick"]=false;custom["VideoPanelTypes"]={{"mp4",true},{"webm",false}};custom["VideoPanelMinKb"]={{"mp4",1024}};custom["VideoPanelExcludedHosts"]="*.example.test media.*";custom["BrowserContextMenus"]={{"chromium",{{"Link",false},{"All",true}}},{"firefox",{{"Link",true},{"All",false}}}};
  validateBrowserSettings(custom);check(!yes(browserPreferences(custom),"forceClick")&&browserPreferences(custom)["panelMinKb"]["mp4"]==1024,"Custom panel and key rules serialize");
  check(browserPreferences(custom,"chrome.exe")["contextMenu"]["Link"]==false&&browserPreferences(custom,"FIREFOX.EXE")["contextMenu"]["All"]==false,"Context menus use the verified browser family");
  auto broken=custom;broken["CaptureForceKey"]="Ins+Ins";rejects([&]{validateBrowserSettings(broken);},"Repeated force keys rejected");
  broken=custom;broken["CaptureForceKey"]="Del";rejects([&]{validateBrowserSettings(broken);},"Force key rejects bypass-only Delete");
  broken=custom;broken["CaptureBypassKey"]="Ctrl+Alt";broken["CaptureForceKey"]="Alt+Ctrl";rejects([&]{validateBrowserSettings(broken);},"Equivalent differently ordered key combinations conflict");
  broken=custom;broken["VideoPanelMinKb"]["mp4"]=-1;rejects([&]{validateBrowserSettings(broken);},"Negative panel minimum rejected");
  broken=custom;broken["VideoPanelMinKb"]["webm"]=1.5;rejects([&]{validateBrowserSettings(broken);},"Fractional panel minimum rejected");
  broken=custom;broken["VideoPanelMinKb"]["exe"]=1;rejects([&]{validateBrowserSettings(broken);},"Panel minimum must name a configured type");
  broken=custom;broken["VideoPanelTypes"]["mp4"]="false";rejects([&]{validateBrowserSettings(broken);},"Panel file type flags must be boolean");
  broken=custom;broken["VideoPanelExcludedHosts"]="https://example.test/path";rejects([&]{validateBrowserSettings(broken);},"Panel host exceptions reject URL syntax");
  broken=custom;broken["BrowserContextMenus"]["chromium"]["Unknown"]=true;rejects([&]{validateBrowserSettings(broken);},"Unsupported menu commands rejected");
  {Manager customManager(root/L"custom-browser-settings");customManager.setSettings(custom);}Manager customRestored(root/L"custom-browser-settings");check(browserPreferences(customRestored.state["Settings"])==browserPreferences(custom),"Browser customization survives persistence");
  check(yes(basic,"panelEnabled")&&yes(basic,"captureAllowed")&&str(basic,"panelPosition")=="Top right","Browser settings preserve existing panel defaults");
  p["CaptureExcludedUrls"]="https://example.com/private/*\nhttps://*.example.org/files/*";
  p["VideoPanelPosition"]="Bottom left";p["VideoPanelCompact"]=true;p["CaptureForceKey"]="Alt+Shift";
  validateBrowserSettings(p);check(browserPreferences(p)["excludedUrls"].size()==2&&yes(browserPreferences(p),"panelCompact"),"Desktop panel preferences serialize without private settings");
  check(!basic.contains("ProxySecret")&&!basic.contains("SiteLogins"),"Browser settings omit stored credentials");
  auto invalid=p;invalid["CaptureExcludedUrls"]="file:///C:/secret/*";rejects([&]{validateBrowserSettings(invalid);},"Address exceptions reject non-web schemes");
  invalid=p;invalid["CaptureForceKey"]="Alt";rejects([&]{validateBrowserSettings(invalid);},"Force and bypass keys must differ");
  invalid=p;invalid["VideoPanelMenuWidth"]=900;rejects([&]{validateBrowserSettings(invalid);},"Panel menu size has explicit bounds");
  invalid=p;invalid["VideoPanelPosition"]="elsewhere";rejects([&]{validateBrowserSettings(invalid);},"Panel position validates enum");
  invalid=p;invalid["CaptureExcludedHosts"]="https://example.com";rejects([&]{validateBrowserSettings(invalid);},"Capture host exceptions reject URL syntax");
  {Manager prefs(root/L"browser-settings");prefs.setSettings(p);}
  Manager restored(root/L"browser-settings");
  check(browserPreferences(restored.state["Settings"])==browserPreferences(p),"Browser preferences survive a state reload");
 }
 catalogChecks(root);individualStartChecks(root,fixture);idmExportChecks(root);
 zipChecks(root);remoteZipModelChecks(root);toolbarChecks(root);contentSniffChecks(root);
 recycleChecks(root);
 queueChecks(root,fixture);wakeChecks(root);startupExportChecks(root,fixture);
 auto failedProject=explore({{"Id",guid()},{"Name","Error fixture"},{"StartUrl",fixture.url("/expired")},{"Extensions","zip"},{"Depth",0},{"MaxPages",1}},manager.state["Settings"],c);check(failedProject["Errors"].size()==1&&num(failedProject,"PagesVisited")==1,"Grabber records HTTP failures for its error dialog");
 authenticationChecks(root);
 guiChecks(root,fixture);
 mediaAdmissionChecks(root);updateChecks(root);protocolChecks(fixture);connectionChecks(root);dialCredentialChecks();proxyPolicyChecks(root);browserProxyChecks(root,fixture);offlineModelChecks(root);offlineArchiveChecks(root);postChecks(root);captureReceiptChecks(root);captureLegacyChecks(root);captureTransactionChecks(root);captureAtomicChecks(root);capturePresentationChecks(root);captureReviewChecks(root);captureExclusionChecks(root);completionActionChecks(root);checkpointChecks(root);
 schedulerChecks(root,fixture);scannerChecks(root,fixture);protocolFallbackChecks(root,fixture);windowsLoginChecks(root);ftpChecks(root);proxyLoginChecks(root);pacChecks(root);
 reliabilityChecks(root,fixture);
 duplicateChecks(root,fixture);overwriteChecks(root,fixture);
 workflowChecks(root,fixture);quotaChecks(root,fixture);
 recoveryChecks(root,fixture);
 transferChecks(root);
 mediaChecks(manager,root);parallelMediaChecks(manager);parallelMediaChecks(manager,true);audioStreamingChecks(manager,root);streamRecoveryChecks(root);
 adaptiveChecks(manager,root);directMediaRefreshChecks(root);
 bridgeChecks(manager);
 auto report=Json{{"passed",passed},{"failed",failed},{"language","C++17"},{"engine","WinHTTP"},{"fixtureRequests",fixture.requests.load()},{"root",utf8(root.wstring())},{"finished",date()}};atomicText(appDir()/L"native-test-evidence.json",report.dump(2));
 }catch(const std::exception& e){++failed;std::cerr<<"UNEXPECTED "<<e.what()<<std::endl;}std::cout<<passed<<" passed, "<<failed<<" failed"<<std::endl;CoUninitialize();WSACleanup();return failed?1:0;}
