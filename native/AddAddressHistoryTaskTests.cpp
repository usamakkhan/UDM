#include "AddAddressHistoryTask.hpp"
#include <iostream>
using namespace udm;
template<class F>static bool until(F ready){const auto end=GetTickCount64()+6000;while(!ready()&&GetTickCount64()<end)Sleep(1);return ready();}
int wmain(int argc,wchar_t** argv){
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 2;fs::create_directories(root);Json checks=Json::array();std::string error;
 const auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{
  Manager manager(root/L"catalog");
  for(int i=0;i<40;++i)manager.jobs.push_back(std::make_shared<Job>(Json{{"Id",guid()},{"Url","https://history.test/"+std::to_string(i%32)},{"FileName","history.bin"},{"Folder",utf8((root/L"files").native())},{"Status","Paused"}}));
  const auto before=manager.snapshot();
  {
   std::atomic_uint notices=0;AddAddressHistoryTask task;check(task.start(manager,[&]{++notices;}),"One dialog can start an owned recent-address read");check(!task.start(manager),"An unconsumed read cannot be overwritten");check(until([&]{return task.ready();}),"The recent-address read settles asynchronously");const auto result=task.take();
   check(!result.cancelled&&result.error.empty()&&result.addresses.size()==25,"History retains the existing limit of twenty-five distinct addresses");
   check(result.addresses[0]=="https://history.test/7"&&result.addresses[7]=="https://history.test/0"&&result.addresses[8]=="https://history.test/31"&&result.addresses.back()=="https://history.test/15","Recent order and duplicate suppression match reverse catalog traversal");
   check(until([&]{return notices==1;})&&manager.snapshot()==before,"Reading history sends one result wake without modifying or saving downloads");
  }
  for(const bool decision:{false,true})for(const bool cancel:{false,true}){
   AddAddressHistoryTask task;std::atomic_bool waiting=false;std::promise<void> release,entered;auto gate=release.get_future().share(),ready=entered.get_future().share();std::thread writer;
   if(decision)manager.fileInfoDecisionPending=true;else writer=std::thread([&]{Lock lock(manager.mutex);entered.set_value();gate.wait();});
   struct Cleanup{Manager& manager;std::promise<void>& release;std::thread& writer;~Cleanup(){manager.fileInfoDecisionPending=false;try{release.set_value();}catch(...){}if(writer.joinable())writer.join();}} cleanup{manager,release,writer};
   if(!decision)check(ready.wait_for(std::chrono::seconds(3))==std::future_status::ready,"A real writer holds the catalog before Add URL history starts");
   task.start(manager,{},[&](const char* stage){if(std::string(stage)=="waiting-model")waiting=true;});check(until([&]{return waiting.load();})&&!task.ready(),"Catalog and foreign decision waits stay on the reader instead of the requesting thread");
   if(cancel){task.cancelRead();check(until([&]{return task.ready();}),"Cancellation wakes a blocked history read before its foreign owner releases");auto result=task.take();check(result.cancelled&&result.addresses.empty()&&manager.fileInfoDecisionPending.load()==decision,"Cancellation returns no stale history and preserves a foreign decision flag");}
   else{if(decision)manager.fileInfoDecisionPending=false;else{release.set_value();writer.join();}check(until([&]{return task.ready();})&&task.take().addresses.size()==25,"The existing wait resumes from a native model or decision notification");}
  }
  {
   AddAddressHistoryTask task;task.start(manager,{},[](const char* stage){if(std::string(stage)=="before-read")throw std::runtime_error("Owned history failure");});check(until([&]{return task.ready();}),"A failed advisory read settles without a UI callback");auto result=task.take();check(result.addresses.empty()&&!result.cancelled&&result.error=="Owned history failure","A history failure is explicit and cannot invent addresses");check(task.start(manager)&&until([&]{return task.ready();})&&task.take().addresses.size()==25,"A consumed error leaves the history owner reusable");
  }
  {
   AddAddressHistoryTask task;{Manager other(root/L"retired");task.start(other);check(until([&]{return task.ready();})&&task.take().addresses.empty(),"An empty history settles and releases its temporary Manager owner");other.stop();}task.cancelRead();task.finish();check(task.start(manager)&&until([&]{return task.ready();})&&task.take().addresses.size()==25,"A consumed reader survives its former Manager and can be reused");
  }
  check(manager.snapshot()==before,"All history reads preserve the original catalog and request fields");manager.stop();
 }catch(const std::exception& failure){error=failure.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
