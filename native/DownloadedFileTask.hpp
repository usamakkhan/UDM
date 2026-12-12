#pragma once
#include "Core.hpp"
#include "ListedFileTask.hpp"
namespace udm {
inline bool completedFileOpenReady(const Json& record,bool busy){
 if(busy||str(record,"Status")!="Complete")return false;
 const auto scan=record.find("ScanResult");if(scan==record.end())return true;
 const auto status=str(*scan,"Status");return status!="Pending"&&status!="Running";
}
// Physical inspection precedes a fresh policy read. The optional retry path is
// published with the task result and must only be read after take() acquires
// that request's published result; no window, selection or dialog draft enters the worker.
inline void startDownloadedFileTask(ListedFileTask& task,Manager& manager,JobPtr job,fs::path path,bool open,
 std::function<void()> notify={},ListedFileTask::Probe probe={},ListedFileTask::Launcher launcher={},std::shared_ptr<fs::path> retryPath={}){
 auto policy=[owner=&manager,job=std::move(job),path,retryPath=std::move(retryPath)](const std::function<bool()>& cancelled){
  for(;;){
   if(!owner->mutex.lockUnless(cancelled))return ListedFilePolicy::Obsolete;
   std::unique_lock lock(owner->mutex,std::adopt_lock);
   if(cancelled())return ListedFilePolicy::Obsolete;
   if(!owner->fileInfoDecisionPending){
    if(std::find(owner->jobs.begin(),owner->jobs.end(),job)==owner->jobs.end()||!completedFileOpenReady(job->data,owner->isActive(job)||owner->isRelocating(job)))return ListedFilePolicy::Obsolete;
    const auto target=job->target();if(retryPath)*retryPath=target;
    return target==path?ListedFilePolicy::Ready:ListedFilePolicy::Retry;
   }
   lock.unlock();const auto ticket=owner->fileInfoDecisionPending.waitTicket();
   if(owner->fileInfoDecisionPending&&!owner->fileInfoDecisionPending.waitForChange(ticket,cancelled))return ListedFilePolicy::Obsolete;
  }
 };
 task.start(std::move(path),open,std::move(policy),std::move(notify),std::move(probe),std::move(launcher),[owner=&manager]{owner->mutex.wakeWaiters();owner->fileInfoDecisionPending.wakeWaiters();});
}
}
