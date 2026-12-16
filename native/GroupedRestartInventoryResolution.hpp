#pragma once
#include "RestartInventoryResolution.hpp"
#include "AcceptedRestartCohort.hpp"
namespace udm {
// A native consuming operation, separately typed from read-only coverage and
// the sealed independent-source format-six/seven coordinator.
class RestartInventoryResolution::Grouped {
 std::shared_ptr<const AcceptedRestartCohort> cohort;
 const fs::path root;
 const Json inputs,records,preparations;
 Grouped(std::shared_ptr<const AcceptedRestartCohort> owner,fs::path folder,Json scope,Json outcomes,Json acknowledgements)
  :cohort(std::move(owner)),root(std::move(folder)),inputs(std::move(scope)),records(std::move(outcomes)),preparations(std::move(acknowledgements)){}
 static void idle(Manager& manager,bool ownSave=false){
  if(manager.stopping||manager.catalogTransaction||manager.fileInfoDecisionPending||(!ownSave&&!PublicationCatalogProof::resolutionInputsIdle(manager)))throw std::runtime_error("Grouped inventory waits for an idle canonical input scope.");
  auto pending=manager.jobs;std::set<const Job*> seen;
  while(!pending.empty()){auto job=pending.back();pending.pop_back();if(!job)throw std::runtime_error("Unknown grouped inventory consumer.");if(!seen.insert(job.get()).second)continue;if(manager.isActive(job))throw std::runtime_error("An active consumer protects grouped inventory.");auto flag=job->data.find("ConfirmationPending");if(flag!=job->data.end()&&(!flag->is_boolean()||flag->get<bool>()))throw std::runtime_error("A confirmation protects grouped inventory.");if(job->video)pending.push_back(job->video);if(job->audio)pending.push_back(job->audio);}
 }
 static std::unique_ptr<CatalogRootOrigin> actual(Manager& manager){auto saved=RecoveryJournal::snapshot(manager.root/L"state.json");auto physical=CatalogRootOrigin::inspect(manager.root,parseCatalogDocument(saved->text()));if(!physical||(physical->catalogFormat()!=CatalogFormat::GroupedRestart&&physical->catalogFormat()!=CatalogFormat::GroupedSourceRetirement)||!physical->admittedRestarts())throw std::runtime_error("Grouped inventory requires its independently admitted fresh format-eight root.");return physical;}
 static void eligible(Manager& manager,const AcceptedRestartCohort& owner,bool ownSave=false){idle(manager,ownSave);if(!owner.isPinned())throw std::runtime_error("Grouped inventory lost its real final coverage owner.");owner.validate(manager);}
 class ClaimCatalog {
  std::unique_ptr<RecoveryJournal> saved;
  std::unique_ptr<CatalogCompatibility> compatibility;
 public:
  ClaimCatalog(Manager& manager,const AcceptedRestartCohort& owner,RecoveryJournal& before){
   if(!before.snapshotStillNamed(manager.root/L"state.json"))throw std::runtime_error("The actual grouped inventory decision changed before its claim window.");
   compatibility=CatalogCompatibility::pin(manager.root,static_cast<int>(readCatalogFormat(manager.snapshot())));saved=RecoveryJournal::pinRead(manager.root/L"state.json",before);owner.validate(manager);
  }
  void validate()const{if(!saved||!saved->isOpen()||saved->hasText()||!compatibility)throw std::runtime_error("The original grouped inventory claim window lost its pins.");}
 };
public:
 Grouped(const Grouped&)=delete;
 static std::shared_ptr<const Grouped> prepare(Manager& manager,std::shared_ptr<const AcceptedRestartCohort> original,const std::function<void()>& checkpoint={},const std::function<void(const char*)>& observe={}){
  Lock model(manager.mutex);if(!original)throw std::runtime_error("Grouped inventory needs its genuine final coverage owner.");const auto folder=manager.root;if(checkpoint)checkpoint();if(manager.root!=folder)throw std::runtime_error("The grouped input root changed before capture.");eligible(manager,*original);
  auto saved=RecoveryJournal::snapshot(manager.root/L"state.json");auto physical=CatalogRootOrigin::inspect(manager.root,parseCatalogDocument(saved->text()));
  if(!physical||(physical->catalogFormat()!=CatalogFormat::GroupedRestart&&physical->catalogFormat()!=CatalogFormat::GroupedSourceRetirement)||!physical->admittedRestarts())throw std::runtime_error("Grouped inventory requires its independently admitted fresh format-eight root.");
  saved->fingerprint(checkpoint);saved->discardSnapshotText();if(manager.root!=folder)throw std::runtime_error("The grouped input root changed during capture.");if(!PublicationOwnership::idle(manager))throw std::runtime_error("Other publication work owns grouped inventory inputs.");auto discovery=PublicationOwnership::discovery(manager);
  const auto initial=manager.snapshot();if(readCatalogFormat(initial)!=physical->catalogFormat())throw std::runtime_error("A cached older root cannot adopt grouped inventory.");
  const auto scope=RestartResolutionDisposition::inputDigests(initial);const auto inputHash=RecoveryFingerprint::digestBytes(scope.dump());const auto live=RestartLiveProtection::capture(folder,manager.jobs);if(!live.valid())throw std::runtime_error("Uninspectable grouped input graph.");
  const auto resolved=physical->admittedRestarts()->groupedResolutions();
  for(const auto& source:original->sources())if(physical->admittedRestarts()->resolutions().contains(source.attempt))throw std::runtime_error("An independent disposition already owns this grouped source.");
  Json result=Json::object(),acknowledgements=Json::object();std::vector<Item> items;std::map<std::wstring,Handle,windowsPath::Less> parents;std::set<std::string> objects;windowsPath::Keys names;std::map<std::string,std::pair<std::string,size_t>> positions;
  const auto check=[&]{if(checkpoint)checkpoint();idle(manager);if(manager.root!=folder||!discovery.isolatedDiscovery()||!live.matches(folder,manager.jobs)||RestartResolutionDisposition::inputDigests(manager.snapshot())!=scope||!saved->snapshotStillNamed(folder/L"state.json"))throw std::runtime_error("The actual grouped inventory consumer scope or saved object changed.");};
  for(const auto& group:original->groups()){
   check();acknowledgements[group.attempt]=group.descriptorSha256;
   if(resolved.contains(group.attempt)){result[group.attempt]=resolved.at(group.attempt);continue;}
   const auto& head=original->sources().at(group.firstSource);Json row={{"Schema",1},{"Kind","UDM resolved restart group inventory"},{"RootOrigin",initial.at("RootOrigin")},{"Job",original->descriptor().json().at("Job")},{"Attempt",group.attempt},{"Source",head.original.json()},{"Acceptance",group.acceptance.json()},{"PreparationSha256",group.descriptorSha256},{"InputSha256",inputHash},{"Sources",Json::array()}};
   for(size_t i=0;i<group.sourceCount;++i){
    check();const auto& source=original->sources().at(group.firstSource+i);auto journal=RecoveryJournal::snapshot(folder/L"restarts"/wide(source.attempt+".json"));
    if(!journal->fingerprint(checkpoint).same(source.original))throw std::runtime_error("An original grouped source changed.");check();auto draft=parseRestartRecord(journal->text());
    if(yes(draft,"Committed")||str(draft,"Id")!=str(row,"Job")||str(draft,"Attempt")!=source.attempt||str(draft.at("Before"),"RestartAttempt")!=source.previous)throw std::runtime_error("The grouped source lost its actual original ancestry.");
    const auto parts=plain(str(draft,"Parts"));const auto& before=draft.at("Before");const auto prior=str(before,"RestartAttempt");const auto beforeParts=str(before,"PartsFolder").empty()?folder/L"parts"/wide(str(draft,"Id")):plain(str(before,"PartsFolder"));
    if(!windowsPath::equal(windowsPath::key(parts),windowsPath::key(beforeParts))||parts.filename()!=wide(prior.empty()?str(draft,"Id"):prior)||(!windowsPath::equal(windowsPath::key(parts.parent_path()),windowsPath::key(folder/L"parts"))&&!windowsPath::equal(parts.parent_path().filename().wstring(),L"UDM-parts")))throw std::runtime_error("Grouped inventory is outside its declared original generation.");
    Json outcome={{"Attempt",source.attempt},{"Previous",source.previous},{"Source",source.original.json()},{"InventorySha256",RecoveryFingerprint::digestBytes(Json{{"Parts",draft.at("Parts")},{"Files",draft.at("Files")}}.dump())},{"Files",draft.at("Files").size()},{"Counts",{{"Deleted",0},{"Missing",0},{"Foreign",0}}}};
    positions.emplace(source.attempt,std::make_pair(group.attempt,i));const bool present=pinParents(parts,parents);
    for(const auto& file:draft.at("Files")){
     if(items.size()>=RestartResolutionRecord::maximumFiles||!file.contains("Identity")||file.at("Identity").is_null()||num(file.at("Identity"),"Size",-1)!=num(file,"Size"))throw std::runtime_error("Grouped inventory requires bounded complete original identities.");
     const auto& expected=file.at("Identity");const auto identity=expected.at("Volume").dump()+":"+expected.at("Id").dump();const auto path=parts/wide(str(file,"Name"));
     if(!objects.insert(identity).second||!names.insert(windowsPath::key(path)).second)throw std::runtime_error("Grouped original inventories alias an object or name.");
     items.emplace_back(path,expected,source.attempt);auto& item=items.back();
     if(live.protects(path)||historyProtectsPath(manager,path))throw std::runtime_error("Current or saved provenance protects grouped original bytes.");
     if(!present){item.outcome="Missing";continue;}
     item.claim.h=CreateFileW(path.c_str(),FILE_READ_ATTRIBUTES|DELETE,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
     if(!item.claim){if(missing(GetLastError())){item.outcome="Missing";continue;}throw std::runtime_error("Grouped original inventory is busy or unavailable.");}
     const auto identityNow=stableFileIdentity(item.claim.h);if(identityNow.is_null())throw std::runtime_error("Grouped inventory preserves linked or pending objects.");
     if(identityNow.dump()!=expected.dump()){item.outcome="Foreign";Handle release;std::swap(release.h,item.claim.h);}
    }
    row["Sources"].push_back(std::move(outcome));
   }
   result[group.attempt]=std::move(row);
  }
  if(observe)observe("group-resolution-preflight-ready");check();eligible(manager,*original);ClaimCatalog catalog(manager,*original,*saved);catalog.validate();
  for(auto& item:items){
   if(observe)observe("group-resolution-before-file");check();catalog.validate();
   if(item.claim){if(live.protects(item.path)||historyProtectsPath(manager,item.path)||stableFileIdentity(item.claim.h).dump()!=item.expected.dump())throw std::runtime_error("A grouped original object or consumer changed before deletion.");FILE_DISPOSITION_INFO disposition{TRUE};if(!SetFileInformationByHandle(item.claim.h,FileDispositionInfo,&disposition,sizeof(disposition)))throw std::runtime_error("Cannot retire a claimed grouped inventory file.");if(!CloseHandle(item.claim.h))throw std::runtime_error("Cannot close a retired grouped inventory file.");item.claim.h=INVALID_HANDLE_VALUE;item.outcome="Deleted";}
   const auto& position=positions.at(item.attempt);auto& count=result.at(position.first).at("Sources").at(position.second).at("Counts").at(item.outcome);count=count.get<i64>()+1;if(observe)observe("group-resolution-file-retired");
  }
  if(observe)observe("group-resolution-before-result");check();eligible(manager,*original);catalog.validate();
  for(const auto& row:result)RestartGroupedResolutionRecord::validate(row,initial.at("RestartAcceptancePreparations"));
  return std::shared_ptr<const Grouped>(new Grouped(std::move(original),folder,scope,std::move(result),std::move(acknowledgements)));
 }
 static std::shared_ptr<const Grouped> prepareAccepted(Manager& manager,const std::string& attempt,const std::function<void()>& checkpoint={},const std::function<void(const char*)>& observe={}){Lock model(manager.mutex);auto owner=std::shared_ptr<const AcceptedRestartCohort>(AcceptedRestartCohort::open(manager,attempt,checkpoint));return prepare(manager,std::move(owner),checkpoint,observe);}
 const Json& resolvedRecords()const noexcept{return records;}
 static bool commit(Manager& manager,std::shared_ptr<const Grouped> owner,const std::function<void()>& checkpoint={},const std::function<void(const char*)>& observe={}){
  Lock model(manager.mutex);if(checkpoint)checkpoint();if(!owner)throw std::runtime_error("Grouped inventory persistence requires its actual consuming owner.");eligible(manager,*owner->cohort);
  if(!PublicationOwnership::idle(manager)||manager.root!=owner->root||RestartResolutionDisposition::inputDigests(manager.snapshot())!=owner->inputs)throw std::runtime_error("The grouped consuming owner lost its input scope.");
  const auto durable=actual(manager)->admittedRestarts()->groupedResolutions();bool complete=true;
  for(auto row=owner->records.begin();row!=owner->records.end();++row)if(!durable.contains(row.key()))complete=false;else if(durable.at(row.key()).dump()!=row->dump())throw std::runtime_error("A conflicting durable group already closes this inventory.");
  if(complete)return true;
  if(observe)observe("group-resolution-before-enrollment");if(checkpoint)checkpoint();eligible(manager,*owner->cohort);
  if(manager.root!=owner->root||RestartResolutionDisposition::inputDigests(manager.snapshot())!=owner->inputs)throw std::runtime_error("Grouped inputs changed before native enrollment.");
  const auto key=RestartGroupedResolutionRecord::key;const auto prior=manager.state.find(key);const bool had=prior!=manager.state.end();Json previous=had?*prior:Json::object(),next=previous;
  for(auto row=owner->records.begin();row!=owner->records.end();++row){if(next.contains(row.key())&&next.at(row.key()).dump()!=row->dump())throw std::runtime_error("A conflicting pending group owns this inventory.");next[row.key()]=row.value();}
  RestartResolutionDisposition disposition(manager.snapshot(),str(owner->cohort->descriptor().json(),"Job"),owner->records,owner->preparations,key);manager.state[key]=std::move(next);PublicationCatalogProof::Lease proof;
  try{proof=PublicationCatalogProof::prepareRetainedResolution(manager,disposition,owner);}catch(...){if(had)manager.state[key]=std::move(previous);else manager.state.erase(key);throw;}
  std::exception_ptr failure;
  try{if(observe)observe("group-resolution-before-save");if(checkpoint)checkpoint();eligible(manager,*owner->cohort,true);if(!PublicationOwnership::idle(manager)||manager.root!=owner->root||RestartResolutionDisposition::inputDigests(manager.snapshot())!=owner->inputs)throw std::runtime_error("Grouped inputs changed before actual containing save.");manager.save();}catch(...){failure=std::current_exception();}
  const bool accepted=proof.resolve();proof.release();if(!accepted){if(had)manager.state[key]=std::move(previous);else manager.state.erase(key);if(failure)std::rethrow_exception(failure);throw std::runtime_error("Grouped inventory outcome was not durably acknowledged.");}
  if(failure)manager.storageError.clear();if(observe)observe("group-resolution-acknowledged");return true;
 }
};
using GroupedRestartInventoryResolution=RestartInventoryResolution::Grouped;
}
