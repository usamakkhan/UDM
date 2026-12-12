#include "CurlHttp.hpp"
#include <iostream>
using namespace udm;
int wmain(int argc,wchar_t** argv){
 if(argc!=3||fs::exists(argv[2]))return 2;auto root=fs::absolute(argv[2]);fs::create_directories(root);Json rows=Json::array();std::string error;
 WSADATA sockets{};WSAStartup(MAKEWORD(2,2),&sockets);CoInitializeEx(nullptr,COINIT_MULTITHREADED);
 try{
  auto input=Json::parse(readText(fs::absolute(argv[1])));auto shared=std::make_shared<CurlSession>();std::weak_ptr<CurlSession> weak=shared;
  for(const auto& spec:input["requests"]){
   const auto action=str(spec,"action","full"),name=str(spec,"name");Json row={{"name",name},{"action",action}};Bytes data;std::string outcome="complete",detail;
   auto cancel=std::make_shared<Cancel>();if(action=="cancel-headers")cancel->deadline=GetTickCount64()+500;
   const auto begun=GetTickCount64();
   try{
    CurlHttp http(str(spec,"url"),wide(str(spec,"headers")),spec["preferences"],*cancel,nullptr,false,{},shared);
    row["status"]=http.status();if(http.status()!=200)throw std::runtime_error("Unexpected fixture status.");
    if(action=="partial"||action=="cancel-body"){
     uint8_t first=0;if(http.read(&first,1,*cancel)!=1)throw std::runtime_error("Missing first byte.");data.push_back(first);
     if(action=="cancel-body"){cancel->stop=true;http.read(&first,1,*cancel);throw std::runtime_error("Cancellation was ignored.");}
     outcome="partial";
    }else{
     uint8_t buffer[4096];for(;;){auto count=http.read(buffer,sizeof(buffer),*cancel);if(!count)break;data.insert(data.end(),buffer,buffer+count);if(data.size()>1024*1024)throw std::runtime_error("Fixture byte bound exceeded.");}
    }
   }catch(const Cancelled&){outcome="cancelled";}catch(const CurlBodyDisconnect& e){outcome="interrupted";detail=e.what();}
   row["elapsedMs"]=GetTickCount64()-begun;row["outcome"]=outcome;row["bytes"]=data.size();row["bodyBase64"]=b64(data);row["error"]=detail;
   row["passed"]=outcome==str(spec,"expected","complete");rows.push_back(row);if(!yes(row,"passed"))throw std::runtime_error("Unexpected outcome: "+name);
  }
  shared.reset();if(!weak.expired())throw std::runtime_error("Shared proxy transport retained after its final owner.");
 }catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"error",error},{"requests",rows}}.dump(2),false);std::cout<<rows.size()<<" requests; "<<error<<"\n";CoUninitialize();WSACleanup();return error.empty()?0:1;
}
