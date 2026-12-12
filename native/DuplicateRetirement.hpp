#pragma once
#include "DuplicateChoicePersistence.hpp"
#include "PublicationOwnership.hpp"
#include "ManagedModelWork.hpp"
#include <future>
namespace udm {
inline DuplicateRetirementResult retireDuplicateFiles(Manager& manager,const DuplicateRetirementPermit& permit,const std::function<void(const char*)>& observer={}){
 // Audited callers hold no outer Manager lock. The retained worker admits no
 // new work after shutdown starts and is joined before the final checkpoint.
 auto work=std::make_shared<ManagedModelWork>([&manager]{manager.mutex.wakeWaiters();});auto promise=std::make_shared<std::promise<DuplicateRetirementResult>>();auto future=promise->get_future();manager.retainModelWork(work);
 try{work->start([&manager,permit,observer,work,promise]{try{
   if(!manager.mutex.lockUnless([&]{return work->isCancelled();}))throw Cancelled();std::unique_lock lock(manager.mutex,std::adopt_lock);if(work->isCancelled())throw Cancelled();auto lifetime=CatalogAdmissionRegistry::lifetimeOf(manager);if(permit.manager!=&manager||!permit.inventory||permit.lifetime.expired()||lifetime.expired()||lifetime.owner_before(permit.lifetime)||permit.lifetime.owner_before(lifetime)||!windowsPath::equal(windowsPath::key(permit.inventory->dataRoot()),windowsPath::key(manager.root)))throw std::runtime_error("Missing native retirement capability.");
   auto current=manager.snapshot();DuplicateRetirementInventory::validateAccepted(current,permit.receipt);auto paths=permit.inventory->paths();paths.push_back(manager.root/L"retirements"/(wide(str(permit.receipt,"Operation"))+L".json"));auto publication=PublicationOwnership::receiptRetirement(manager,{},paths);publication.beginCommit();lock.unlock();
   auto report=permit.run(current,[&](const char* stage){if(work->isCancelled())throw Cancelled();if(observer)observer(stage);if(work->isCancelled())throw Cancelled();});promise->set_value(DuplicateRetirementResult(manager,permit.lifetime,permit.inventory,permit.receipt,std::move(report)));
  }catch(...){promise->set_exception(std::current_exception());}});auto result=future.get();work->join();manager.releaseModelWork(work);return result;
 }catch(...){work->cancel();work->join();manager.releaseModelWork(work);throw;}
}
}
