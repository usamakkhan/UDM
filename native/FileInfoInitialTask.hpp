#pragma once
#include "FileInfoInitialView.hpp"
#include "SiteLogins.hpp"
#include <future>
namespace udm {
struct FileInfoInitialResult {
 std::shared_ptr<const FileInfoInitialView> view;std::string address;
 std::pair<std::string,std::string> login;bool basic=false,cancelled=false;
};
using FileInfoInitialObserver=std::function<void(const char*)>;
class FileInfoInitialTask {
 std::atomic_bool stopping=false;std::mutex mutex;Manager* owner=nullptr;
 std::future<FileInfoInitialResult> future;std::thread worker;
 FileInfoInitialResult read(Manager& manager,const JobPtr& job,const std::shared_ptr<const FileInfoInitialView>& prepared,const FileInfoInitialObserver& observe){
  FileInfoInitialResult result;
  for(;;){
   if(stopping){result.cancelled=true;return result;}
   const auto cancelled=[this]{return stopping.load();};
   std::unique_lock lock(manager.mutex,std::try_to_lock);
   if(!lock.owns_lock()){
    if(observe)observe("waiting-model");
    if(!manager.mutex.lockUnless(cancelled)){result.cancelled=true;return result;}
    lock=std::unique_lock<ModelMutex>(manager.mutex,std::adopt_lock);
   }
   if(stopping){result.cancelled=true;return result;}
   if(!manager.fileInfoDecisionPending){
    if(observe)observe("before-read");
    if(std::find(manager.jobs.begin(),manager.jobs.end(),job)==manager.jobs.end())throw std::runtime_error("This download is no longer in the list.");
    const auto current=captureFileInfoInitialView(manager,*job);
    result.view=prepared&&sameFileInfoInitialView(*prepared,*current)?prepared:current;
    break;
   }
   lock.unlock();if(observe)observe("waiting-model");const auto ticket=manager.fileInfoDecisionPending.waitTicket();
   if(manager.fileInfoDecisionPending&&!manager.fileInfoDecisionPending.waitForChange(ticket,cancelled)){result.cancelled=true;return result;}
  }
  return details(std::move(result.view),observe);
 }
 FileInfoInitialResult details(std::shared_ptr<const FileInfoInitialView> view,const FileInfoInitialObserver& observe){
  FileInfoInitialResult result;result.view=std::move(view);
  const auto cancelled=[&]{if(!stopping)return false;result=FileInfoInitialResult{};result.cancelled=true;return true;};
  if(cancelled())return result;
  // Both accepted and provisional reads use only this owned immutable snapshot.
  // No Manager lock or UI control is needed for address/login decoding.
  if(observe)observe("before-details");if(cancelled())return result;
  result.address=downloadAddress(result.view->addressInputs);
  if(!result.view->media){const auto headers=siteRequestHeaders(str(result.view->data,"Url"),readHeaders(result.view->data),result.view->preferences);result.login=basicLogin(headers);result.basic=lower(headerValue(headers,"Authorization")).rfind("basic ",0)==0;}
  if(cancelled())return result;if(observe)observe("captured");return result;
 }
public:
 FileInfoInitialTask()=default;FileInfoInitialTask(const FileInfoInitialTask&)=delete;FileInfoInitialTask& operator=(const FileInfoInitialTask&)=delete;
 ~FileInfoInitialTask(){finish();}
 bool valid()const noexcept{return future.valid();}
 bool ready()const{return future.valid()&&future.wait_for(std::chrono::seconds(0))==std::future_status::ready;}
 void start(Manager& manager,JobPtr job,std::shared_ptr<const FileInfoInitialView> prepared={},std::function<void()> notify={},FileInfoInitialObserver observe={}){
  if(valid())throw std::runtime_error("Initial download details are already being read.");if(!job)throw std::invalid_argument("Missing download for File Info.");
  stopping=false;std::promise<FileInfoInitialResult> result;future=result.get_future();{std::lock_guard<std::mutex> lock(mutex);owner=&manager;}
  try{worker=std::thread([this,&manager,job=std::move(job),prepared=std::move(prepared),notify=std::move(notify),observe=std::move(observe),result=std::move(result)]()mutable{try{result.set_value(read(manager,job,prepared,observe));}catch(...){result.set_exception(std::current_exception());}if(notify)try{notify();}catch(...) {}});}catch(...){future={};std::lock_guard<std::mutex> lock(mutex);owner=nullptr;throw;}
 }
 // A prepared browser offer is not a live Job and must not wait for admission's
 // held catalog writer just to decode its private display inputs.
 void startPrepared(std::shared_ptr<const FileInfoInitialView> prepared,std::function<void()> notify={},FileInfoInitialObserver observe={}){
  if(valid()||worker.joinable())throw std::runtime_error("Initial download details are already being read.");if(!prepared)throw std::invalid_argument("Missing prepared File Info details.");
  stopping=false;std::promise<FileInfoInitialResult> result;future=result.get_future();{std::lock_guard<std::mutex> lock(mutex);owner=nullptr;}
  try{worker=std::thread([this,prepared=std::move(prepared),notify=std::move(notify),observe=std::move(observe),result=std::move(result)]()mutable{try{result.set_value(details(std::move(prepared),observe));}catch(...){result.set_exception(std::current_exception());}if(notify)try{notify();}catch(...) {}});}catch(...){future={};throw;}
 }
 void cancel()noexcept{stopping=true;std::lock_guard<std::mutex> lock(mutex);if(owner){owner->mutex.wakeWaiters();owner->fileInfoDecisionPending.wakeWaiters();}}
 FileInfoInitialResult take(){if(!ready())throw std::runtime_error("Initial download details are still being read.");if(worker.joinable())worker.join();{std::lock_guard<std::mutex> lock(mutex);owner=nullptr;}return future.get();}
 void finish()noexcept{cancel();if(worker.joinable())worker.join();future={};std::lock_guard<std::mutex> lock(mutex);owner=nullptr;}
};
#ifdef UDM_TOOLBAR_COMPONENT_TEST
inline FileInfoInitialObserver fileInfoInitialTestObserver;
#endif
}
