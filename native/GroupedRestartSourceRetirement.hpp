#pragma once
#include "RestartSourceRetirement.hpp"
#include "AcceptedRestartCohort.hpp"
namespace udm {
// The existing trusted native source owner has a separately typed group route.
// No generic JSON caller, readonly coverage owner or old format grants deletion.
class RestartSourceRetirement::Grouped:public std::enable_shared_from_this<RestartSourceRetirement::Grouped> {
 std::unique_ptr<AcceptedRestartCohort> cohort;
 const fs::path root;const Json inputs;const RestartLiveProtection::Image live;
 Json intents=Json::object(),outcomes=Json::object(),preparations=Json::object();
 std::vector<std::unique_ptr<RecoveryJournal::PinnedRetirement>> originals;
 std::vector<std::string> observed;
 std::atomic<Phase> progress{Phase::Prepared};std::atomic_bool busy{false};
 Grouped(std::unique_ptr<AcceptedRestartCohort> facts,fs::path folder,Json scope,RestartLiveProtection::Image image):cohort(std::move(facts)),root(std::move(folder)),inputs(std::move(scope)),live(std::move(image)){}
 static std::unique_ptr<CatalogRootOrigin> actual(Manager& manager){auto saved=RecoveryJournal::snapshot(manager.root/L"state.json");auto physical=CatalogRootOrigin::inspect(manager.root,parseCatalogDocument(saved->text()));if(!physical||physical->catalogFormat()!=CatalogFormat::GroupedSourceRetirement||!physical->admittedRestarts())throw std::runtime_error("Grouped source retirement needs its independently admitted fresh format-nine root.");return physical;}
 class ClaimCatalog {
  std::unique_ptr<RecoveryJournal> containing;std::unique_ptr<CatalogRootOrigin> physical;std::unique_ptr<CatalogCompatibility> compatibility;
 public:
  ClaimCatalog(Manager& manager,const AcceptedRestartCohort& owner,const Json& intents){owner.validate(manager);auto saved=RecoveryJournal::snapshot(manager.root/L"state.json");physical=CatalogRootOrigin::inspect(manager.root,parseCatalogDocument(saved->text()));if(!physical||physical->catalogFormat()!=CatalogFormat::GroupedSourceRetirement||!physical->admittedRestarts()||physical->admittedRestarts()->physicalRoot()!=owner.head->rootPin->admittedRestarts()->physicalRoot())throw std::runtime_error("No actual grouped source claim window.");const auto& ledger=*physical->admittedRestarts();for(const auto& group:owner.groups())if(!ledger.preparations().contains(group.attempt)||RecoveryFingerprint::digestBytes(ledger.preparations().at(group.attempt).dump())!=group.descriptorSha256)throw std::runtime_error("A grouped source claim lost its genuine covering head.");for(auto row=intents.begin();row!=intents.end();++row)if(!ledger.groupedSourceRetirements().contains(row.key())||ledger.groupedSourceRetirements().at(row.key()).dump()!=row->dump())throw std::runtime_error("A grouped source claim lost its actual durable intent.");compatibility=CatalogCompatibility::pin(manager.root,9);containing=RecoveryJournal::pinRead(manager.root/L"state.json",*saved);}
  void validate(const fs::path& root)const{if(!containing||!containing->isOpen()||containing->hasText()||!compatibility)throw std::runtime_error("The grouped source claim lost its actual containing pins.");auto named=ReopenedRestartAcceptance::directory(root);Handle rights(CreateFileW(root.c_str(),FILE_LIST_DIRECTORY|FILE_READ_ATTRIBUTES|READ_CONTROL,FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,OPEN_EXISTING,FILE_FLAG_BACKUP_SEMANTICS|FILE_FLAG_OPEN_REPARSE_POINT,nullptr));if(!rights||!ReopenedRestartAcceptance::sameDirectory(named.h,rights.h)||CatalogRootOrigin::physicalIdentity(rights.h)!=physical->admittedRestarts()->physicalRoot())throw std::runtime_error("The grouped source claim changed its physical root or owner.");}
 };
 void eligible(Manager& manager,bool saving=false,const PublicationOwnership* discovery=nullptr,const ClaimCatalog* catalog=nullptr)const{
  if(!live.valid()||!live.matches(root,manager.jobs)||manager.stopping||manager.root!=root||manager.catalogTransaction||manager.fileInfoDecisionPending||(discovery?!discovery->isolatedDiscovery():!PublicationOwnership::idle(manager))||(!saving&&!PublicationCatalogProof::resolutionInputsIdle(manager))||RestartGroupedSourceRecord::inputDigests(manager.snapshot())!=inputs)throw std::runtime_error("The grouped source retirement consumer scope changed.");
  auto pending=manager.jobs;std::set<const Job*> seen;while(!pending.empty()){auto job=pending.back();pending.pop_back();if(!job)throw std::runtime_error("Unknown grouped source consumer.");if(!seen.insert(job.get()).second)continue;if(manager.isActive(job))throw std::runtime_error("An active consumer protects grouped source journals.");if(job->video)pending.push_back(job->video);if(job->audio)pending.push_back(job->audio);}
  if(catalog)catalog->validate(root);else cohort->validate(manager);
 }
 bool save(Manager& manager,const char* key,const Json& rows,const std::shared_ptr<Grouped>& lifetime,const std::function<void()>& checkpoint,const std::function<void(const char*)>& observe){
  eligible(manager);const auto physical=actual(manager);const auto& durable=physical->admittedRestarts()->dispositions(key);bool complete=true;for(auto row=rows.begin();row!=rows.end();++row)if(!durable.contains(row.key()))complete=false;else if(durable.at(row.key()).dump()!=row->dump())throw std::runtime_error("A conflicting grouped source disposition owns this head.");if(complete)return true;
  if(checkpoint)checkpoint();eligible(manager);const auto prior=manager.state.find(key);const bool had=prior!=manager.state.end();Json previous=had?*prior:Json::object(),next=previous;for(auto row=rows.begin();row!=rows.end();++row){if(next.contains(row.key())&&next.at(row.key()).dump()!=row->dump())throw std::runtime_error("A conflicting pending grouped source disposition owns this head.");next[row.key()]=row.value();}
  RestartResolutionDisposition disposition(manager.snapshot(),str(cohort->descriptor().json(),"Job"),rows,preparations,key);manager.state[key]=std::move(next);PublicationCatalogProof::Lease proof;
  try{proof=PublicationCatalogProof::prepareRetainedResolution(manager,disposition,lifetime);}catch(...){if(had)manager.state[key]=std::move(previous);else manager.state.erase(key);throw;}
  std::exception_ptr failure;try{if(observe)observe(key==RestartGroupedSourceRecord::intentsKey?"group-source-before-intent-save":"group-source-before-outcome-save");if(checkpoint)checkpoint();eligible(manager,true);manager.save();}catch(...){failure=std::current_exception();}const bool accepted=proof.resolve();proof.release();
  if(!accepted){if(had)manager.state[key]=std::move(previous);else manager.state.erase(key);if(failure)std::rethrow_exception(failure);throw std::runtime_error("The grouped source disposition was not durably acknowledged.");}if(failure)manager.storageError.clear();return true;
 }
public:
 Grouped(const Grouped&)=delete;
 static std::shared_ptr<Grouped> prepare(Manager& manager,const std::string& attempt,const std::function<void()>& checkpoint={},const std::function<void(const char*)>& observe={}){
  Lock model(manager.mutex);continuationIdle(manager);if(checkpoint)checkpoint();auto physical=actual(manager);auto facts=AcceptedRestartCohort::openImpl(manager,attempt,checkpoint,{},true);auto result=std::shared_ptr<Grouped>(new Grouped(std::move(facts),manager.root,RestartGroupedSourceRecord::inputDigests(manager.snapshot()),RestartLiveProtection::capture(manager.root,manager.jobs)));result->eligible(manager);const auto& ledger=*physical->admittedRestarts();const auto inputHash=RecoveryFingerprint::digestBytes(result->inputs.dump());result->originals.resize(result->cohort->sourceCount());result->observed.resize(result->cohort->sourceCount());
  for(const auto& group:result->cohort->groups()){
   if(checkpoint)checkpoint();const auto& key=group.attempt;if(!ledger.groupedResolutions().contains(key))throw std::runtime_error("Grouped source retirement waits for every actual covering inventory closure.");const auto& resolved=ledger.groupedResolutions().at(key);const auto& prepared=ledger.preparations().at(key);result->preparations[key]=group.descriptorSha256;
   if(ledger.groupedSourceRetirements().contains(key))result->intents[key]=ledger.groupedSourceRetirements().at(key);
   if(ledger.groupedRetiredSources().contains(key)){result->outcomes[key]=ledger.groupedRetiredSources().at(key);for(size_t j=0;j<group.sourceCount;++j)result->observed[group.firstSource+j]=str(result->outcomes.at(key).at("Sources").at(j),"Outcome");continue;}
   if(result->intents.contains(key)&&str(result->intents.at(key),"InputSha256")!=inputHash)throw std::runtime_error("Pending grouped retirement belongs to changed consumer inputs.");
   for(size_t j=0;j<group.sourceCount;++j){if(checkpoint)checkpoint();const auto i=group.firstSource+j;const auto& source=result->cohort->sources().at(i);auto& pin=result->cohort->head->sources.at(i);const auto path=manager.root/L"restarts"/wide(source.attempt+".json");
    if(!pin){if(!result->intents.contains(key))throw std::runtime_error("An absent grouped original has no durable intent.");result->observed[i]=ReopenedRestartAcceptance::exists(path)?"Foreign":"Missing";continue;}
    if(result->live.protects(path)||historyProtectsPath(manager,path))throw std::runtime_error("Current or saved provenance protects a grouped source journal.");auto journal=RecoveryJournal::snapshot(path);if(!journal->fingerprint(checkpoint).same(source.original))throw std::runtime_error("An original grouped source changed before intent.");const auto draft=parseRestartRecord(journal->text());const auto digest=RecoveryFingerprint::digestBytes(Json{{"Parts",draft.at("Parts")},{"Files",draft.at("Files")}}.dump());const auto& closure=resolved.at("Sources").at(j);if(str(closure,"InventorySha256")!=digest||num(closure,"Files")!=static_cast<i64>(draft.at("Files").size()))throw std::runtime_error("The actual group closure does not close this original source inventory.");
   }
   if(!result->intents.contains(key)){Json row={{"Schema",1},{"Kind","UDM retiring restart group sources"},{"RootOrigin",prepared.at("RootOrigin")},{"Job",prepared.at("Job")},{"Attempt",key},{"Source",prepared.at("Source")},{"Acceptance",prepared.at("Acceptance")},{"PreparationSha256",group.descriptorSha256},{"ResolutionSha256",RecoveryFingerprint::digestBytes(resolved.dump())},{"InputSha256",inputHash},{"Sources",resolved.at("Sources")}};RestartGroupedSourceRecord::intent(row,prepared,resolved,ledger.preparations());result->intents[key]=std::move(row);}
  }
  if(result->outcomes.size()==result->cohort->acceptanceCount())result->progress.store(Phase::Durable,std::memory_order_release);if(observe)observe("group-source-prepared");if(checkpoint)checkpoint();result->eligible(manager);return result;
 }
 void retire(Manager& manager,const std::function<void()>& checkpoint={},const std::function<void(const char*)>& observe={}){
  auto lifetime=shared_from_this();Guard operation(busy);Lock model(manager.mutex);if(checkpoint)checkpoint();eligible(manager);if(progress.load(std::memory_order_acquire)==Phase::Durable)return;
  save(manager,RestartGroupedSourceRecord::intentsKey,intents,lifetime,checkpoint,observe);
  // Acquire the actual newly acknowledged typed source-slot authority, then
  // release the previous independent read pins before bridging original claims.
  if(progress.load(std::memory_order_acquire)<Phase::IntentAccepted){const auto attempt=str(cohort->descriptor().json(),"Attempt");cohort=AcceptedRestartCohort::openImpl(manager,attempt,checkpoint,{},true);progress.store(Phase::IntentAccepted,std::memory_order_release);}
  if(observe)observe("group-source-intent-acknowledged");if(checkpoint)checkpoint();eligible(manager);
  {auto discovery=PublicationOwnership::discovery(manager);ClaimCatalog catalog(manager,*cohort,intents);
   for(size_t i=0;i<cohort->sourceCount();++i)if(cohort->head->sources[i]&&!originals[i])originals[i]=RecoveryJournal::preparePinnedRetirement(cohort->head->sources[i],root/L"restarts"/wide(cohort->sources().at(i).attempt+".json"));
   try{for(auto& source:originals)if(source&&!source->claim)source->acquire();}catch(...){for(auto& source:originals)if(source&&!source->disposed)source->release(source->claim);throw;}
   if(observe)observe("group-source-claims-ready");if(checkpoint)checkpoint();eligible(manager,false,&discovery,&catalog);
   for(size_t i=0;i<cohort->sourceCount();++i){const auto& source=cohort->sources().at(i);if(outcomes.contains(cohort->groups().at(source.group).attempt))continue;if(observe)observe("group-source-before-source");if(checkpoint)checkpoint();eligible(manager,false,&discovery,&catalog);if(originals[i]){const auto path=root/L"restarts"/wide(source.attempt+".json");if(originals[i]->outcome.empty()&&!originals[i]->disposed&&(live.protects(path)||historyProtectsPath(manager,path)))throw std::runtime_error("A current consumer protects a claimed grouped source.");originals[i]->finish();observed[i]=originals[i]->outcome;}if(observed[i].empty())throw std::logic_error("No actual grouped source outcome.");if(observe)observe("group-source-source-handled");}
  }
  for(const auto& group:cohort->groups())if(!outcomes.contains(group.attempt)){const auto& intent=intents.at(group.attempt);Json row={{"Schema",1},{"Kind","UDM retired restart group sources"},{"RootOrigin",intent.at("RootOrigin")},{"Job",intent.at("Job")},{"Attempt",intent.at("Attempt")},{"Source",intent.at("Source")},{"Acceptance",intent.at("Acceptance")},{"PreparationSha256",intent.at("PreparationSha256")},{"IntentSha256",RecoveryFingerprint::digestBytes(intent.dump())},{"Sources",Json::array()}};for(size_t j=0;j<group.sourceCount;++j){const auto i=group.firstSource+j;const auto& source=cohort->sources().at(i);row["Sources"].push_back({{"Attempt",source.attempt},{"Previous",source.previous},{"Source",source.original.json()},{"Outcome",observed[i]}});}outcomes[group.attempt]=std::move(row);}
  progress.store(Phase::SourcesHandled,std::memory_order_release);if(observe)observe("group-source-before-outcome");if(checkpoint)checkpoint();eligible(manager);save(manager,RestartGroupedSourceRecord::outcomesKey,outcomes,lifetime,checkpoint,observe);progress.store(Phase::Durable,std::memory_order_release);if(observe)observe("group-source-durable");
 }
 Phase phase()const noexcept{return progress.load(std::memory_order_acquire);}
 const Json& retiringRecords()const noexcept{return intents;}
 const Json& retiredRecords()const{if(phase()!=Phase::Durable)throw std::logic_error("Grouped outcomes are exposed only after durable completion.");return outcomes;}
};
using GroupedRestartSourceRetirement=RestartSourceRetirement::Grouped;
}
