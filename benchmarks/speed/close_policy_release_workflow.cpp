#ifndef UDM_CLOSE_HEADER
#define UDM_CLOSE_HEADER "MainClosePolicyTask.hpp"
#endif
#include UDM_CLOSE_HEADER
#include <iostream>
using namespace udm;
using Clock=std::chrono::steady_clock;
struct Gate {
 std::promise<void> entered,release;std::shared_future<void> released=release.get_future().share();std::atomic_bool first{true};
 void open(){try{release.set_value();}catch(...) {}}
};
int wmain(int argc,wchar_t** argv){
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 2;fs::create_directories(root);Json samples=Json::array();std::string error;
 try{Manager manager(root/L"catalog");{Lock lock(manager.mutex);manager.state["Settings"]["CloseToTray"]=true;}MainClosePolicyTask task;
  for(bool decision:{false,true})for(unsigned n=0;n<30;++n){
   std::unique_lock owner(manager.mutex,std::defer_lock);if(decision)manager.fileInfoDecisionPending=true;else owner.lock();
   auto gate=std::make_shared<Gate>();auto entered=gate->entered.get_future();std::promise<void> notified;auto done=notified.get_future();Clock::time_point captured;
   struct Cleanup{std::shared_ptr<Gate> gate;MainClosePolicyTask& task;Manager& manager;~Cleanup(){gate->open();task.finish();manager.fileInfoDecisionPending=false;}}cleanup{gate,task,manager};
   const auto request=Clock::now();task.start(manager,[&]{notified.set_value();},[&,gate](const char* point){if(std::string_view(point)=="waiting-model"&&gate->first.exchange(false)){gate->entered.set_value();gate->released.wait();}else if(std::string_view(point)=="captured")captured=Clock::now();});
   if(entered.wait_for(std::chrono::seconds(3))!=std::future_status::ready)throw std::runtime_error("The reader did not reach the held ownership gate.");
   // Release during the existing observer hook: both routes have just found
   // ownership unavailable. No sleep, priority or timer setting is introduced.
   const auto released=Clock::now();if(decision)manager.fileInfoDecisionPending=false;else owner.unlock();gate->open();
   if(done.wait_for(std::chrono::seconds(3))!=std::future_status::ready)throw std::runtime_error("The released reader did not notify its owner.");
   const auto result=task.take();const auto joined=Clock::now();if(result.cancelled||!result.error.empty()||!result.closeToTray)throw std::runtime_error("The close reader returned an invalid result.");
   const auto ms=[](auto from,auto to){return std::chrono::duration<double,std::milli>(to-from).count();};
   samples.push_back({{"decisionPending",decision},{"warmup",n<5},{"releaseToCapturedMs",ms(released,captured)},{"releaseToJoinedMs",ms(released,joined)},{"requestToJoinedMs",ms(request,joined)}});
  }manager.stop();
 }catch(const std::exception& failed){error=failed.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"error",error},{"samples",samples},{"controlledRace",true},{"actualAppExitTiming",false},{"actualIdmComparison",false},{"installed",false}}.dump(2),false);std::cout<<samples.size()<<" samples; "<<(error.empty()?"passed":error)<<'\n';return error.empty()?0:1;
}
