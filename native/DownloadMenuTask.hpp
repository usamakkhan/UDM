#pragma once
#include "MainClosePolicyTask.hpp"
#include "CommandAvailability.hpp"
#include "QueueLabels.hpp"
namespace udm {
struct DownloadMenuView {
 std::vector<JobPtr> selection;
 std::map<UINT,CommandAvailability> commands;
 QueueLabels queueLabels;std::vector<std::string> queueNames;
 Json queues;std::vector<std::pair<bool,bool>> membership;
 std::string doubleClick;bool adding=false,obsolete=false;
};
struct DownloadMenuResult {DownloadMenuView view;bool cancelled=false;std::string error;};
// The reader owns no HWND. Capture only model data under Manager, then publish
// an owned value. Cancellation never waits to acquire the catalog mutex.
class DownloadMenuTask {
 std::future<DownloadMenuResult> future;std::thread worker;std::atomic_bool cancelled=false;
 Manager* owner=nullptr; // UI-owned; Manager outlives the joined reader.
public:
 DownloadMenuTask()=default;DownloadMenuTask(const DownloadMenuTask&)=delete;DownloadMenuTask& operator=(const DownloadMenuTask&)=delete;~DownloadMenuTask(){finish();}
 bool valid()const noexcept{return future.valid();}
 bool ready()const{return valid()&&future.wait_for(std::chrono::seconds(0))==std::future_status::ready;}
 void start(Manager& manager,std::function<DownloadMenuView()> read,std::function<void()> notify={}){
  if(valid()||worker.joinable())throw std::runtime_error("A download menu is already being prepared.");
  cancelled=false;std::promise<DownloadMenuResult> promise;future=promise.get_future();owner=&manager;
  try{worker=std::thread([this,&manager,read=std::move(read),notify=std::move(notify),promise=std::move(promise)]()mutable{
   DownloadMenuResult result;
   try{const auto stopping=[this]{return cancelled.load();};for(;;){
    if(!manager.mutex.lockUnless(stopping)){result.cancelled=true;break;}
    std::unique_lock lock(manager.mutex,std::adopt_lock);
    if(cancelled){result.cancelled=true;break;}
    if(!manager.fileInfoDecisionPending){result.view=read();break;}
    lock.unlock();const auto ticket=manager.fileInfoDecisionPending.waitTicket();
    if(manager.fileInfoDecisionPending&&!manager.fileInfoDecisionPending.waitForChange(ticket,stopping)){result.cancelled=true;break;}
   }}catch(const std::exception& error){result.error=error.what();}catch(...){result.error="The download menu could not be prepared. Try again.";}
   result.cancelled=result.cancelled||cancelled.load();promise.set_value(std::move(result));if(notify)try{notify();}catch(...){}
  });}catch(...){future={};owner=nullptr;throw;}
 }
 void cancelRead()noexcept{cancelled=true;if(owner){owner->mutex.wakeWaiters();owner->fileInfoDecisionPending.wakeWaiters();}}
 DownloadMenuResult take(){if(!ready())throw std::runtime_error("The download menu is not ready.");auto result=future.get();if(worker.joinable())worker.join();owner=nullptr;return result;}
 void finish()noexcept{cancelRead();if(worker.joinable())worker.join();future={};owner=nullptr;}
};
}
