#pragma once
#include "HistoryRemovalPersistence.hpp"
#include "PostBodyStore.hpp"
#include "RestartReceiptProbe.hpp"
#include <string_view>
#include <future>
namespace udm {
struct PendingHistoryRemovalResult {std::string selected,error;Json report;bool attempted=false,acknowledged=false,pruned=false,recovered=false;};
class PendingHistoryRemovalTask {
 Manager* owner=nullptr;std::weak_ptr<const void> lifetime;std::shared_ptr<ManagedModelWork> work;std::future<PendingHistoryRemovalResult> future;std::chrono::steady_clock::time_point next{};std::string cursor;
 struct Retry{unsigned failures=0;std::chrono::steady_clock::time_point until{};};std::map<std::string,Retry> retries;PendingHistoryRemovalResult last;size_t attempts=0,acknowledgements=0;
 void record(PendingHistoryRemovalResult value,std::chrono::steady_clock::time_point now){if(!value.attempted){if(value.pruned||value.recovered||!value.error.empty())last=std::move(value);return;}last=std::move(value);cursor=last.selected;++attempts;if(last.acknowledged){++acknowledgements;retries.erase(last.selected);}else{auto& retry=retries[last.selected];retry.failures=std::min(7u,retry.failures+1);retry.until=now+std::chrono::seconds(std::min(300u,5u<<(retry.failures-1)));}}
 // Only recoverOne's fresh managed thread calls this entry. Unlike canonical
 // nested callers, it owns exactly this explicit outer model lease.
 static void recoverRestarts(Manager& manager,std::unique_lock<ModelMutex>& lock,const std::shared_ptr<ManagedModelWork>& work,const std::function<void(const char*)>& observe){
  if(!lock.owns_lock()||!ManagedModelWork::executingFor(&manager)||currentModelWorkIdentity!=work.get())throw std::logic_error("Restart discovery needs its managed caller lease.");
  if(work->isCancelled())throw Cancelled();if(manager.stopping||manager.catalogTransaction||manager.fileInfoDecisionPending||!PublicationOwnership::idle(manager))return;
  const auto root=manager.root;
  auto discovery=PublicationOwnership::discovery(manager);lock.unlock();
  const auto hint=RestartReceiptProbe::inspect(root,[&]{return work->isCancelled();},observe);if(observe)observe("restart-discovery-ready");if(work->isCancelled())throw Cancelled();
  if(!manager.mutex.lockUnless([&]{return work->isCancelled();}))throw Cancelled();lock=std::unique_lock<ModelMutex>(manager.mutex,std::adopt_lock);
  if(work->isCancelled())throw Cancelled();if(manager.stopping||manager.catalogTransaction||manager.fileInfoDecisionPending||manager.root!=root||!discovery.isolatedDiscovery()||!DuplicateChoicePersistence::destinations(manager).empty()||PublicationCatalogProof::historyRemovalActive(manager))return;
  for(const auto& job:manager.jobs)if(!job||manager.isActive(job))return;
  // The hint grants no receipt authority. Canonical recovery rereads current
  // paths/bytes under the unchanged lease; replacements are never replayed.
  if(hint.canonical)manager.recoverRestarts();
 }
 static PendingHistoryRemovalResult recoverOne(Manager& manager,const std::shared_ptr<ManagedModelWork>& work,const std::string& cursor,const std::map<std::string,Retry>& retries,std::chrono::steady_clock::time_point now,const std::function<void(const char*)>& observer){
  PendingHistoryRemovalResult result;try{if(!manager.mutex.lockUnless([&]{return work->isCancelled();}))throw Cancelled();std::unique_lock lock(manager.mutex,std::adopt_lock);if(work->isCancelled())throw Cancelled();if(manager.fileInfoDecisionPending||manager.catalogTransaction||manager.stopping)return result;const bool preferences=PublicationCatalogProof::recoverRemovalPreferences(manager);const bool removed=PublicationCatalogProof::recoverHistoryRemoval(manager,[&](const std::string& id){manager.existingOffers.erase(id);});result.recovered=PublicationCatalogProof::recoverHistoryAcknowledgement(manager)||removed||preferences;auto ledger=manager.state.find("HistoryRemovals");if(ledger==manager.state.end()||!ledger->is_object()||ledger->empty())return result;
   for(const auto& job:manager.jobs)if(!job||manager.isActive(job))return result;
   const auto eligible=[&](const Json& row,const std::string& id){auto retry=retries.find(id);return nativeHistoryRemovalReceipt(row,id)&&num(row,"Version")==2&&!nativeHistoryRemovalAcknowledged(row,id)&&(retry==retries.end()||now>=retry->second.until);};auto selected=ledger->end();for(auto i=ledger->begin();i!=ledger->end();++i)if(i.key()>cursor&&eligible(i.value(),i.key())){selected=i;break;}if(selected==ledger->end())for(auto i=ledger->begin();i!=ledger->end();++i)if(i.key()<=cursor&&eligible(i.value(),i.key())){selected=i;break;}
   const auto observe=[&](const char* stage){if(work->isCancelled())throw Cancelled();if(observer)observer(stage);if(work->isCancelled())throw Cancelled();};
   if(selected!=ledger->end()){result.selected=selected.key();result.attempted=true;result.report=HistoryRemovalPersistence::retireMaintenance(manager,result.selected,lock,work,observe);result.acknowledged=yes(result.report,"Acknowledged");if(!result.acknowledged)result.error="Some temporary files remain busy or their ownership cannot be verified.";}
   if(!work->isCancelled()){recoverRestarts(manager,lock,work,observe);result.pruned=HistoryRemovalPersistence::pruneAcknowledged(manager,lock,work,observer);pruneStagedPostBodies(manager);}
  }catch(const std::exception& e){result.error=std::string_view(e.what()).substr(0,4096);}catch(...){result.error="Pending history cleanup could not finish.";}return result;
 }
public:
 PendingHistoryRemovalTask()=default;PendingHistoryRemovalTask(const PendingHistoryRemovalTask&)=delete;~PendingHistoryRemovalTask(){finish();}
 bool active()const noexcept{return bool(work);}const PendingHistoryRemovalResult& latest()const noexcept{return last;}size_t attempted()const noexcept{return attempts;}size_t acknowledged()const noexcept{return acknowledgements;}
 void pulse(Manager& manager,std::chrono::steady_clock::time_point now=std::chrono::steady_clock::now(),std::function<void(const char*)> observer={}){
  if(work){if(!work->isComplete())return;work->join();if(owner&&!lifetime.expired())owner->releaseModelWork(work);auto completed=std::move(future);work.reset();PendingHistoryRemovalResult result;try{result=completed.get();}catch(const std::exception& e){result.error=std::string_view(e.what()).substr(0,4096);}catch(...){result.error="History recovery did not return its report.";}const bool attempted=result.attempted;record(std::move(result),now);next=now+(attempted?std::chrono::milliseconds(0):std::chrono::milliseconds(2000));}
  if(owner&&lifetime.expired()){owner=nullptr;cursor.clear();next={};last={};attempts=acknowledgements=0;retries.clear();}if(owner&&owner!=&manager)throw std::logic_error("One history cleanup task belongs to one live manager.");if(now<next||manager.fileInfoDecisionPending)return;
  {std::unique_lock lock(manager.mutex,std::try_to_lock);if(lock.owns_lock()){const auto ledger=manager.state.find("HistoryRemovals");if((ledger==manager.state.end()||ledger->empty())&&!PublicationCatalogProof::hasHistoryAcknowledgementRecovery(manager)&&!PublicationCatalogProof::hasHistoryRemovalRecovery(manager)&&!PublicationCatalogProof::hasRemovalPreferencesRecovery(manager)){next=now+std::chrono::seconds(2);return;}}}
  auto pending=std::make_shared<ManagedModelWork>([&manager]{manager.mutex.wakeWaiters();});auto promise=std::make_shared<std::promise<PendingHistoryRemovalResult>>();auto result=promise->get_future();next=now+std::chrono::seconds(2);manager.retainModelWork(pending);
  try{pending->start([&manager,pending,promise,cursor=cursor,retries=retries,now,observer=std::move(observer)]{try{promise->set_value(recoverOne(manager,pending,cursor,retries,now,observer));}catch(...){promise->set_exception(std::current_exception());}});}catch(...){pending->cancel();pending->join();manager.releaseModelWork(pending);throw;}owner=&manager;lifetime=CatalogAdmissionRegistry::lifetimeOf(manager);work=std::move(pending);future=std::move(result);
 }
 void finish()noexcept{if(!work)return;try{if(!lifetime.expired())work->cancel();work->join();if(owner&&!lifetime.expired())owner->releaseModelWork(work);if(future.valid())try{record(future.get(),std::chrono::steady_clock::now());}catch(...){last={};last.error="History recovery did not return its final report.";}work.reset();future={};}catch(...){std::terminate();}}
};
}
