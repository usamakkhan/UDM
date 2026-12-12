#pragma once
#include "CatalogFormat.hpp"
namespace udm {
// Borrowed validation for an already accepted removal. Caller owns the model
// lock; live jobs, rather than state.Downloads, are the authoritative row set.
// No protected request, job tree or unrelated catalog payload is copied.
struct NativeAcknowledgementBinding {
 enum class Phase {Pending,Acknowledged};
 static void jobShape(const Job& job){
  if(!job.data.is_object()&&!job.data.is_null())throw std::runtime_error("Invalid live download layout.");
  if(job.video)jobShape(*job.video);if(job.audio)jobShape(*job.audio);
 }
 static Phase validate(const Manager& manager,const Json& before,const Json& after){
  const auto& catalog=manager.state;
  if(requiredCatalogFormat(catalog)<CatalogFormat::RemovalTransactions||!catalog.contains("Settings")||!catalog.at("Settings").is_object()||!catalog.contains("Queues")||!catalog.at("Queues").is_array())throw std::runtime_error("Invalid acknowledgement catalog format.");
  const auto candidate=nativeDuplicateString(before,"Candidate");if(!candidate)throw std::runtime_error("Missing acknowledgement identity.");
  bool uncertain=false;
  for(const auto& job:manager.jobs){if(!job)throw std::runtime_error("Missing live download.");jobShape(*job);auto id=nativeDuplicateString(job->data,"Id");if(!id)uncertain=true;else if(*id==*candidate)throw std::runtime_error("The retired download is live again.");}
  auto ledger=catalog.find("DuplicateDecisions");if(ledger==catalog.end()||!ledger->is_object()||!ledger->contains(*candidate))throw std::runtime_error("The acknowledged removal outcome is missing.");
  const auto& current=ledger->at(*candidate);if(current==before)return Phase::Pending;if(current!=after)throw std::runtime_error("The removal changed before acknowledgement.");
  // Match snapshot pruning: an acknowledged decision survives only through a
  // historical receipt/presentation, or a reference inventory we cannot prove.
  auto captures=catalog.find("BrowserCaptures");if(captures!=catalog.end()){
   if(!captures->is_object())uncertain=true;else for(const auto& row:*captures){
    if(!row.is_object()){uncertain=true;continue;}auto id=nativeDuplicateString(row,"id");if(row.contains("id")&&!id)uncertain=true;else if(id&&*id==*candidate)return Phase::Acknowledged;
    auto presentation=row.find("presentation");if(presentation!=row.end()){
     if(!presentation->is_object()||!presentation->contains("id")){uncertain=true;continue;}auto target=nativeDuplicateString(*presentation,"id");if(!target)uncertain=true;else if(*target==*candidate)return Phase::Acknowledged;
    }
   }
  }
  if(uncertain)return Phase::Acknowledged;throw std::runtime_error("The acknowledged removal outcome is unreferenced.");
 }
};
}
