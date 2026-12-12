#include "CurlRequestReuse.hpp"
#include <iostream>
using namespace udm;
int wmain(int argc,wchar_t** argv){
 if(argc!=2||fs::exists(argv[1]))return 2;fs::create_directories(argv[1]);Json checks=Json::array();std::string error;
 auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{
  const Json p={{"ProxyMode","Use a proxy server"},{"Proxy","127.0.0.1:19001"},{"ProxyUser","owned"},{"ProxySecret","protected-owned"},{"ProxyAuthMode","Automatic"}};
  const std::wstring h=L"Authorization: Bearer origin\r\nCookie: owned=origin\r\nIf-Match: \"v1\"\r\nRange: bytes=0-9\r\n";
  auto key=[&](const std::string& u,const std::wstring& headers,const Json& prefs,bool direct=false,bool body=false,bool head=false,bool digest=false){return curlRequestReuseIdentity(u,headers,prefs,direct,body,head,digest);};
  const std::string u="http://owned.example.test/a",a=key(u,h,p);check(!a.empty(),"Authenticated automatic proxy GET has an exact bounded reuse identity");
  check(a==key("http://owned.example.test/b",L"Authorization: Bearer origin\r\nCookie: owned=origin\r\nIf-Match: \"v2\"\r\nRange: bytes=10-19\r\n",p),"Resource URL and replaced range/conditional fields do not discard negotiated authentication");
  check(a!=key("http://owned.example.test:81/a",h,p)&&a!=key("https://owned.example.test/a",h,p),"Origin port and scheme isolate retained handles");
  check(a!=key("http://other.example.test/a",h,p),"Another origin cannot borrow retained authentication state");
  for(const auto* field:{"Proxy","ProxyUser","ProxySecret","ProxyBypass"}){auto changed=p;changed[field]="changed";check(a!=key(u,h,changed),field);}
  check(a!=key(u,L"Authorization: Bearer changed\r\nCookie: owned=origin\r\n",p),"Changed origin authorization cannot borrow the retained handle");
  check(a!=key(u,L"Authorization: Bearer origin\r\nCookie: owned=changed\r\n",p),"Changed origin cookies cannot borrow the retained handle");
  check(key(u,h,p,true).empty()&&key(u,h,p,false,true).empty()&&key(u,h,p,false,false,true).empty()&&key(u,h,p,false,false,false,true).empty(),"Direct, POST, HEAD and origin-Digest requests keep ordinary ownership");
  for(const auto* mode:{"Basic","Digest","NTLM","Negotiate"}){auto changed=p;changed["ProxyAuthMode"]=mode;check(key(u,h,changed).empty(),mode);}
  auto noUser=p;noUser["ProxyUser"]="";check(key(u,h,noUser).empty(),"Anonymous proxy requests are not retained by the authentication optimization");
  auto huge=p;huge["owned"]=std::string(1024*1024,'x');check(key(u,h,huge).empty(),"Oversized complete identities fall back without retention");
  check(key(u,L"Malformed",p).empty(),"Malformed identity header cannot enter the reuse pool");
 }catch(const std::exception& e){error=e.what();}
 atomicText(fs::path(argv[1])/L"results.json",Json{{"passed",error.empty()},{"error",error},{"checks",checks}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<error<<"\n";return error.empty()?0:1;
}
