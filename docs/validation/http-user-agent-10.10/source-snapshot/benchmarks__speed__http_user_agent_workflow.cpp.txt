#include "Core.hpp"
#include <iostream>
using namespace udm;
int wmain(int argc,wchar_t** argv){
 if(argc!=4||fs::exists(argv[1]))return 2;auto root=fs::absolute(argv[1]);fs::create_directories(root);Json checks=Json::array(),observations=Json::array();std::string error;bool all=true;
 WSADATA sockets{};WSAStartup(MAKEWORD(2,2),&sockets);CoInitializeEx(nullptr,COINIT_MULTITHREADED);
 auto check=[&](bool ok,const char* label){checks.push_back({{"name",label},{"passed",ok}});if(!ok)throw std::runtime_error(label);};
 try{
  for(int backend=0;backend<2;++backend){const auto base=utf8(argv[backend+2]);
   for(const std::string name:{"default","empty","setting","header-upper","header-lower","captured","captured-lower"}){
    std::string failure;try{
    Json prefs={{"ProxyMode","Connect directly"}};Headers headers;
    if(name=="empty")prefs["UserAgent"]="";
    if(name=="setting"||name.rfind("header-",0)==0||name.rfind("captured",0)==0)prefs["UserAgent"]="OwnedSetting/7";
    if(name=="header-upper")headers["User-Agent"]="OwnedHeader/8";
    if(name=="header-lower"||name=="captured-lower")headers["user-agent"]="OwnedLower/8";
    if(name.rfind("captured",0)==0)prefs["ActiveBrowserSession"]={{"Origin",Url(base).origin},{"UserAgent","OwnedCaptured/9"},{"LogoutPages",""},{"Cookies",Json::array()}};
    auto cancel=std::make_shared<Cancel>();cancel->deadline=GetTickCount64()+10000;Http response(base+"/"+name,headers,prefs,*cancel);
    check(response.status==200,"User-Agent selection preserves successful response status");std::string text;char buffer[16];for(size_t count;(count=response.read(buffer,sizeof(buffer),*cancel))!=0;)text.append(buffer,count);check(text=="owned","Identity selection preserves complete response bytes");
    }catch(const std::exception& e){failure=e.what();all=false;}observations.push_back({{"backend",backend?"curl":"winhttp"},{"case",name},{"passed",failure.empty()},{"error",failure}});
   }
  }
 }catch(const std::exception& e){error=e.what();}
 Json result={{"passed",error.empty()&&all},{"error",error},{"checks",checks},{"observations",observations}};atomicText(root/L"results.json",result.dump(2),false);std::cout<<result.dump()<<"\n";CoUninitialize();WSACleanup();return error.empty()&&all?0:1;
}
