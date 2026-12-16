#pragma once
#include "CatalogAdmissionRegistry.hpp"
#include "RestartAcceptanceDescriptor.hpp"
#include "WindowsPath.hpp"
namespace udm {
// A qualified read-only artifact cohort. Reopening is not original creation,
// current consumer adoption, final publication or inventory retirement.
class ReopenedRestartAcceptance {
 friend class RecoveredRestartPublication;
 friend class AcceptedRestartChain;
 friend class AcceptedRestartCohort;
 friend class RestartSourceRetirement;
 friend class CapturedAcceptedRestartParent;
 friend class ReopenedRestartAncestry;
public:
 enum class Placement {PreparedStage,PublishedFinal};
private:
 enum class GroupedMode {None,Completed,Pending};
 class GroupedDisposition {
  friend class ReopenedRestartAcceptance;
  Json intents=Json::object(),outcomes=Json::object(),preparations=Json::object();
  std::set<std::string> covered;
  std::vector<std::unique_ptr<RecoveryJournal>> finals;
  std::vector<fs::path> stages;
  GroupedDisposition()=default;
  bool isPinned()const noexcept{return finals.size()==intents.size()&&std::all_of(finals.begin(),finals.end(),[](const auto& pin){return pin&&pin->isOpen()&&!pin->hasText();});}
  void validate(const RestartAdmissionLedger& ledger)const{if(!isPinned())throw std::runtime_error("The grouped source disposition lost its genuine covering finals.");for(auto row=intents.begin();row!=intents.end();++row)if(!ledger.groupedSourceRetirements().contains(row.key())||ledger.groupedSourceRetirements().at(row.key()).dump()!=row->dump()||!ledger.preparations().contains(row.key())||RecoveryFingerprint::digestBytes(ledger.preparations().at(row.key()).dump())!=preparations.at(row.key()).get<std::string>())throw std::runtime_error("The actual grouped source intent or acknowledgement changed.");for(auto row=outcomes.begin();row!=outcomes.end();++row)if(!ledger.groupedRetiredSources().contains(row.key())||ledger.groupedRetiredSources().at(row.key()).dump()!=row->dump())throw std::runtime_error("The actual completed grouped source outcome changed.");for(const auto& stage:stages)if(exists(stage))throw std::runtime_error("A genuine grouped covering final became ambiguous.");}
 };
 std::shared_ptr<const GroupedDisposition> groupedDisposition;
 std::unique_ptr<CatalogRootOrigin> rootPin;
 std::vector<Handle> ancestry;
 Handle acceptanceDirectory,restartDirectory;
 const RestartAcceptanceDescriptor description;
 const fs::path artifactPath;
 const Placement location;
 std::unique_ptr<RecoveryJournal> acceptance;
 std::vector<std::unique_ptr<RecoveryJournal>> sources;
 bool retiring=false;Json retirementIntents=Json::object();std::function<void(Manager&)> retiredValidation;
 static void requireActiveReader(Manager& manager){if(manager.stopping)throw Cancelled();}
 ReopenedRestartAcceptance(std::unique_ptr<CatalogRootOrigin> root,std::vector<Handle> parents,Handle&& accepts,Handle&& restarts,RestartAcceptanceDescriptor descriptor,fs::path path,Placement placement,std::unique_ptr<RecoveryJournal> artifact,std::vector<std::unique_ptr<RecoveryJournal>> cohort)
  :rootPin(std::move(root)),ancestry(std::move(parents)),acceptanceDirectory(std::move(accepts)),restartDirectory(std::move(restarts)),description(std::move(descriptor)),artifactPath(std::move(path)),location(placement),acceptance(std::move(artifact)),sources(std::move(cohort)){}
 static Handle directory(const fs::path& path){Handle value(CreateFileW(path.c_str(),FILE_LIST_DIRECTORY|FILE_READ_ATTRIBUTES,FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,OPEN_EXISTING,FILE_FLAG_BACKUP_SEMANTICS|FILE_FLAG_OPEN_REPARSE_POINT,nullptr));FILE_ATTRIBUTE_TAG_INFO attributes{};if(!value||!GetFileInformationByHandleEx(value.h,FileAttributeTagInfo,&attributes,sizeof(attributes))||!(attributes.FileAttributes&FILE_ATTRIBUTE_DIRECTORY)||(attributes.FileAttributes&FILE_ATTRIBUTE_REPARSE_POINT))throw std::runtime_error("Restart reopening needs its ordinary pinned namespaces. Files preserved.");return value;}
 static bool exists(const fs::path& path){const auto attributes=GetFileAttributesW(path.c_str());if(attributes!=INVALID_FILE_ATTRIBUTES)return true;const auto error=GetLastError();if(error==ERROR_FILE_NOT_FOUND)return false;throw std::system_error(static_cast<int>(error),std::system_category(),"Cannot inspect a restart artifact name. Files preserved.");}
 static bool sameDirectory(HANDLE a,HANDLE b){FILE_ID_INFO left{},right{};return GetFileInformationByHandleEx(a,FileIdInfo,&left,sizeof(left))&&GetFileInformationByHandleEx(b,FileIdInfo,&right,sizeof(right))&&left.VolumeSerialNumber==right.VolumeSerialNumber&&!memcmp(left.FileId.Identifier,right.FileId.Identifier,16);}
 static void validatePublication(Manager& manager,const ReopenedRestartAcceptance& facts){
  if(manager.stopping)throw Cancelled();const auto admitted=CatalogAdmissionRegistry::admittedRestartsOf(manager);const auto& data=facts.description.json();
  if(!admitted||admitted->physicalRoot().dump()!=facts.rootPin->admittedRestarts()->physicalRoot().dump()||admitted->origin()!=str(data,"RootOrigin"))throw std::runtime_error("Recovered publication requires this same admitted physical root.");
  auto name=directory(manager.root);auto current=RecoveryJournal::snapshot(manager.root/L"state.json");auto inspected=CatalogRootOrigin::inspect(manager.root,parseCatalogDocument(current->text()));
  if(!inspected||!inspected->admittedRestarts()||inspected->admittedRestarts()->physicalRoot().dump()!=admitted->physicalRoot().dump()||inspected->admittedRestarts()->origin()!=admitted->origin()||!inspected->admittedRestarts()->preparations().contains(str(data,"Attempt"))||inspected->admittedRestarts()->preparations().at(str(data,"Attempt")).dump()!=data.dump())throw std::runtime_error("The actual containing recovery preparation changed before publication.");
  for(auto row=facts.retirementIntents.begin();row!=facts.retirementIntents.end();++row)if(!inspected->admittedRestarts()->sourceRetirements().contains(row.key())||inspected->admittedRestarts()->sourceRetirements().at(row.key()).dump()!=row->dump())throw std::runtime_error("A source retirement lost its durable containing intent.");if(facts.groupedDisposition)facts.groupedDisposition->validate(*inspected->admittedRestarts());if(facts.retiredValidation)facts.retiredValidation(manager);if(!facts.sourcePinsValid())throw std::runtime_error("The original recovered source cohort lost its pins.");
 }
 static std::vector<Handle> pinAncestry(const fs::path& logical,HANDLE root){
  std::vector<Handle> pins;std::set<std::wstring> seen;
  auto pin=[&](fs::path path){for(;!path.empty();){if(seen.insert(windowsPath::key(path)).second){if(pins.size()>=512)throw std::runtime_error("Restart reopening ancestry exceeds its supported bound.");Handle held(CreateFileW(path.c_str(),FILE_LIST_DIRECTORY|FILE_READ_ATTRIBUTES,FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,OPEN_EXISTING,FILE_FLAG_BACKUP_SEMANTICS|FILE_FLAG_OPEN_REPARSE_POINT,nullptr));FILE_ATTRIBUTE_TAG_INFO attributes{};if(!held||!GetFileInformationByHandleEx(held.h,FileAttributeTagInfo,&attributes,sizeof(attributes))||!(attributes.FileAttributes&FILE_ATTRIBUTE_DIRECTORY))throw std::runtime_error("Cannot pin restart namespace ancestry.");if(attributes.FileAttributes&FILE_ATTRIBUTE_REPARSE_POINT){Handle fixed(CreateFileW(path.c_str(),FILE_LIST_DIRECTORY|FILE_READ_ATTRIBUTES,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_BACKUP_SEMANTICS|FILE_FLAG_OPEN_REPARSE_POINT,nullptr));if(!fixed)throw std::runtime_error("Restart namespace alias is changing.");std::swap(held.h,fixed.h);}pins.push_back(std::move(held));}auto parent=path.parent_path();const auto text=parent.wstring();if(text.rfind(L"\\\\?\\",0)==0&&text.size()==6&&text[5]==L':')parent+=wchar_t(92);if(parent==path)break;path=std::move(parent);}};
  const auto count=GetFinalPathNameByHandleW(root,nullptr,0,VOLUME_NAME_DOS);if(!count||count>32768)throw std::runtime_error("Cannot inspect original restart namespace ancestry.");std::vector<wchar_t> name(count+1);const auto size=GetFinalPathNameByHandleW(root,name.data(),static_cast<DWORD>(name.size()),VOLUME_NAME_DOS);if(!size||size>=name.size())throw std::runtime_error("Restart namespace ancestry changed.");pin(logical.parent_path());pin(fs::path(std::wstring(name.data(),size)).parent_path());return pins;
 }
 static std::shared_ptr<const GroupedDisposition> qualifyGrouped(Manager& manager,const CatalogRootOrigin& physical,const Json& description,GroupedMode mode,const std::function<void()>& checkpoint){
  if(mode==GroupedMode::None)return {};if(physical.catalogFormat()!=CatalogFormat::GroupedSourceRetirement)throw std::runtime_error("Grouped source reopening requires its fresh format-nine root.");
  const auto& ledger=*physical.admittedRestarts();const auto& chain=description.at("Chain");const auto& prepared=ledger.preparations();
  auto result=std::shared_ptr<GroupedDisposition>(new GroupedDisposition());bool retiredSuffix=false;std::string pendingInput;
  for(size_t i=0;i<chain.size();++i){const auto key=str(chain.at(i),"Attempt");if(!prepared.contains(key))continue;const auto& data=prepared.at(key);const auto& suffix=data.at("Chain");
   if(suffix.size()!=chain.size()-i||str(data,"Job")!=str(description,"Job")||str(data,"RootOrigin")!=str(description,"RootOrigin"))throw std::runtime_error("A grouped covering head changed its actual source suffix.");for(size_t j=0;j<suffix.size();++j)if(suffix.at(j)!=chain.at(i+j))throw std::runtime_error("A grouped covering head changed its original ancestry.");
   const bool intent=ledger.groupedSourceRetirements().contains(key),completed=ledger.groupedRetiredSources().contains(key);
   if(mode==GroupedMode::Completed){if(intent&&!completed)throw std::runtime_error("Finish pending grouped source retirement before continuing ancestry.");if(completed)retiredSuffix=true;else if(retiredSuffix)throw std::runtime_error("Incomplete grouped retired suffix.");}
   if(!intent)continue;const auto& row=ledger.groupedSourceRetirements().at(key);
   if(!completed){if(pendingInput.empty())pendingInput=RecoveryFingerprint::digestBytes(RestartGroupedSourceRecord::inputDigests(manager.snapshot()).dump());if(str(row,"InputSha256")!=pendingInput)throw std::runtime_error("Pending grouped source retirement belongs to changed consumer inputs.");}
   if(checkpoint)checkpoint();const auto stage=manager.root/L"acceptances"/wide(str(data,"Stage")),final=manager.root/L"acceptances"/wide(str(data,"Final"));
   if(exists(stage)||!exists(final))throw std::runtime_error("Grouped source retirement requires its genuine unambiguous final acknowledgement.");
   auto artifact=RecoveryJournal::snapshot(final,RestartAcceptanceDescriptor::maximumBytes);if(!artifact->fingerprint(checkpoint).same(RecoveryFingerprint::parse(data.at("Acceptance"))))throw std::runtime_error("A different object occupies a grouped covering final.");const auto payload=RestartAcceptanceDescriptor::parsePayload(artifact->text(),checkpoint);for(auto field:{"Schema","RootOrigin","Job","Attempt","Source","Chain","Decision"})if(payload.at(field)!=data.at(field))throw std::runtime_error("A grouped covering final changed its payload.");
   result->finals.push_back(RecoveryJournal::pinRead(final,*artifact));result->stages.push_back(stage);result->intents[key]=row;result->preparations[key]=RecoveryFingerprint::digestBytes(data.dump());if(completed)result->outcomes[key]=ledger.groupedRetiredSources().at(key);for(const auto& source:row.at("Sources"))result->covered.insert(str(source,"Attempt"));
  }
  result->validate(ledger);return result;
 }
public:
 ReopenedRestartAcceptance(const ReopenedRestartAcceptance&)=delete;
 // A Manager's physical admission and the independently inspected actual
 // containing catalog supply the descriptor. Caller JSON/generic proofs cannot.
 static std::unique_ptr<ReopenedRestartAcceptance> open(Manager& manager,const std::string& attempt,const std::function<void()>& checkpoint={},const std::function<void(const char*)>& observe={}){return openImpl(manager,attempt,checkpoint,observe,false);}
private:
 static std::unique_ptr<ReopenedRestartAcceptance> openImpl(Manager& manager,const std::string& attempt,const std::function<void()>& checkpoint,const std::function<void(const char*)>& observe,bool retirement,GroupedMode grouped=GroupedMode::None){
  Lock model(manager.mutex);if(manager.stopping)throw Cancelled();if(checkpoint)checkpoint();
  const auto admitted=CatalogAdmissionRegistry::admittedRestartsOf(manager);if(!admitted||!RecoveryFingerprint::hex(attempt,32))throw std::runtime_error("No admitted physical protocol root authorizes this restart reopen.");
  const auto root=manager.root;if(!root.is_absolute())throw std::runtime_error("Restart reopening needs its admitted absolute root.");auto rootName=directory(root);auto parents=pinAncestry(root,rootName.h);
  auto catalog=RecoveryJournal::snapshot(root/L"state.json");const auto current=parseCatalogDocument(catalog->text());auto physical=CatalogRootOrigin::inspect(root,current);
  if(!physical||(physical->catalogFormat()!=CatalogFormat::ImmutableRestart&&physical->catalogFormat()!=CatalogFormat::ResolvedRestart&&physical->catalogFormat()!=CatalogFormat::RetiredRestart&&physical->catalogFormat()!=CatalogFormat::GroupedRestart&&physical->catalogFormat()!=CatalogFormat::GroupedSourceRetirement)||!physical->admittedRestarts()||physical->admittedRestarts()->physicalRoot().dump()!=admitted->physicalRoot().dump()||physical->admittedRestarts()->origin()!=admitted->origin()||!physical->admittedRestarts()->preparations().contains(attempt)||(admitted->preparations().contains(attempt)&&physical->admittedRestarts()->preparations().at(attempt).dump()!=admitted->preparations().at(attempt).dump()))throw std::runtime_error("The restart preparation no longer belongs to this admitted physical root.");
  auto descriptor=RestartAcceptanceDescriptor::parse(physical->admittedRestarts()->preparations().at(attempt).dump(),checkpoint);const auto& data=descriptor.json();
  auto accepts=directory(root/L"acceptances"),restarts=directory(root/L"restarts");const auto stage=root/L"acceptances"/wide(str(data,"Stage")),final=root/L"acceptances"/wide(str(data,"Final"));
  const bool hasStage=exists(stage),hasFinal=exists(final);if(hasStage==hasFinal)throw std::runtime_error("Restart acceptance names are missing or ambiguous. Both are preserved.");const auto placement=hasFinal?Placement::PublishedFinal:Placement::PreparedStage;const auto path=hasFinal?final:stage,other=hasFinal?stage:final;
  if(observe)observe("restart-reopen-before-artifact");if(checkpoint)checkpoint();auto artifact=RecoveryJournal::snapshot(path,RestartAcceptanceDescriptor::maximumBytes);if(!artifact->fingerprint(checkpoint).same(RecoveryFingerprint::parse(data.at("Acceptance"))))throw std::runtime_error("The named restart acceptance is not its recorded original object.");
  auto artifactPin=RecoveryJournal::pinRead(path,*artifact);if(observe)observe("restart-reopen-acceptance-pinned");
  auto groupFacts=qualifyGrouped(manager,*physical,data,grouped,checkpoint);
  std::vector<std::unique_ptr<RecoveryJournal>> pins;pins.reserve(data.at("Chain").size());Json intents=Json::object();const auto& durableIntents=physical->admittedRestarts()->sourceRetirements();const auto& durableOutcomes=physical->admittedRestarts()->retiredSources();
  // Read one source body at a time, then retain only its actual stable pin.
  // Never retain a complete source cohort's protected request/inventory bodies.
  for(const auto& node:data.at("Chain")){
   if(checkpoint)checkpoint();const auto key=str(node,"Attempt");const auto sourcePath=root/L"restarts"/wide(key+".json");const bool groupAuthorized=groupFacts&&groupFacts->covered.count(key);if(groupAuthorized){bool completed=false;for(const auto& row:groupFacts->outcomes)for(const auto& entry:row.at("Sources"))if(str(entry,"Attempt")==key)completed=true;if(completed){pins.push_back(nullptr);continue;}}const bool authorized=(retirement&&durableIntents.contains(key))||groupAuthorized;if(retirement&&durableIntents.contains(key)){intents[key]=durableIntents.at(key);if(durableOutcomes.contains(key)){pins.push_back(nullptr);continue;}}std::unique_ptr<RecoveryJournal> source;try{source=RecoveryJournal::snapshot(sourcePath);}catch(const std::system_error& e){if(!authorized||(e.code().value()!=ERROR_FILE_NOT_FOUND&&e.code().value()!=ERROR_PATH_NOT_FOUND))throw;pins.push_back(nullptr);continue;}if(authorized&&!source->fingerprint(checkpoint).same(RecoveryFingerprint::parse(node.at("Source")))){pins.push_back(nullptr);continue;}const auto proof=RestartDraftFingerprint::capture(*source,checkpoint);
   if(proof.job()!=str(data,"Job")||proof.attempt()!=str(node,"Attempt")||proof.previous()!=str(node,"Previous")||!proof.fingerprint().same(RecoveryFingerprint::parse(node.at("Source"))))throw std::runtime_error("An original restart ancestor is missing, changed or foreign. All files preserved.");
   pins.push_back(RecoveryJournal::pinRead(sourcePath,*source));if(observe)observe("restart-reopen-source-pinned");
  }
  // Validate the acceptance payload against the exact retained descriptor.
  const auto payload=RestartAcceptanceDescriptor::parsePayload(artifact->text(),checkpoint);for(const auto key:{"Schema","RootOrigin","Job","Attempt","Source","Chain","Decision"})if(payload.at(key).dump()!=data.at(key).dump())throw std::runtime_error("Restart acceptance payload disagrees with its admitted preparation.");
  if(observe)observe("restart-reopen-before-result");if(checkpoint)checkpoint();if(manager.stopping||!windowsPath::equal(windowsPath::key(manager.root),windowsPath::key(root))||exists(other))throw std::runtime_error("The reopening namespace or Manager changed before completion. Files preserved.");
  auto namedRoot=directory(root);if(!sameDirectory(rootName.h,namedRoot.h))throw std::runtime_error("The original restart root name changed before result publication.");
  // No source/catalog body, creator, mutable lease or Manager pointer escapes.
  auto result=std::unique_ptr<ReopenedRestartAcceptance>(new ReopenedRestartAcceptance(std::move(physical),std::move(parents),std::move(accepts),std::move(restarts),std::move(descriptor),path,placement,std::move(artifactPin),std::move(pins)));result->groupedDisposition=std::move(groupFacts);result->retiring=retirement;result->retirementIntents=std::move(intents);return result;
 }
 bool sourcePinsValid()const noexcept{if(sources.size()!=description.json().at("Chain").size()||(groupedDisposition&&!groupedDisposition->isPinned()))return false;for(size_t i=0;i<sources.size();++i){if(sources[i]){if(!sources[i]->isOpen()||sources[i]->hasText())return false;}else{const auto& key=description.json().at("Chain").at(i).at("Attempt").get_ref<const std::string&>();if((!retiring||!retirementIntents.contains(key))&&(!groupedDisposition||!groupedDisposition->covered.count(key)))return false;}}return true;}
public:
 Placement placement()const noexcept{return location;}
 const fs::path& path()const noexcept{return artifactPath;}
 const RestartAcceptanceDescriptor& descriptor()const noexcept{return description;}
 const RecoveryFingerprint& fingerprint()const{return acceptance->fingerprint();}
 size_t sourceCount()const noexcept{return sources.size();}
 bool isPinned()const noexcept{return rootPin&&!ancestry.empty()&&acceptance&&acceptance->isOpen()&&!acceptance->hasText()&&sourcePinsValid();}
};
}
