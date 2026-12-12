#pragma once
#define UDM_SHELL_FOLDER_READ_TASK_AVAILABLE
#include "Core.hpp"
#include <future>
namespace udm {
struct ShellFolderReadResult {fs::path path;std::string error;bool cancelled=false;};
// Resolves a listed download on a worker. The shell receives only the detached
// path through ShellFolderTask after this read has released the model lock.
class ShellFolderReadTask {
 std::future<ShellFolderReadResult> future;std::thread worker;std::atomic_bool cancelled=false;std::mutex mutex;Manager* owner=nullptr;
public:
 ShellFolderReadTask()=default;ShellFolderReadTask(const ShellFolderReadTask&)=delete;ShellFolderReadTask& operator=(const ShellFolderReadTask&)=delete;
 ~ShellFolderReadTask(){finish();}
 bool valid()const noexcept{return future.valid();}
 bool ready()const{return valid()&&future.wait_for(std::chrono::seconds(0))==std::future_status::ready;}
 void start(Manager& manager,JobPtr job,std::function<void()> notify={},std::function<void(const char*)> observe={}){
  if(valid()||worker.joinable())throw std::runtime_error("A download folder is already being read.");
  cancelled=false;std::promise<ShellFolderReadResult> promise;future=promise.get_future();{std::lock_guard lock(mutex);owner=&manager;}
  try{worker=std::thread([this,&manager,job=std::move(job),notify=std::move(notify),observe=std::move(observe),promise=std::move(promise)]()mutable{
   ShellFolderReadResult result;
   try{for(;;){
    if(cancelled){result.cancelled=true;break;}
    std::unique_lock lock(manager.mutex,std::try_to_lock);
    if(!lock.owns_lock()){
     if(observe)observe("waiting-model");
     if(!manager.mutex.lockUnless([this]{return cancelled.load();})){result.cancelled=true;break;}
     lock=std::unique_lock<ModelMutex>(manager.mutex,std::adopt_lock);
    }
    if(cancelled){result.cancelled=true;break;}
    if(lock.owns_lock()){
     if(observe)observe("before-read");
     if(!job||std::find(manager.jobs.begin(),manager.jobs.end(),job)==manager.jobs.end())throw std::runtime_error("This download is no longer in the list.");
     result.path=job->target().parent_path();
     if(result.path.empty()||!result.path.is_absolute())throw std::runtime_error("The destination folder must be an absolute path.");
     break;
    }
   }}catch(const std::exception& e){result.error=e.what();}catch(...){result.error="The download folder could not be read.";}
   promise.set_value(std::move(result));if(notify)try{notify();}catch(...){}
  });}catch(...){future={};std::lock_guard lock(mutex);owner=nullptr;throw;}
 }
 ShellFolderReadResult take(){if(!ready())throw std::runtime_error("The download folder is still being read.");if(worker.joinable())worker.join();{std::lock_guard lock(mutex);owner=nullptr;}return future.get();}
 void cancelRead()noexcept{cancelled=true;std::lock_guard lock(mutex);if(owner)owner->mutex.wakeWaiters();}
 void finish()noexcept{cancelRead();if(worker.joinable())worker.join();future={};std::lock_guard lock(mutex);owner=nullptr;}
};
}
