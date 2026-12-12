#pragma once
#include "Core.hpp"
#include <future>
namespace udm {
struct BrowserPresentationRestoreResult {Json offer;JobPtr job;bool cancelled=false;};
// Validation can decrypt and hash a retained request. Neither that work nor a
// wait for the catalog belongs on the window thread. No receipt is acknowledged
// here; the exact offered tokens remain owned until presentation completes.
class BrowserPresentationRestoreTask {
 std::atomic_bool stopping=false;std::mutex lifecycle;Manager* owner=nullptr;
 std::future<BrowserPresentationRestoreResult> future;std::thread worker;
public:
 using Observer=std::function<void(const char*)>;
 BrowserPresentationRestoreTask()=default;
 BrowserPresentationRestoreTask(const BrowserPresentationRestoreTask&)=delete;
 BrowserPresentationRestoreTask& operator=(const BrowserPresentationRestoreTask&)=delete;
 ~BrowserPresentationRestoreTask(){finish();}
 bool valid()const noexcept{return future.valid();}
 bool ready()const{return valid()&&future.wait_for(std::chrono::seconds(0))==std::future_status::ready;}
 bool start(Manager& manager,Json offer,std::function<void()> notify={},Observer observe={}){
  if(valid())return false;stopping=false;
  std::promise<BrowserPresentationRestoreResult> result;future=result.get_future();
  {std::lock_guard<std::mutex> lock(lifecycle);owner=&manager;}
  try{worker=std::thread([this,&manager,offer=std::move(offer),notify=std::move(notify),observe=std::move(observe),result=std::move(result)]()mutable{
   try{
    BrowserPresentationRestoreResult value;value.offer=std::move(offer);
    std::unique_lock lock(manager.mutex,std::try_to_lock);
    if(!lock.owns_lock()){if(observe)observe("waiting-model");if(manager.mutex.lockUnless([this]{return stopping.load();}))lock=std::unique_lock<ModelMutex>(manager.mutex,std::adopt_lock);}
    if(!lock.owns_lock()||stopping)value.cancelled=true;
    else{if(observe)observe("before-restore");if(stopping)value.cancelled=true;else value.job=manager.restoreBrowserPresentation(value.offer);}
    if(lock.owns_lock())lock.unlock();result.set_value(std::move(value));
   }catch(...){result.set_exception(std::current_exception());}
   if(notify)try{notify();}catch(...){}
  });}catch(...){future={};std::lock_guard<std::mutex> lock(lifecycle);owner=nullptr;throw;}return true;
 }
 void cancel()noexcept{stopping=true;std::lock_guard<std::mutex> lock(lifecycle);if(owner)owner->mutex.wakeWaiters();}
 BrowserPresentationRestoreResult take(){if(!ready())throw std::runtime_error("The browser request is still being checked.");if(worker.joinable())worker.join();{std::lock_guard<std::mutex> lock(lifecycle);owner=nullptr;}return future.get();}
 void finish()noexcept{cancel();if(worker.joinable())worker.join();future={};std::lock_guard<std::mutex> lock(lifecycle);owner=nullptr;}
};
}
