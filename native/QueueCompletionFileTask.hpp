#pragma once
#include "Core.hpp"
#include "ListedFileTask.hpp"
namespace udm {
// Detached queue event and path only. Revalidate after physical inspection so
// a canceled/replaced queue plan cannot launch a stale completion action.
inline void startQueueCompletionFile(ListedFileTask& task,Manager& manager,Json event,
 std::function<void()> notify={},ListedFileTask::Probe probe={},ListedFileTask::Launcher launcher={}){
 auto path=fs::path(wide(str(event,"File")));
 auto policy=[&manager,event=std::move(event)](const std::function<bool()>& cancelled){
  for(;;){
   if(!manager.mutex.lockUnless(cancelled))return ListedFilePolicy::Obsolete;
   std::unique_lock lock(manager.mutex,std::adopt_lock);
   if(cancelled())return ListedFilePolicy::Obsolete;
   if(!manager.fileInfoDecisionPending)return manager.completionEventReady(event)?ListedFilePolicy::Ready:ListedFilePolicy::Obsolete;
   lock.unlock();const auto ticket=manager.fileInfoDecisionPending.waitTicket();
   if(manager.fileInfoDecisionPending&&!manager.fileInfoDecisionPending.waitForChange(ticket,cancelled))return ListedFilePolicy::Obsolete;
  }
 };
 task.start(std::move(path),true,std::move(policy),std::move(notify),std::move(probe),std::move(launcher),
  [owner=&manager]{owner->mutex.wakeWaiters();owner->fileInfoDecisionPending.wakeWaiters();});
}
}
