#pragma once
#include "Core.hpp"
#include <future>
namespace udm {
inline bool progressOpeningPrefetch(const Job& job,std::chrono::steady_clock::time_point now){
 if(job.prefetchPeakDisplayUntil)return now<*job.prefetchPeakDisplayUntil;
 return job.prefetchConfirmedAt&&now-*job.prefetchConfirmedAt<std::chrono::seconds(10);
}
struct ProgressCloseResult {std::optional<std::chrono::steady_clock::time_point> closeAfter;bool cancelled=false;};
// Caller holds Manager. This only changes the transient, in-memory display
// deadline: no catalog save, transfer command or physical file operation.
inline ProgressCloseResult captureProgressClose(Job& job,std::chrono::steady_clock::time_point now){
 ProgressCloseResult result;
 if(progressOpeningPrefetch(job,now)){
  if(!job.prefetchPeakDisplayUntil)job.prefetchPeakDisplayUntil=now+std::chrono::seconds(2);
  result.closeAfter=job.prefetchPeakDisplayUntil;
 }
 return result;
}
class ProgressCloseTask {
 std::atomic_bool stopping=false;std::mutex lifecycle;Manager* owner=nullptr;
 std::future<ProgressCloseResult> future;std::thread worker;
public:
 using Observer=std::function<void(const char*)>;
 ProgressCloseTask()=default;ProgressCloseTask(const ProgressCloseTask&)=delete;ProgressCloseTask& operator=(const ProgressCloseTask&)=delete;
 ~ProgressCloseTask(){finish();}
 bool valid()const noexcept{return future.valid();}
 bool ready()const{return valid()&&future.wait_for(std::chrono::seconds(0))==std::future_status::ready;}
 bool start(Manager& manager,JobPtr job,std::function<void()> notify={},Observer observe={}){
  if(valid())return false;if(!job)throw std::invalid_argument("Missing download for progress closure.");
  stopping=false;std::promise<ProgressCloseResult> result;future=result.get_future();{std::lock_guard<std::mutex> lock(lifecycle);owner=&manager;}
  try{worker=std::thread([this,&manager,job=std::move(job),notify=std::move(notify),observe=std::move(observe),result=std::move(result)]()mutable{
   try{
    ProgressCloseResult value;const auto cancelled=[this]{return stopping.load();};
    std::unique_lock lock(manager.mutex,std::try_to_lock);
    if(!lock.owns_lock()){
     if(observe)observe("waiting-model");
     if(manager.mutex.lockUnless(cancelled))lock=std::unique_lock<ModelMutex>(manager.mutex,std::adopt_lock);
    }
    if(!lock.owns_lock()||stopping)value.cancelled=true;
    else{if(observe)observe("before-read");if(stopping)value.cancelled=true;else value=captureProgressClose(*job,std::chrono::steady_clock::now());}
    if(lock.owns_lock())lock.unlock();result.set_value(std::move(value));
   }catch(...){result.set_exception(std::current_exception());}
   if(notify)try{notify();}catch(...){}
  });}catch(...){future={};std::lock_guard<std::mutex> lock(lifecycle);owner=nullptr;throw;}
  return true;
 }
 void cancel()noexcept{stopping=true;std::lock_guard<std::mutex> lock(lifecycle);if(owner)owner->mutex.wakeWaiters();}
 ProgressCloseResult take(){if(!ready())throw std::runtime_error("Progress closure is still being prepared.");if(worker.joinable())worker.join();{std::lock_guard<std::mutex> lock(lifecycle);owner=nullptr;}return future.get();}
 void finish()noexcept{cancel();if(worker.joinable())worker.join();future={};std::lock_guard<std::mutex> lock(lifecycle);owner=nullptr;}
};
}
