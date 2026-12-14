#pragma once
#include "RestartAcceptanceDescriptor.hpp"
#include "RestartCatalogDisposition.hpp"
#include <type_traits>
namespace udm {
// An unpublished acceptance candidate owned together with its original native
// draft creators. This is not a retained catalog decision or a cleanup right.
// No public publish API exists until the containing durable proof is supplied.
class PreparedRestartAcceptance {
 static_assert(std::is_nothrow_move_constructible_v<RestartCatalogDisposition>,"Disposition transfer must preserve the caller-cohort strong guarantee.");
 static_assert(std::is_nothrow_move_constructible_v<RestartAcceptanceDescriptor>,"Successful owner transfer must not throw after moving the caller cohort.");
 std::vector<std::unique_ptr<CreatedRestartDraft>> creators;
 std::unique_ptr<RecoveryJournal::Prepared> writer;
 const RestartAcceptanceDescriptor description;
 const RestartCatalogDisposition disposition;
 PreparedRestartAcceptance(std::vector<std::unique_ptr<CreatedRestartDraft>>&& originals,std::unique_ptr<RecoveryJournal::Prepared>&& prepared,RestartAcceptanceDescriptor&& descriptor,RestartCatalogDisposition&& requirements) noexcept
  :creators(std::move(originals)),writer(std::move(prepared)),description(std::move(descriptor)),disposition(std::move(requirements)){}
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
 const RestartCatalogDisposition& catalogDisposition()const noexcept{return disposition;}
 const RestartAcceptanceDescriptor& descriptor()const noexcept{return description;}
 const fs::path& stagePath()const noexcept{return writer->stagePath();}
 const fs::path& finalPath()const noexcept{return writer->finalPath();}
 bool isPrepared()const noexcept{return writer&&writer->isPrepared();}
 bool publicationPinned()const noexcept{return isPrepared()&&!creators.empty()&&std::all_of(creators.begin(),creators.end(),[](const auto& source){return source&&source->publicationPinned();});}
 size_t sourceCount()const noexcept{return creators.size();}
};
}
