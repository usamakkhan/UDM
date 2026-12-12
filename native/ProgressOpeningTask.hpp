#pragma once
#include "Core.hpp"
#include "DownloadedFileTask.hpp"
#include "GuiModels.hpp"
#include <future>
namespace udm {
inline bool progressLiveSavePending(const Json& record){
 if(!yes(record,"LiveRecording")||str(record,"Status")=="Complete")return false;
 if(yes(record,"LiveStopRequested")||yes(record,"LiveCaptureSealed")||str(record,"Status")=="Merging")return true;
 const auto receipt=record.find("RetainedMediaOutput");
 return receipt!=record.end()&&str(*receipt,"Kind")=="LiveHls";
}
struct ProgressMenuState {
 bool complete=false,refresh=false,canOpen=false,recording=false,recordingActive=false,recordingCanResume=false,saving=false;
};
class ProgressMenuCache {
 Json refreshInputs,adaptiveCiphertext;
 bool refresh=false;
public:
 ProgressMenuState capture(Manager& manager,const JobPtr& job){
  const auto& data=job->data;const bool active=manager.isActive(job),complete=str(data,"Status")=="Complete";
  Json inputs={{"active",active},{"complete",complete},{"offline",data.contains("OfflineProject")},
   {"request",hasNonemptyString(data,"ProtectedRequest")},{"requiresCapture",yes(data,"RequiresRequestCapture")},
   {"source",hasNonemptyString(data,"SourceUrl")},{"sabr",hasNonemptyString(data,"ProtectedSabr")},
   {"live",yes(data,"LiveRecording")},{"video",static_cast<bool>(job->video)},
   {"output",str(data,"MediaOutput")},{"url",str(data,"Url")}};
  const auto& adaptive=addressInputString(data,"ProtectedAdaptive");
  if(inputs!=refreshInputs||adaptive!=adaptiveCiphertext){
   refresh=manager.canRefreshAddress(job);refreshInputs=std::move(inputs);adaptiveCiphertext=adaptive;
  }
  ProgressMenuState result;result.complete=complete;result.refresh=refresh;
  result.canOpen=!manager.isRelocating(job)&&completedFileOpenReady(data,active);
  result.recording=yes(data,"LiveRecording")&&!complete;result.recordingActive=active;result.saving=progressLiveSavePending(data);
  result.recordingCanResume=result.saving?(!active&&str(data,"Status")!="Queued"):str(data,"Status")!="Pausing";
  return result;
 }
};

struct ProgressOpeningView {
 JobPtr job;Json preferences=Json::object();fs::path target;
 i64 limit=0;bool persistentLimit=false,queueOrigin=false;
 ProgressMenuCache menuCache;ProgressMenuState menu;
};
// Caller holds Manager. One immutable settings/target snapshot supplies both
// the main-window presentation decision and the progress form's controls.
inline std::shared_ptr<const ProgressOpeningView> captureProgressOpening(Manager& manager,const JobPtr& job){
 if(!job||std::find(manager.jobs.begin(),manager.jobs.end(),job)==manager.jobs.end())return {};
 auto view=std::make_shared<ProgressOpeningView>();view->job=job;view->preferences=manager.state["Settings"];view->target=job->target();
 const auto saved=num(job->data,"LimitKbps");view->limit=job->sessionLimit.value_or(saved);view->persistentLimit=!job->sessionLimit.has_value()&&saved>0;view->queueOrigin=yes(job->data,"QueueOrigin");view->menu=view->menuCache.capture(manager,job);return view;
}
struct ProgressOpeningResult {std::shared_ptr<const ProgressOpeningView> view;bool cancelled=false;};
inline std::optional<ProgressOpeningResult> tryProgressOpening(Manager& manager,const JobPtr& job){
 std::unique_lock lock(manager.mutex,std::try_to_lock);if(!lock.owns_lock())return std::nullopt;return ProgressOpeningResult{captureProgressOpening(manager,job),false};
}
class ProgressOpeningTask {
 std::atomic_bool stopping=false;std::mutex lifecycle;Manager* owner=nullptr;
 std::future<ProgressOpeningResult> future;std::thread worker;
public:
 using Observer=std::function<void(const char*)>;
 ProgressOpeningTask()=default;ProgressOpeningTask(const ProgressOpeningTask&)=delete;ProgressOpeningTask& operator=(const ProgressOpeningTask&)=delete;
 ~ProgressOpeningTask(){finish();}
 bool valid()const noexcept{return future.valid();}
 bool ready()const{return valid()&&future.wait_for(std::chrono::seconds(0))==std::future_status::ready;}
 bool start(Manager& manager,JobPtr job,std::function<void()> notify={},Observer observe={}){
  if(valid())return false;if(!job)throw std::invalid_argument("Missing download for progress opening.");stopping=false;
  std::promise<ProgressOpeningResult> result;future=result.get_future();{std::lock_guard<std::mutex> lock(lifecycle);owner=&manager;}
  try{worker=std::thread([this,&manager,job=std::move(job),notify=std::move(notify),observe=std::move(observe),result=std::move(result)]()mutable{
   try{ProgressOpeningResult value;const auto cancelled=[this]{return stopping.load();};std::unique_lock lock(manager.mutex,std::try_to_lock);
    if(!lock.owns_lock()){if(observe)observe("waiting-model");if(manager.mutex.lockUnless(cancelled))lock=std::unique_lock<ModelMutex>(manager.mutex,std::adopt_lock);}
    if(!lock.owns_lock()||stopping)value.cancelled=true;else{if(observe)observe("before-read");if(stopping)value.cancelled=true;else value.view=captureProgressOpening(manager,job);}
    if(lock.owns_lock())lock.unlock();if(observe)observe("captured");if(stopping){value.view.reset();value.cancelled=true;}result.set_value(std::move(value));
   }catch(...){result.set_exception(std::current_exception());}
   if(notify)try{notify();}catch(...){}
  });}catch(...){future={};std::lock_guard<std::mutex> lock(lifecycle);owner=nullptr;throw;}return true;
 }
 void cancel()noexcept{stopping=true;std::lock_guard<std::mutex> lock(lifecycle);if(owner)owner->mutex.wakeWaiters();}
 ProgressOpeningResult take(){if(!ready())throw std::runtime_error("Progress settings are still being read.");if(worker.joinable())worker.join();{std::lock_guard<std::mutex> lock(lifecycle);owner=nullptr;}return future.get();}
 void finish()noexcept{cancel();if(worker.joinable())worker.join();future={};std::lock_guard<std::mutex> lock(lifecycle);owner=nullptr;}
};
}
