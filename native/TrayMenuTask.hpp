#pragma once
#include "MainShellText.hpp"
#include <future>
namespace udm {
struct TrayMenuView {std::vector<QueueCommandState> queues;QueueLabels labels;std::map<std::string,QueueCommandState> advice;bool dropBasket=false;};
struct TrayMenuResult {TrayMenuView view;bool cancelled=false;std::string error;};
// Read-only, cancellable ownership. A worker never captures a window/menu.
class TrayMenuTask {
 std::future<TrayMenuResult> future;std::thread worker;std::atomic_bool cancelled=false;Manager* owner=nullptr;
public:
 TrayMenuTask()=default;TrayMenuTask(const TrayMenuTask&)=delete;TrayMenuTask& operator=(const TrayMenuTask&)=delete;~TrayMenuTask(){finish();}
 bool valid()const noexcept{return future.valid();}bool ready()const{return valid()&&future.wait_for(std::chrono::seconds(0))==std::future_status::ready;}
 void start(Manager& manager,UiLocale locale,std::function<void()> notify={},std::function<void(const char*)> observe={}){
  if(valid()||worker.joinable())throw std::runtime_error("Tray menu preparation is already pending.");cancelled=false;owner=&manager;
  try{std::promise<TrayMenuResult> promise;future=promise.get_future();worker=std::thread([this,&manager,locale,notify=std::move(notify),observe=std::move(observe),promise=std::move(promise)]()mutable{
   TrayMenuResult result;Json catalog;try{const auto stopped=[this]{return cancelled.load();};for(;;){
    if(observe)observe("waiting-read");if(!manager.mutex.lockUnless(stopped)){result.cancelled=true;break;}std::unique_lock lock(manager.mutex,std::adopt_lock);
    if(stopped()){result.cancelled=true;break;}if(!manager.fileInfoDecisionPending){if(observe)observe("before-read");result.view.queues=manager.queueCommandStates();catalog=manager.state["Queues"];result.view.dropBasket=yes(manager.state["Settings"],"DropBasket");lock.unlock();if(observe)observe("captured");break;}
    lock.unlock();if(observe)observe("waiting-decision");const auto ticket=manager.fileInfoDecisionPending.waitTicket();if(manager.fileInfoDecisionPending&&!manager.fileInfoDecisionPending.waitForChange(ticket,stopped)){result.cancelled=true;break;}
   }if(!result.cancelled&&!stopped()){result.view.labels=localizedQueueLabels(catalog,locale);for(const auto& queue:result.view.queues)result.view.advice.emplace(queue.name,queue);}
   }catch(const std::exception& error){result.error=error.what();}catch(...){result.error="The tray menu could not be prepared.";}
   result.cancelled=result.cancelled||cancelled.load();promise.set_value(std::move(result));if(notify)try{notify();}catch(...){}
  });}catch(...){future={};owner=nullptr;throw;}
 }
 void cancelRead()noexcept{cancelled=true;if(owner){owner->mutex.wakeWaiters();owner->fileInfoDecisionPending.wakeWaiters();}}
 TrayMenuResult take(){if(!ready())throw std::runtime_error("Tray menu preparation is not ready.");auto result=future.get();if(worker.joinable())worker.join();owner=nullptr;return result;}
 void finish()noexcept{cancelRead();if(worker.joinable())worker.join();if(future.valid())try{future.get();}catch(...){}future={};owner=nullptr;}
};
}
