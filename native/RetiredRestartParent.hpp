#pragma once
#include "RestartSourceRetirement.hpp"
namespace udm {
class PreparedRestartAcceptance;
// A native capture of the saved BEFORE row plus independently retired ancestry.
// It is neither an old source creator nor current-generation adoption authority.
class RetiredRestartParent {
 friend class PreparedRestartAcceptance;
 std::shared_ptr<const RestartSourceRetirement> facts;
 const JobPtr producer;
 const fs::path root;
 const std::string beforeDigest;
 const RecoveryFingerprint beforeCatalog;
 RetiredRestartParent(std::shared_ptr<const RestartSourceRetirement> parent,JobPtr job,fs::path folder,std::string digest,RecoveryFingerprint saved):facts(std::move(parent)),producer(std::move(job)),root(std::move(folder)),beforeDigest(std::move(digest)),beforeCatalog(std::move(saved)){}
 void validate(Manager& manager)const{if(manager.root!=root||!isPinned()||std::count(manager.jobs.begin(),manager.jobs.end(),producer)!=1||producer->id()!=str(descriptor().json(),"Job"))throw std::runtime_error("The retired-parent producer or root changed.");facts->validateParentFacts(manager);}
 void requireNamespace(const fs::path& folder,HANDLE directory)const{facts->requireParentNamespace(folder,directory);}
 void matchHead(const CreatedRestartDraft& head,const std::function<void()>& checkpoint)const{const auto& reference=head.reference();if(!head.publicationPinned()||str(reference,"Job")!=str(descriptor().json(),"Job")||str(reference,"Previous")!=str(descriptor().json(),"Attempt")||head.journalPath().parent_path()!=root/L"restarts")throw std::runtime_error("The new native source does not follow this retired parent.");auto source=RecoveryJournal::snapshot(head.journalPath());if(!source->fingerprint(checkpoint).same(RecoveryFingerprint::parse(reference.at("Source"))))throw std::runtime_error("The new source lost its original identity.");auto draft=parseRestartRecord(source->text());if(RecoveryFingerprint::digestBytes(draft.at("Before").dump(),checkpoint)!=beforeDigest)throw std::runtime_error("The new source BEFORE row is not the actually saved captured generation.");}
public:
 RetiredRestartParent(const RetiredRestartParent&)=delete;
 static std::shared_ptr<const RetiredRestartParent> capture(Manager& manager,const std::string& attempt,const std::function<void()>& checkpoint={},const std::function<void(const char*)>& observe={}){
  Lock model(manager.mutex);if(checkpoint)checkpoint();auto owner=RestartSourceRetirement::prepare(manager,attempt,checkpoint);if(!owner->retiredParentPinned())throw std::runtime_error("Parent capture requires every source's durable completed disposition.");owner->validateParentFacts(manager);auto lifetime=PublicationOwnership::discovery(manager);auto saved=RecoveryJournal::snapshot(manager.root/L"state.json");const auto state=parseCatalogDocument(saved->text());auto physical=CatalogRootOrigin::inspect(manager.root,state);if(!physical||physical->catalogFormat()!=CatalogFormat::RetiredRestart)throw std::runtime_error("Retired-parent capture needs its fresh format-seven root.");const auto job=str(owner->cohort->descriptor().json(),"Job");JobPtr selected;for(const auto& candidate:manager.jobs)if(candidate&&candidate->id()==job){if(selected)throw std::runtime_error("Ambiguous retired-parent producer.");selected=candidate;}if(!selected||str(selected->data,"RestartAttempt")!=attempt)throw std::runtime_error("The current producer does not belong to the selected parent generation.");const Json* row=nullptr;for(const auto& item:state.at("Downloads"))if(str(item,"Id")==job){if(row)throw std::runtime_error("Ambiguous saved BEFORE generation.");row=&item;}if(!row||row->dump()!=selected->snapshot().dump())throw std::runtime_error("Save the exact current producer before capturing a retired parent.");const auto digest=RecoveryFingerprint::digestBytes(row->dump(),checkpoint);const auto fingerprint=saved->fingerprint(checkpoint);const auto live=RestartLiveProtection::capture(manager.root,manager.jobs);if(!live.valid())throw std::runtime_error("Uninspectable captured producer scope.");if(observe)observe("retired-parent-before-capture");if(checkpoint)checkpoint();if(!lifetime.isolatedDiscovery()||!live.matches(manager.root,manager.jobs)||selected->snapshot().dump()!=row->dump())throw std::runtime_error("The actual BEFORE scope changed during parent capture.");auto current=RecoveryJournal::snapshot(manager.root/L"state.json");if(!current->fingerprint(checkpoint).same(fingerprint))throw std::runtime_error("The actual saved BEFORE catalog changed during capture.");saved->discardSnapshotText();return std::shared_ptr<const RetiredRestartParent>(new RetiredRestartParent(std::move(owner),std::move(selected),manager.root,digest,fingerprint));
 }
 bool isPinned()const noexcept{return facts&&facts->retiredParentPinned()&&producer;}
 const RestartAcceptanceDescriptor& descriptor()const noexcept{return facts->cohort->descriptor();}
 size_t sourceCount()const noexcept{return facts->cohort->sourceCount();}
};
}
