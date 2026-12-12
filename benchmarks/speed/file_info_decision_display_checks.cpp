#ifndef UDM_FILE_INFO_DISPLAY_HEADER
#define UDM_FILE_INFO_DISPLAY_HEADER "../../native/FileInfoDisplayTask.hpp"
#endif
#include UDM_FILE_INFO_DISPLAY_HEADER
#include <future>
#include <iostream>
using namespace udm;
template<class F>static bool until(F test){const auto end=GetTickCount64()+1500;while(!test()&&GetTickCount64()<end)Sleep(1);return test();}
int wmain(int argc,wchar_t** argv){
 if(argc!=3)return 2;const auto root=fs::absolute(argv[1]);const bool frozen=std::wstring(argv[2])==L"frozen";
 if(fs::exists(root))return 2;fs::create_directories(root);Json checks=Json::array();std::string error;
 auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{
  Manager manager(root/L"catalog");auto job=manager.add("http://127.0.0.1:1/size.bin",utf8((root/L"files").native()),"size.bin","Main queue",true);
  {
   manager.fileInfoDecisionPending=true;std::atomic_bool waiting=false;std::atomic_uint wakes=0;
   FileInfoDisplayTask display([&]{++wakes;},[&](const char* stage){if(std::string(stage)=="waiting-decision")waiting=true;});
   check(display.request(manager,job,false),"One display request is accepted while a decision is pending");
   check(until([&]{auto state=display.take();return waiting.load()||(wakes>0&&!state.active&&!state.pending);}),"The reader reaches the pending-decision boundary");
   check(!display.take().snapshot,"Uncommitted state is not exposed by the display");
   {Lock lock(manager.mutex);job->data["Size"]=59201;job->data["PrefetchedFinalSize"]=59201;}
   // Deliberately do not request another read or send a prefetch notification.
   manager.fileInfoDecisionPending=false;
   const bool delivered=until([&]{auto view=display.take().snapshot;return view&&view->member&&num(view->data,"PrefetchedFinalSize",-1)==59201;});
   check(frozen?!delivered:delivered,frozen?"Frozen reader loses the one-shot update until an external retry":"Decision completion delivers exact final size without a timer or another request");
   display.stop();
  }
  if(!frozen){
   manager.fileInfoDecisionPending=true;std::atomic_bool waiting=false;FileInfoDisplayTask display({},[&](const char* stage){if(std::string(stage)=="waiting-decision")waiting=true;});
   display.request(manager,job,false);check(until([&]{return waiting.load();}),"Cancellation test reaches the actual decision wait");
   auto stopped=std::async(std::launch::async,[&]{display.stop();});const bool joined=stopped.wait_for(std::chrono::milliseconds(750))==std::future_status::ready;
   manager.fileInfoDecisionPending=false;stopped.get();check(joined,"Closing File Info cancels and joins the reader before decision release");
   check(!display.request(manager,job,false),"A stopped display cannot accept another request");
   manager.fileInfoDecisionPending=true;std::atomic_bool removalWait=false;FileInfoDisplayTask removed({},[&](const char* stage){if(std::string(stage)=="waiting-decision")removalWait=true;});
   removed.request(manager,job,false);check(until([&]{return removalWait.load();}),"Removal test reaches the pending decision");
   {Lock lock(manager.mutex);manager.jobs.erase(std::remove(manager.jobs.begin(),manager.jobs.end(),job),manager.jobs.end());}
   manager.fileInfoDecisionPending=false;
   check(until([&]{auto view=removed.take().snapshot;return view&&!view->member;}),"The resumed reader revalidates membership rather than returning stale size");removed.stop();
  }
  manager.stop();
 }catch(const std::exception& failure){error=failure.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"frozen",frozen},{"checks",checks},{"error",error},{"networkRequests",0},{"responsePayloadBytes",0}}.dump(2),false);
 std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
