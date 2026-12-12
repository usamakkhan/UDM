#pragma once
#include "DuplicateRetirement.hpp"
namespace udm {
// The caller keeps Manager alive and holds no outer model lock. Once a save
// publishes, settle its exact accepted delta even if shutdown requests cancel.
inline void acknowledgeDuplicateRetirement(Manager& manager,DuplicateRetirementResult result,const std::function<void(const char*)>& observer={}){
 auto work=std::make_shared<ManagedModelWork>([&manager]{manager.mutex.wakeWaiters();});auto promise=std::make_shared<std::promise<void>>();auto future=promise->get_future();manager.retainModelWork(work);
 try{work->start([&manager,result=std::move(result),observer,work,promise]{try{
   auto lease=DuplicateChoicePersistence::acknowledgement(manager,result,[w=work.get()]{return w->isCancelled();},observer);
   if(observer)observer("acknowledgement-prepared");if(work->isCancelled())throw Cancelled();
   std::exception_ptr error;try{manager.save();}catch(...){error=std::current_exception();}
   if(!lease.resolve()){if(error)std::rethrow_exception(error);throw std::runtime_error("Native acknowledgement was not published.");}
   if(observer)observer("acknowledgement-before-install");lease.installAcknowledgement(manager,observer);if(observer)observer("acknowledgement-installed");promise->set_value();
  }catch(...){promise->set_exception(std::current_exception());}});future.get();work->join();manager.releaseModelWork(work);
 }catch(...){work->cancel();work->join();manager.releaseModelWork(work);throw;}
}
}
