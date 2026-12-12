#pragma once
#include "Core.hpp"
#include <future>
#define UDM_COMPLETION_ADMISSION_AVAILABLE
namespace udm {
struct CompletionReadinessResult {bool cancelled=false;std::string error;};
// A cancellable availability wake-up only. Presentation data is read afresh
// on the UI thread using try_lock; this worker never consumes an action.
class CompletionReadinessTask {
 std::future<CompletionReadinessResult> future;std::thread worker;std::atomic_bool cancelled=false;std::mutex mutex;Manager* owner=nullptr;
public:
 CompletionReadinessTask()=default;CompletionReadinessTask(const CompletionReadinessTask&)=delete;CompletionReadinessTask& operator=(const CompletionReadinessTask&)=delete;~CompletionReadinessTask(){finish();}
 bool valid()const noexcept{return future.valid();}bool ready()const{return valid()&&future.wait_for(std::chrono::seconds(0))==std::future_status::ready;}
 void start(Manager& manager,std::function<void()> notify={},std::function<void(const char*)> observe={}){
  if(valid()||worker.joinable())throw std::runtime_error("Completion admission is already waiting.");cancelled=false;std::promise<CompletionReadinessResult> promise;future=promise.get_future();{std::lock_guard lock(mutex);owner=&manager;}
  try{worker=std::thread([this,&manager,notify=std::move(notify),observe=std::move(observe),promise=std::move(promise)]()mutable{
   CompletionReadinessResult result;
   try{const auto stopping=[this]{return cancelled.load();};for(;;){if(cancelled){result.cancelled=true;break;}std::unique_lock lock(manager.mutex,std::try_to_lock);
    if(!lock.owns_lock()){
     if(observe)observe("waiting-model");if(!manager.mutex.lockUnless(stopping)){result.cancelled=true;break;}
     lock=std::unique_lock<ModelMutex>(manager.mutex,std::adopt_lock);
    }
    if(cancelled){result.cancelled=true;break;}
    if(!manager.fileInfoDecisionPending){lock.unlock();if(observe)observe("available");break;}
    lock.unlock();if(observe)observe("waiting-model");const auto ticket=manager.fileInfoDecisionPending.waitTicket();
    if(manager.fileInfoDecisionPending&&!manager.fileInfoDecisionPending.waitForChange(ticket,stopping)){result.cancelled=true;break;}
   }}catch(const std::exception& error){result.error=error.what();}catch(...){result.error="Completion admission could not be prepared.";}
   result.cancelled=result.cancelled||cancelled.load();promise.set_value(std::move(result));if(notify)try{notify();}catch(...){}
  });}catch(...){future={};std::lock_guard lock(mutex);owner=nullptr;throw;}
 }
 void cancelRead()noexcept{cancelled=true;std::lock_guard lock(mutex);if(owner){owner->mutex.wakeWaiters();owner->fileInfoDecisionPending.wakeWaiters();}}
 CompletionReadinessResult take(){if(!ready())throw std::runtime_error("Completion admission is not ready.");if(worker.joinable())worker.join();{std::lock_guard lock(mutex);owner=nullptr;}return future.get();}
 CompletionReadinessResult finish()noexcept{cancelRead();if(worker.joinable())worker.join();CompletionReadinessResult result;if(future.valid())try{result=future.get();}catch(...){}future={};std::lock_guard lock(mutex);owner=nullptr;return result;}
};
}
