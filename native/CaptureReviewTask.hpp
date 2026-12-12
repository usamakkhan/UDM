#pragma once
#include "Core.hpp"
#include "BrowserAdmissionContext.hpp"
#include <future>
#include <condition_variable>
namespace udm {
using CaptureReviewView=std::shared_ptr<const Json>;
enum class CaptureReviewAction {Read,Choose};
struct CaptureReviewCommand {CaptureReviewAction action=CaptureReviewAction::Read;CaptureReviewView shown;std::string choice;};
struct CaptureReviewResult {CaptureReviewAction action=CaptureReviewAction::Read;CaptureReviewView view;Json outcome;bool cancelled=false,changed=false,resolved=false,handled=false;std::string error;};
using CaptureReviewObserver=std::function<void(const char*)>;
// Read is advisory; a choice accepted by the modal must settle on this joined
// worker before the modal releases its owner. No worker callback touches HWNDs.
class CaptureReviewTask {
 struct Work {CaptureReviewCommand command;std::promise<CaptureReviewResult> result;std::function<void()> notify;CaptureReviewObserver observe;};
 Manager& manager;const std::string token;std::mutex mutex;std::condition_variable wake;std::thread worker;std::optional<Work> queued;std::future<CaptureReviewResult> future;std::atomic_bool cancelWaiting=false;bool stopping=false;
 std::unique_lock<ModelMutex> acquire(bool cancellable,const CaptureReviewObserver& observe){
  if(observe)observe("before-acquire");for(;;){const auto stop=[&]{return cancellable&&cancelWaiting.load();};if(stop())return {};
   std::unique_lock lock(manager.mutex,std::try_to_lock);if(!lock.owns_lock()){
    if(observe)observe("waiting-model");if(cancellable){if(!manager.mutex.lockUnless(stop))return {};}else manager.mutex.lock();lock=std::unique_lock<ModelMutex>(manager.mutex,std::adopt_lock);
   }
   if(stop())return {};if(!manager.fileInfoDecisionPending)return lock;lock.unlock();if(observe)observe("waiting-decision");const auto ticket=manager.fileInfoDecisionPending.waitTicket();if(manager.fileInfoDecisionPending&&!manager.fileInfoDecisionPending.waitForChange(ticket,stop))return {};
  }
 }
 CaptureReviewResult execute(const CaptureReviewCommand& command,const CaptureReviewObserver& observe){
  CaptureReviewResult result;result.action=command.action;try{
   if(command.action==CaptureReviewAction::Choose&&(command.choice!="new"&&command.choice!="refresh"&&command.choice!="discard"))throw std::runtime_error("Choose a new download, review the replacement, or discard the capture.");
   auto lock=acquire(command.action==CaptureReviewAction::Read,observe);if(!lock.owns_lock()){result.cancelled=true;return result;}
   if(observe)observe("before-read");result.view=std::make_shared<const Json>(manager.browserCaptureReview(token));result.handled=result.view->is_null();if(command.action==CaptureReviewAction::Read)return result;
   if(!command.shown)throw std::runtime_error("Wait for the saved capture details before choosing.");if(*result.view!=*command.shown){result.changed=true;return result;}if(result.handled)return result;
   if(observe)observe("before-choice");lock.unlock();BrowserAdmissionContext context;result.outcome=manager.resolveBrowserCaptureReview(*command.shown,command.choice);
   if(str(result.outcome,"status")=="review"){result.view=std::make_shared<const Json>(manager.browserCaptureReview(token));result.handled=result.view->is_null();result.changed=true;return result;}
   result.resolved=true;if(observe)observe("choice-saved");
  }catch(const std::exception& e){result.error=e.what();if(command.action==CaptureReviewAction::Choose)try{
    // Failure alone is not replay permission: reclassify authoritative state.
    Lock lock(manager.mutex);result.view=std::make_shared<const Json>(manager.browserCaptureReview(token));result.handled=result.view->is_null();
   }catch(...){result.view.reset();}
  }catch(...){result.view.reset();result.error="The captured download could not be reviewed. Retry details before choosing again.";}return result;
 }
 void run()noexcept{for(;;){std::optional<Work> work;{std::unique_lock lock(mutex);wake.wait(lock,[&]{return stopping||queued.has_value();});if(!queued)return;work=std::move(queued);queued.reset();}try{work->result.set_value(execute(work->command,work->observe));}catch(...){work->result.set_exception(std::current_exception());}if(work->notify)try{work->notify();}catch(...){}}}
public:
 CaptureReviewTask(Manager& owner,std::string id):manager(owner),token(std::move(id)){}
 CaptureReviewTask(const CaptureReviewTask&)=delete;CaptureReviewTask& operator=(const CaptureReviewTask&)=delete;~CaptureReviewTask(){finish();}
 bool valid()const noexcept{return future.valid();}bool ready()const{return future.valid()&&future.wait_for(std::chrono::seconds(0))==std::future_status::ready;}
 bool start(CaptureReviewCommand command,std::function<void()> notify={},CaptureReviewObserver observe={}){if(valid())return false;std::lock_guard lock(mutex);if(stopping)return false;cancelWaiting=false;std::promise<CaptureReviewResult> promise;future=promise.get_future();try{if(!worker.joinable())worker=std::thread([this]{run();});queued.emplace(Work{std::move(command),std::move(promise),std::move(notify),std::move(observe)});}catch(...){future={};throw;}wake.notify_one();return true;}
 void cancelRead()noexcept{cancelWaiting=true;manager.mutex.wakeWaiters();manager.fileInfoDecisionPending.wakeWaiters();wake.notify_all();}
 CaptureReviewResult take(){if(!ready())throw std::runtime_error("The captured download is still being reviewed.");return future.get();}
 void finish()noexcept{cancelRead();{std::lock_guard lock(mutex);stopping=true;}wake.notify_all();if(worker.joinable())worker.join();future={};}
};
#ifdef UDM_TOOLBAR_COMPONENT_TEST
inline CaptureReviewObserver captureReviewTestObserver;
#endif
}
