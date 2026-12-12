#include "ProductLinkTask.hpp"
#include <iostream>
using namespace udm;
template<class F>static bool until(F test){const auto end=GetTickCount64()+5000;while(!test()&&GetTickCount64()<end)Sleep(1);return test();}
int wmain(int argc,wchar_t** argv){
 if(argc!=2||fs::exists(argv[1]))return 2;auto root=fs::absolute(argv[1]);fs::create_directories(root);Json checks=Json::array();std::string error;
 const auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{
  ProductLinkTask task;check(!task.valid()&&!task.ready(),"A fresh product-link owner has no worker");
  for(const std::string address:{"file:///C:/test","javascript:alert(1)","https://github.com.evil.invalid/usamakkhan/UDM","https://github.com/usamakkhan/UDM?changed=1","mailto:someone@example.invalid",""}){bool rejected=false;try{task.start(address);}catch(...){rejected=true;}check(rejected&&!task.valid(),"Unknown or modified product links fail before worker admission");}
  for(const auto* address:{productHome,productSupport,productLicense,toolbarGallery,productShareMail}){
   std::string received;DWORD worker=0;task.start(address,{},[&](const std::string& value){received=value;worker=GetCurrentThreadId();});check(until([&]{return task.ready();}),"An allowlisted product link publishes a result");auto result=task.take();check(result.error.empty()&&result.address==address&&received==address&&worker!=GetCurrentThreadId(),"The exact browser or mail-draft address crosses only the owned worker boundary");
  }
  std::promise<void> entered,release;auto gate=release.get_future().share();auto began=entered.get_future();std::atomic_uint notifications=0;
  task.start(productHome,[&]{++notifications;},[gate,&entered](const std::string&){entered.set_value();if(gate.wait_for(std::chrono::seconds(5))!=std::future_status::ready)throw std::runtime_error("Owned link deadline");});
  const bool held=began.wait_for(std::chrono::seconds(2))==std::future_status::ready&&task.valid()&&!task.ready();bool duplicate=false;try{task.start(productSupport);}catch(...){duplicate=true;}release.set_value();auto final=task.finish();
  check(held&&duplicate,"Accepted Windows handoff ownership prevents duplicate or replacement work");check(final.error.empty()&&final.address==productHome&&notifications==1&&!task.valid(),"Finish joins accepted work and its notification without losing the selected address");
  task.start(productShareMail,[]{throw std::runtime_error("Ignored link wake failure");},[](const std::string&){throw std::runtime_error("Owned mail handoff failure");});final=task.finish();check(final.error=="Owned mail handoff failure"&&final.address==productShareMail,"A mail-app failure remains reportable despite a throwing notification");
  task.start(productLicense,{},[](const std::string&){throw 7;});check(!task.finish().error.empty(),"Unknown Windows launch failures still produce an owned acknowledgement");
  task.start(productHome,{},[](const std::string&){});check(until([&]{return task.ready();})&&task.take().error.empty(),"The same owner can retry after a failed handoff");bool rejected=false;try{task.take();}catch(...){rejected=true;}check(rejected,"A product link result cannot be acknowledged twice");task.finish();task.finish();check(!task.valid(),"Repeated product-link owner cleanup is safe");
 }catch(const std::exception& problem){error=problem.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<error<<"\n";return error.empty()?0:1;
}
