#pragma once
#include "CreatedRestartDraft.hpp"
#include "ControlCatalogSave.hpp"
#include <thread>
#include "EnclosingRestartCatalogImage.hpp"
#include "CapturedAcceptedRestartParent.hpp"
namespace udm {
// Synchronous enclosing model owner only. No durable decision, detached work
// lifetime or destructive recovery permission can be reconstructed from it.
class RestartDraftScope {
 friend class EnclosingRestartCatalogObservation;friend class EnclosingRestartPublication;
public:
 // In-process native producer observation only. This is not a saved BEFORE,
 // catalog acknowledgement, adoption capability or retirement permission.
 class Before {
  friend class RestartDraftScope;
  friend class EnclosingRestartCatalogObservation;
  struct Node {JobPtr job,video,audio;std::string digest;};
  RestartDraftScope* frame;Manager* owner;fs::path root;std::thread::id thread;
  std::weak_ptr<const void> frameLifetime,managerLifetime;JobPtr producer;
  std::vector<Node> graph;std::string dataDigest,sourceDigest;const CreatedRestartDraft* source=nullptr;
  std::shared_ptr<const CapturedAcceptedRestartParent> acceptedParent;
  Before(RestartDraftScope& scope,JobPtr job):frame(&scope),owner(&scope.manager),root(scope.manager.root),thread(std::this_thread::get_id()),frameLifetime(scope.frameLifetime),managerLifetime(CatalogAdmissionRegistry::lifetimeOf(scope.manager)),producer(std::move(job)){}
 public:
  Before(const Before&)=delete;Before& operator=(const Before&)=delete;
  Before(Before&&)=delete;Before& operator=(Before&&)=delete;
 };
private:
 std::shared_ptr<const void> frameLifetime;
 std::vector<std::unique_ptr<Before>> befores;
 std::weak_ptr<const EnclosingRestartCatalogImage> image;
 static RestartDraftScope* enclosing(Manager& owner){auto* scope=current;while(scope&& &scope->manager!=&owner)scope=scope->previous;return scope;}
 static std::string dataDigest(const Json& data){return RecoveryFingerprint::digestBytes(data.dump());}
 static void validateProducer(Manager& owner,const Before& before){
  const auto frame=before.frameLifetime.lock(),manager=before.managerLifetime.lock();
  if(!frame||!manager||before.owner!=&owner||before.thread!=std::this_thread::get_id()||enclosing(owner)!=before.frame||CatalogAdmissionRegistry::lifetimeOf(owner).lock()!=manager)
   throw std::runtime_error("The native restart BEFORE lost its enclosing lifetime.");
  if(before.frame->closed||before.root!=owner.root||before.frame->frameLifetime!=frame||!CatalogAdmissionRegistry::immutableRestartOf(owner))throw std::runtime_error("The native restart BEFORE changed its admitted scope.");
  size_t count=0;for(const auto& job:owner.jobs){if(!job)throw std::runtime_error("The restart producer catalog contains a null row.");if(job==before.producer)++count;else if(job->id()==before.producer->id())throw std::runtime_error("The restart producer identity is ambiguous.");}
  if(count!=1)throw std::runtime_error("The native restart producer was removed or replaced.");
 }
 static std::vector<Before::Node> captureGraph(const JobPtr& producer){
  std::vector<Before::Node> graph;std::vector<JobPtr> pending{producer};std::set<const Job*> seen;size_t bytes=0;
  while(!pending.empty()){
   auto job=pending.back();pending.pop_back();if(!job||!seen.insert(job.get()).second||seen.size()>256)throw std::runtime_error("The native restart graph is null, aliased, cyclic or oversized.");
   auto raw=job->data.dump();if(raw.size()>static_cast<size_t>(RecoveryFingerprint::maximumBytes)-bytes)throw std::runtime_error("The native restart graph exceeds its memory bound.");bytes+=raw.size();
   graph.push_back({job,job->video,job->audio,RecoveryFingerprint::digestBytes(raw)});
   if(job->video)pending.push_back(job->video);if(job->audio)pending.push_back(job->audio);
  }return graph;
 }
 static std::string rootInputsDigest(const Json& state){Json metadata=Json::object();for(auto field=state.begin();field!=state.end();++field)if(field.key()!="Downloads")metadata[field.key()]=field.value();return dataDigest(metadata);}
 static void validateGraph(const std::vector<Before::Node>& graph){for(const auto& node:graph)if(node.job->video!=node.video||node.job->audio!=node.audio||dataDigest(node.job->data)!=node.digest)throw std::runtime_error("The native restart graph changed before catalog publication.");}
 static void validateBefore(Manager& owner,const Before& before){
  validateProducer(owner,before);
  for(const auto& node:before.graph)if(node.job->video!=node.video||node.job->audio!=node.audio||dataDigest(node.job->data)!=node.digest)throw std::runtime_error("The native restart BEFORE changed before source binding.");
  if(before.acceptedParent)before.acceptedParent->validatePending(owner);
 }
 static void validateSource(Manager& owner,const Before& before,const CreatedRestartDraft& source){
  validateProducer(owner,before);
  if(before.source!=&source||!source.publicationPinned()||str(source.reference(),"Job")!=before.producer->id()||dataDigest(source.reference())!=before.sourceDigest)throw std::runtime_error("The native restart BEFORE belongs to a different original source.");
  if(before.acceptedParent)before.acceptedParent->validatePending(owner);
 }
 Manager& manager;RestartDraftScope* previous;inline static thread_local RestartDraftScope* current=nullptr;
 std::vector<std::shared_ptr<const CreatedRestartDraft>> sources;std::set<std::string> removed;Json heads=Json::array();bool closed=false,prepared=false;
public:
 explicit RestartDraftScope(Manager& owner):manager(owner),previous(current){current=this;}
 RestartDraftScope(const RestartDraftScope&)=delete;RestartDraftScope& operator=(const RestartDraftScope&)=delete;
 ~RestartDraftScope(){frameLifetime.reset();current=previous;}
 static std::unique_ptr<Before> captureBefore(Manager& owner,const JobPtr& producer,const std::function<void(const char*)>& observer={}){
  if(!CatalogAdmissionRegistry::immutableRestartOf(owner))return {};
  auto* scope=enclosing(owner);if(!scope)return {};
  if(scope->closed||scope->prepared||!producer)throw std::runtime_error("The enclosing restart owner is not capturing another BEFORE.");
  if(!scope->frameLifetime)scope->frameLifetime=std::make_shared<int>(0);
  auto result=std::unique_ptr<Before>(new Before(*scope,producer));
  result->graph=captureGraph(producer);result->dataDigest=result->graph.front().digest;
  const auto parent=str(producer->data,"RestartAttempt");if(!parent.empty()&&std::none_of(scope->sources.begin(),scope->sources.end(),[&](const auto& source){return str(source->reference(),"Attempt")==parent;}))result->acceptedParent=CapturedAcceptedRestartParent::capture(owner,producer,observer);
  validateBefore(owner,*result);if(observer)observer("restart-before-captured");validateBefore(owner,*result);return result;
 }
 static void bindBefore(Manager& owner,Before& before,const CreatedRestartDraft& source,const Json& operation){
  validateBefore(owner,before);
  if(before.frame->prepared||!source.publicationPinned()||str(source.reference(),"Job")!=before.producer->id()||!operation.contains("Before")||dataDigest(operation.at("Before"))!=before.dataDigest)throw std::runtime_error("The source does not bind this native restart BEFORE.");
  const auto attempt=str(source.reference(),"Attempt");
  if(!windowsPath::equal(windowsPath::key(source.journalPath()),windowsPath::key(owner.root/L"restarts"/(wide(attempt)+L".json"))))throw std::runtime_error("The native restart BEFORE source belongs to another root.");
  const auto raw=operation.dump();const auto fingerprint=RecoveryFingerprint::parse(source.reference().at("Source"));
  if(num(fingerprint.json(),"Bytes")!=static_cast<i64>(raw.size())||str(fingerprint.json(),"Sha256")!=RecoveryFingerprint::digestBytes(raw))throw std::runtime_error("The supplied restart body is not the original source bytes.");
  if(before.acceptedParent)before.acceptedParent->matchBoundOperation(owner,source,operation);
  auto digest=dataDigest(source.reference());if(before.source&&(before.source!=&source||before.sourceDigest!=digest))throw std::runtime_error("The native restart BEFORE was already bound to another creator.");
  before.sourceDigest=std::move(digest);before.source=&source;
 }
 static bool retain(Manager& owner,std::unique_ptr<CreatedRestartDraft>&& source,const std::string& removedCandidate={},std::unique_ptr<Before>&& before={}){
  auto* scope=enclosing(owner);if(!scope||scope->closed)return false;
  if(scope->prepared||!source||!source->publicationPinned())throw std::runtime_error("The enclosing restart owner is not accepting a new guarded source.");const auto attempt=str(source->reference(),"Attempt");
  if(!windowsPath::equal(windowsPath::key(source->journalPath()),windowsPath::key(owner.root/L"restarts"/(wide(attempt)+L".json"))))throw std::runtime_error("The guarded restart belongs to another catalog root.");
  for(const auto& original:scope->sources)if(str(original->reference(),"Attempt")==attempt)throw std::runtime_error("The enclosing restart repeats a source identity.");
  if(!removedCandidate.empty()&&(!RecoveryFingerprint::hex(lower(removedCandidate),32)||removedCandidate==str(source->reference(),"Job")))throw std::runtime_error("Invalid removed restart candidate.");
  const bool immutable=CatalogAdmissionRegistry::immutableRestartOf(owner);if(immutable){if(!before)throw std::runtime_error("An immutable enclosing restart requires its captured native BEFORE.");validateSource(owner,*before,*source);}else if(before)throw std::runtime_error("A legacy restart cannot enroll immutable BEFORE ownership.");
  // Allocate the shared native control block before transferring any capability.
  auto holder=std::make_shared<std::unique_ptr<CreatedRestartDraft>>();std::shared_ptr<const CreatedRestartDraft> retained(holder,source.get());
  // Allocate before transferring the native owner. A failed enrollment leaves
  // the caller able to roll back its own original record.
  if(scope->sources.size()==scope->sources.capacity())scope->sources.reserve(std::max<size_t>(4,scope->sources.size()*2));if(immutable&&scope->befores.size()==scope->befores.capacity())scope->befores.reserve(std::max<size_t>(4,scope->befores.size()*2));if(!removedCandidate.empty())scope->removed.insert(removedCandidate);*holder=std::move(source);scope->sources.push_back(std::move(retained));if(immutable)scope->befores.push_back(std::move(before));return true;
 }
 bool empty()const noexcept{return sources.empty();}
 bool active()const noexcept{return !closed;}
 size_t size()const noexcept{return sources.size();}
 const Json& preparedHeads()const noexcept{return heads;}
 const std::set<std::string>& removedCandidates()const noexcept{return removed;}
 bool ownedBy(const Manager& owner)const noexcept{return &manager==&owner;}
 void prepare(){
  if(closed)throw std::runtime_error("The enclosing restart scope already finished.");
  const bool immutable=CatalogAdmissionRegistry::immutableRestartOf(manager);if(immutable){if(befores.size()!=sources.size())throw std::runtime_error("Incomplete native restart BEFORE ownership.");for(size_t i=0;i<sources.size();++i)validateSource(manager,*befores[i],*sources[i]);}if(prepared)return;
  std::map<std::string,const CreatedRestartDraft*> attempts;std::map<std::string,size_t> counts;
  for(const auto& source:sources){if(!source->publicationPinned())throw std::runtime_error("An enclosing restart source lost its publication guard.");attempts.emplace(str(source->reference(),"Attempt"),source.get());++counts[str(source->reference(),"Job")];}
  Json next=Json::array();std::set<std::string> visited;
  for(const auto& group:counts){JobPtr live;for(const auto& job:manager.jobs)if(job->id()==group.first){if(live)throw std::runtime_error("The enclosing restart has ambiguous live rows.");live=job;}if(!live)throw std::runtime_error("The enclosing restart row was removed.");
   auto found=attempts.find(str(live->data,"RestartAttempt"));if(found==attempts.end()||str(found->second->reference(),"Job")!=group.first)throw std::runtime_error("The enclosing restart head changed before saving.");if(immutable)(void)captureGraph(live);const auto row=live->snapshot();const auto digest=found->second->continuationDigest(row);const auto* head=found->second;size_t seen=0;
   for(;;){const auto* source=found->second;if(str(source->reference(),"Job")!=group.first||!visited.insert(found->first).second)throw std::runtime_error("The enclosing restart ancestry is cyclic or cross-job.");++seen;auto parent=attempts.find(lower(str(source->reference(),"Previous")));if(parent==attempts.end())break;if(!source->follows(*parent->second))throw std::runtime_error("The enclosing restart parts ancestry changed.");found=parent;}
   if(seen!=group.second)throw std::runtime_error("The enclosing restart contains an unselected source branch.");next.push_back({{"Job",group.first},{"Attempt",str(head->reference(),"Attempt")},{"GenerationSha256",digest}});
  }
  heads=std::move(next);prepared=true;
 }
 std::shared_ptr<const EnclosingRestartCatalogImage> capturedImage()const noexcept{return image.lock();}
 static std::shared_ptr<const EnclosingRestartCatalogImage> capturedFor(Manager& owner){auto* scope=enclosing(owner);return scope?scope->capturedImage():nullptr;}
private:
 friend void saveEnclosingRestartCatalog(Manager&,RestartDraftScope&,const std::vector<PublicationCatalogProof::ControlRow>&,const std::string&,const std::vector<PublicationCatalogProof::ReceiptRow>&,const PublicationCatalogProof::SettingsRow*);
 std::unique_ptr<EnclosingRestartCatalogImage::Capture> guardCatalogImage(bool proposal=false,std::shared_ptr<const EnclosingRestartCatalogImage>* retained=nullptr){
  if(!CatalogAdmissionRegistry::immutableRestartOf(manager)||sources.empty())return {};
  prepare();std::vector<std::vector<Before::Node>> graphs;
  for(const auto& head:heads){auto found=std::find_if(befores.begin(),befores.end(),[&](const auto& before){return before->producer->id()==str(head,"Job");});if(found==befores.end())throw std::runtime_error("The enclosing serializer lost its native head.");graphs.push_back(captureGraph((*found)->producer));}
  const std::weak_ptr<const void> frame=frameLifetime;const auto metadata=rootInputsDigest(manager.state);const auto topology=manager.jobs;
  auto check=[this,frame,metadata,topology,graphs=std::move(graphs)](const Json* serialized){
   if(frame.expired())throw std::runtime_error("The enclosing serializer frame expired.");prepare();if(manager.jobs!=topology||rootInputsDigest(manager.state)!=metadata)throw std::runtime_error("The enclosing catalog routing or root metadata changed before publication.");for(const auto& graph:graphs)validateGraph(graph);
   if(!serialized)return;
   if(!serialized->contains("Downloads")||!serialized->at("Downloads").is_array())throw std::runtime_error("The enclosing serialized catalog has no root rows.");
   for(const auto& head:heads){const Json* selected=nullptr;for(const auto& row:serialized->at("Downloads"))if(str(row,"Id")==str(head,"Job")){if(selected)throw std::runtime_error("The serialized restart root is ambiguous.");selected=&row;}if(!selected||dataDigest(*selected)!=str(head,"GenerationSha256"))throw std::runtime_error("The actual serializer changed an enclosing restart head.");}
   for(const auto& candidate:removed)for(const auto& row:serialized->at("Downloads"))if(str(row,"Id")==candidate)throw std::runtime_error("The actual serializer retained a removed restart candidate.");
  };
  return std::make_unique<EnclosingRestartCatalogImage::Capture>(manager,frame,std::move(check),[this,frame,retained](std::shared_ptr<const EnclosingRestartCatalogImage> value){if(frame.expired())throw std::runtime_error("The enclosing serializer frame expired before image handoff.");image=value;if(retained)*retained=std::move(value);},proposal);
 }
public:
 // Call after actual acceptance, or after restoring rejected model state.
 // Canonical recovery retains its existing authority; this never deletes a
 // scoped record merely because a C++ owner is unwinding.
 void release()noexcept{closed=true;frameLifetime.reset();image.reset();befores.clear();sources.clear();}
};
class EnclosingRestartPublication {
public:
 static void save(Manager&,RestartDraftScope&,const std::vector<PublicationCatalogProof::ControlRow>&,const std::string&,const std::vector<PublicationCatalogProof::ReceiptRow>&,const PublicationCatalogProof::SettingsRow*,const std::vector<std::string>&);
};
inline void saveEnclosingRestartCatalog(Manager& manager,RestartDraftScope& scope,const std::vector<PublicationCatalogProof::ControlRow>& rows,const std::string& queue={},const std::vector<PublicationCatalogProof::ReceiptRow>& receipts={},const PublicationCatalogProof::SettingsRow* settings=nullptr){
 std::vector<std::string> roots;roots.reserve(rows.size());for(const auto& row:rows)if(row.inCatalog&&row.exact)roots.push_back(str(row.after,"Id"));
 if(!scope.ownedBy(manager)||!scope.active())throw std::runtime_error("The enclosing restart owner belongs to another or completed catalog operation.");if(scope.empty()){saveControlCatalog(manager,rows,queue,nullptr,receipts,settings,{},{},{},roots);scope.release();return;}scope.prepare();
 for(const auto& head:scope.preparedHeads()){const auto found=std::find_if(rows.begin(),rows.end(),[&](const auto& row){return row.inCatalog&&row.exact&&str(row.after,"Id")==str(head,"Job");});if(found==rows.end()||RecoveryFingerprint::digestBytes(found->after.dump())!=str(head,"GenerationSha256"))throw std::runtime_error("The enclosing publication omitted or changed a guarded restart generation.");}
 std::vector<Json> identities;identities.reserve(scope.removedCandidates().size());auto controls=rows;controls.reserve(controls.size()+scope.removedCandidates().size());
 for(const auto& id:scope.removedCandidates()){auto found=std::find_if(controls.begin(),controls.end(),[&](const auto& row){return str(row.after,"Id")==id;});if(found!=controls.end()){if(found->inCatalog)throw std::runtime_error("A removed restart candidate remains in the enclosing publication.");continue;}identities.push_back(Json{{"Id",id}});controls.push_back({identities.back(),identities.back(),false,true});}
 if(CatalogAdmissionRegistry::immutableRestartOf(manager)){EnclosingRestartPublication::save(manager,scope,controls,queue,receipts,settings,roots);return;}
 auto imageGuard=scope.guardCatalogImage();saveControlCatalog(manager,controls,queue,nullptr,receipts,settings,{},{},{},roots);scope.release();
}
}
