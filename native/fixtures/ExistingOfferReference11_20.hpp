// Qualified 11.20 presentOffer body, with member access redirected and a gap callback at resume entry.
namespace udm {struct CatalogCheckpointTestAccess {
 static void observe(Manager& manager,std::function<void(const char*)> callback){Lock lock(manager.mutex);manager.catalogCheckpoint=std::move(callback);}
 static OfferPresentation legacyPresent(Manager& manager,JobPtr job,const std::function<void()>& gap){
 auto& mutex=manager.mutex;auto& jobs=manager.jobs;auto& existingOffers=manager.existingOffers;auto isActive=[&](const JobPtr& value){return manager.isActive(value);};auto resume=[&](const JobPtr& value){gap();manager.resume(value);};
 std::unique_lock<ModelMutex> lock(mutex);if(!job||std::find(jobs.begin(),jobs.end(),job)==jobs.end())throw std::runtime_error("This download was removed.");
 if(!str(job->data,"DuplicateOf").empty())throw std::runtime_error("Choose how to handle this duplicate first.");
 if(str(job->data,"Status")=="Complete"){existingOffers.erase(job->id());return OfferPresentation::Complete;}
 if(existingOffers.count(job->id())&&!isActive(job)&&str(job->data,"Status")!="Queued"){lock.unlock();resume(job);lock.lock();if(std::find(jobs.begin(),jobs.end(),job)==jobs.end())throw std::runtime_error("This download was removed.");if(str(job->data,"Status")=="Complete"){existingOffers.erase(job->id());return OfferPresentation::Complete;}}
 existingOffers.erase(job->id());
 return isActive(job)||str(job->data,"Status")=="Queued"?OfferPresentation::Progress:OfferPresentation::Information;
}
};}
