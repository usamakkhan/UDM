#ifndef UDM_FILE_INFO_PREFETCH_HEADER
#define UDM_FILE_INFO_PREFETCH_HEADER "../../native/FileInfoPrefetchTask.hpp"
#endif
#include UDM_FILE_INFO_PREFETCH_HEADER
#include <iostream>
using namespace udm;
template<class F>static bool until(F test){const auto end=GetTickCount64()+1500;while(!test()&&GetTickCount64()<end)Sleep(1);return test();}
int wmain(int argc,wchar_t** argv){
 if(argc!=3)return 2;const auto root=fs::absolute(argv[1]);const bool frozen=std::wstring(argv[2])==L"frozen";if(fs::exists(root))return 2;fs::create_directories(root);
 Json checks=Json::array();std::string error;auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{
  Manager manager(root/L"catalog");manager.state["Settings"]["PrefetchFileInfo"]=false;
  auto job=manager.add("http://127.0.0.1:1/owned.bin",utf8((root/L"files").native()),"owned.bin","Main queue",true);
  {
   manager.fileInfoDecisionPending=true;std::atomic_bool waiting=false;FileInfoPrefetchTask task;
   task.start(manager,job,{},[&](const char* stage){if(std::string(stage)=="waiting-decision")waiting=true;});
   check(until([&]{return waiting.load()||task.ready();}),"One admission reaches the actual pending-decision boundary");
   if(frozen){check(task.ready()&&task.take().deferred,"Frozen admission requires an external timer retry after a decision");manager.fileInfoDecisionPending=false;}
   else{
    check(waiting&&!task.ready(),"The owned admission retains its request while the decision is pending");manager.fileInfoDecisionPending=false;
    check(until([&]{return task.ready();}),"The same attempt resumes on decision release without another start call");
    check(!task.take().deferred&&!manager.isActive(job),"Disabled prefetch remains unavailable rather than starting unwanted traffic");
   }
  }
  if(!frozen){
   manager.fileInfoDecisionPending=true;std::atomic_bool waiting=false;FileInfoPrefetchTask task;task.start(manager,job,{},[&](const char* stage){if(std::string(stage)=="waiting-decision")waiting=true;});
   check(until([&]{return waiting.load();}),"Cancellation reaches a real pending-decision wait");auto stop=std::async(std::launch::async,[&]{task.finish();});const bool joined=stop.wait_for(std::chrono::milliseconds(750))==std::future_status::ready;
   manager.fileInfoDecisionPending=false;stop.get();check(joined&&!task.valid()&&!manager.isActive(job),"Cancellation joins the waiting admission before releasing its decision");
   std::promise<void> entered,release;auto gate=release.get_future().share();auto ready=entered.get_future();std::thread writer([&]{Lock lock(manager.mutex);entered.set_value();gate.wait();});
   struct Join{std::promise<void>& release;std::thread& writer;~Join(){try{release.set_value();}catch(...){}if(writer.joinable())writer.join();}} cleanup{release,writer};
   check(ready.wait_for(std::chrono::seconds(2))==std::future_status::ready,"A real unrelated writer holds the model");std::atomic_bool waitingModel=false;FileInfoPrefetchTask held;
   held.start(manager,job,{},[&](const char* stage){if(std::string(stage)=="waiting-model")waitingModel=true;});check(until([&]{return waitingModel.load();}),"Admission reaches the held-model boundary");auto stopped=std::async(std::launch::async,[&]{held.finish();});const bool cancelled=stopped.wait_for(std::chrono::milliseconds(750))==std::future_status::ready;
   release.set_value();writer.join();stopped.get();check(cancelled&&!held.valid()&&!manager.isActive(job),"Unaccepted admission joins before an unrelated catalog writer releases");
  }
  manager.stop();
 }catch(const std::exception& failure){error=failure.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"frozen",frozen},{"checks",checks},{"error",error},{"networkRequests",0},{"responsePayloadBytes",0}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
