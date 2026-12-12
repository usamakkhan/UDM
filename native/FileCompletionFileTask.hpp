#pragma once
#include "CompletionCountdown.hpp"
#include "CompletionPolicy.hpp"
#include "ListedFileTask.hpp"
namespace udm {
struct FileCompletionContinuation {
 JobPtr job;Json claim;std::vector<std::string> steps;size_t nextStep=0;
 FileCompletionContinuation(JobPtr value,Json action):job(std::move(value)),claim(std::move(action)),steps(validateCompletionSteps(claim.at("Actions").get<std::vector<std::string>>())){}
};
// No window or mutable UI state enters the worker. Inspect the detached path,
// then check the durable claim, scanner, work policy and current destination.
inline void startFileCompletionFile(ListedFileTask& task,Manager& manager,JobPtr job,Json claim,fs::path path,
 std::function<void()> notify={},ListedFileTask::Probe probe={},ListedFileTask::Launcher launcher={}){
 auto policy=[owner=&manager,job=std::move(job),claim=std::move(claim),path](const std::function<bool()>& cancelled){
  for(;;){
   if(!owner->mutex.lockUnless(cancelled))return ListedFilePolicy::Obsolete;
   std::unique_lock lock(owner->mutex,std::adopt_lock);
   if(cancelled())return ListedFilePolicy::Obsolete;
   if(!owner->fileInfoDecisionPending){
    if(str(claim,"Id").empty()||str(claim,"Generation").empty())return ListedFilePolicy::Obsolete;
    const auto current=fileCompletionCountdownLocked(*owner,job,claim);
    if(current.state==CompletionCountdownState::Obsolete)return ListedFilePolicy::Obsolete;
    return current.state==CompletionCountdownState::Ready&&current.target==path?ListedFilePolicy::Ready:ListedFilePolicy::Retry;
   }
   lock.unlock();const auto ticket=owner->fileInfoDecisionPending.waitTicket();
   if(owner->fileInfoDecisionPending&&!owner->fileInfoDecisionPending.waitForChange(ticket,cancelled))return ListedFilePolicy::Obsolete;
  }
 };
 task.start(std::move(path),true,std::move(policy),std::move(notify),std::move(probe),std::move(launcher),[owner=&manager]{owner->mutex.wakeWaiters();owner->fileInfoDecisionPending.wakeWaiters();});
}
}
