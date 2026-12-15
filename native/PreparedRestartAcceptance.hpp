#pragma once
#include "RestartAcceptanceDescriptor.hpp"
#include "RestartCatalogDisposition.hpp"
#include <type_traits>
namespace udm {
// An unpublished acceptance candidate owned together with its original native
// draft creators. This is not a retained catalog decision or a cleanup right.
// Only the typed containing-publication coordinator can publish this writer.
class PreparedRestartAcceptance {
 friend class RetainedRestartPublication;
 friend class PublishedRestartAcceptance;
public:
 enum class PublicationPhase {Prepared,Published,Pinned};
private:
 static_assert(std::is_nothrow_move_constructible_v<RestartCatalogDisposition>,"Disposition transfer must preserve the caller-cohort strong guarantee.");
 static_assert(std::is_nothrow_move_constructible_v<RestartAcceptanceDescriptor>,"Successful owner transfer must not throw after moving the caller cohort.");
 std::vector<std::unique_ptr<CreatedRestartDraft>> creators;
 std::shared_ptr<const CreatedRestartDraft> nextCreator;
 std::shared_ptr<const PreparedRestartAcceptance> previousOwner;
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
 template<class F>void eachSource(F&& visit)const{for(const auto& source:creators)visit(*source);if(nextCreator)visit(*nextCreator);if(previousOwner)previousOwner->eachSource(visit);}
 bool sourcesPinned()const noexcept{return !creators.empty()?std::all_of(creators.begin(),creators.end(),[](const auto& source){return source&&source->publicationPinned();}):nextCreator&&nextCreator->publicationPinned()&&previousOwner&&previousOwner->phase()==PublicationPhase::Pinned&&previousOwner->sourcesPinned();}
 void requireNamespace(const fs::path& root,HANDLE acceptanceDirectory)const{
  if(!windowsPath::equal(windowsPath::key(finalPath().parent_path()),windowsPath::key(root/L"acceptances"))||!writer->sameParent(acceptanceDirectory))throw std::runtime_error("The prepared stage belongs to another acceptance namespace.");
  eachSource([&](const CreatedRestartDraft& source){if(!windowsPath::equal(windowsPath::key(source.journalPath().parent_path()),windowsPath::key(root/L"restarts")))throw std::runtime_error("An original creator belongs to another restart namespace.");});if(previousOwner)previousOwner->requireNamespace(root,acceptanceDirectory);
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
  if(!str(sources.back()->reference(),"Previous").empty())throw std::runtime_error("Missing ancestry needs its own durable disposition.");
  const auto decision=RestartDecisionSnapshot::capture(catalog,*head,expectedOrigin,checkpoint);Json chain=Json::array();for(const auto* source:sources){const auto& reference=source->reference();chain.push_back({{"Attempt",reference.at("Attempt")},{"Previous",reference.at("Previous")},{"Source",reference.at("Source")}});}
  Json payload={{"Schema",1},{"Kind","UDM immutable restart acceptance"},{"RootOrigin",decision.origin()},{"Job",decision.job()},{"Attempt",decision.attempt()},{"Source",decision.source()},{"Chain",std::move(chain)},{"Decision",decision.decision()}};const auto bytes=payload.dump();RestartAcceptanceDescriptor::parsePayload(bytes,checkpoint);
  auto prepared=RecoveryJournal::prepareNew(directory/wide(decision.attempt()+".json"),bytes,[&](const char* phase){if(checkpoint)checkpoint();if(observe)observe(phase);},RecoveryJournal::StagePurpose::AcceptanceCandidate);
  auto value=std::move(payload);value["Kind"]="UDM restart acceptance preparation";value["Acceptance"]=prepared->fingerprint().json();value["Stage"]=utf8(prepared->stagePath().filename().wstring());value["Final"]=utf8(prepared->finalPath().filename().wstring());auto descriptor=RestartAcceptanceDescriptor::parse(value.dump(),checkpoint);if(descriptor.matchDecisionSnapshot(decision)!=RestartAcceptanceDescriptor::DecisionMatch::RecordedSnapshot)throw std::runtime_error("The next acceptance changed its captured decision.");RestartCatalogDisposition requirements(decision,descriptor.json());
  if(!head->publicationPinned()||!parent->sourcesPinned())throw std::runtime_error("The original next-generation cohort lost its pins before handoff.");
  return std::unique_ptr<PreparedRestartAcceptance>(new PreparedRestartAcceptance(std::move(head),std::move(parent),std::move(prepared),std::move(descriptor),std::move(requirements)));
 }
 const RestartCatalogDisposition& catalogDisposition()const noexcept{return disposition;}
 const RestartAcceptanceDescriptor& descriptor()const noexcept{return description;}
 const fs::path& stagePath()const noexcept{return writer->stagePath();}
 const fs::path& finalPath()const noexcept{return writer->finalPath();}
 PublicationPhase phase()const noexcept{return publicationPhase.load(std::memory_order_acquire);}
 bool isPrepared()const noexcept{return phase()==PublicationPhase::Prepared;}
 bool publicationPinned()const noexcept{return isPrepared()&&sourcesPinned();}
 size_t sourceCount()const noexcept{return creators.size()+(nextCreator?1:0)+(previousOwner?previousOwner->sourceCount():0);}
};
}
