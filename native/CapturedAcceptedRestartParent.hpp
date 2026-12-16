#pragma once
#include "ReopenedRestartAcceptance.hpp"
#include <thread>
namespace udm {
// A real admitted parent plus its native live BEFORE. No old creator,
// containing acknowledgement, adoption or retirement permission is synthesized.
class CapturedAcceptedRestartParent {
 std::shared_ptr<const ReopenedRestartAcceptance> parent;
 const Manager* owner;const JobPtr producer;const fs::path root;
 const std::thread::id thread;
 const std::weak_ptr<const void> lifetime;
 const RecoveryFingerprint saved;
 const std::string beforeDigest;
 struct Node {JobPtr job,video,audio;std::string digest;};
 const std::vector<Node> graph;
 CapturedAcceptedRestartParent(Manager& manager,JobPtr job,std::shared_ptr<const ReopenedRestartAcceptance> facts,RecoveryFingerprint catalog,std::string before,std::vector<Node> nodes)
  :parent(std::move(facts)),owner(&manager),producer(std::move(job)),root(manager.root),thread(std::this_thread::get_id()),lifetime(CatalogAdmissionRegistry::lifetimeOf(manager)),saved(std::move(catalog)),beforeDigest(std::move(before)),graph(std::move(nodes)){}
 void context(Manager& manager)const{
  auto held=lifetime.lock();if(!held||owner!=&manager||thread!=std::this_thread::get_id()||CatalogAdmissionRegistry::lifetimeOf(manager).lock()!=held||manager.root!=root||!parent->isPinned()||std::count(manager.jobs.begin(),manager.jobs.end(),producer)!=1)throw std::runtime_error("The accepted parent lost its original native producer context.");
  auto actual=RecoveryJournal::snapshot(root/L"state.json");if(!actual->fingerprint().same(saved))throw std::runtime_error("The saved parent catalog changed during capture.");
 }
public:
 CapturedAcceptedRestartParent(const CapturedAcceptedRestartParent&)=delete;
 static std::shared_ptr<const CapturedAcceptedRestartParent> capture(Manager& manager,const JobPtr& producer,const std::function<void(const char*)>& observe={}){
  Lock model(manager.mutex);if(!producer||std::count(manager.jobs.begin(),manager.jobs.end(),producer)!=1)throw std::runtime_error("A parent capture needs the actual selected producer.");
  const auto attempt=str(producer->data,"RestartAttempt");if(!RecoveryFingerprint::hex(attempt,32))throw std::runtime_error("The native producer has no accepted parent identity.");
  auto saved=RecoveryJournal::snapshot(manager.root/L"state.json");const auto document=parseCatalogDocument(saved->text());
  const Json* row=nullptr;for(const auto& candidate:document.at("Downloads"))if(str(candidate,"Id")==producer->id()){if(row)throw std::runtime_error("Ambiguous saved parent producer.");row=&candidate;}
  const auto parts=manager.root/L"parts"/wide(attempt);const auto sameParts=[&](const Json& value){return windowsPath::equal(windowsPath::key(fs::path(wide(str(value,"PartsFolder")))),windowsPath::key(parts));};
  if(!row||str(*row,"RestartAttempt")!=attempt||!sameParts(*row)||!sameParts(producer->data))throw std::runtime_error("The saved and live producer do not name the same parent generation.");
  auto reopened=ReopenedRestartAcceptance::open(manager,attempt);if(str(reopened->descriptor().json(),"Job")!=producer->id())throw std::runtime_error("The actual accepted parent belongs to another producer.");
  std::vector<Node> nodes;std::vector<JobPtr> pending{producer};std::set<const Job*> seen;
  while(!pending.empty()){auto job=pending.back();pending.pop_back();if(!job||!seen.insert(job.get()).second||nodes.size()>=4096)throw std::runtime_error("Unsupported or cyclic native parent graph.");nodes.push_back({job,job->video,job->audio,RecoveryFingerprint::digestBytes(job->data.dump())});if(job->video)pending.push_back(job->video);if(job->audio)pending.push_back(job->audio);}
  auto result=std::shared_ptr<const CapturedAcceptedRestartParent>(new CapturedAcceptedRestartParent(manager,producer,std::move(reopened),saved->fingerprint(),RecoveryFingerprint::digestBytes(producer->data.dump()),std::move(nodes)));
  result->validateBefore(manager);if(observe)observe("accepted-parent-before-capture");result->validateBefore(manager);return result;
 }
 void validateBefore(Manager& manager)const{
  if(owner!=&manager||thread!=std::this_thread::get_id())throw std::runtime_error("The parent validation needs its original owner thread.");Lock model(manager.mutex);
  context(manager);for(const auto& node:graph)if(node.job->video!=node.video||node.job->audio!=node.audio||RecoveryFingerprint::digestBytes(node.job->data.dump())!=node.digest)throw std::runtime_error("The actual parent BEFORE graph changed.");
 }
 void matchHead(Manager& manager,const CreatedRestartDraft& head)const{
  if(owner!=&manager||thread!=std::this_thread::get_id())throw std::runtime_error("The parent continuation needs its original owner thread.");Lock model(manager.mutex);
  context(manager);const auto& description=parent->descriptor().json();const auto& reference=head.reference();
  if(!head.publicationPinned()||str(reference,"Job")!=producer->id()||str(reference,"Previous")!=str(description,"Attempt")||head.journalPath().parent_path()!=root/L"restarts")throw std::runtime_error("The new original source does not follow this accepted parent.");
  auto original=RecoveryJournal::snapshot(head.journalPath());if(!original->fingerprint().same(RecoveryFingerprint::parse(reference.at("Source"))))throw std::runtime_error("The new parent continuation lost its original source identity.");
  const auto body=parseRestartRecord(original->text());if(RecoveryFingerprint::digestBytes(body.at("Before").dump())!=beforeDigest)throw std::runtime_error("The new source does not bind the captured native BEFORE.");
 }
 const RestartAcceptanceDescriptor& descriptor()const noexcept{return parent->descriptor();}
 size_t sourceCount()const noexcept{return parent->sourceCount();}
};
}
