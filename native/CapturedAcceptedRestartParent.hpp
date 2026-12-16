#pragma once
#include "ReopenedRestartAncestry.hpp"
#include <thread>
namespace udm {
// A real admitted parent plus its native live BEFORE. No old creator,
// containing acknowledgement, adoption or retirement permission is synthesized.
class CapturedAcceptedRestartParent {
 friend class RestartDraftScope;friend class PreparedRestartAcceptance;
 std::shared_ptr<const ReopenedRestartAcceptance> parent;
 mutable std::unique_ptr<RecoveryJournal> catalogPin;
 const Manager* owner;const JobPtr producer;const fs::path root;
 const std::thread::id thread;
 const std::weak_ptr<const void> lifetime;
 const RecoveryFingerprint saved;
 const std::string beforeDigest;
 struct Node {JobPtr job,video,audio;std::string digest;};
 const std::vector<Node> graph;
 CapturedAcceptedRestartParent(Manager& manager,JobPtr job,std::shared_ptr<const ReopenedRestartAcceptance> facts,std::unique_ptr<RecoveryJournal> catalog,RecoveryFingerprint fingerprint,std::string before,std::vector<Node> nodes)
  :parent(std::move(facts)),catalogPin(std::move(catalog)),owner(&manager),producer(std::move(job)),root(manager.root),thread(std::this_thread::get_id()),lifetime(CatalogAdmissionRegistry::lifetimeOf(manager)),saved(std::move(fingerprint)),beforeDigest(std::move(before)),graph(std::move(nodes)){}
 void context(Manager& manager)const{
  auto held=lifetime.lock();if(!held||owner!=&manager||thread!=std::this_thread::get_id()||CatalogAdmissionRegistry::lifetimeOf(manager).lock()!=held||manager.root!=root||!parent->isPinned()||std::count(manager.jobs.begin(),manager.jobs.end(),producer)!=1)throw std::runtime_error("The accepted parent lost its original native producer context.");
  for(const auto& job:manager.jobs)if(!job||(job!=producer&&job->id()==producer->id()))throw std::runtime_error("The native parent producer identity became ambiguous.");
  if(!catalogPin||!catalogPin->isOpen()||catalogPin->hasText()||!catalogPin->fingerprint().same(saved)||!catalogPin->snapshotStillNamed(root/L"state.json"))throw std::runtime_error("The saved parent catalog changed during capture.");
 }
 void validatePending(Manager& manager)const{if(owner!=&manager||thread!=std::this_thread::get_id())throw std::runtime_error("The parent continuation needs its original owner thread.");context(manager);}
 void validateRetained(Manager& manager)const{
  auto held=lifetime.lock();if(!held||owner!=&manager||manager.root!=root||CatalogAdmissionRegistry::lifetimeOf(manager).lock()!=held||!isPinned())throw std::runtime_error("The retained accepted parent lost its owning native root.");
  ReopenedRestartAcceptance::validatePublication(manager,*parent);
 }
 void requireNamespace(const fs::path& folder,HANDLE directory)const{if(folder!=root||!isPinned()||!ReopenedRestartAcceptance::sameDirectory(directory,parent->acceptanceDirectory.h))throw std::runtime_error("The captured accepted parent belongs to another acceptance namespace.");}
 void releaseBeforeCatalog()const noexcept{catalogPin.reset();}
 void matchBoundOperation(Manager& manager,const CreatedRestartDraft& head,const Json& original)const{
  validatePending(manager);const auto& reference=head.reference();
  if(!head.publicationPinned()||str(reference,"Job")!=producer->id()||str(reference,"Previous")!=str(parent->descriptor().json(),"Attempt")||head.journalPath().parent_path()!=root/L"restarts"||!original.contains("Before")||RecoveryFingerprint::digestBytes(original.at("Before").dump())!=beforeDigest)throw std::runtime_error("The original source does not bind this captured accepted parent BEFORE.");
 }
public:
 CapturedAcceptedRestartParent(const CapturedAcceptedRestartParent&)=delete;
 static std::shared_ptr<const CapturedAcceptedRestartParent> capture(Manager& manager,const JobPtr& producer,const std::function<void(const char*)>& observe={}){
  Lock model(manager.mutex);if(!producer||std::count(manager.jobs.begin(),manager.jobs.end(),producer)!=1)throw std::runtime_error("A parent capture needs the actual selected producer.");
  const auto attempt=str(producer->data,"RestartAttempt");if(!RecoveryFingerprint::hex(attempt,32))throw std::runtime_error("The native producer has no accepted parent identity.");
  auto saved=RecoveryJournal::snapshot(manager.root/L"state.json");const auto document=parseCatalogDocument(saved->text());
  const Json* row=nullptr;for(const auto& candidate:document.at("Downloads"))if(str(candidate,"Id")==producer->id()){if(row)throw std::runtime_error("Ambiguous saved parent producer.");row=&candidate;}
  const auto parts=row?fs::path(wide(str(*row,"PartsFolder"))):fs::path{};const auto liveParts=fs::path(wide(str(producer->data,"PartsFolder")));
  if(!row||str(*row,"RestartAttempt")!=attempt||!parts.is_absolute()||parts.filename()!=wide(attempt)||!liveParts.is_absolute()||!windowsPath::equal(windowsPath::key(liveParts),windowsPath::key(parts)))throw std::runtime_error("The saved and live producer do not name the same parent generation.");
  auto reopened=ReopenedRestartAncestry::openCaptured(manager,attempt,*saved,document);if(str(reopened->descriptor().json(),"Job")!=producer->id())throw std::runtime_error("The actual accepted parent belongs to another producer.");
  std::vector<Node> nodes;std::vector<JobPtr> pending{producer};std::set<const Job*> seen;size_t bytes=0;
  while(!pending.empty()){auto job=pending.back();pending.pop_back();if(!job||!seen.insert(job.get()).second||nodes.size()>=256)throw std::runtime_error("Unsupported or cyclic native parent graph.");auto raw=job->data.dump();if(raw.size()>static_cast<size_t>(RecoveryFingerprint::maximumBytes)-bytes)throw std::runtime_error("The native parent graph exceeds its memory bound.");bytes+=raw.size();nodes.push_back({job,job->video,job->audio,RecoveryFingerprint::digestBytes(raw)});if(job->video)pending.push_back(job->video);if(job->audio)pending.push_back(job->audio);}
  const auto fingerprint=saved->fingerprint();saved->discardSnapshotText();
  auto result=std::shared_ptr<const CapturedAcceptedRestartParent>(new CapturedAcceptedRestartParent(manager,producer,std::move(reopened),std::move(saved),fingerprint,RecoveryFingerprint::digestBytes(producer->data.dump()),std::move(nodes)));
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
 bool isPinned()const noexcept{return parent&&parent->isPinned()&&!lifetime.expired();}
};
}
