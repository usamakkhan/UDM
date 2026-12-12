#pragma once
#include "DuplicateAcknowledgement.hpp"
#include "PostBodyStore.hpp"
namespace udm {
struct DuplicateRemovalCompletion {JobPtr job;bool presentationReady=false;std::string warning;};
// Called without an outer model lock. The retained owner settles a published
// choice even when closing cancels preparation or defers its later cleanup.
inline DuplicateRemovalCompletion coordinateDuplicateRemoval(Manager& manager,const JobPtr& candidate,const JobPtr& original,bool existing,bool remember,const std::function<void()>& validateLocked,const std::function<void(const char*)>& observer={}){
 auto work=std::make_shared<ManagedModelWork>([&manager]{manager.mutex.wakeWaiters();});auto promise=std::make_shared<std::promise<DuplicateRemovalCompletion>>();auto future=promise->get_future();manager.retainModelWork(work);
 try{work->start([&manager,candidate,original,existing,remember,validateLocked,observer,work,promise]{
  bool accepted=false;DuplicateRemovalCompletion result;result.job=existing?original:JobPtr{};
  try{
   if(!manager.mutex.lockUnless([&]{return work->isCancelled();}))throw Cancelled();std::unique_lock lock(manager.mutex,std::adopt_lock);if(work->isCancelled())throw Cancelled();validateLocked();
   PublicationOwnership ownership(manager,{candidate},{candidate->target()});ownership.beginCommit();const auto selected=candidate->snapshot();const auto policy=manager.state.at("Settings").value("DuplicatePolicy",Json("Ask"));lock.unlock();
   if(observer)observer("removal-inventory-begin");auto inventory=DuplicateRetirementInventory::capture(manager.root,selected,false);if(observer)observer("removal-inventory-prepared");
   lock.lock();if(work->isCancelled())throw Cancelled();validateLocked();if(candidate->snapshot()!=selected)throw std::runtime_error("The duplicate changed while its storage was prepared. Review it again.");if(remember&&manager.state.at("Settings").value("DuplicatePolicy",Json("Ask"))!=policy)throw std::runtime_error("The remembered duplicate preference changed. Review it again.");
   auto decision=DuplicateChoicePersistence::removal(manager,candidate,existing?DuplicateRemovalPlan::Choice::Existing:DuplicateRemovalPlan::Choice::Cancel,remember,inventory);inventory.reset();lock.unlock();
   if(observer)observer("removal-private-prepared");if(work->isCancelled())throw Cancelled();std::exception_ptr failure;try{manager.save();}catch(...){failure=std::current_exception();}
   if(!decision.resolve()){if(failure)std::rethrow_exception(failure);throw std::runtime_error("The duplicate choice was not saved. Review it and try again.");}accepted=true;
   if(observer)observer("removal-before-install");lock.lock();decision.install(manager,candidate);auto permit=decision.retirementPermit(manager);lock.unlock();if(observer)observer("removal-installed");
   if(work->isCancelled())throw Cancelled();auto retired=retireDuplicateFiles(manager,permit,observer);if(!retired.complete()){result.warning="The duplicate choice was saved. Some temporary files are still in use; their cleanup remains pending.";promise->set_value(std::move(result));return;}
   if(work->isCancelled())throw Cancelled();acknowledgeDuplicateRetirement(manager,std::move(retired),observer);pruneStagedPostBodies(manager);result.presentationReady=true;promise->set_value(std::move(result));
  }catch(const std::exception& e){if(accepted){result.warning="The duplicate choice was saved. Its remaining cleanup or presentation is pending: "+std::string(e.what());promise->set_value(std::move(result));}else promise->set_exception(std::current_exception());}
  catch(...){if(accepted){result.warning="The duplicate choice was saved; its remaining work is pending.";promise->set_value(std::move(result));}else promise->set_exception(std::current_exception());}
 });auto result=future.get();work->join();manager.releaseModelWork(work);return result;}
 catch(...){work->cancel();work->join();manager.releaseModelWork(work);throw;}
}
}
