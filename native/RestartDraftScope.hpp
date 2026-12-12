#pragma once
#include "CreatedRestartDraft.hpp"
#include "ControlCatalogSave.hpp"
namespace udm {
// Synchronous enclosing model owner only. No durable decision, detached work
// lifetime or destructive recovery permission can be reconstructed from it.
class RestartDraftScope {
 Manager& manager;RestartDraftScope* previous;inline static thread_local RestartDraftScope* current=nullptr;
 std::vector<std::unique_ptr<CreatedRestartDraft>> sources;std::set<std::string> removed;Json heads=Json::array();bool closed=false,prepared=false;
public:
 explicit RestartDraftScope(Manager& owner):manager(owner),previous(current){current=this;}
 RestartDraftScope(const RestartDraftScope&)=delete;RestartDraftScope& operator=(const RestartDraftScope&)=delete;
 ~RestartDraftScope(){current=previous;}
 static bool retain(Manager& owner,std::unique_ptr<CreatedRestartDraft>&& source,const std::string& removedCandidate={}){
  auto* scope=current;while(scope&& &scope->manager!=&owner)scope=scope->previous;if(!scope||scope->closed)return false;
  if(scope->prepared||!source||!source->publicationPinned())throw std::runtime_error("The enclosing restart owner is not accepting a new guarded source.");const auto attempt=str(source->reference(),"Attempt");
  if(!windowsPath::equal(windowsPath::key(source->journalPath()),windowsPath::key(owner.root/L"restarts"/(wide(attempt)+L".json"))))throw std::runtime_error("The guarded restart belongs to another catalog root.");
  for(const auto& original:scope->sources)if(str(original->reference(),"Attempt")==attempt)throw std::runtime_error("The enclosing restart repeats a source identity.");
  if(!removedCandidate.empty()&&(!RecoveryFingerprint::hex(lower(removedCandidate),32)||removedCandidate==str(source->reference(),"Job")))throw std::runtime_error("Invalid removed restart candidate.");
  // Allocate before transferring the native owner. A failed enrollment leaves
  // the caller able to roll back its own original record.
  if(scope->sources.size()==scope->sources.capacity())scope->sources.reserve(std::max<size_t>(4,scope->sources.size()*2));if(!removedCandidate.empty())scope->removed.insert(removedCandidate);scope->sources.push_back(std::move(source));return true;
 }
 bool empty()const noexcept{return sources.empty();}
 bool active()const noexcept{return !closed;}
 size_t size()const noexcept{return sources.size();}
 const Json& preparedHeads()const noexcept{return heads;}
 const std::set<std::string>& removedCandidates()const noexcept{return removed;}
 bool ownedBy(const Manager& owner)const noexcept{return &manager==&owner;}
 void prepare(){
  if(closed)throw std::runtime_error("The enclosing restart scope already finished.");if(prepared)return;
  std::map<std::string,const CreatedRestartDraft*> attempts;std::map<std::string,size_t> counts;
  for(const auto& source:sources){if(!source->publicationPinned())throw std::runtime_error("An enclosing restart source lost its publication guard.");attempts.emplace(str(source->reference(),"Attempt"),source.get());++counts[str(source->reference(),"Job")];}
  Json next=Json::array();std::set<std::string> visited;
  for(const auto& group:counts){JobPtr live;for(const auto& job:manager.jobs)if(job->id()==group.first){if(live)throw std::runtime_error("The enclosing restart has ambiguous live rows.");live=job;}if(!live)throw std::runtime_error("The enclosing restart row was removed.");
   auto found=attempts.find(str(live->data,"RestartAttempt"));if(found==attempts.end()||str(found->second->reference(),"Job")!=group.first)throw std::runtime_error("The enclosing restart head changed before saving.");const auto row=live->snapshot();const auto digest=found->second->continuationDigest(row);const auto* head=found->second;size_t seen=0;
   for(;;){const auto* source=found->second;if(str(source->reference(),"Job")!=group.first||!visited.insert(found->first).second)throw std::runtime_error("The enclosing restart ancestry is cyclic or cross-job.");++seen;auto parent=attempts.find(lower(str(source->reference(),"Previous")));if(parent==attempts.end())break;if(!source->follows(*parent->second))throw std::runtime_error("The enclosing restart parts ancestry changed.");found=parent;}
   if(seen!=group.second)throw std::runtime_error("The enclosing restart contains an unselected source branch.");next.push_back({{"Job",group.first},{"Attempt",str(head->reference(),"Attempt")},{"GenerationSha256",digest}});
  }
  heads=std::move(next);prepared=true;
 }
 // Call after actual acceptance, or after restoring rejected model state.
 // Canonical recovery retains its existing authority; this never deletes a
 // scoped record merely because a C++ owner is unwinding.
 void release()noexcept{closed=true;sources.clear();}
};
inline void saveEnclosingRestartCatalog(Manager& manager,RestartDraftScope& scope,const std::vector<PublicationCatalogProof::ControlRow>& rows,const std::string& queue={},const std::vector<PublicationCatalogProof::ReceiptRow>& receipts={},const PublicationCatalogProof::SettingsRow* settings=nullptr){
 std::vector<std::string> roots;roots.reserve(rows.size());for(const auto& row:rows)if(row.inCatalog&&row.exact)roots.push_back(str(row.after,"Id"));
 if(!scope.ownedBy(manager)||!scope.active())throw std::runtime_error("The enclosing restart owner belongs to another or completed catalog operation.");if(scope.empty()){saveControlCatalog(manager,rows,queue,nullptr,receipts,settings,{},{},{},roots);scope.release();return;}scope.prepare();
 for(const auto& head:scope.preparedHeads()){const auto found=std::find_if(rows.begin(),rows.end(),[&](const auto& row){return row.inCatalog&&row.exact&&str(row.after,"Id")==str(head,"Job");});if(found==rows.end()||RecoveryFingerprint::digestBytes(found->after.dump())!=str(head,"GenerationSha256"))throw std::runtime_error("The enclosing publication omitted or changed a guarded restart generation.");}
 std::vector<Json> identities;identities.reserve(scope.removedCandidates().size());auto controls=rows;controls.reserve(controls.size()+scope.removedCandidates().size());
 for(const auto& id:scope.removedCandidates()){auto found=std::find_if(controls.begin(),controls.end(),[&](const auto& row){return str(row.after,"Id")==id;});if(found!=controls.end()){if(found->inCatalog)throw std::runtime_error("A removed restart candidate remains in the enclosing publication.");continue;}identities.push_back(Json{{"Id",id}});controls.push_back({identities.back(),identities.back(),false,true});}
 saveControlCatalog(manager,controls,queue,nullptr,receipts,settings,{},{},{},roots);scope.release();
}
}
