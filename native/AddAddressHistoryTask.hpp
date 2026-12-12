#pragma once
#include "Core.hpp"
#include <future>
namespace udm {
struct AddAddressHistoryResult {std::vector<std::string> addresses;bool cancelled=false;std::string error;};
using AddAddressHistoryObserver=std::function<void(const char*)>;
// Advisory history belongs to the open Add URL dialog. It cannot add downloads
// or keep Manager alive after the dialog has joined its reader.
class AddAddressHistoryTask {
 std::atomic_bool cancelled=false;std::mutex mutex;Manager* owner=nullptr;
 std::future<AddAddressHistoryResult> future;std::thread worker;
 AddAddressHistoryResult read(Manager& manager,const AddAddressHistoryObserver& observe){
  AddAddressHistoryResult result;
  try{for(;;){
   if(cancelled){result.cancelled=true;return result;}
   const auto stopped=[this]{return cancelled.load();};std::unique_lock lock(manager.mutex,std::try_to_lock);
   if(!lock.owns_lock()){
    if(observe)observe("waiting-model");if(!manager.mutex.lockUnless(stopped)){result.cancelled=true;return result;}
    lock=std::unique_lock<ModelMutex>(manager.mutex,std::adopt_lock);
   }
   if(cancelled){result.cancelled=true;return result;}
   if(!manager.fileInfoDecisionPending){
    if(observe)observe("before-read");
    for(auto it=manager.jobs.rbegin();it!=manager.jobs.rend()&&result.addresses.size()<25;++it){
     if(cancelled){result.addresses.clear();result.cancelled=true;return result;}
     auto address=str((*it)->data,"Url");if(std::find(result.addresses.begin(),result.addresses.end(),address)==result.addresses.end())result.addresses.push_back(std::move(address));
    }
    break;
   }
   lock.unlock();if(observe)observe("waiting-model");const auto ticket=manager.fileInfoDecisionPending.waitTicket();
   if(manager.fileInfoDecisionPending&&!manager.fileInfoDecisionPending.waitForChange(ticket,stopped)){result.cancelled=true;return result;}
  }if(observe)observe("captured");}
  catch(const std::exception& error){result.addresses.clear();result.error=error.what();}
  catch(...){result.addresses.clear();result.error="Recent download addresses are unavailable.";}
  if(cancelled){result.addresses.clear();result.cancelled=true;}return result;
 }
public:
 AddAddressHistoryTask()=default;AddAddressHistoryTask(const AddAddressHistoryTask&)=delete;AddAddressHistoryTask& operator=(const AddAddressHistoryTask&)=delete;
 ~AddAddressHistoryTask(){finish();}
 bool valid()const noexcept{return future.valid();}bool ready()const{return valid()&&future.wait_for(std::chrono::seconds(0))==std::future_status::ready;}
 bool start(Manager& manager,std::function<void()> notify={},AddAddressHistoryObserver observe={}){
  if(valid())return false;cancelled=false;std::promise<AddAddressHistoryResult> promise;future=promise.get_future();{std::lock_guard lock(mutex);owner=&manager;}
  try{worker=std::thread([this,&manager,notify=std::move(notify),observe=std::move(observe),promise=std::move(promise)]()mutable{try{promise.set_value(read(manager,observe));}catch(...){promise.set_exception(std::current_exception());}if(notify)try{notify();}catch(...) {}});}
  catch(...){future={};std::lock_guard lock(mutex);owner=nullptr;throw;}return true;
 }
 void cancelRead()noexcept{cancelled=true;std::lock_guard lock(mutex);if(owner){owner->mutex.wakeWaiters();owner->fileInfoDecisionPending.wakeWaiters();}}
 AddAddressHistoryResult take(){if(!ready())throw std::runtime_error("Recent addresses are still being read.");if(worker.joinable())worker.join();{std::lock_guard lock(mutex);owner=nullptr;}return future.get();}
 void finish()noexcept{cancelRead();if(worker.joinable())worker.join();future={};std::lock_guard lock(mutex);owner=nullptr;}
};
}
