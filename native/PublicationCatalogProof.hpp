#pragma once
#include "Core.hpp"
#include "WindowsPath.hpp"
#include "CatalogFormat.hpp"
#include "HistoryRemovalReceipt.hpp"
#include "HistoryRemovalPlan.hpp"
#include "CatalogAdmissionRegistry.hpp"
#include "RestartCatalogDisposition.hpp"
#include "RestartResolutionDisposition.hpp"
#include <limits>
#include <unordered_map>
#include <string_view>
#include <cmath>
namespace udm {
class HistoryRemovalPersistence;
class RemovalPreferencesPersistence;
// In-process evidence tied to the exact serialized catalog snapshot. Neither
// an ID nor an unrelated newer sequence can acknowledge a publication.
class PublicationCatalogProof {
 friend class HistoryRemovalPersistence;
 friend class RemovalPreferencesPersistence;
 friend class RetainedRestartPublication;
 friend class EnclosingRestartPublication;
 friend class RestartInventoryResolution;
 friend class RestartSourceRetirement;
public:
 struct RecoveryRow {Json before,after;bool inCatalog=true;};
 // Exact mode binds the complete typed serialized job, including unchanged
 // metadata and nested tracks. Delta controls retain their existing contract.
 struct ControlRow {const Json& before;const Json& after;bool inCatalog=true;bool exact=false;};
 struct ReceiptRow {const std::string& token;const Json* after=nullptr;};
 struct SettingsRow {const Json& before;const Json& after;};
 // nullptr binds absence; a pointer to JSON null binds a present null value.
 // Outcome evidence only: root bindings do not validate a new disk protocol.
 struct RootRow {std::string key;const Json* after=nullptr;};
private:
 // Windows job/parts identifiers share one hexadecimal namespace. Fold for
 // comparison only; serialized IDs and complete typed row values stay exact.
 static constexpr unsigned char idByte(unsigned char value)noexcept{return value>='A'&&value<='F'?static_cast<unsigned char>(value+('a'-'A')):value;}
 struct IdEqual {bool operator()(std::string_view a,std::string_view b)const noexcept{if(a.size()!=b.size())return false;for(size_t i=0;i<a.size();++i)if(idByte(static_cast<unsigned char>(a[i]))!=idByte(static_cast<unsigned char>(b[i])))return false;return true;}};
 struct IdLess {bool operator()(std::string_view a,std::string_view b)const noexcept{const auto count=std::min(a.size(),b.size());for(size_t i=0;i<count;++i){const auto left=idByte(static_cast<unsigned char>(a[i])),right=idByte(static_cast<unsigned char>(b[i]));if(left!=right)return left<right;}return a.size()<b.size();}};
 struct IdHash {size_t operator()(std::string_view value)const noexcept{size_t hash=static_cast<size_t>(sizeof(size_t)==8?14695981039346656037ull:2166136261u);const auto prime=static_cast<size_t>(sizeof(size_t)==8?1099511628211ull:16777619u);for(const unsigned char c:value){hash^=idByte(c);hash*=prime;}return hash;}};
 using JobIds=std::set<std::string,IdLess>;
 static bool jobId(const std::string& value){return value.size()==32&&std::all_of(value.begin(),value.end(),[](char c){return(c>='0'&&c<='9')||(c>='a'&&c<='f')||(c>='A'&&c<='F');});}
 static bool sameRootValue(const Json& left,const Json& right){
  const auto scalar=[](const Json& a,const Json& b){
   if(a.is_binary()||b.is_binary()||a.is_discarded()||b.is_discarded())return false;
   if((a.is_number_float()&&!std::isfinite(a.get<double>()))||(b.is_number_float()&&!std::isfinite(b.get<double>())))return false;
   if(a.is_number_integer()&&b.is_number_integer()){
    if(a.is_number_unsigned()==b.is_number_unsigned())return a==b;
    const auto& signedValue=a.is_number_unsigned()?b:a;const auto& unsignedValue=a.is_number_unsigned()?a:b;const auto value=signedValue.get<i64>();
    return value>=0&&static_cast<unsigned long long>(value)==unsignedValue.get<unsigned long long>();
   }return a.type()==b.type()&&a==b;
  };
  if(!left.is_structured()||!right.is_structured())return scalar(left,right);
  std::vector<std::pair<const Json*,const Json*>> pending{{&left,&right}};
  while(!pending.empty()){const auto [a,b]=pending.back();pending.pop_back();
   if(!a->is_structured()||!b->is_structured()){if(!scalar(*a,*b))return false;continue;}
   if(a->type()!=b->type())return false;
   if(a->is_object()){if(a->size()!=b->size())return false;for(auto i=a->begin();i!=a->end();++i){auto j=b->find(i.key());if(j==b->end())return false;pending.emplace_back(&i.value(),&j.value());}}
   else if(a->is_array()){if(a->size()!=b->size())return false;for(size_t i=0;i<a->size();++i)pending.emplace_back(&a->at(i),&b->at(i));}
   else if(*a!=*b)return false;
  }return true;
 }
 static bool rootKey(const std::string& key){
  if(key.empty()||key.size()>64||!std::all_of(key.begin(),key.end(),[](char c){return(c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='_';}))return false;
  static const std::set<std::string> reserved{"Schema","RootOrigin","RootProtocol","RestartProtocol","Settings","Downloads","Queues","Projects","BrowserCaptures","HistoryRemovals","PublicationReceipts","DuplicateDecisions"};return !reserved.count(key);
 }
 struct RecoveryBinding {Json values=Json::object();std::set<std::string> absent;std::string id;bool inCatalog=true,exact=false;};
 template<class Row>static RecoveryBinding recoveryBinding(const Row& row,bool control=false,bool exact=false){
  RecoveryBinding result;result.id=str(row.after,"Id");result.inCatalog=row.inCatalog;
  if(result.id!=str(row.before,"Id")||!jobId(result.id))throw std::runtime_error("Invalid recovery catalog identity.");
  // A control absence proves only that this exact ID is gone from the whole
  // catalog forest. It grants no file authority; malformed legacy destinations
  // must not prevent removing history. Present controls and recovery still
  // require a valid destination before accepting any row binding.
  if(!(control&&!row.inCatalog)&&(!fs::path(wide(str(row.after,"Folder"))).is_absolute()||str(row.after,"FileName").empty()||safeName(str(row.after,"FileName"))!=str(row.after,"FileName")))throw std::runtime_error("Invalid recovery catalog binding.");
  if(exact&&row.inCatalog){if(!sameRootValue(row.after,row.after))throw std::runtime_error("An exact control needs supported JSON values.");result.values=row.after;result.exact=true;return result;}
  for(auto it=row.after.begin();it!=row.after.end();++it)if(!row.before.contains(it.key())||row.before.at(it.key())!=it.value())result.values[it.key()]=it.value();
  for(auto it=row.before.begin();it!=row.before.end();++it)if(!row.after.contains(it.key()))result.absent.insert(it.key());
  for(const char* key:{"Id","Folder","FileName","Status"}){if(row.after.contains(key))result.values[key]=row.after.at(key);else result.absent.insert(key);}
  if(!control)for(const char* key:{"Size","Received","Sha256","Finished","PublicationCommitId"}){if(row.after.contains(key))result.values[key]=row.after.at(key);else result.absent.insert(key);}
  return result;
 }
 static bool recoveryRowMatches(const RecoveryBinding& expected,const Json& row){if(expected.exact)return sameRootValue(expected.values,row);for(auto it=expected.values.begin();it!=expected.values.end();++it)if(!row.contains(it.key())||row.at(it.key())!=it.value())return false;for(const auto& key:expected.absent)if(row.contains(key))return false;return true;}
 static bool containsRecoveryRow(const Json& catalog,const RecoveryBinding& expected){
  auto downloads=catalog.find("Downloads");if(downloads==catalog.end()||!downloads->is_array())return false;std::vector<const Json*> pending;for(const auto& row:*downloads)pending.push_back(&row);size_t count=0;bool matches=false;
  while(!pending.empty()){const auto& row=*pending.back();pending.pop_back();if(!row.is_object())continue;if(IdEqual{}(str(row,"Id"),expected.id)){++count;matches=recoveryRowMatches(expected,row);}for(const char* key:{"Video","Audio"})if(row.contains(key)&&row.at(key).is_object())pending.push_back(&row.at(key));}
  return expected.inCatalog?count==1&&matches:count==0;
 }
 static constexpr const char* restartPreparationKey="RestartAcceptancePreparations";
 struct RestartFloor {
  std::shared_ptr<const RestartCatalogDisposition> disposition;Json descriptor;size_t bytes;unsigned long long accepted=0;
  RestartFloor(std::shared_ptr<const RestartCatalogDisposition> value,const Json& record):disposition(std::move(value)),descriptor(record),bytes(record.dump().size()){}
 };
 struct RestartFloors {std::map<std::string,std::shared_ptr<RestartFloor>> rows;size_t bytes=0;std::weak_ptr<const void> lifetime;};
 struct ResolutionFloor {Json record;std::string origin,ledgerKey;unsigned long long accepted=0;ResolutionFloor(Json row,std::string key):record(std::move(row)),origin(str(record,"RootOrigin")),ledgerKey(std::move(key)){} };
 struct ResolutionFloors {std::map<std::string,std::shared_ptr<ResolutionFloor>> rows;std::weak_ptr<const void> lifetime;};
 struct Entry {std::shared_ptr<const void> enclosingGroup;std::shared_ptr<const void> resolutionOwner;std::shared_ptr<const RestartResolutionDisposition> resolutionDisposition;std::vector<std::shared_ptr<ResolutionFloor>> resolutionFloors;std::shared_ptr<const void> restartOwner;std::shared_ptr<RestartFloor> restartFloor;std::shared_ptr<const RestartCatalogDisposition> restartDisposition;std::vector<RecoveryBinding> recovery;Json recoveryReceipt;Json retiredReceipts;Json controlQueues,controlRoot,controlProjects,controlCaptures,controlHistory,controlSettings;std::set<std::string> controlSettingsAbsent;std::set<std::string> controlRootAbsent;JobIds exactGraphIds,topLevelJobs;bool control=false;Json expected,related;std::string id,job,relatedJob;JobIds retirementJobs;std::set<std::string> ownedRoots;std::atomic<unsigned long long> durable{0};size_t captures=0;bool owner=true,resolving=false,receipt=false;std::shared_ptr<const HistoryRemovalPlan> privateRemoval;Json privateHistoryBefore;std::string privateHistoryId;bool privateHistoryInstalled=false,privateSettings=false;Json privateSettingsBefore;explicit Entry(Json row,bool privateReceipt):expected(std::move(row)),id(str(expected,"PublicationCommitId")),job(str(expected,"Id")),receipt(privateReceipt){};};
 static bool rootConflict(const Entry& left,const Entry& right){
  const auto resolutionLedger=[](const Entry& entry){for(auto key:{RestartResolutionRecord::key,RestartSourceRecord::intentsKey,RestartSourceRecord::outcomesKey,RestartGroupedResolutionRecord::key,RestartGroupedSourceRecord::intentsKey,RestartGroupedSourceRecord::outcomesKey})if(entry.controlRoot.contains(key)||entry.controlRootAbsent.count(key))return true;return false;};
  if((!left.resolutionFloors.empty()&&resolutionLedger(right))||(!right.resolutionFloors.empty()&&resolutionLedger(left)))return true;
  const auto ledger=[](const Entry& entry){return entry.controlRoot.contains(restartPreparationKey)||entry.controlRootAbsent.count(restartPreparationKey);};
  if((left.restartFloor&&ledger(right))||(right.restartFloor&&ledger(left))||(left.restartFloor&&right.restartFloor&&left.restartFloor->disposition->attempt==right.restartFloor->disposition->attempt))return true;
  const auto overlaps=[&](const std::string& key){const bool a=left.controlRoot.contains(key),b=right.controlRoot.contains(key);const bool absent=right.controlRootAbsent.count(key)!=0;if(!b&&!absent)return false;return left.ownedRoots.count(key)||right.ownedRoots.count(key)||a!=b||(a&&!sameRootValue(left.controlRoot.at(key),right.controlRoot.at(key)));};
  for(auto i=left.controlRoot.begin();i!=left.controlRoot.end();++i)if(overlaps(i.key()))return true;for(const auto& key:left.controlRootAbsent)if(overlaps(key))return true;return false;
 }
 static bool privatePending(const Entry& entry){return entry.privateSettings||!entry.privateHistoryId.empty();}
 static Json projectRemovalPreferences(const Json& settings,const Entry& entry){
  if(!settings.is_object())throw std::runtime_error("Invalid current removal preferences.");Json next=settings;for(auto i=entry.controlSettings.begin();i!=entry.controlSettings.end();++i){auto current=settings.find(i.key());const bool unchanged=entry.privateSettingsBefore.contains(i.key())?(current!=settings.end()&&*current==entry.privateSettingsBefore.at(i.key())):current==settings.end();if(!unchanged&&(current==settings.end()||*current!=i.value()))throw std::runtime_error("A newer preference owns this confirmation change.");next[i.key()]=i.value();}return next;
 }
 static bool references(const Entry& entry,const std::string& job){return !job.empty()&&(IdEqual{}(entry.job,job)||IdEqual{}(entry.relatedJob,job)||entry.retirementJobs.count(job));}
 static bool overlaps(const Entry& left,const Entry& right){if(references(left,right.job)||references(left,right.relatedJob))return true;for(const auto& job:right.retirementJobs)if(references(left,job))return true;return false;}
 struct State {std::mutex mutex;std::condition_variable changed;std::map<const Manager*,std::map<std::string,std::shared_ptr<Entry>>> entries;std::atomic<size_t> removalCount{0},restartFloorCount{0};std::map<const Manager*,RestartFloors> restartFloors;std::map<const Manager*,ResolutionFloors> resolutionFloors;std::map<const Manager*,std::shared_ptr<const RestartResolutionDisposition>> resolutionEnrollment;std::map<const Manager*,std::shared_ptr<const RestartCatalogDisposition>> restartEnrollment;};
 static State& state(){static auto* value=new State;return *value;}
 static void retire(State& state,const Manager* manager,const std::shared_ptr<Entry>& entry){if(entry->owner||entry->captures||(privatePending(*entry)&&!entry->privateHistoryInstalled&&entry->durable.load(std::memory_order_acquire)))return;auto found=state.entries.find(manager);if(found==state.entries.end())return;auto item=found->second.find(entry->id);if(item!=found->second.end()&&item->second==entry){if(entry->privateRemoval)state.removalCount.fetch_sub(1,std::memory_order_release);found->second.erase(item);}if(found->second.empty())state.entries.erase(found);
  if(!entry->resolutionFloors.empty()){auto floors=state.resolutionFloors.find(manager);if(floors!=state.resolutionFloors.end()){for(const auto& floor:entry->resolutionFloors)if(!floor->accepted){auto row=floors->second.rows.find(floor->ledgerKey+"/"+str(floor->record,"Attempt"));if(row!=floors->second.rows.end()&&row->second==floor){floors->second.rows.erase(row);state.restartFloorCount.fetch_sub(1,std::memory_order_release);}}if(floors->second.rows.empty())state.resolutionFloors.erase(floors);}}
  if(entry->restartFloor&&!entry->restartFloor->accepted){auto floors=state.restartFloors.find(manager);if(floors!=state.restartFloors.end()){auto row=floors->second.rows.find(entry->restartFloor->disposition->attempt);if(row!=floors->second.rows.end()&&row->second==entry->restartFloor){floors->second.bytes-=row->second->bytes;floors->second.rows.erase(row);state.restartFloorCount.fetch_sub(1,std::memory_order_release);}if(floors->second.rows.empty())state.restartFloors.erase(floors);}}
 }
 // The registry mutex is held. All validation precedes any snapshot mutation.
 static void requireRestartFloors(const State& shared,const Manager& manager,const Json& catalog){
  const auto admitted=admittedRestartLedger(manager,catalog);const auto ledger=catalog.find(restartPreparationKey);
  const auto require=[&](const std::string& key,const Json& expected){if(ledger==catalog.end()||!ledger->is_object())throw std::runtime_error("A snapshot cannot omit its accepted restart preparations.");auto current=ledger->find(key);if(current==ledger->end()||!sameRootValue(*current,expected))throw std::runtime_error("A snapshot cannot replace an accepted restart preparation.");};
  if(admitted)for(auto row=admitted->preparations().begin();row!=admitted->preparations().end();++row)require(row.key(),row.value());
  auto found=shared.restartFloors.find(&manager);if(found==shared.restartFloors.end())return;for(const auto& item:found->second.rows){const auto& row=*item.second;if(!row.accepted)continue;if(!row.disposition->matchesEnvelope(catalog))throw std::runtime_error("A retained restart cannot change its root contract.");require(item.first,row.descriptor);}
 }
 static void projectRestartFloors(const State& shared,const Manager& manager,Json& catalog){
  const auto admitted=admittedRestartLedger(manager,catalog);auto found=shared.restartFloors.find(&manager);auto ledger=catalog.find(restartPreparationKey);bool missing=false;
  const auto validate=[&](const std::string& key,const Json& expected){if(ledger==catalog.end()){missing=true;return;}if(!ledger->is_object())throw std::runtime_error("Invalid retained restart preparation map.");auto current=ledger->find(key);if(current==ledger->end())missing=true;else if(!sameRootValue(*current,expected))throw std::runtime_error("An accepted restart preparation changed. Original retained.");};
  if(admitted)for(auto row=admitted->preparations().begin();row!=admitted->preparations().end();++row)validate(row.key(),row.value());
  if(found!=shared.restartFloors.end())for(const auto& item:found->second.rows){const auto& row=*item.second;if(!row.accepted)continue;if(!row.disposition->matchesEnvelope(catalog))throw std::runtime_error("A retained restart cannot change its root contract.");validate(item.first,row.descriptor);}
  if(!missing)return;Json projected=ledger==catalog.end()?Json::object():*ledger;if(admitted)for(auto row=admitted->preparations().begin();row!=admitted->preparations().end();++row)if(!projected.contains(row.key()))projected[row.key()]=row.value();if(found!=shared.restartFloors.end())for(const auto& item:found->second.rows)if(item.second->accepted&&!projected.contains(item.first))projected[item.first]=item.second->descriptor;
  if(ledger==catalog.end())catalog.emplace(restartPreparationKey,std::move(projected));else ledger->swap(projected);
 }
 // Static floors are rooted in a live registry owner. Startup metadata stays
 // with its admitted root, rather than copying it into this address index.
 static void reconcileRestartLifetime(State& shared,const Manager& manager){
  if(!shared.restartFloorCount.load(std::memory_order_acquire))return;const auto owner=CatalogAdmissionRegistry::lifetimeOf(manager).lock();auto found=shared.restartFloors.find(&manager);
  auto resolutions=shared.resolutionFloors.find(&manager);if(resolutions!=shared.resolutionFloors.end()&&resolutions->second.lifetime.lock()!=owner){shared.restartFloorCount.fetch_sub(resolutions->second.rows.size(),std::memory_order_release);shared.resolutionFloors.erase(resolutions);}
  if(found!=shared.restartFloors.end()&&found->second.lifetime.lock()!=owner){shared.restartFloorCount.fetch_sub(found->second.rows.size(),std::memory_order_release);shared.restartFloors.erase(found);}
 }
 static std::shared_ptr<const RestartAdmissionLedger> admittedRestartLedger(const Manager& manager,const Json& catalog){
  auto admitted=CatalogAdmissionRegistry::admittedRestartsOf(manager);if(admitted&&((readCatalogFormat(catalog)!=CatalogFormat::ImmutableRestart&&readCatalogFormat(catalog)!=CatalogFormat::ResolvedRestart&&readCatalogFormat(catalog)!=CatalogFormat::RetiredRestart&&readCatalogFormat(catalog)!=CatalogFormat::GroupedRestart&&readCatalogFormat(catalog)!=CatalogFormat::GroupedSourceRetirement)||str(catalog,"RootOrigin")!=admitted->origin()))throw std::runtime_error("The admitted restart ledger cannot change its root contract.");return admitted;
 }
 static void requireOwnedRestartRows(const State& shared,const Manager& manager,const Json& catalog,bool enrollment=false,bool restoreMissing=false){
  const auto admitted=admittedRestartLedger(manager,catalog);if(!admitted)return;
  auto ledger=catalog.find(restartPreparationKey);const auto floors=shared.restartFloors.find(&manager);
  if(ledger==catalog.end()){if(restoreMissing&&(!admitted->preparations().empty()||(floors!=shared.restartFloors.end()&&std::any_of(floors->second.rows.begin(),floors->second.rows.end(),[](const auto& row){return row.second->accepted!=0;}))))return;throw std::runtime_error("The admitted restart ledger is missing. Original retained.");}
  if(!ledger->is_object())throw std::runtime_error("Invalid admitted restart ledger. Original retained.");
  for(auto row=ledger->begin();row!=ledger->end();++row){
   auto retained=admitted->preparations().find(row.key());if(retained!=admitted->preparations().end()&&sameRootValue(*retained,row.value()))continue;
   if(floors!=shared.restartFloors.end()){auto known=floors->second.rows.find(row.key());if(known!=floors->second.rows.end()&&sameRootValue(known->second->descriptor,row.value()))continue;}
   if(enrollment){auto pending=shared.restartEnrollment.find(&manager);if(pending!=shared.restartEnrollment.end()&&pending->second->attempt==row.key()&&pending->second->matches(catalog))continue;}
   throw std::runtime_error("A native prepared owner must enroll every new restart disposition. Original retained.");
  }
 }
 static void requireOwnedResolutions(const State& shared,const Manager& manager,const Json& catalog,bool enrollment=false,bool /*restore*/=false){
  const auto admitted=admittedRestartLedger(manager,catalog);if(!admitted)return;for(auto ledgerKey:{RestartResolutionRecord::key,RestartSourceRecord::intentsKey,RestartSourceRecord::outcomesKey,RestartGroupedResolutionRecord::key,RestartGroupedSourceRecord::intentsKey,RestartGroupedSourceRecord::outcomesKey}){const auto rows=catalog.find(ledgerKey);if(rows==catalog.end())continue;if(!rows->is_object())throw std::runtime_error("Invalid restart resolution map.");const auto floors=shared.resolutionFloors.find(&manager);
  for(auto row=rows->begin();row!=rows->end();++row){auto imported=admitted->dispositions(ledgerKey).find(row.key());if(imported!=admitted->dispositions(ledgerKey).end()&&sameRootValue(*imported,row.value()))continue;
   if(floors!=shared.resolutionFloors.end()){auto known=floors->second.rows.find(std::string(ledgerKey)+"/"+row.key());if(known!=floors->second.rows.end()&&sameRootValue(known->second->record,row.value()))continue;}
   auto pending=shared.resolutionEnrollment.find(&manager);if(enrollment&&pending!=shared.resolutionEnrollment.end()&&pending->second->ledgerKey==ledgerKey&&pending->second->records.contains(row.key())&&sameRootValue(pending->second->records.at(row.key()),row.value())&&pending->second->matches(catalog))continue;
   throw std::runtime_error("A native disposition owner must enroll each new resolved or retired record.");
  }}
 }
 static void resolutionFloors(const State& shared,const Manager& manager,Json* overlay,const Json& catalog){
  const auto admitted=admittedRestartLedger(manager,catalog);if(!admitted)return;for(auto ledgerKey:{RestartResolutionRecord::key,RestartSourceRecord::intentsKey,RestartSourceRecord::outcomesKey,RestartGroupedResolutionRecord::key,RestartGroupedSourceRecord::intentsKey,RestartGroupedSourceRecord::outcomesKey}){const auto actual=catalog.find(ledgerKey);Json missing=Json::object();
  const auto require=[&](const std::string& key,const Json& expected){if(actual!=catalog.end()&&!actual->is_object())throw std::runtime_error("Invalid resolved inventory map.");if(actual==catalog.end()||!actual->contains(key)){if(!overlay)throw std::runtime_error("A saved snapshot cannot omit resolved inventory.");missing[key]=expected;}else if(!sameRootValue(actual->at(key),expected))throw std::runtime_error("A resolved original inventory cannot be replaced or rearmed.");};
  for(auto row=admitted->dispositions(ledgerKey).begin();row!=admitted->dispositions(ledgerKey).end();++row)require(row.key(),row.value());auto found=shared.resolutionFloors.find(&manager);if(found!=shared.resolutionFloors.end())for(const auto& item:found->second.rows)if(item.second->accepted&&item.second->ledgerKey==ledgerKey){if(item.second->origin!=str(catalog,"RootOrigin"))throw std::runtime_error("Resolved inventory changed its root contract.");require(str(item.second->record,"Attempt"),item.second->record);}
  if(((ledgerKey==RestartResolutionRecord::key&&readCatalogFormat(catalog)>=CatalogFormat::ResolvedRestart)||((ledgerKey==RestartSourceRecord::intentsKey||ledgerKey==RestartSourceRecord::outcomesKey)&&readCatalogFormat(catalog)>=CatalogFormat::RetiredRestart)||(ledgerKey==RestartGroupedResolutionRecord::key&&readCatalogFormat(catalog)>=CatalogFormat::GroupedRestart)||((ledgerKey==RestartGroupedSourceRecord::intentsKey||ledgerKey==RestartGroupedSourceRecord::outcomesKey)&&readCatalogFormat(catalog)==CatalogFormat::GroupedSourceRetirement))&&actual==catalog.end()){if(!overlay)throw std::runtime_error("A format-six snapshot cannot omit its resolution map.");if(missing.empty()){(*overlay)[ledgerKey]=Json::object();continue;}}
  if(!missing.empty()){auto projected=actual==catalog.end()?Json::object():*actual;for(auto row=missing.begin();row!=missing.end();++row)projected[row.key()]=row.value();(*overlay)[ledgerKey]=std::move(projected);}
 }}
 class ResolutionEnrollment {
  const Manager* manager;std::shared_ptr<const RestartResolutionDisposition> value;
 public:
  ResolutionEnrollment(const Manager& owner,const RestartResolutionDisposition& disposition):manager(&owner),value(std::make_shared<const RestartResolutionDisposition>(disposition)){auto& shared=state();std::lock_guard lock(shared.mutex);reconcileRestartLifetime(shared,owner);if(!shared.resolutionEnrollment.emplace(manager,value).second)throw std::runtime_error("Another inventory resolution enrollment is active.");}
  ~ResolutionEnrollment(){auto& shared=state();std::lock_guard lock(shared.mutex);auto found=shared.resolutionEnrollment.find(manager);if(found!=shared.resolutionEnrollment.end()&&found->second==value)shared.resolutionEnrollment.erase(found);}
 };
 class RestartEnrollment {
  const Manager* manager;std::shared_ptr<const RestartCatalogDisposition> value;
 public:
  RestartEnrollment(const Manager& owner,const RestartCatalogDisposition& disposition):manager(&owner),value(std::make_shared<const RestartCatalogDisposition>(disposition)){auto& shared=state();std::lock_guard<std::mutex> lock(shared.mutex);reconcileRestartLifetime(shared,owner);if(!shared.restartEnrollment.emplace(manager,value).second)throw std::runtime_error("Another restart enrollment is being validated.");}
  ~RestartEnrollment(){auto& shared=state();std::lock_guard<std::mutex> lock(shared.mutex);auto found=shared.restartEnrollment.find(manager);if(found!=shared.restartEnrollment.end()&&found->second==value)shared.restartEnrollment.erase(found);}
 };
 static void validatePrivateHistory(const Json& catalog,const Entry& entry){
  if(entry.privateHistoryId.empty()||readCatalogFormat(catalog)<CatalogFormat::HistoryRetirements||entry.recovery.size()!=1||!containsRecoveryRow(catalog,entry.recovery.front()))throw std::runtime_error("Private history acknowledgement needs exact retired-row absence.");auto history=catalog.find("HistoryRemovals");if(history==catalog.end()||!history->is_object())throw std::runtime_error("The pending history acknowledgement is missing.");auto row=history->find(entry.privateHistoryId);if(row==history->end()||(*row!=entry.privateHistoryBefore&&*row!=entry.controlHistory.at(entry.privateHistoryId)))throw std::runtime_error("The pending history acknowledgement changed.");
 }
 static bool containsRow(const Json& catalog,const Json& expected){
  const auto downloads=catalog.find("Downloads");if(downloads==catalog.end()||!downloads->is_array())return false;std::vector<const Json*> pending;for(const auto& row:*downloads)pending.push_back(&row);unsigned matches=0;
  while(!pending.empty()){const auto& row=*pending.back();pending.pop_back();if(!row.is_object())continue;if(IdEqual{}(str(row,"Id"),str(expected,"Id"))){++matches;for(auto it=expected.begin();it!=expected.end();++it)if(!row.contains(it.key())||row.at(it.key())!=it.value())return false;}for(const char* child:{"Video","Audio"})if(row.contains(child)&&row.at(child).is_object())pending.push_back(&row.at(child));}return matches==1;
 }
 static bool containsControl(const Manager& manager,const Json& catalog,const Entry& entry,const CatalogAdmissionRegistry::Publication* admission){
  if(entry.restartDisposition&&!entry.restartDisposition->matches(catalog))return false;
  if(entry.resolutionDisposition&&!entry.resolutionDisposition->matches(catalog))return false;
  if(!entry.recovery.empty()){
   auto downloads=catalog.find("Downloads");if(downloads==catalog.end()||!downloads->is_array())return false;
   struct Match{const RecoveryBinding* binding;size_t count=0;bool valid=false;};std::unordered_map<std::string_view,Match,IdHash,IdEqual> index;index.reserve(entry.recovery.size()+entry.exactGraphIds.size());for(const auto& row:entry.recovery)index.emplace(row.id,Match{&row});for(const auto& id:entry.exactGraphIds)index.emplace(id,Match{nullptr});
   std::vector<const Json*> pending;pending.reserve(downloads->size());size_t roots=0;
   for(const auto& row:*downloads){pending.push_back(&row);if(!entry.topLevelJobs.empty()&&row.is_object()){const auto id=row.find("Id");if(id!=row.end()&&id->is_string()&&entry.topLevelJobs.count(id->get_ref<const std::string&>()))++roots;}}
   if(roots!=entry.topLevelJobs.size())return false;
   while(!pending.empty()){const auto& row=*pending.back();pending.pop_back();if(!row.is_object())continue;auto id=row.find("Id");if(id!=row.end()&&id->is_string()&&id->get_ref<const std::string&>().size()==32){auto match=index.find(id->get_ref<const std::string&>());if(match!=index.end()){if(++match->second.count!=1)return false;if(match->second.binding)match->second.valid=recoveryRowMatches(*match->second.binding,row);}}
    for(const auto* key:{"Video","Audio"})if(row.contains(key)&&row.at(key).is_object())pending.push_back(&row.at(key));
   }
   for(const auto& match:index)if(!match.second.binding?match.second.count!=1:match.second.binding->inCatalog?(match.second.count!=1||!match.second.valid):match.second.count!=0)return false;
  }
  if(!entry.controlQueues.is_null()){
   auto queues=catalog.find("Queues");if(queues==catalog.end()||!queues->is_array())return false;
   for(auto it=entry.controlQueues.begin();it!=entry.controlQueues.end();++it){size_t count=0;bool matches=false;for(const auto& q:*queues)if(str(q,"Name")==it.key()){++count;matches=q==it.value();}if(count!=1||!matches)return false;}
  }
  if(!entry.controlProjects.is_null()){
   auto projects=catalog.find("Projects");if(projects==catalog.end()||!projects->is_array())return false;
   for(auto it=entry.controlProjects.begin();it!=entry.controlProjects.end();++it){size_t count=0;bool matches=false;for(const auto& project:*projects)if(str(project,"Id")==it.key()){++count;matches=project==it.value();}if(count!=1||!matches)return false;}
  }
  if(!entry.controlCaptures.is_null()){
   auto captures=catalog.find("BrowserCaptures");if(captures!=catalog.end()&&!captures->is_object())return false;
   for(auto it=entry.controlCaptures.begin();it!=entry.controlCaptures.end();++it){if(it.value().is_null()){if(captures!=catalog.end()&&captures->contains(it.key()))return false;}else if(captures==catalog.end()||!captures->contains(it.key())||(captures->at(it.key())!=it.value()&&(!admission||!admission->projectsCapture(manager,it.key(),it.value(),captures->at(it.key())))))return false;}
  }
  if(!entry.controlHistory.is_null()){
   if(readCatalogFormat(catalog)<CatalogFormat::HistoryRetirements)return false;
   const auto history=catalog.find("HistoryRemovals");if(history!=catalog.end()&&!history->is_object())return false;
   for(auto it=entry.controlHistory.begin();it!=entry.controlHistory.end();++it){if(it.value().is_null()){if(history!=catalog.end()&&history->contains(it.key()))return false;}else if(history==catalog.end()||!history->contains(it.key())||history->at(it.key())!=it.value())return false;}
  }
  if(!entry.controlSettings.is_null()){
   auto settings=catalog.find("Settings");if(settings==catalog.end()||!settings->is_object())return false;
   for(auto it=entry.controlSettings.begin();it!=entry.controlSettings.end();++it)if(!settings->contains(it.key())||settings->at(it.key())!=it.value())return false;
   for(const auto& key:entry.controlSettingsAbsent)if(settings->contains(key))return false;
  }
  if(!entry.controlRoot.is_null())for(auto it=entry.controlRoot.begin();it!=entry.controlRoot.end();++it)if(!catalog.contains(it.key())||!sameRootValue(catalog.at(it.key()),it.value()))return false;
  for(const auto& key:entry.controlRootAbsent)if(catalog.contains(key))return false;return true;
 }
 static bool contains(const Manager& manager,const Json& catalog,const Entry& entry,const CatalogAdmissionRegistry::Publication* admission=nullptr){
  if(entry.privateRemoval)return entry.privateRemoval->applied(catalog);
  if(entry.control)return containsControl(manager,catalog,entry,admission);
  if(!entry.retiredReceipts.is_null()){
   const auto receipts=catalog.find("PublicationReceipts");if(receipts==catalog.end())return true;if(!receipts->is_object())return false;
   for(auto it=entry.retiredReceipts.begin();it!=entry.retiredReceipts.end();++it)if(receipts->contains(it.key()))return false;
   return true;
  }
  if(!entry.recovery.empty()){for(const auto& row:entry.recovery)if(!containsRecoveryRow(catalog,row))return false;if(!entry.recoveryReceipt.is_null()){auto receipts=catalog.find("PublicationReceipts");if(receipts==catalog.end()||!receipts->is_object())return false;auto found=receipts->find(str(entry.recoveryReceipt,"PublicationCommitId"));if(found==receipts->end()||*found!=entry.recoveryReceipt)return false;}return true;}
  if(!entry.related.is_null()&&!containsRow(catalog,entry.related))return false;
  if(!entry.receipt)return containsRow(catalog,entry.expected);
  auto receipts=catalog.find("PublicationReceipts");if(receipts==catalog.end()||!receipts->is_object())return false;auto found=receipts->find(entry.id);return found!=receipts->end()&&*found==entry.expected;
 }
public:
 class Lease {
  friend class PublicationCatalogProof;const Manager* manager=nullptr;std::shared_ptr<Entry> entry;
  Lease(const Manager& owner,std::shared_ptr<Entry> value):manager(&owner),entry(std::move(value)){}
 public:
  Lease()=default;Lease(const Lease&)=delete;Lease& operator=(const Lease&)=delete;Lease(Lease&&)=default;
  Lease& operator=(Lease&& other){if(this!=&other){release();manager=other.manager;entry=std::move(other.entry);}return *this;}
  ~Lease(){release();}
  // No Manager lock: already captured writers may need it to retire.
  bool resolve(){if(!entry)return false;auto& shared=state();std::unique_lock<std::mutex> lock(shared.mutex);entry->resolving=true;shared.changed.wait(lock,[&]{return entry->durable.load(std::memory_order_acquire)||entry->captures==0;});return entry->durable.load(std::memory_order_acquire)!=0;}
  explicit operator bool()const noexcept{return bool(entry);}
  unsigned long long acceptedSequence()const noexcept{return entry?entry->durable.load(std::memory_order_acquire):0;}
  void installHistoryAcknowledgement(Manager& owner){
   if(!entry||manager!=&owner||entry->privateHistoryId.empty()||entry->privateRemoval||!entry->durable.load(std::memory_order_acquire))throw std::runtime_error("History acknowledgement has not been accepted.");Json replacement=entry->controlHistory.at(entry->privateHistoryId);
   Lock model(owner.mutex);validatePrivateHistory(owner.snapshot(),*entry);auto& row=owner.state.at("HistoryRemovals").at(entry->privateHistoryId);if(row!=replacement)row.swap(replacement);auto& shared=state();std::lock_guard<std::mutex> lock(shared.mutex);entry->privateHistoryInstalled=true;
  }
  template<class RetireRuntime>void installHistoryRemoval(Manager& owner,const RetireRuntime& retireRuntime){
   if(!entry||manager!=&owner||!entry->privateRemoval||!entry->durable.load(std::memory_order_acquire))throw std::runtime_error("History removal has not been accepted.");Lock model(owner.mutex);auto next=entry->privateRemoval->apply(owner.snapshot());auto jobs=owner.jobs;jobs.erase(std::remove_if(jobs.begin(),jobs.end(),[&](const JobPtr& job){return job&&job->id()==entry->privateHistoryId;}),jobs.end());next.at("Downloads").clear();owner.state.swap(next);owner.jobs.swap(jobs);retireRuntime(entry->privateHistoryId);auto& shared=state();std::lock_guard<std::mutex> lock(shared.mutex);entry->privateHistoryInstalled=true;
  }
  void installRemovalPreferences(Manager& owner){if(!entry||manager!=&owner||!entry->privateSettings||!acceptedSequence())throw std::runtime_error("Removal preferences have not been accepted.");Lock model(owner.mutex);auto settings=projectRemovalPreferences(owner.state.at("Settings"),*entry);owner.state.at("Settings").swap(settings);auto& shared=state();std::lock_guard<std::mutex> lock(shared.mutex);entry->privateHistoryInstalled=true;}
  void release(){if(!entry)return;auto& shared=state();{std::lock_guard<std::mutex> lock(shared.mutex);entry->owner=false;retire(shared,manager,entry);}entry.reset();}
 };
private:
 static Lease prepareRemovalPreferences(Manager& manager,bool completed,bool incomplete){
  const auto& settings=manager.state.at("Settings");if(!settings.is_object())throw std::runtime_error("Invalid removal preferences.");auto entry=std::make_shared<Entry>(Json{{"Id",""}},false);entry->id=guid();entry->control=true;entry->privateSettings=true;entry->controlSettings=Json::object();entry->privateSettingsBefore=Json::object();for(const auto& requested:{std::pair{"SkipCompletedRemovalConfirmation",completed},std::pair{"SkipIncompleteRemovalConfirmation",incomplete}}){if(!requested.second)continue;auto value=settings.find(requested.first);if(value!=settings.end()){if(!value->is_boolean())throw std::runtime_error("Invalid saved removal preference.");if(value->get<bool>())continue;entry->privateSettingsBefore[requested.first]=*value;}entry->controlSettings[requested.first]=true;}
  if(entry->controlSettings.empty())return {};auto& shared=state();std::lock_guard<std::mutex> lock(shared.mutex);auto found=shared.entries.find(&manager);if(found!=shared.entries.end())for(const auto& item:found->second){const auto& prior=*item.second;if(!prior.owner&&!(prior.privateSettings&&!prior.privateHistoryInstalled))continue;for(auto key=entry->controlSettings.begin();key!=entry->controlSettings.end();++key)if(prior.controlSettings.contains(key.key())||prior.controlSettingsAbsent.count(key.key()))throw std::runtime_error("Another save owns these removal preferences.");}
  if(found==shared.entries.end()){std::map<std::string,std::shared_ptr<Entry>> entries;entries.emplace(entry->id,entry);shared.entries.emplace(&manager,std::move(entries));}else found->second.emplace(entry->id,entry);return Lease(manager,std::move(entry));
 }
 static Lease prepareHistoryRemoval(Manager& manager,const Json& selected,const Json& receipt,const std::vector<fs::path>& paths){
  auto plan=std::make_shared<const HistoryRemovalPlan>(manager.snapshot(),selected,receipt,paths);auto entry=std::make_shared<Entry>(Json{{"Id",plan->id()}},false);entry->id=guid();entry->control=true;entry->privateHistoryId=plan->id();entry->privateRemoval=std::move(plan);entry->controlHistory[entry->privateHistoryId]=receipt;entry->retirementJobs.insert(entry->privateRemoval->identities().begin(),entry->privateRemoval->identities().end());
  auto& shared=state();std::lock_guard<std::mutex> lock(shared.mutex);auto found=shared.entries.find(&manager);if(found!=shared.entries.end())for(const auto& item:found->second)if(overlaps(*item.second,*entry)&&(item.second->owner||(!item.second->privateHistoryId.empty()&&!item.second->privateHistoryInstalled)))throw std::runtime_error("Another publication owns this history removal.");if(found==shared.entries.end()){std::map<std::string,std::shared_ptr<Entry>> entries;entries.emplace(entry->id,entry);shared.entries.emplace(&manager,std::move(entries));}else found->second.emplace(entry->id,entry);shared.removalCount.fetch_add(1,std::memory_order_release);return Lease(manager,std::move(entry));
 }
 // Only the native retirement owner may prepare this delta. Live state keeps
 // its pending receipt and sealed-input references until actual publication.
 static Lease prepareHistoryAcknowledgement(Manager& manager,const Json& before,const Json& after){
  const auto id=str(before,"Id");if(!nativeHistoryRemovalReceipt(before,id)||num(before,"Version")!=2||nativeHistoryRemovalAcknowledged(before,id)||!nativeHistoryRemovalAcknowledged(after,id))throw std::runtime_error("Invalid private history acknowledgement.");auto expected=before;expected["Acknowledged"]=true;expected["AckOperation"]=str(before,"Operation");expected["RetirementReport"]=after.at("RetirementReport");if(expected!=after)throw std::runtime_error("History acknowledgement changed its declared owner.");
  auto entry=std::make_shared<Entry>(Json{{"Id",id}},false);entry->id=guid();entry->control=true;entry->privateHistoryId=id;entry->privateHistoryBefore=before;entry->controlHistory[id]=after;entry->retirementJobs.insert(id);RecoveryBinding absent;absent.id=id;absent.inCatalog=false;entry->recovery.push_back(std::move(absent));validatePrivateHistory(manager.snapshot(),*entry);
  auto& shared=state();std::lock_guard<std::mutex> lock(shared.mutex);auto found=shared.entries.find(&manager);if(found!=shared.entries.end())for(const auto& item:found->second)if(overlaps(*item.second,*entry)&&(item.second->owner||(!item.second->privateHistoryId.empty()&&!item.second->privateHistoryInstalled)))throw std::runtime_error("Another publication owns this history acknowledgement.");
  if(found==shared.entries.end()){std::map<std::string,std::shared_ptr<Entry>> entries;entries.emplace(entry->id,entry);shared.entries.emplace(&manager,std::move(entries));}else found->second.emplace(entry->id,entry);return Lease(manager,std::move(entry));
 }
public:
 static bool hasRemovalPreferencesRecovery(const Manager& manager){auto& shared=state();std::lock_guard<std::mutex> lock(shared.mutex);auto found=shared.entries.find(&manager);if(found==shared.entries.end())return false;for(const auto& item:found->second){const auto& entry=*item.second;if(entry.privateSettings&&!entry.owner&&!entry.privateHistoryInstalled&&entry.durable.load(std::memory_order_acquire))return true;}return false;}
 static bool recoverRemovalPreferences(Manager& manager){Lease recovery;{auto& shared=state();std::lock_guard<std::mutex> lock(shared.mutex);auto found=shared.entries.find(&manager);if(found!=shared.entries.end())for(const auto& item:found->second){const auto& entry=item.second;if(entry->privateSettings&&!entry->owner&&!entry->privateHistoryInstalled&&entry->durable.load(std::memory_order_acquire)){entry->owner=true;recovery=Lease(manager,entry);break;}}}if(!recovery.acceptedSequence())return false;recovery.installRemovalPreferences(manager);return true;}
 static bool hasHistoryRemovalRecovery(const Manager& manager){auto& shared=state();std::lock_guard<std::mutex> lock(shared.mutex);auto found=shared.entries.find(&manager);if(found==shared.entries.end())return false;for(const auto& item:found->second){const auto& entry=*item.second;if(entry.privateRemoval&&!entry.owner&&!entry.privateHistoryInstalled&&entry.durable.load(std::memory_order_acquire))return true;}return false;}
 template<class RetireRuntime>static bool recoverHistoryRemoval(Manager& manager,const RetireRuntime& retireRuntime){Lease recovery;{auto& shared=state();std::lock_guard<std::mutex> lock(shared.mutex);auto found=shared.entries.find(&manager);if(found!=shared.entries.end())for(const auto& item:found->second){const auto& entry=item.second;if(entry->privateRemoval&&!entry->owner&&!entry->privateHistoryInstalled&&entry->durable.load(std::memory_order_acquire)){entry->owner=true;recovery=Lease(manager,entry);break;}}}if(!recovery.acceptedSequence())return false;recovery.installHistoryRemoval(manager,retireRuntime);return true;}
 static std::vector<std::shared_ptr<const HistoryRemovalPlan>> historyRemovalPlans(const Manager& manager){std::vector<std::shared_ptr<const HistoryRemovalPlan>> plans;auto& shared=state();if(!shared.removalCount.load(std::memory_order_acquire))return plans;std::lock_guard<std::mutex> lock(shared.mutex);auto found=shared.entries.find(&manager);if(found!=shared.entries.end())for(const auto& item:found->second)if(item.second->privateRemoval&&!item.second->privateHistoryInstalled)plans.push_back(item.second->privateRemoval);return plans;}
 static bool historyRemovalBusy(const Manager& manager,const JobPtr& job){if(!job)return false;auto plans=historyRemovalPlans(manager);if(plans.empty())return false;std::vector<JobPtr> pending{job};std::set<const Job*> seen;while(!pending.empty()){auto value=pending.back();pending.pop_back();if(!value||!seen.insert(value.get()).second)continue;for(const auto& plan:plans)if(plan->identities().count(value->id()))return true;if(value->video)pending.push_back(value->video);if(value->audio)pending.push_back(value->audio);}return false;}
 static windowsPath::Keys historyRemovalDestinations(const Manager& manager){windowsPath::Keys result;for(const auto& plan:historyRemovalPlans(manager))result.insert(plan->destinations().begin(),plan->destinations().end());return result;}
 static bool historyRemovalReserves(const Manager& manager,const fs::path& path){const auto paths=historyRemovalDestinations(manager);return paths.count(windowsPath::key(path))!=0;}
 static bool historyRemovalActive(const Manager& manager){return !historyRemovalPlans(manager).empty();}
 static bool hasHistoryAcknowledgementRecovery(const Manager& manager){auto& shared=state();std::lock_guard<std::mutex> lock(shared.mutex);auto found=shared.entries.find(&manager);if(found==shared.entries.end())return false;for(const auto& item:found->second){const auto& entry=*item.second;if(!entry.privateHistoryId.empty()&&!entry.privateRemoval&&!entry.owner&&!entry.privateHistoryInstalled&&entry.durable.load(std::memory_order_acquire))return true;}return false;}
 static bool recoverHistoryAcknowledgement(Manager& manager){
  Lease recovery;{auto& shared=state();std::lock_guard<std::mutex> lock(shared.mutex);auto found=shared.entries.find(&manager);if(found!=shared.entries.end())for(const auto& item:found->second){const auto& entry=item.second;if(!entry->privateHistoryId.empty()&&!entry->privateRemoval&&!entry->owner&&!entry->privateHistoryInstalled&&entry->durable.load(std::memory_order_acquire)){entry->owner=true;recovery=Lease(manager,entry);break;}}}if(!recovery.acceptedSequence())return false;recovery.installHistoryAcknowledgement(manager);return true;
 }
 static void forgetHistoryAcknowledgements(const Manager& manager)noexcept{auto& shared=state();std::lock_guard<std::mutex> lock(shared.mutex);auto found=shared.entries.find(&manager);if(found==shared.entries.end())return;for(auto i=found->second.begin();i!=found->second.end();)if(privatePending(*i->second)&&!i->second->owner&&!i->second->captures){if(i->second->privateRemoval)shared.removalCount.fetch_sub(1,std::memory_order_release);i=found->second.erase(i);}else ++i;if(found->second.empty())shared.entries.erase(found);}
 class Publication {
  friend class PublicationCatalogProof;const Manager* manager=nullptr;std::vector<std::shared_ptr<Entry>> entries;
  Publication(const Manager& owner,std::vector<std::shared_ptr<Entry>> values):manager(&owner),entries(std::move(values)){}
  void release(){if(entries.empty())return;auto& shared=state();{std::lock_guard<std::mutex> lock(shared.mutex);for(const auto& entry:entries){--entry->captures;retire(shared,manager,entry);}shared.changed.notify_all();}entries.clear();}
 public:
  Publication()=default;Publication(const Publication&)=delete;Publication& operator=(const Publication&)=delete;Publication(Publication&&)=default;
  Publication& operator=(Publication&& other){if(this!=&other){release();manager=other.manager;entries=std::move(other.entries);}return *this;}
  ~Publication(){release();}explicit operator bool()const noexcept{return !entries.empty();}
  bool nonControl()const noexcept{return std::any_of(entries.begin(),entries.end(),[](const auto& entry){return !entry->control;});}
  // Control proof is recorded before any fallible post-publication observer.
  // A containing control snapshot also proves its exact completion/recovery
  // groups. Completion-only observer ordering remains unchanged.
  bool controlsPublished(unsigned long long sequence)noexcept{if(!sequence||entries.empty()||std::none_of(entries.begin(),entries.end(),[](const auto& e){return e->control;}))return false;auto& shared=state();std::lock_guard<std::mutex> lock(shared.mutex);for(const auto& entry:entries){auto previous=entry->durable.load(std::memory_order_relaxed);while(previous<sequence&&!entry->durable.compare_exchange_weak(previous,sequence,std::memory_order_release,std::memory_order_relaxed)){};if(entry->restartFloor)entry->restartFloor->accepted=std::max(entry->restartFloor->accepted,sequence);for(const auto& floor:entry->resolutionFloors)floor->accepted=std::max(floor->accepted,sequence);}shared.changed.notify_all();return true;}
  // Only after these exact snapshot bytes were successfully published.
  void published(unsigned long long sequence)noexcept{if(!sequence||entries.empty())return;auto& shared=state();std::lock_guard<std::mutex> lock(shared.mutex);for(const auto& entry:entries){auto previous=entry->durable.load(std::memory_order_relaxed);while(previous<sequence&&!entry->durable.compare_exchange_weak(previous,sequence,std::memory_order_release,std::memory_order_relaxed)){};if(entry->restartFloor)entry->restartFloor->accepted=std::max(entry->restartFloor->accepted,sequence);for(const auto& floor:entry->resolutionFloors)floor->accepted=std::max(floor->accepted,sequence);}shared.changed.notify_all();}
 };
 // Caller holds Manager::mutex while installing the complete row.
 // Complete byte counters are exact bounded integers, never unknown or
 // fractional values. Paused rows retain their separate partial-byte schema.
 static bool completeByteCounts(const Json& row){
  i64 counts[2]{};size_t index=0;
  for(const char* key:{"Size","Received"}){
   auto value=row.find(key);if(value==row.end()||!value->is_number_integer())return false;
   if(value->is_number_unsigned()){const auto count=value->get<unsigned long long>();if(count>static_cast<unsigned long long>(std::numeric_limits<i64>::max()))return false;counts[index++]=static_cast<i64>(count);}
   else{const auto count=value->get<i64>();if(count<0)return false;counts[index++]=count;}
  }
  return counts[0]==counts[1];
 }
 static Json binding(const Json& row){Json expected=Json::object();for(const char* key:{"Id","Folder","FileName","Status","Size","Received","Sha256","Finished","PublicationCommitId"}){if(!row.contains(key))throw std::runtime_error("Missing publication catalog binding.");expected[key]=row.at(key);}if(str(row,"Status")!="Complete"||!completeByteCounts(row)||!std::regex_match(str(row,"PublicationCommitId"),std::regex("[a-f0-9]{32}"))||!std::regex_match(str(row,"Id"),std::regex("[a-fA-F0-9]{32}"))||!fs::path(wide(str(row,"Folder"))).is_absolute()||str(row,"FileName").empty()||safeName(str(row,"FileName"))!=str(row,"FileName"))throw std::runtime_error("Invalid publication catalog binding.");return expected;}
 static bool installReceipt(Manager& manager,const Json& descriptor){auto found=manager.state.find("PublicationReceipts");Json receipts=found==manager.state.end()?Json::object():*found;if(!receipts.is_object())throw std::runtime_error("Invalid private publication receipt store.");const auto id=str(descriptor,"PublicationCommitId");auto existing=receipts.find(id);if(existing!=receipts.end()){if(*existing!=descriptor)throw std::runtime_error("Conflicting private publication receipt.");return false;}receipts[id]=descriptor;if(found==manager.state.end())manager.state.emplace("PublicationReceipts",std::move(receipts));else found->swap(receipts);return true;}
 static bool eraseReceipt(Manager& manager,const Json& descriptor){auto found=manager.state.find("PublicationReceipts");if(found==manager.state.end()||!found->is_object())return false;auto item=found->find(str(descriptor,"PublicationCommitId"));if(item==found->end()||*item!=descriptor)return false;found->erase(item);if(found->empty())manager.state.erase(found);return true;}
 static Lease prepare(const Manager& manager,const Json& row,bool privateReceipt=false,const Json* related=nullptr){
  auto entry=std::make_shared<Entry>(binding(row),privateReceipt);if(related){entry->related=binding(*related);entry->relatedJob=str(entry->related,"Id");if(entry->relatedJob==entry->job||str(entry->related,"PublicationCommitId")!=entry->id)throw std::runtime_error("Invalid paired publication binding.");}auto& shared=state();std::lock_guard<std::mutex> lock(shared.mutex);auto found=shared.entries.find(&manager);
  if(found!=shared.entries.end())for(const auto& item:found->second)if(item.first==entry->id||(item.second->owner&&(!item.second->control||!item.second->durable.load(std::memory_order_acquire))&&overlaps(*item.second,*entry)))throw std::runtime_error("Another catalog publication owns this completion.");
  if(found==shared.entries.end()){std::map<std::string,std::shared_ptr<Entry>> entries;entries.emplace(entry->id,entry);shared.entries.emplace(&manager,std::move(entries));}else found->second.emplace(entry->id,entry);return Lease(manager,std::move(entry));
 }
 // Recovery binds the owned row delta (including removed fields), identity
 // and membership to actual serialized snapshots. No persisted ID or sequence
 // alone can acknowledge a legacy/Paused/private recovery outcome.
 static Lease prepareRecovery(const Manager& manager,const std::vector<RecoveryRow>& rows,const Json& receipt=Json()){
  if(rows.empty()||rows.size()>2)throw std::runtime_error("Invalid recovery catalog rows.");
  auto entry=std::make_shared<Entry>(rows.front().after,false);entry->id=guid();
  for(const auto& row:rows){if(str(row.after,"Status")!="Complete"&&str(row.after,"Status")!="Paused")throw std::runtime_error("Invalid recovery outcome binding.");if(str(row.after,"Status")=="Complete"&&!completeByteCounts(row.after))throw std::runtime_error("Invalid recovered completion byte counts.");if(!row.inCatalog&&str(row.after,"Status")=="Complete"&&(receipt.is_null()||str(receipt,"Id")!=str(row.after,"Id")))throw std::runtime_error("A private recovered completion requires its exact catalog receipt.");entry->recovery.push_back(recoveryBinding(row));}
  if(rows.size()==2){entry->relatedJob=str(rows.back().after,"Id");if(IdEqual{}(entry->relatedJob,entry->job))throw std::runtime_error("Duplicate recovery catalog row.");}
  if(!receipt.is_null()){if(binding(receipt)!=receipt)throw std::runtime_error("Invalid private recovery receipt.");entry->recoveryReceipt=receipt;}
  auto& shared=state();std::lock_guard<std::mutex> lock(shared.mutex);auto found=shared.entries.find(&manager);
  if(found!=shared.entries.end())for(const auto& item:found->second)if(item.first==entry->id||(item.second->owner&&(!item.second->control||!item.second->durable.load(std::memory_order_acquire))&&overlaps(*item.second,*entry)))throw std::runtime_error("Another catalog publication owns this recovery.");
  if(found==shared.entries.end()){std::map<std::string,std::shared_ptr<Entry>> entries;entries.emplace(entry->id,entry);shared.entries.emplace(&manager,std::move(entries));}else found->second.emplace(entry->id,entry);return Lease(manager,std::move(entry));
 }
 // Canonical control callers hold the model lock through this save. Bind
 // owned row deltas and the selected queue; do not infer acceptance from a
 // sequence, a status string, or an unrelated newer catalog write.
 static Lease prepareControl(const Manager& manager,const std::vector<ControlRow>& rows,const std::string& queue={},const Json* project=nullptr,const std::vector<ReceiptRow>& receipts={},const SettingsRow* settings=nullptr,const std::vector<ReceiptRow>& historyRows={},const std::vector<RootRow>& rootRows={},const std::vector<std::string>& queueNames={},const std::vector<std::string>& topLevelJobs={},const RestartCatalogDisposition* restartDisposition=nullptr){
  if(rows.empty()&&queue.empty()&&!project&&receipts.empty()&&!settings&&historyRows.empty()&&rootRows.empty()&&queueNames.empty())throw std::runtime_error("Missing native control binding.");
  auto entry=std::make_shared<Entry>(Json{{"Id",rows.empty()?std::string{}:str(rows.front().after,"Id")}},false);entry->id=guid();entry->control=true;JobIds ids;
  if(restartDisposition){if(!restartDisposition->matches(manager.snapshot()))throw std::runtime_error("The containing restart disposition changed before catalog enrollment.");entry->restartDisposition=std::make_shared<const RestartCatalogDisposition>(*restartDisposition);}
  for(const auto& row:rows){auto binding=recoveryBinding(row,true,row.exact);if(!ids.insert(binding.id).second)throw std::runtime_error("Invalid native control row group.");entry->retirementJobs.insert(binding.id);entry->recovery.push_back(std::move(binding));
   if(row.exact&&row.inCatalog){std::vector<const Json*> pending{&row.after};JobIds graph;while(!pending.empty()){const auto& node=*pending.back();pending.pop_back();const auto id=str(node,"Id");if(!jobId(id)||!graph.insert(id).second)throw std::runtime_error("An exact control needs unique supported descendant identities.");entry->exactGraphIds.insert(id);entry->retirementJobs.insert(id);for(const auto* key:{"Video","Audio"})if(node.contains(key)&&!node.at(key).is_null()){if(!node.at(key).is_object())throw std::runtime_error("Invalid exact control descendant.");pending.push_back(&node.at(key));}}}
  }
  // Position is explicit: generic exact controls retain any-position semantics.
  // Each required root is already an exact positive owned row, not a new right.
  std::set<std::string> foldedRoots;
  for(const auto& id:topLevelJobs){const auto found=std::find_if(entry->recovery.begin(),entry->recovery.end(),[&](const auto& row){return row.id==id&&row.inCatalog&&row.exact;});if(!jobId(id)||!foldedRoots.insert(lower(id)).second||found==entry->recovery.end())throw std::runtime_error("A required top-level generation needs one unique exact positive control row.");entry->topLevelJobs.insert(id);}
  std::set<std::string> controlledQueues;for(const auto& name:queueNames)if(name.empty()||!controlledQueues.insert(name).second)throw std::runtime_error("Invalid controlled queue group.");if(!queue.empty())controlledQueues.insert(queue);
  for(const auto& queue:controlledQueues){
   auto queues=manager.state.find("Queues");if(queues==manager.state.end()||!queues->is_array())throw std::runtime_error("Invalid controlled queue inventory.");size_t count=0;for(const auto& q:*queues)if(str(q,"Name")==queue){++count;entry->controlQueues[queue]=q;}if(count!=1)throw std::runtime_error("The controlled queue changed.");
   if(manager.state.contains("CompletionWorkEpoch"))entry->controlRoot["CompletionWorkEpoch"]=manager.state.at("CompletionWorkEpoch");else entry->controlRootAbsent.insert("CompletionWorkEpoch");
  }
  for(const auto& row:rootRows){
   if(!rootKey(row.key)||!entry->ownedRoots.insert(row.key).second)throw std::runtime_error("Invalid or repeated controlled root field.");const auto current=manager.state.find(row.key);
   if(row.after){if(current==manager.state.end()||!sameRootValue(*current,*row.after)||entry->controlRootAbsent.count(row.key)||(entry->controlRoot.contains(row.key)&&!sameRootValue(entry->controlRoot.at(row.key),*row.after)))throw std::runtime_error("The controlled root field changed.");entry->controlRoot[row.key]=*row.after;}
   else{if(current!=manager.state.end()||entry->controlRoot.contains(row.key))throw std::runtime_error("The removed root field is still present.");entry->controlRootAbsent.insert(row.key);}
  }
  if(project){
   const auto id=str(*project,"Id");if(id.empty()||!project->is_object())throw std::runtime_error("Missing controlled project identity.");
   auto projects=manager.state.find("Projects");if(projects==manager.state.end()||!projects->is_array())throw std::runtime_error("Invalid controlled project inventory.");
   size_t count=0;bool matches=false;for(const auto& current:*projects)if(str(current,"Id")==id){++count;matches=current==*project;}if(count!=1||!matches)throw std::runtime_error("The controlled project changed.");
   entry->controlProjects[id]=*project;
  }
  if(!receipts.empty()){
   const auto captures=manager.state.find("BrowserCaptures");if(captures!=manager.state.end()&&!captures->is_object())throw std::runtime_error("Invalid controlled capture inventory.");
   // Journal keys are opaque here; public capture entry points validate their
   // primary transport token. Historical keys may still need exact retirement.
   for(const auto& receipt:receipts){if(receipt.token.empty()||receipt.token.size()>1024||receipt.token.find(char(0))!=std::string::npos||entry->controlCaptures.contains(receipt.token))throw std::runtime_error("Invalid controlled capture token.");
    const bool present=captures!=manager.state.end()&&captures->contains(receipt.token);
    if(receipt.after){if(!receipt.after->is_object()||!present||captures->at(receipt.token)!=*receipt.after)throw std::runtime_error("The controlled capture changed.");entry->controlCaptures[receipt.token]=*receipt.after;}
    else{if(present)throw std::runtime_error("The removed controlled capture is still present.");entry->controlCaptures[receipt.token]=nullptr;}
   }
  }
  if(!historyRows.empty()){
   const auto history=manager.state.find("HistoryRemovals");if(history!=manager.state.end()&&!history->is_object())throw std::runtime_error("Invalid controlled history cleanup inventory.");
   for(const auto& row:historyRows){if(!nativeDuplicateOperation(row.token)||entry->controlHistory.contains(row.token))throw std::runtime_error("Invalid controlled history cleanup identity.");const bool present=history!=manager.state.end()&&history->contains(row.token);if(row.after){if(!nativeHistoryRemovalReceipt(*row.after,row.token)||!present||history->at(row.token)!=*row.after)throw std::runtime_error("The controlled history cleanup changed.");entry->controlHistory[row.token]=*row.after;}else{if(present)throw std::runtime_error("The retired history cleanup is still present.");entry->controlHistory[row.token]=nullptr;}entry->retirementJobs.insert(row.token);}
  }
  if(settings){
   const auto current=manager.state.find("Settings");if(!settings->before.is_object()||!settings->after.is_object()||current==manager.state.end()||*current!=settings->after)throw std::runtime_error("The controlled settings changed.");
   entry->controlSettings=Json::object();for(auto it=settings->after.begin();it!=settings->after.end();++it)if(!settings->before.contains(it.key())||settings->before.at(it.key())!=it.value())entry->controlSettings[it.key()]=it.value();
   for(auto it=settings->before.begin();it!=settings->before.end();++it)if(!settings->after.contains(it.key()))entry->controlSettingsAbsent.insert(it.key());
  }
  auto& shared=state();std::lock_guard<std::mutex> lock(shared.mutex);auto found=shared.entries.find(&manager);
  if(found!=shared.entries.end())for(const auto& item:found->second){const auto& prior=*item.second;if(prior.control&&!prior.durable.load(std::memory_order_acquire)&&(prior.owner||prior.captures)&&rootConflict(prior,*entry))throw std::runtime_error("Another catalog control owns this root field.");}
  if(found!=shared.entries.end())for(const auto& item:found->second){const auto& prior=*item.second;if(!prior.control||((!prior.owner||prior.durable.load(std::memory_order_acquire))&&!(prior.privateSettings&&!prior.privateHistoryInstalled)))continue;bool sharedQueue=false;if(!prior.controlQueues.is_null()&&!entry->controlQueues.is_null())for(auto q=entry->controlQueues.begin();q!=entry->controlQueues.end();++q)if(prior.controlQueues.contains(q.key()))sharedQueue=true;bool sharedProject=false;if(!prior.controlProjects.is_null()&&!entry->controlProjects.is_null())for(auto p=entry->controlProjects.begin();p!=entry->controlProjects.end();++p)if(prior.controlProjects.contains(p.key()))sharedProject=true;bool sharedCapture=false;if(!prior.controlCaptures.is_null()&&!entry->controlCaptures.is_null())for(auto c=entry->controlCaptures.begin();c!=entry->controlCaptures.end();++c)if(prior.controlCaptures.contains(c.key()))sharedCapture=true;bool sharedSettings=false;if(!prior.controlSettings.is_null()&&!entry->controlSettings.is_null()){for(auto v=entry->controlSettings.begin();v!=entry->controlSettings.end();++v)if(prior.controlSettings.contains(v.key())||prior.controlSettingsAbsent.count(v.key()))sharedSettings=true;for(const auto& key:entry->controlSettingsAbsent)if(prior.controlSettings.contains(key)||prior.controlSettingsAbsent.count(key))sharedSettings=true;}if(overlaps(prior,*entry)||sharedQueue||sharedProject||sharedCapture||sharedSettings)throw std::runtime_error("Another native control is awaiting publication.");}
  if(found==shared.entries.end()){std::map<std::string,std::shared_ptr<Entry>> values;values.emplace(entry->id,entry);shared.entries.emplace(&manager,std::move(values));}else found->second.emplace(entry->id,entry);return Lease(manager,std::move(entry));
 }
 // Receipt absence is a distinct durable outcome, not a completed row binding.
 // Additional opt-in lifetime floor. No persisted-row import or IO authority.
 // Caller holds Manager::mutex; only a native prepared owner mints this DTO.
private:
 // Caller holds the model lock. Stored floor data alone cannot authorize IO.
 static std::shared_ptr<const void> authorizeRestartPublication(const Manager& manager,const Lease& proof,const std::shared_ptr<const void>& original,const RestartCatalogDisposition& disposition){
  const auto admitted=CatalogAdmissionRegistry::admittedRestartsOf(manager);if(!admitted||(disposition.schema!=5&&disposition.schema!=6&&disposition.schema!=7&&disposition.schema!=8&&disposition.schema!=9)||admitted->origin()!=disposition.origin)throw std::runtime_error("Final restart publication requires its independently admitted protocol root.");
  const auto snapshot=manager.snapshot();if(!disposition.matchesEnvelope(snapshot))throw std::runtime_error("The publication root contract changed.");auto ledger=snapshot.find(restartPreparationKey);if(ledger==snapshot.end()||!ledger->is_object()||!ledger->contains(disposition.attempt))throw std::runtime_error("The accepted preparation is unavailable.");
  auto lifetime=CatalogAdmissionRegistry::lifetimeOf(manager).lock();auto& shared=state();std::lock_guard<std::mutex> lock(shared.mutex);
  if(!lifetime||proof.manager!=&manager||!proof.entry||!proof.entry->owner||!original||proof.entry->restartOwner.get()!=original.get()||proof.entry->restartOwner.owner_before(original)||original.owner_before(proof.entry->restartOwner))throw std::runtime_error("Final publication requires this original owner's live containing lease.");
  const auto& entry=proof.entry;const auto entries=shared.entries.find(&manager);const auto floors=shared.restartFloors.find(&manager);
  if(entries==shared.entries.end()||!entries->second.count(entry->id)||entries->second.at(entry->id)!=entry||floors==shared.restartFloors.end()||floors->second.lifetime.lock()!=lifetime||!entry->restartFloor||!entry->restartDisposition||entry->restartDisposition->preparation!=disposition.preparation||!entry->durable.load(std::memory_order_acquire)||!entry->restartFloor->accepted)throw std::runtime_error("This containing publication has not acknowledged the original stage.");
  const auto row=floors->second.rows.find(disposition.attempt);if(row==floors->second.rows.end()||row->second!=entry->restartFloor||!sameRootValue(ledger->at(disposition.attempt),row->second->descriptor))throw std::runtime_error("The retained original publication binding changed.");
  return entry->restartOwner;
 }
 static bool resolutionInputsIdle(const Manager& manager){auto& shared=state();std::lock_guard lock(shared.mutex);auto found=shared.entries.find(&manager);if(found==shared.entries.end())return true;for(const auto& item:found->second)if(item.second->captures||((item.second->owner||item.second->resolving)&&!item.second->durable.load(std::memory_order_acquire)))return false;return true;}
 static Lease prepareRetainedResolution(const Manager& manager,const RestartResolutionDisposition& disposition,std::shared_ptr<const void> owner){
  if(!owner||disposition.records.empty()||!CatalogAdmissionRegistry::immutableRestartOf(manager))throw std::runtime_error("Resolution persistence needs its actual native owner and admitted root.");ResolutionEnrollment enrollment(manager,disposition);const auto snapshot=manager.snapshot();if(!disposition.matches(snapshot))throw std::runtime_error("Resolution inputs changed before containing enrollment.");RestartAdmissionLedger::validateRows(snapshot);
  auto entry=std::make_shared<Entry>(Json{{"Id",disposition.job}},false);entry->id=guid();entry->control=true;entry->resolutionOwner=std::move(owner);entry->resolutionDisposition=std::make_shared<const RestartResolutionDisposition>(disposition);entry->retirementJobs.insert(disposition.job);entry->controlRoot[disposition.ledgerKey]=snapshot.at(disposition.ledgerKey);entry->ownedRoots.insert(disposition.ledgerKey);
  auto& shared=state();std::lock_guard lock(shared.mutex);reconcileRestartLifetime(shared,manager);auto found=shared.entries.find(&manager);if(found!=shared.entries.end())for(const auto& item:found->second){const auto& prior=*item.second;if(prior.captures||((prior.owner||prior.resolving)&&!prior.durable.load(std::memory_order_acquire)))throw std::runtime_error("Another captured or pending publication owns these resolution inputs.");}
  auto floors=shared.resolutionFloors.find(&manager);ResolutionFloors next=floors==shared.resolutionFloors.end()?ResolutionFloors{}:floors->second;next.lifetime=CatalogAdmissionRegistry::lifetimeOf(manager);size_t added=0;
  for(auto row=disposition.records.begin();row!=disposition.records.end();++row){const auto key=disposition.ledgerKey+"/"+row.key();auto existing=next.rows.find(key);if(existing!=next.rows.end()){if(!sameRootValue(existing->second->record,row.value()))throw std::runtime_error("A pending or accepted resolution cannot be replaced.");entry->resolutionFloors.push_back(existing->second);}else{auto floor=std::make_shared<ResolutionFloor>(row.value(),disposition.ledgerKey);entry->resolutionFloors.push_back(floor);next.rows.emplace(key,std::move(floor));++added;}}if(next.rows.size()>(disposition.schema==9?768:disposition.schema==8?512:384))throw std::runtime_error("Resolved inventory reached its supported bound.");
  if(found==shared.entries.end()){std::map<std::string,std::shared_ptr<Entry>> values;values.emplace(entry->id,entry);found=shared.entries.emplace(&manager,std::move(values)).first;}else found->second.emplace(entry->id,entry);
  try{if(floors==shared.resolutionFloors.end())shared.resolutionFloors.emplace(&manager,std::move(next));else{floors->second.rows.swap(next.rows);floors->second.lifetime.swap(next.lifetime);}shared.restartFloorCount.fetch_add(added,std::memory_order_release);}catch(...){found->second.erase(entry->id);if(found->second.empty())shared.entries.erase(found);throw;}
  return Lease(manager,std::move(entry));
 }
 static void bindEnclosingGroup(const Manager& manager,Lease& proof,std::shared_ptr<const void> group){
  auto& shared=state();std::lock_guard lock(shared.mutex);const auto entries=shared.entries.find(&manager);
  if(!group||proof.manager!=&manager||!proof.entry||!proof.entry->control||!proof.entry->owner||proof.entry->captures||proof.entry->durable.load(std::memory_order_acquire)||proof.entry->enclosingGroup||entries==shared.entries.end()||!entries->second.count(proof.entry->id)||entries->second.at(proof.entry->id)!=proof.entry)throw std::runtime_error("The enclosing group needs its original unresolved native control.");proof.entry->enclosingGroup=std::move(group);
 }
 static std::shared_ptr<const void> enclosingGroup(const Manager& manager,const Lease* proof){
  if(!proof)return {};auto& shared=state();std::lock_guard lock(shared.mutex);const auto entries=shared.entries.find(&manager);
  if(proof->manager!=&manager||!proof->entry||!proof->entry->owner||!proof->entry->enclosingGroup||proof->entry->durable.load(std::memory_order_acquire)||entries==shared.entries.end()||!entries->second.count(proof->entry->id)||entries->second.at(proof->entry->id)!=proof->entry)throw std::runtime_error("The enclosing native group lost its original control.");return proof->entry->enclosingGroup;
 }
 static Lease prepareRetainedRestart(const Manager& manager,const RestartCatalogDisposition& disposition,std::shared_ptr<const void> originalOwner,const Lease* enclosing=nullptr,const Json* projected=nullptr){
  auto group=enclosingGroup(manager,enclosing);if(projected&&!group)throw std::runtime_error("A projected restart snapshot requires its original native enclosing group.");if(!originalOwner)throw std::runtime_error("Retained restart publication requires its original native owner.");
  RestartEnrollment enrollment(manager,disposition);std::optional<Json> ordinary;if(!projected)ordinary=manager.snapshot();const auto& snapshot=projected?*projected:*ordinary;if(!disposition.matches(snapshot))throw std::runtime_error("The retained restart disposition changed before enrollment.");if(CatalogAdmissionRegistry::immutableRestartOf(manager))RestartAdmissionLedger::validateRows(snapshot);
  auto entry=std::make_shared<Entry>(Json{{"Id",disposition.job}},false);entry->id=guid();entry->control=true;entry->enclosingGroup=group;entry->restartDisposition=std::make_shared<const RestartCatalogDisposition>(disposition);entry->restartFloor=std::make_shared<RestartFloor>(entry->restartDisposition,snapshot.at(restartPreparationKey).at(disposition.attempt));entry->restartOwner=std::move(originalOwner);
  std::vector<const Json*> pending;for(const auto& row:snapshot.at("Downloads"))if(str(row,"Id")==disposition.job)pending.push_back(&row);while(!pending.empty()){const auto* row=pending.back();pending.pop_back();entry->retirementJobs.insert(str(*row,"Id"));for(const char* key:{"Video","Audio"}){auto child=row->find(key);if(child!=row->end()&&child->is_object())pending.push_back(&*child);}}
  auto& shared=state();std::lock_guard<std::mutex> lock(shared.mutex);auto found=shared.entries.find(&manager);
  if(found!=shared.entries.end())for(const auto& item:found->second){const auto& prior=*item.second;if((prior.owner||prior.captures)&&(!prior.control||!prior.durable.load(std::memory_order_acquire))&&(overlaps(prior,*entry)||rootConflict(prior,*entry))&&!(group&&prior.enclosingGroup==group&&!group.owner_before(prior.enclosingGroup)&&!prior.enclosingGroup.owner_before(group)))throw std::runtime_error("Another publication owns this retained restart.");}
  auto floors=shared.restartFloors.find(&manager);const auto admitted=admittedRestartLedger(manager,snapshot);size_t count=admitted?admitted->preparations().size():0,totalBytes=0;
  if(admitted)for(const auto& row:admitted->preparations())totalBytes+=row.dump().size();if(floors!=shared.restartFloors.end())for(const auto& item:floors->second.rows)if(!admitted||!admitted->preparations().contains(item.first)){++count;totalBytes+=item.second->bytes;}
  const bool alreadyKnown=(admitted&&admitted->preparations().contains(disposition.attempt))||(floors!=shared.restartFloors.end()&&floors->second.rows.count(disposition.attempt));if(!alreadyKnown&&(count>=128||entry->restartFloor->bytes>8*1024*1024-totalBytes))throw std::runtime_error("Retained restart preparations reached their supported bound.");
  bool newRow=true;if(floors!=shared.restartFloors.end()){auto row=floors->second.rows.find(disposition.attempt);if(row!=floors->second.rows.end()){if(row->second->disposition->preparation!=disposition.preparation)throw std::runtime_error("An accepted or pending restart binding cannot be replaced.");entry->restartFloor=row->second;newRow=false;}else if(floors->second.rows.size()>=128||entry->restartFloor->bytes>8*1024*1024-floors->second.bytes)throw std::runtime_error("Retained restart preparations reached their supported bound.");}
  if(found==shared.entries.end()){std::map<std::string,std::shared_ptr<Entry>> entries;entries.emplace(entry->id,entry);found=shared.entries.emplace(&manager,std::move(entries)).first;}else found->second.emplace(entry->id,entry);
  try{if(newRow){if(floors==shared.restartFloors.end()){RestartFloors initial;initial.lifetime=CatalogAdmissionRegistry::lifetimeOf(manager);initial.bytes=entry->restartFloor->bytes;initial.rows.emplace(disposition.attempt,entry->restartFloor);shared.restartFloors.emplace(&manager,std::move(initial));}else{floors->second.rows.emplace(disposition.attempt,entry->restartFloor);floors->second.bytes+=entry->restartFloor->bytes;}shared.restartFloorCount.fetch_add(1,std::memory_order_release);}}
  catch(...){found->second.erase(entry->id);if(found->second.empty())shared.entries.erase(found);throw;}
  return Lease(manager,std::move(entry));
 }
public:
 static void projectRetainedRestarts(const Manager& manager,Json& catalog){auto& shared=state();if(!shared.restartFloorCount.load(std::memory_order_acquire)&&!CatalogAdmissionRegistry::anyImmutableRestarts())return;std::lock_guard<std::mutex> lock(shared.mutex);reconcileRestartLifetime(shared,manager);requireOwnedRestartRows(shared,manager,catalog,true,true);projectRestartFloors(shared,manager,catalog);requireOwnedResolutions(shared,manager,catalog,true,true);resolutionFloors(shared,manager,&catalog,catalog);}
 static void forgetRetainedRestarts(const Manager& manager)noexcept{auto& shared=state();if(!shared.restartFloorCount.load(std::memory_order_acquire)&&!CatalogAdmissionRegistry::anyImmutableRestarts())return;std::lock_guard<std::mutex> lock(shared.mutex);auto found=shared.restartFloors.find(&manager);if(found!=shared.restartFloors.end()){shared.restartFloorCount.fetch_sub(found->second.rows.size(),std::memory_order_release);shared.restartFloors.erase(found);}auto resolutions=shared.resolutionFloors.find(&manager);if(resolutions!=shared.resolutionFloors.end()){shared.restartFloorCount.fetch_sub(resolutions->second.rows.size(),std::memory_order_release);shared.resolutionFloors.erase(resolutions);}}
 static Lease prepareReceiptRetirement(const Manager& manager,const Json& receipts){
  if(!receipts.is_object()||receipts.empty())throw std::runtime_error("Missing receipt retirement bindings.");
  auto entry=std::make_shared<Entry>(Json{{"Id",""},{"PublicationCommitId",guid()}},false);entry->retiredReceipts=receipts;
  for(auto it=receipts.begin();it!=receipts.end();++it){if(binding(it.value())!=it.value()||it.key()!=str(it.value(),"PublicationCommitId"))throw std::runtime_error("Invalid receipt retirement binding.");entry->retirementJobs.insert(str(it.value(),"Id"));}
  auto& shared=state();std::lock_guard<std::mutex> lock(shared.mutex);auto found=shared.entries.find(&manager);
  if(found!=shared.entries.end())for(const auto& item:found->second)if(item.first==entry->id||(item.second->owner&&(!item.second->control||!item.second->durable.load(std::memory_order_acquire))&&overlaps(*item.second,*entry)))throw std::runtime_error("Another catalog publication owns this receipt retirement.");
  if(found==shared.entries.end()){std::map<std::string,std::shared_ptr<Entry>> entries;entries.emplace(entry->id,entry);shared.entries.emplace(&manager,std::move(entries));}else found->second.emplace(entry->id,entry);return Lease(manager,std::move(entry));
 }
 static bool recoveryMatches(const Json& before,const Json& applied,const Json& current){return recoveryRowMatches(recoveryBinding(RecoveryRow{before,applied,true}),current);}
 // Caller holds Manager::mutex. Validate all bindings before capturing any.
private:
 static Publication captureLocked(const Manager& manager,const Json& catalog,const std::map<std::string,std::shared_ptr<Entry>>& entries,const CatalogAdmissionRegistry::Publication* admission){std::vector<std::shared_ptr<Entry>> included;
  for(const auto& item:entries){const auto& entry=item.second;if(entry->control&&entry->durable.load(std::memory_order_acquire))continue;if(!entry->owner){if(entry->captures&&!entry->durable.load(std::memory_order_acquire))throw std::runtime_error("An abandoned publication outcome is still pending.");continue;}if(privatePending(*entry)&&entry->resolving&&!entry->durable.load(std::memory_order_acquire)&&!entry->captures)continue;if(entry->resolving&&!entry->durable.load(std::memory_order_acquire))throw std::runtime_error("A publication catalog outcome is being resolved. Retry shortly.");if(!contains(manager,catalog,*entry,admission))throw std::runtime_error("A catalog snapshot cannot omit or change its pending publication.");included.push_back(entry);}
  for(const auto& entry:included)++entry->captures;return Publication(manager,std::move(included));
 }
public:
 // The caller holds Manager::mutex. Query before the actual native overlay;
 // registration also requires that lock, while resolution may run outside it.
 static std::set<std::string> controlledCaptureTokens(const Manager& manager){
  std::set<std::string> tokens;auto& shared=state();std::lock_guard lock(shared.mutex);auto found=shared.entries.find(&manager);if(found==shared.entries.end())return tokens;
  for(const auto& item:found->second){const auto& entry=*item.second;if(!entry.owner||!entry.control||entry.durable.load(std::memory_order_acquire)||entry.controlCaptures.is_null())continue;for(auto row=entry.controlCaptures.begin();row!=entry.controlCaptures.end();++row)tokens.insert(row.key());}
  return tokens;
 }
 static Publication capture(const Manager& manager,const Json& catalog,const CatalogAdmissionRegistry::Publication* admission=nullptr){auto& shared=state();std::lock_guard<std::mutex> lock(shared.mutex);reconcileRestartLifetime(shared,manager);requireOwnedRestartRows(shared,manager,catalog);requireRestartFloors(shared,manager,catalog);requireOwnedResolutions(shared,manager,catalog);resolutionFloors(shared,manager,nullptr,catalog);auto found=shared.entries.find(&manager);return found==shared.entries.end()?Publication{}:captureLocked(manager,catalog,found->second,admission);}
 // Overlay and ticket enrollment share one registry lock. A projected snapshot
 // must never escape without its writer being counted by the resolver.
 static Publication capture(const Manager& manager,Json& catalog,const CatalogAdmissionRegistry::Publication* admission=nullptr){auto& shared=state();std::lock_guard<std::mutex> lock(shared.mutex);reconcileRestartLifetime(shared,manager);requireOwnedRestartRows(shared,manager,catalog,false,true);projectRestartFloors(shared,manager,catalog);requireOwnedResolutions(shared,manager,catalog);resolutionFloors(shared,manager,&catalog,catalog);auto found=shared.entries.find(&manager);if(found==shared.entries.end())return {};
  for(const auto& item:found->second){const auto& entry=*item.second;if(!privatePending(entry)||entry.privateHistoryInstalled)continue;const bool durable=entry.durable.load(std::memory_order_acquire)!=0;if(!durable&&(!entry.owner||entry.resolving)){if(entry.captures)throw std::runtime_error("Private history acknowledgement is being reconciled.");continue;}if(entry.privateSettings)catalog.at("Settings")=projectRemovalPreferences(catalog.at("Settings"),entry);else if(entry.privateRemoval)catalog=entry.privateRemoval->apply(catalog);else{validatePrivateHistory(catalog,entry);catalog.at("HistoryRemovals").at(entry.privateHistoryId)=entry.controlHistory.at(entry.privateHistoryId);}}
  return captureLocked(manager,catalog,found->second,admission);
 }
};
}
