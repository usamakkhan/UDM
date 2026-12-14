#pragma once
#include "QueueLabels.hpp"
#include <future>
namespace udm {
struct QueueChoiceView {std::vector<std::string> names;QueueLabels labels;std::map<std::string,std::string> roles;};
inline QueueChoiceView captureQueueChoiceView(const Json& queues){
 QueueChoiceView view;view.labels=queueDisplayLabels(queues);for(const auto& queue:queues){auto name=str(queue,"Name");view.names.push_back(name);const auto role=queue.find("DefaultQueueRole");if(role!=queue.end()&&role->is_string()){const auto& key=role->get_ref<const std::string&>();if(key=="Download"||key=="Synchronization")view.roles.emplace(std::move(name),key);}}return view;
}
struct QueueChoiceResult {QueueChoiceView view;bool cancelled=false;std::string error;};
using QueueChoiceObserver=std::function<void(const char*)>;
// Read-only selector preparation. Names and labels belong to one catalog cohort;
// the eventual command remains responsible for validating and saving its choice.
class QueueChoiceTask {
 std::future<QueueChoiceResult> future;std::thread worker;std::atomic_bool cancelled=false;std::mutex mutex;Manager* owner=nullptr;
public:
 QueueChoiceTask()=default;QueueChoiceTask(const QueueChoiceTask&)=delete;QueueChoiceTask& operator=(const QueueChoiceTask&)=delete;~QueueChoiceTask(){finish();}
 bool valid()const noexcept{return future.valid();}bool ready()const{return valid()&&future.wait_for(std::chrono::seconds(0))==std::future_status::ready;}
 void start(Manager& manager,std::function<void()> notify={},QueueChoiceObserver observe={}){
  if(valid()||worker.joinable())throw std::runtime_error("The queue list is already being prepared.");cancelled=false;std::promise<QueueChoiceResult> promise;future=promise.get_future();{std::lock_guard lock(mutex);owner=&manager;}
  try{worker=std::thread([this,&manager,notify=std::move(notify),observe=std::move(observe),promise=std::move(promise)]()mutable{
   QueueChoiceResult result;
   try{for(;;){
    if(cancelled){result.cancelled=true;break;}
    std::unique_lock lock(manager.mutex,std::try_to_lock);
    if(!lock.owns_lock()){
      if(observe)observe("waiting-model");if(!manager.mutex.lockUnless([this]{return cancelled.load();})){result.cancelled=true;break;}
      lock=std::unique_lock<ModelMutex>(manager.mutex,std::adopt_lock);
     }
     if(cancelled){result.cancelled=true;break;}
     if(!manager.fileInfoDecisionPending){
     if(observe)observe("before-read");const auto& queues=manager.state["Queues"];
     result.view=captureQueueChoiceView(queues);break;
    }
    lock.unlock();if(observe)observe("waiting-model");const auto ticket=manager.fileInfoDecisionPending.waitTicket();
     if(manager.fileInfoDecisionPending&&!manager.fileInfoDecisionPending.waitForChange(ticket,[this]{return cancelled.load();})){result.cancelled=true;break;}
   }result.cancelled=result.cancelled||cancelled.load();if(observe&&!result.cancelled)observe("captured");}
   catch(const std::exception& error){result.error=error.what();result.cancelled=cancelled;}catch(...){result.error="The queue list could not be read. Try again.";result.cancelled=cancelled;}
   promise.set_value(std::move(result));if(notify)try{notify();}catch(...){}
  });}catch(...){future={};std::lock_guard lock(mutex);owner=nullptr;throw;}
 }
 void cancelRead()noexcept{cancelled=true;std::lock_guard lock(mutex);if(owner){owner->mutex.wakeWaiters();owner->fileInfoDecisionPending.wakeWaiters();}}
 QueueChoiceResult take(){if(!ready())throw std::runtime_error("The queue list is still being prepared.");auto result=future.get();if(worker.joinable())worker.join();{std::lock_guard lock(mutex);owner=nullptr;}return result;}
 void finish()noexcept{cancelRead();if(worker.joinable())worker.join();future={};std::lock_guard lock(mutex);owner=nullptr;}
};
#ifdef UDM_TOOLBAR_COMPONENT_TEST
inline QueueChoiceObserver queueChoiceTestObserver;
#endif
}
