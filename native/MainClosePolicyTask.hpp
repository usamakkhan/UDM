#pragma once
#include "QueueChoiceTask.hpp"
namespace udm {
struct MainClosePolicyResult {bool closeToTray=false,cancelled=false;std::string error;};
class MainClosePolicyTask {
 std::future<MainClosePolicyResult> future;std::thread worker;std::atomic_bool cancelled=false;
 Manager* owner=nullptr; // The UI owner joins before Manager is destroyed.
public:
 MainClosePolicyTask()=default;MainClosePolicyTask(const MainClosePolicyTask&)=delete;MainClosePolicyTask& operator=(const MainClosePolicyTask&)=delete;~MainClosePolicyTask(){finish();}
 bool valid()const noexcept{return future.valid();}bool ready()const{return valid()&&future.wait_for(std::chrono::seconds(0))==std::future_status::ready;}
 void start(Manager& manager,std::function<void()> notify={},std::function<void(const char*)> observe={}){
  if(valid()||worker.joinable())throw std::runtime_error("A close decision is already pending.");cancelled=false;std::promise<MainClosePolicyResult> promise;future=promise.get_future();owner=&manager;
  try{worker=std::thread([this,&manager,notify=std::move(notify),observe=std::move(observe),promise=std::move(promise)]()mutable{
   MainClosePolicyResult result;
   try{const auto stopping=[this]{return cancelled.load();};for(;;){
    if(cancelled){result.cancelled=true;break;}
    std::unique_lock lock(manager.mutex,std::try_to_lock);
    if(!lock.owns_lock()){
     if(observe)observe("waiting-model");
     if(!manager.mutex.lockUnless(stopping)){result.cancelled=true;break;}
     lock=std::unique_lock<ModelMutex>(manager.mutex,std::adopt_lock);
    }
    if(cancelled){result.cancelled=true;break;}
    if(!manager.fileInfoDecisionPending){if(observe)observe("before-read");result.closeToTray=yes(manager.state["Settings"],"CloseToTray");lock.unlock();if(observe)observe("captured");break;}
    lock.unlock();if(observe)observe("waiting-model");const auto ticket=manager.fileInfoDecisionPending.waitTicket();
    if(manager.fileInfoDecisionPending&&!manager.fileInfoDecisionPending.waitForChange(ticket,stopping)){result.cancelled=true;break;}
   }}catch(const std::exception& error){result.error=error.what();}catch(...){result.error="Download settings could not be read. Try closing again.";}
   result.cancelled=result.cancelled||cancelled.load();promise.set_value(std::move(result));if(notify)try{notify();}catch(...){}
  });}catch(...){future={};owner=nullptr;throw;}
 }
 void cancelRead()noexcept{cancelled=true;if(owner){owner->mutex.wakeWaiters();owner->fileInfoDecisionPending.wakeWaiters();}}
 MainClosePolicyResult take(){if(!ready())throw std::runtime_error("The close decision is not ready.");auto result=future.get();if(worker.joinable())worker.join();owner=nullptr;return result;}
 void finish()noexcept{cancelRead();if(worker.joinable())worker.join();future={};owner=nullptr;}
};
}
