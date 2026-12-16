#pragma once
#include "RestartAcceptanceDescriptor.hpp"
#include "RestartCatalogDisposition.hpp"
#include "RetiredRestartParent.hpp"
#include "CapturedAcceptedRestartParent.hpp"
#include <type_traits>
namespace udm {
// An unpublished acceptance candidate owned together with its original native
// draft creators. This is not a retained catalog decision or a cleanup right.
// Only the typed containing-publication coordinator can publish this writer.
class PreparedRestartAcceptance {
 friend class RetainedRestartPublication;
 friend class PublishedRestartAcceptance;
 friend class EnclosingRestartCatalogObservation;
 friend class EnclosingRestartPublication;
public:
 enum class PublicationPhase {Prepared,Published,Pinned};
private:
 static_assert(std::is_nothrow_move_constructible_v<RestartCatalogDisposition>,"Disposition transfer must preserve the caller-cohort strong guarantee.");
 static_assert(std::is_nothrow_move_constructible_v<RestartAcceptanceDescriptor>,"Successful owner transfer must not throw after moving the caller cohort.");
 std::vector<std::unique_ptr<CreatedRestartDraft>> creators;
 std::vector<std::shared_ptr<const CreatedRestartDraft>> enclosingCreators;
 std::shared_ptr<const CreatedRestartDraft> nextCreator;
 std::shared_ptr<const PreparedRestartAcceptance> previousOwner;
 std::shared_ptr<const RetiredRestartParent> retiredParent;
 std::shared_ptr<const CapturedAcceptedRestartParent> acceptedParent;
 std::unique_ptr<RecoveryJournal::Prepared> writer;
 const RestartAcceptanceDescriptor description;
 const RestartCatalogDisposition disposition;
 mutable std::unique_ptr<RecoveryJournal> publishedReader,finalPin;
 mutable std::atomic_bool publishing{false};
 mutable std::atomic<PublicationPhase> publicationPhase{PublicationPhase::Prepared};
 class PublicationGuard {
  const PreparedRestartAcceptance& owner;
 public:
  explicit PublicationGuard(const PreparedRestartAcceptance& value):owner(value){if(owner.publishing.exchange(true,std::memory_order_acq_rel))throw std::runtime_error("Acceptance publication is already in progress.");}
  ~PublicationGuard(){owner.publishing.store(false,std::memory_order_release);}
 };
 template<class F>void eachSource(F&& visit)const{for(const auto& source:creators)visit(*source);for(const auto& source:enclosingCreators)visit(*source);if(nextCreator)visit(*nextCreator);if(previousOwner)previousOwner->eachSource(visit);}
 bool sourcesPinned()const noexcept{if(!enclosingCreators.empty())return (!acceptedParent||acceptedParent->isPinned())&&std::all_of(enclosingCreators.begin(),enclosingCreators.end(),[](const auto& source){return source&&source->publicationPinned();});return !creators.empty()?std::all_of(creators.begin(),creators.end(),[](const auto& source){return source&&source->publicationPinned();}):nextCreator&&nextCreator->publicationPinned()&&((previousOwner&&previousOwner->phase()==PublicationPhase::Pinned&&previousOwner->sourcesPinned())||(retiredParent&&retiredParent->isPinned()));}
 bool hasAnchoredParent()const noexcept{return bool(retiredParent)||bool(acceptedParent)||(previousOwner&&previousOwner->hasAnchoredParent());}
 void validateParents(Manager& manager)const{if(retiredParent)retiredParent->validate(manager);if(acceptedParent)acceptedParent->validateRetained(manager);if(previousOwner)previousOwner->validateParents(manager);}
 void releasePendingParentCatalog()const noexcept{if(acceptedParent)acceptedParent->releaseBeforeCatalog();}
 void requireNamespace(const fs::path& root,HANDLE acceptanceDirectory)const{
  if(!windowsPath::equal(windowsPath::key(finalPath().parent_path()),windowsPath::key(root/L"acceptances"))||!writer->sameParent(acceptanceDirectory))throw std::runtime_error("The prepared stage belongs to another acceptance namespace.");
  eachSource([&](const CreatedRestartDraft& source){if(!windowsPath::equal(windowsPath::key(source.journalPath().parent_path()),windowsPath::key(root/L"restarts")))throw std::runtime_error("An original creator belongs to another restart namespace.");});if(previousOwner)previousOwner->requireNamespace(root,acceptanceDirectory);if(retiredParent)retiredParent->requireNamespace(root,acceptanceDirectory);if(acceptedParent)acceptedParent->requireNamespace(root,acceptanceDirectory);
 }
 std::vector<std::unique_ptr<RecoveryJournal>> pinSourceNames()const{if(!sourcesPinned())throw std::runtime_error("The original restart creator cohort lost its pins.");std::vector<std::unique_ptr<RecoveryJournal>> pins;pins.reserve(sourceCount());eachSource([&](const CreatedRestartDraft& source){pins.push_back(source.pinOriginalName());});return pins;}
 void finishPublication(const std::function<void(const char*)>& observe)const{
  if(finalPin)return;
  if(!publishedReader)publishedReader=writer->finishOriginalPublication([&](const char* phase){if(writer->isPublished())publicationPhase.store(PublicationPhase::Published,std::memory_order_release);if(observe)observe(phase);});
  const auto expected=RecoveryFingerprint::parse(description.json().at("Acceptance"));if(!publishedReader->fingerprint().same(expected))throw std::runtime_error("The original acceptance reader changed its fingerprint.");
  auto pin=RecoveryJournal::pinRead(finalPath(),*publishedReader);if(!pin->fingerprint().same(expected))throw std::runtime_error("The final acceptance name does not bind the original writer.");finalPin=std::move(pin);publishedReader.reset();publicationPhase.store(PublicationPhase::Pinned,std::memory_order_release);if(observe)observe("restart-acceptance-pinned");
 }
 PreparedRestartAcceptance(std::vector<std::unique_ptr<CreatedRestartDraft>>&& originals,std::unique_ptr<RecoveryJournal::Prepared>&& prepared,RestartAcceptanceDescriptor&& descriptor,RestartCatalogDisposition&& requirements) noexcept
  :creators(std::move(originals)),writer(std::move(prepared)),description(std::move(descriptor)),disposition(std::move(requirements)){}
 PreparedRestartAcceptance(std::shared_ptr<const CreatedRestartDraft>&& head,std::shared_ptr<const PreparedRestartAcceptance>&& parent,std::unique_ptr<RecoveryJournal::Prepared>&& prepared,RestartAcceptanceDescriptor&& descriptor,RestartCatalogDisposition&& requirements) noexcept
  :nextCreator(std::move(head)),previousOwner(std::move(parent)),writer(std::move(prepared)),description(std::move(descriptor)),disposition(std::move(requirements)){}
 PreparedRestartAcceptance(std::shared_ptr<const CreatedRestartDraft>&& head,std::shared_ptr<const RetiredRestartParent>&& parent,std::unique_ptr<RecoveryJournal::Prepared>&& prepared,RestartAcceptanceDescriptor&& descriptor,RestartCatalogDisposition&& requirements) noexcept
  :nextCreator(std::move(head)),retiredParent(std::move(parent)),writer(std::move(prepared)),description(std::move(descriptor)),disposition(std::move(requirements)){}
// Only the genuine enclosing observation can prepare shared original creators.
 PreparedRestartAcceptance(std::vector<std::shared_ptr<const CreatedRestartDraft>>&& originals,std::unique_ptr<RecoveryJournal::Prepared>&& prepared,RestartAcceptanceDescriptor&& descriptor,RestartCatalogDisposition&& requirements,std::shared_ptr<const CapturedAcceptedRestartParent>&& parent) noexcept
  :enclosingCreators(std::move(originals)),acceptedParent(std::move(parent)),writer(std::move(prepared)),description(std::move(descriptor)),disposition(std::move(requirements)){}
 static std::unique_ptr<PreparedRestartAcceptance> prepareObserved(Manager& manager,const fs::path& directory,const RestartDecisionSnapshot& decision,std::vector<std::shared_ptr<const CreatedRestartDraft>> originals,const std::function<void(const char*)>& observe,const std::function<void()>& checkpoint,std::shared_ptr<const CapturedAcceptedRestartParent> parent={}){
  if(checkpoint)checkpoint();if(!directory.is_absolute()||directory.filename()!=L"acceptances"||originals.empty()||originals.size()+(parent?parent->sourceCount():0)>RestartAcceptanceDescriptor::maximumChain)throw std::runtime_error("Incomplete enclosing native acceptance cohort.");
  Json chain=Json::array();const auto restarts=directory.parent_path()/L"restarts";
  for(size_t i=0;i<originals.size();++i){if(checkpoint)checkpoint();const auto& source=originals[i];if(!source||!source->publicationPinned()||!windowsPath::equal(windowsPath::key(source->journalPath().parent_path()),windowsPath::key(restarts))||(i&&!originals[i-1]->follows(*source)))throw std::runtime_error("The enclosing acceptance lost its complete original ancestry.");const auto& reference=source->reference();chain.push_back({{"Attempt",reference.at("Attempt")},{"Previous",reference.at("Previous")},{"Source",reference.at("Source")}});}
  if(parent){parent->matchHead(manager,*originals.back());if(str(parent->descriptor().json(),"RootOrigin")!=decision.origin())throw std::runtime_error("The accepted parent belongs to another observed root.");for(const auto& node:parent->descriptor().json().at("Chain"))chain.push_back(node);}
  else if(!str(originals.back()->reference(),"Previous").empty())throw std::runtime_error("Independent or retired ancestry requires its own native parent bridge.");
  if(str(originals.front()->reference(),"Attempt")!=decision.attempt()||str(originals.front()->reference(),"Job")!=decision.job()||originals.front()->reference().at("Source").dump()!=decision.source().dump())throw std::runtime_error("The observed decision changed its original native head.");
  Json payload={{"Schema",1},{"Kind","UDM immutable restart acceptance"},{"RootOrigin",decision.origin()},{"Job",decision.job()},{"Attempt",decision.attempt()},{"Source",decision.source()},{"Chain",std::move(chain)},{"Decision",decision.decision()}};
  const auto bytes=payload.dump();RestartAcceptanceDescriptor::parsePayload(bytes,checkpoint);
  auto prepared=RecoveryJournal::prepareNew(directory/wide(decision.attempt()+".json"),bytes,[&](const char* phase){if(checkpoint)checkpoint();if(observe)observe(phase);if(checkpoint)checkpoint();},RecoveryJournal::StagePurpose::AcceptanceCandidate);
  auto value=std::move(payload);value["Kind"]="UDM restart acceptance preparation";value["Acceptance"]=prepared->fingerprint().json();value["Stage"]=utf8(prepared->stagePath().filename().wstring());value["Final"]=utf8(prepared->finalPath().filename().wstring());auto descriptor=RestartAcceptanceDescriptor::parse(value.dump(),checkpoint);
  if(descriptor.matchDecisionSnapshot(decision)!=RestartAcceptanceDescriptor::DecisionMatch::RecordedSnapshot)throw std::runtime_error("The enclosing preparation changed its genuine decision.");RestartCatalogDisposition requirements(decision,descriptor.json());if(checkpoint)checkpoint();
  return std::unique_ptr<PreparedRestartAcceptance>(new PreparedRestartAcceptance(std::move(originals),std::move(prepared),std::move(descriptor),std::move(requirements),std::move(parent)));
 }
public:
 PreparedRestartAcceptance(const PreparedRestartAcceptance&)=delete;PreparedRestartAcceptance& operator=(const PreparedRestartAcceptance&)=delete;
 // Consume the original cohort only on success; all failures keep caller pins.
 static std::unique_ptr<PreparedRestartAcceptance> prepare(const fs::path& directory,RecoveryJournal& catalog,std::vector<std::unique_ptr<CreatedRestartDraft>>& originals,const std::string& expectedOrigin,const std::function<void(const char*)>& observe={},const std::function<void()>& checkpoint={}){
  if(checkpoint)checkpoint();
  if(!directory.is_absolute()||directory.filename()!=L"acceptances"||originals.empty()||originals.size()>RestartAcceptanceDescriptor::maximumChain)throw std::runtime_error("An acceptance preparation requires its supported destination and complete native source chain.");
  const auto restartDirectory=directory.parent_path()/L"restarts";
  for(size_t i=0;i<originals.size();++i){
   if(checkpoint)checkpoint();const auto& source=originals[i];
   if(!source||!source->publicationPinned()||!windowsPath::equal(windowsPath::key(source->journalPath().parent_path()),windowsPath::key(restartDirectory)))throw std::runtime_error("An acceptance preparation lost its original source creator or namespace.");
   if(i&&!originals[i-1]->follows(*source))throw std::runtime_error("An acceptance preparation has incomplete or foreign original ancestry.");
  }
  if(!str(originals.back()->reference(),"Previous").empty())throw std::runtime_error("Missing or retired restart ancestry needs its own durable disposition.");
  const auto decision=RestartDecisionSnapshot::capture(catalog,*originals.front(),expectedOrigin,checkpoint);
  Json chain=Json::array();for(const auto& source:originals){const auto& reference=source->reference();chain.push_back({{"Attempt",reference.at("Attempt")},{"Previous",reference.at("Previous")},{"Source",reference.at("Source")}});}
  Json payload={{"Schema",1},{"Kind","UDM immutable restart acceptance"},{"RootOrigin",decision.origin()},{"Job",decision.job()},{"Attempt",decision.attempt()},{"Source",decision.source()},{"Chain",std::move(chain)},{"Decision",decision.decision()}};
  // Validate the bounded closed proof before creating any candidate file.
  const auto bytes=payload.dump();RestartAcceptanceDescriptor::parsePayload(bytes,checkpoint);
  auto prepared=RecoveryJournal::prepareNew(directory/wide(decision.attempt()+".json"),bytes,[&](const char* phase){if(checkpoint)checkpoint();if(observe)observe(phase);},RecoveryJournal::StagePurpose::AcceptanceCandidate);
  auto value=std::move(payload);value["Kind"]="UDM restart acceptance preparation";value["Acceptance"]=prepared->fingerprint().json();value["Stage"]=utf8(prepared->stagePath().filename().wstring());value["Final"]=utf8(prepared->finalPath().filename().wstring());
  auto descriptor=RestartAcceptanceDescriptor::parse(value.dump(),checkpoint);
  if(descriptor.matchDecisionSnapshot(decision)!=RestartAcceptanceDescriptor::DecisionMatch::RecordedSnapshot)throw std::runtime_error("The prepared acceptance changed its captured decision.");
  RestartCatalogDisposition requirements(decision,descriptor.json());
  return std::unique_ptr<PreparedRestartAcceptance>(new PreparedRestartAcceptance(std::move(originals),std::move(prepared),std::move(descriptor),std::move(requirements)));
 }
 // Continue with a genuinely new native creator while retaining the actual
 // separately published parent owner. No creator is reconstructed from JSON.
 static std::unique_ptr<PreparedRestartAcceptance> prepareNext(const fs::path& directory,RecoveryJournal& catalog,std::shared_ptr<const CreatedRestartDraft> head,std::shared_ptr<const PreparedRestartAcceptance> parent,const std::string& expectedOrigin,const std::function<void(const char*)>& observe={},const std::function<void()>& checkpoint={}){
  if(checkpoint)checkpoint();if(!directory.is_absolute()||directory.filename()!=L"acceptances"||!head||!head->publicationPinned()||!parent||parent->phase()!=PublicationPhase::Pinned||!parent->sourcesPinned()||parent->sourceCount()>=RestartAcceptanceDescriptor::maximumChain||str(parent->description.json(),"RootOrigin")!=expectedOrigin||!windowsPath::equal(windowsPath::key(parent->finalPath().parent_path()),windowsPath::key(directory)))throw std::runtime_error("A next restart needs a new native creator and its separately published original parent.");
  std::vector<const CreatedRestartDraft*> sources{head.get()};sources.reserve(parent->sourceCount()+1);parent->eachSource([&](const CreatedRestartDraft& source){sources.push_back(&source);});
  const auto restarts=directory.parent_path()/L"restarts";for(size_t i=0;i<sources.size();++i){if(checkpoint)checkpoint();const auto& source=*sources[i];if(!source.publicationPinned()||!windowsPath::equal(windowsPath::key(source.journalPath().parent_path()),windowsPath::key(restarts))||(i&&!sources[i-1]->follows(source)))throw std::runtime_error("The next restart lost its complete original creator ancestry.");}
  if(!str(sources.back()->reference(),"Previous").empty()&&!parent->hasAnchoredParent())throw std::runtime_error("Missing ancestry needs its own durable disposition.");
  const auto decision=RestartDecisionSnapshot::capture(catalog,*head,expectedOrigin,checkpoint);const auto& reference=head->reference();Json chain=Json::array({Json{{"Attempt",reference.at("Attempt")},{"Previous",reference.at("Previous")},{"Source",reference.at("Source")}}});for(const auto& node:parent->description.json().at("Chain"))chain.push_back(node);
  Json payload={{"Schema",1},{"Kind","UDM immutable restart acceptance"},{"RootOrigin",decision.origin()},{"Job",decision.job()},{"Attempt",decision.attempt()},{"Source",decision.source()},{"Chain",std::move(chain)},{"Decision",decision.decision()}};const auto bytes=payload.dump();RestartAcceptanceDescriptor::parsePayload(bytes,checkpoint);
  auto prepared=RecoveryJournal::prepareNew(directory/wide(decision.attempt()+".json"),bytes,[&](const char* phase){if(checkpoint)checkpoint();if(observe)observe(phase);},RecoveryJournal::StagePurpose::AcceptanceCandidate);
  auto value=std::move(payload);value["Kind"]="UDM restart acceptance preparation";value["Acceptance"]=prepared->fingerprint().json();value["Stage"]=utf8(prepared->stagePath().filename().wstring());value["Final"]=utf8(prepared->finalPath().filename().wstring());auto descriptor=RestartAcceptanceDescriptor::parse(value.dump(),checkpoint);if(descriptor.matchDecisionSnapshot(decision)!=RestartAcceptanceDescriptor::DecisionMatch::RecordedSnapshot)throw std::runtime_error("The next acceptance changed its captured decision.");RestartCatalogDisposition requirements(decision,descriptor.json());
  if(!head->publicationPinned()||!parent->sourcesPinned())throw std::runtime_error("The original next-generation cohort lost its pins before handoff.");
  return std::unique_ptr<PreparedRestartAcceptance>(new PreparedRestartAcceptance(std::move(head),std::move(parent),std::move(prepared),std::move(descriptor),std::move(requirements)));
 }
 // Only a native capture of the actually saved BEFORE generation can bridge
 // a new creator to durably retired ancestry. No old creator is reconstructed.
 static std::unique_ptr<PreparedRestartAcceptance> prepareNextFromRetired(Manager& manager,RecoveryJournal& catalog,std::shared_ptr<const CreatedRestartDraft> head,std::shared_ptr<const RetiredRestartParent> parent,const std::function<void(const char*)>& observe={},const std::function<void()>& checkpoint={}){
  Lock model(manager.mutex);if(checkpoint)checkpoint();if(!head||!parent||!parent->isPinned()||parent->sourceCount()>=RestartAcceptanceDescriptor::maximumChain)throw std::runtime_error("A retired-parent restart needs its native capture and bounded new creator.");parent->validate(manager);parent->matchHead(*head,checkpoint);auto current=RecoveryJournal::snapshot(manager.root/L"state.json");if(!current->fingerprint(checkpoint).same(catalog.fingerprint(checkpoint)))throw std::runtime_error("The new decision catalog is not the actual current containing object.");const auto origin=str(parent->descriptor().json(),"RootOrigin");const auto decision=RestartDecisionSnapshot::capture(catalog,*head,origin,checkpoint);if(head->continuationDigest(parent->producer->snapshot(),checkpoint)!=str(decision.decision(),"GenerationSha256"))throw std::runtime_error("The captured producer does not hold the actual saved new generation.");const auto& reference=head->reference();Json chain=Json::array({Json{{"Attempt",reference.at("Attempt")},{"Previous",reference.at("Previous")},{"Source",reference.at("Source")}}});for(const auto& node:parent->descriptor().json().at("Chain"))chain.push_back(node);Json payload={{"Schema",1},{"Kind","UDM immutable restart acceptance"},{"RootOrigin",origin},{"Job",decision.job()},{"Attempt",decision.attempt()},{"Source",decision.source()},{"Chain",std::move(chain)},{"Decision",decision.decision()}};const auto bytes=payload.dump();RestartAcceptanceDescriptor::parsePayload(bytes,checkpoint);auto prepared=RecoveryJournal::prepareNew(manager.root/L"acceptances"/wide(decision.attempt()+".json"),bytes,[&](const char* phase){if(checkpoint)checkpoint();if(observe)observe(phase);},RecoveryJournal::StagePurpose::AcceptanceCandidate);auto value=std::move(payload);value["Kind"]="UDM restart acceptance preparation";value["Acceptance"]=prepared->fingerprint().json();value["Stage"]=utf8(prepared->stagePath().filename().wstring());value["Final"]=utf8(prepared->finalPath().filename().wstring());auto descriptor=RestartAcceptanceDescriptor::parse(value.dump(),checkpoint);if(descriptor.matchDecisionSnapshot(decision)!=RestartAcceptanceDescriptor::DecisionMatch::RecordedSnapshot)throw std::runtime_error("The retired-parent preparation changed its observed decision.");RestartCatalogDisposition requirements(decision,descriptor.json());if(checkpoint)checkpoint();parent->validate(manager);parent->matchHead(*head,checkpoint);if(head->continuationDigest(parent->producer->snapshot(),checkpoint)!=str(decision.decision(),"GenerationSha256"))throw std::runtime_error("The original producer changed before handoff.");return std::unique_ptr<PreparedRestartAcceptance>(new PreparedRestartAcceptance(std::move(head),std::move(parent),std::move(prepared),std::move(descriptor),std::move(requirements)));
 }
 const RestartCatalogDisposition& catalogDisposition()const noexcept{return disposition;}
 const RestartAcceptanceDescriptor& descriptor()const noexcept{return description;}
 const fs::path& stagePath()const noexcept{return writer->stagePath();}
 const fs::path& finalPath()const noexcept{return writer->finalPath();}
 PublicationPhase phase()const noexcept{return publicationPhase.load(std::memory_order_acquire);}
 bool isPrepared()const noexcept{return phase()==PublicationPhase::Prepared;}
 bool publicationPinned()const noexcept{return isPrepared()&&sourcesPinned();}
 size_t sourceCount()const noexcept{return creators.size()+enclosingCreators.size()+(nextCreator?1:0)+(previousOwner?previousOwner->sourceCount():0)+(retiredParent?retiredParent->sourceCount():0)+(acceptedParent?acceptedParent->sourceCount():0);}
};
}
