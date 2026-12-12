#pragma once
#include "Core.hpp"
#include <future>
namespace udm {
struct TipOfDayDraft {bool startup=true;size_t next=0;};
struct TipOfDayResult {TipOfDayDraft value;bool saved=false,cancelled=false;std::string error;};
// No window enters this worker. A read is cancellable; an accepted save is
// joined and merges only the two tip fields into the current catalog.
class TipOfDayTask {
 std::future<TipOfDayResult> future;std::thread worker;Manager* guard=nullptr;std::atomic_bool cancelled=false;std::mutex mutex;Manager* owner=nullptr;
 void releaseOwner()noexcept{std::lock_guard lock(mutex);owner=nullptr;}
 void releaseGuard()noexcept{if(guard){guard->fileInfoDecisionPending=false;guard=nullptr;}}
public:
 TipOfDayTask()=default;TipOfDayTask(const TipOfDayTask&)=delete;TipOfDayTask& operator=(const TipOfDayTask&)=delete;~TipOfDayTask(){finish();}
 bool valid()const noexcept{return future.valid();}bool ready()const{return valid()&&future.wait_for(std::chrono::seconds(0))==std::future_status::ready;}bool saving()const noexcept{return guard!=nullptr;}
 void start(Manager& manager,std::optional<TipOfDayDraft> draft={},std::function<void()> notify={},std::function<void(const char*)> observe={}){
  if(valid()||worker.joinable())throw std::runtime_error("Tip settings are already pending.");
  if(draft){if(draft->next>INT64_MAX)throw std::runtime_error("Invalid tip index.");bool expected=false;if(!manager.fileInfoDecisionPending.compare_exchange_strong(expected,true))throw std::runtime_error("Another change is being saved. Try again shortly.");guard=&manager;}
  cancelled=false;try{{std::lock_guard lock(mutex);owner=&manager;}std::promise<TipOfDayResult> promise;future=promise.get_future();worker=std::thread([this,&manager,draft=std::move(draft),notify=std::move(notify),observe=std::move(observe),promise=std::move(promise)]()mutable{
   TipOfDayResult result;
   try{for(;;){const auto stopped=[&]{return !draft&&cancelled.load();};if(stopped()){result.cancelled=true;break;}std::unique_lock lock(manager.mutex,std::try_to_lock);
    if(!lock.owns_lock()){
     if(observe)observe(draft?"waiting-save":"waiting-read");
     if(draft)manager.mutex.lock();else if(!manager.mutex.lockUnless(stopped)){result.cancelled=true;break;}
     lock=std::unique_lock<ModelMutex>(manager.mutex,std::adopt_lock);
    }
    if(draft||!manager.fileInfoDecisionPending){
     if(stopped()){result.cancelled=true;break;}if(observe)observe(draft?"before-save":"before-read");
     if(draft){result.value=*draft;auto next=manager.state["Settings"];next["ShowTipsOnStartup"]=draft->startup;next["NextTipIndex"]=draft->next;manager.setSettings(next);result.saved=true;}
     else{const auto& settings=manager.state["Settings"];result.value={yes(settings,"ShowTipsOnStartup",true),static_cast<size_t>(std::max<int64_t>(0,num(settings,"NextTipIndex")))};}
     lock.unlock();if(observe)try{observe("captured");}catch(...){}break;
    }
    lock.unlock();if(observe)observe("waiting-read");const auto ticket=manager.fileInfoDecisionPending.waitTicket();
    if(manager.fileInfoDecisionPending&&!manager.fileInfoDecisionPending.waitForChange(ticket,stopped)){result.cancelled=true;break;}
   }}catch(const std::exception& error){result.error=error.what();}catch(...){result.error="Tip settings could not be processed.";}
   if(!draft&&cancelled)result.cancelled=true;promise.set_value(std::move(result));if(notify)try{notify();}catch(...){}
  });}catch(...){future={};releaseOwner();releaseGuard();throw;}
 }
 void cancelRead()noexcept{cancelled=true;std::lock_guard lock(mutex);if(owner){owner->mutex.wakeWaiters();owner->fileInfoDecisionPending.wakeWaiters();}}
 TipOfDayResult take(){if(!ready())throw std::runtime_error("Tip settings are not ready.");auto result=future.get();if(worker.joinable())worker.join();releaseOwner();releaseGuard();return result;}
 TipOfDayResult finish()noexcept{cancelRead();if(worker.joinable())worker.join();TipOfDayResult result;if(future.valid())try{result=future.get();}catch(...){}future={};releaseOwner();releaseGuard();return result;}
};
}
