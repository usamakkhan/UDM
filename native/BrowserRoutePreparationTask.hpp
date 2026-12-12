#pragma once
#include "DuplicateDecisionTask.hpp"
namespace udm {
struct BrowserPreparedRoute {
 Json offer,context=Json::object();JobPtr job;DuplicatePromptViewPtr duplicate;
 std::optional<OfferPresentation> presentation;
 bool cancelled=false,freshOffer=false;
};
// An accepted route may resume the canonical existing job. Its decision lease
// lasts until the UI consumes the result; cancellation only stops the initial
// model wait, never a recovery/save that has already begun.
class BrowserRoutePreparationTask {
 FileInfoDecisionTask task;Manager* owner=nullptr;std::atomic_bool stopping=false;
 std::shared_ptr<BrowserPreparedRoute> outcome;
public:
 using Observer=std::function<void(const char*)>;
 BrowserRoutePreparationTask()=default;
 BrowserRoutePreparationTask(const BrowserRoutePreparationTask&)=delete;
 ~BrowserRoutePreparationTask(){finish();}
 bool valid()const noexcept{return task.valid();}
 bool ready(){return valid()&&task.ready();}
 bool start(Manager& manager,Json offer,std::function<void()> notify={},Observer observe={}){
  if(valid())return false;stopping=false;auto next=std::make_shared<BrowserPreparedRoute>();next->offer=std::move(offer);
  task.startAction(manager,[this,&manager,next,observe=std::move(observe)]{
   try{
    std::unique_lock lock(manager.mutex,std::try_to_lock);
    if(!lock.owns_lock()){if(observe)observe("waiting-model");if(manager.mutex.lockUnless([this]{return stopping.load();}))lock=std::unique_lock<ModelMutex>(manager.mutex,std::adopt_lock);}
    if(!lock.owns_lock()||stopping){next->cancelled=true;return FileInfoDecisionResult{};}
    if(observe)observe("before-restore");if(stopping){next->cancelled=true;return FileInfoDecisionResult{};}
    next->job=manager.restoreBrowserPresentation(next->offer);if(!next->job)return FileInfoDecisionResult{};
    if(str(next->offer,"kind")=="refresh")return FileInfoDecisionResult{};
    next->context=manager.takeAutomaticCapture(next->job);
    next->duplicate=captureDuplicatePrompt(manager,next->job);
    const auto status=str(next->job->data,"Status");next->freshOffer=status=="Awaiting confirmation"||status=="Awaiting duplicate choice";
    // Resume/recovery must not inherit this preparation's outer model lease.
    lock.unlock();
    if(!next->duplicate){if(observe)observe("before-route");next->presentation=manager.presentOffer(next->job);if(observe)observe("route-prepared");}
    if(stopping){manager.finishAutomaticCapture(next->context,false);next->context=Json::object();next->cancelled=true;}
   }catch(...){manager.finishAutomaticCapture(next->context,false);next->context=Json::object();throw;}
   return FileInfoDecisionResult{};
  },std::move(notify));owner=&manager;outcome=std::move(next);return true;
 }
 void cancel()noexcept{stopping=true;if(owner)owner->mutex.wakeWaiters();}
 BrowserPreparedRoute take(){if(!ready())throw std::runtime_error("The accepted browser route is still being prepared.");try{task.get();task.release();owner=nullptr;auto value=std::move(*outcome);outcome.reset();return value;}catch(...){task.release();owner=nullptr;outcome.reset();throw;}}
 void finish()noexcept{cancel();task.release();owner=nullptr;outcome.reset();}
};

// Cancellation accounting can wait behind a catalog writer as well. It owns
// no HWND and never borrows the presentation stack. Once submitted it drains.
class AutomaticCaptureFinishTask {
 std::future<Json> future;std::thread worker;
public:
 AutomaticCaptureFinishTask()=default;
 AutomaticCaptureFinishTask(const AutomaticCaptureFinishTask&)=delete;
 ~AutomaticCaptureFinishTask(){finish();}
 bool valid()const noexcept{return future.valid();}
 bool ready()const{return valid()&&future.wait_for(std::chrono::seconds(0))==std::future_status::ready;}
 bool start(Manager& manager,Json context,bool cancelled,std::function<void()> notify={}){
  if(valid())return false;std::promise<Json> result;future=result.get_future();
  try{worker=std::thread([&manager,context=std::move(context),cancelled,notify=std::move(notify),result=std::move(result)]()mutable{
   try{result.set_value(context.empty()?Json::object():manager.finishAutomaticCapture(context,cancelled));}catch(...){result.set_exception(std::current_exception());}
   if(notify)try{notify();}catch(...){}
  });}catch(...){future={};throw;}return true;
 }
 Json take(){if(!ready())throw std::runtime_error("Browser capture accounting is still finishing.");if(worker.joinable())worker.join();return future.get();}
 void finish()noexcept{if(worker.joinable())worker.join();future={};}
};
}
