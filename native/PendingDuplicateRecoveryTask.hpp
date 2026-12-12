#pragma once
#include "DuplicateAcknowledgement.hpp"
#include "PostBodyStore.hpp"
#include <string_view>
namespace udm {
struct PendingDuplicateRecoveryResult {std::string selected,error;bool attempted=false,acknowledged=false;};
// One lazy desktop-owned recovery at a time. Workers never present or resume a
// download. The caller pulses/harvests on its UI owner; Manager joins retained IO.
class PendingDuplicateRecoveryTask {
 Manager* owner=nullptr;std::weak_ptr<const void> lifetime;std::shared_ptr<ManagedModelWork> work;
 std::future<PendingDuplicateRecoveryResult> future;std::chrono::steady_clock::time_point next{};std::string cursor;
 struct Retry{unsigned failures=0;std::chrono::steady_clock::time_point until{};};std::map<std::string,Retry> retries;
 PendingDuplicateRecoveryResult last;size_t attempts=0,acknowledgements=0;
 void record(PendingDuplicateRecoveryResult value,std::chrono::steady_clock::time_point now){if(!value.attempted){if(!value.error.empty())last=std::move(value);return;}last=std::move(value);cursor=last.selected;++attempts;if(last.acknowledged){++acknowledgements;retries.erase(last.selected);}else{auto& retry=retries[last.selected];retry.failures=std::min(7u,retry.failures+1);retry.until=now+std::chrono::seconds(std::min(300u,5u<<(retry.failures-1)));}}
 static bool ordinaryRow(const Json& row,unsigned depth=0){if(!row.is_object()||depth>64||row.contains("OriginalResponse"))return false;for(const char* key:{"Video","Audio"})if(row.contains(key)&&!row.at(key).is_null()&&!ordinaryRow(row.at(key),depth+1))return false;return true;}
 static bool ordinaryJob(const Job& job,unsigned depth=0){return depth<=64&&!job.data.contains("OriginalResponse")&&(!job.video||ordinaryJob(*job.video,depth+1))&&(!job.audio||ordinaryJob(*job.audio,depth+1));}
 static void validateOrdinary(const Json& receipt){if(!ordinaryRow(Json::parse(reveal(str(receipt,"RetiredCandidate")))))throw std::runtime_error("Captured-response cleanup needs its owning protocol.");if(str(receipt,"Choice")=="Existing"){const auto bindings=Json::parse(reveal(str(receipt,"PresentationBindings")));const auto before=bindings.find("before");if(before==bindings.end()||!before->is_object())throw std::runtime_error("Invalid pending capture ownership.");for(const auto& row:*before)if(!str(row,"owner").empty())throw std::runtime_error("Owner-bound Existing cleanup needs its owning protocol.");}}
 static PendingDuplicateRecoveryResult recoverOne(Manager& manager,const std::shared_ptr<ManagedModelWork>& work,const std::string& cursor,const std::map<std::string,Retry>& retries,std::chrono::steady_clock::time_point now,const std::function<void(const char*)>& observer){
  PendingDuplicateRecoveryResult result;
  try{
   if(!manager.mutex.lockUnless([&]{return work->isCancelled();}))throw Cancelled();std::unique_lock lock(manager.mutex,std::adopt_lock);if(work->isCancelled())throw Cancelled();if(manager.fileInfoDecisionPending)return result;for(const auto& job:manager.jobs){if(!job)throw std::runtime_error("Uninspectable live recovery owner.");if(manager.isActive(job)&&!DuplicateChoicePersistence::reconcilable(manager,job))return result;}
   auto recovery=DuplicateChoicePersistence::acquireAcceptedRecovery(manager);Json receipt;
   if(recovery){auto id=recovery->selectedId();auto retry=retries.find(id);if(retry!=retries.end()&&now<retry->second.until)return result;result.selected=std::move(id);result.attempted=true;const auto action=recovery->recoveryAction();
    if(action!=DuplicateChoicePersistence::RecoveryAction::InstallRemoval){const auto ledger=manager.state.find("DuplicateDecisions");if(ledger==manager.state.end()||!ledger->contains(result.selected))throw std::runtime_error("The pending recovery outcome changed.");receipt=ledger->at(result.selected);lock.unlock();validateOrdinary(receipt);lock.lock();}
    if(action==DuplicateChoicePersistence::RecoveryAction::InstallAcknowledgement){lock.unlock();if(observer)observer("pending-recovery-before-ack-install");recovery->installAcknowledgement(manager,observer);pruneStagedPostBodies(manager);result.acknowledged=true;return result;}
    if(action==DuplicateChoicePersistence::RecoveryAction::InstallRemoval){JobPtr selected;for(const auto& job:manager.jobs)if(job->id()==result.selected){if(selected)throw std::runtime_error("Ambiguous pending native removal.");selected=job;}if(!selected)throw std::runtime_error("The pending native selection changed.");if(!ordinaryJob(*selected))throw std::runtime_error("Captured-response cleanup needs its owning protocol.");lock.unlock();if(observer)observer("pending-recovery-before-install");lock.lock();recovery->install(manager,selected);}
    else recovery->installRetirementRecovery(manager);
   }else{
    const auto ledger=manager.state.find("DuplicateDecisions");if(ledger==manager.state.end()||!ledger->is_object()||ledger->empty())return result;
    const auto eligible=[&](const Json& row,const std::string& id){auto retry=retries.find(id);if(retry!=retries.end()&&now<retry->second.until)return false;return nativeRemovalOutcome(row,id)&&nativeDuplicateOutcomePending(row,id)&&row.contains("Retirement")&&row.at("Retirement").is_string();};
    auto selected=ledger->end();for(auto i=ledger->begin();i!=ledger->end();++i)if(i.key()>cursor&&eligible(i.value(),i.key())){selected=i;break;}if(selected==ledger->end())for(auto i=ledger->begin();i!=ledger->end();++i)if(i.key()<=cursor&&eligible(i.value(),i.key())){selected=i;break;}if(selected==ledger->end())return result;
    result.selected=selected.key();result.attempted=true;receipt=selected.value();lock.unlock();validateOrdinary(receipt);if(observer)observer("pending-recovery-inventory-begin");auto inventory=DuplicateRetirementInventory::recover(manager.root,receipt);if(observer)observer("pending-recovery-inventory-prepared");if(work->isCancelled())throw Cancelled();
    recovery.emplace(DuplicateChoicePersistence::recoverRetirement(manager,receipt,std::move(inventory)));if(observer)observer("pending-recovery-prepared");if(work->isCancelled())throw Cancelled();std::exception_ptr error;try{manager.save();}catch(...){error=std::current_exception();}if(!recovery->resolve()){if(error)std::rethrow_exception(error);throw std::runtime_error("Pending cleanup recovery was not published.");}recovery->installRetirementRecovery(manager);lock.lock();
   }
   auto permit=recovery->retirementPermit(manager);lock.unlock();if(observer)observer("pending-recovery-installed");if(work->isCancelled())throw Cancelled();auto retired=retireDuplicateFiles(manager,permit,observer);if(!retired.complete()){result.error="Some pending temporary files are shared, changed or still in use.";return result;}if(work->isCancelled())throw Cancelled();acknowledgeDuplicateRetirement(manager,std::move(retired),observer);pruneStagedPostBodies(manager);result.acknowledged=true;
  }catch(const std::exception& e){result.error=std::string_view(e.what()).substr(0,4096);}catch(...){result.error="Pending native cleanup could not finish.";}return result;
 }
public:
 PendingDuplicateRecoveryTask()=default;PendingDuplicateRecoveryTask(const PendingDuplicateRecoveryTask&)=delete;
 ~PendingDuplicateRecoveryTask(){finish();}
 bool active()const noexcept{return bool(work);}
 const PendingDuplicateRecoveryResult& latest()const noexcept{return last;}
 size_t attempted()const noexcept{return attempts;}size_t acknowledged()const noexcept{return acknowledgements;}
 void pulse(Manager& manager,std::chrono::steady_clock::time_point now=std::chrono::steady_clock::now(),std::function<void(const char*)> observer={}){
  if(work){if(!work->isComplete())return;work->join();if(owner&&!lifetime.expired())owner->releaseModelWork(work);auto complete=std::move(future);work.reset();PendingDuplicateRecoveryResult cycle;try{cycle=complete.get();}catch(const std::exception& e){cycle.error=std::string_view(e.what()).substr(0,4096);}catch(...){cycle.error="Pending native recovery failed.";}const bool attempted=cycle.attempted;record(std::move(cycle),now);next=now+(attempted?std::chrono::milliseconds(0):std::chrono::milliseconds(2000));}
  if(owner&&lifetime.expired()){owner=nullptr;cursor.clear();next={};last={};attempts=acknowledgements=0;retries.clear();}if(owner&&owner!=&manager)throw std::logic_error("One pending recovery task belongs to one live manager.");if(now<next||manager.fileInfoDecisionPending)return;
  auto pending=std::make_shared<ManagedModelWork>([&manager]{manager.mutex.wakeWaiters();});auto promise=std::make_shared<std::promise<PendingDuplicateRecoveryResult>>();auto result=promise->get_future();next=now+std::chrono::seconds(2);manager.retainModelWork(pending);
  try{pending->start([&manager,pending,promise,cursor=cursor,retries=retries,now,observer=std::move(observer)]{try{promise->set_value(recoverOne(manager,pending,cursor,retries,now,observer));}catch(...){promise->set_exception(std::current_exception());}});}catch(...){pending->cancel();pending->join();manager.releaseModelWork(pending);throw;}
  owner=&manager;lifetime=CatalogAdmissionRegistry::lifetimeOf(manager);work=std::move(pending);future=std::move(result);
 }
 void finish()noexcept{if(!work)return;try{if(!lifetime.expired())work->cancel();work->join();if(owner&&!lifetime.expired())owner->releaseModelWork(work);if(future.valid()){try{record(future.get(),std::chrono::steady_clock::now());}catch(...){last={};last.error="Pending native recovery did not return its final report.";}}work.reset();future={};}catch(...){std::terminate();}}
};
}
