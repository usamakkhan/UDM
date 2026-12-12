#pragma once
#include "DuplicateRetirementInventory.hpp"
#include "PublicationOwnership.hpp"
#include "ControlCatalogSave.hpp"
#include "PinnedCatalogRead.hpp"
#include "ManagedModelWork.hpp"
#include "HistoryFileProtection.hpp"
#include "HistoryGuardInspection.hpp"
#include "HistoryGuardOwnership.hpp"
#include "PreparedHistoryRemovalContext.hpp"
#include "RemovalPublicationContext.hpp"
namespace udm {
class PendingHistoryRemovalTask;
class HistoryRemovalPersistence {
 friend class PendingHistoryRemovalTask;
 friend class RemovalPreferencesPersistence;
 static void checkPreferenceOwner(const Manager& manager){if(manager.stopping||manager.catalogTransaction)throw std::runtime_error("Wait for the current catalog operation before saving removal preferences.");}
 // The retained maintenance actor owns this single lock, with no recursive
 // outer lease. Canonical callers deliberately keep the separate retire API.
 static Json retireMaintenance(Manager& m,const std::string& id,std::unique_lock<ModelMutex>& lock,const std::shared_ptr<ManagedModelWork>& work,const std::function<void(const char*)>& observer){
  const auto observe=[&](const char* stage){if(work->isCancelled())throw Cancelled();if(observer)observer(stage);if(work->isCancelled())throw Cancelled();};
  const auto relock=[&]{if(!m.mutex.lockUnless([&]{return work->isCancelled();}))throw Cancelled();lock=std::unique_lock<ModelMutex>(m.mutex,std::adopt_lock);if(work->isCancelled())throw Cancelled();};
  const auto receiptAt=[&]()->Json{if(m.catalogTransaction||m.stopping||m.fileInfoDecisionPending)throw std::runtime_error("History cleanup is deferred by current work.");auto ledger=m.state.find("HistoryRemovals");if(ledger==m.state.end()||!ledger->is_object()||!ledger->contains(id))throw std::runtime_error("Pending history cleanup is missing.");return ledger->at(id);};
  if(!lock.owns_lock()||!work)throw std::logic_error("History maintenance needs its retained model lease.");const Json receipt=receiptAt();if(!nativeHistoryRemovalReceipt(receipt,id)||num(receipt,"Version")!=2||nativeHistoryRemovalAcknowledged(receipt,id))throw std::runtime_error("History cleanup needs an unchanged pending native receipt.");const auto root=m.root;
  lock.unlock();observe("history-maintenance-recover-inventory");auto inventory=DuplicateRetirementInventory::recoverHistory(root,receipt);auto paths=inventory->paths();paths.push_back(root/L"history-removals"/(wide(str(receipt,"Operation"))+L".json"));
  relock();if(receiptAt()!=receipt)throw std::runtime_error("History cleanup changed during inventory recovery.");for(const auto& job:m.jobs)if(!job||m.isActive(job))throw std::runtime_error("History cleanup is deferred by active downloads.");const auto current=m.snapshot();DuplicateRetirementInventory::validateHistoryAccepted(current,receipt);auto ownership=PublicationOwnership::receiptRetirement(m,{},paths);ownership.beginCommit();
  lock.unlock();observe("history-maintenance-read-catalog");
  {
   Handle catalog(CreateFileW((root/L"state.json").c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr));if(!catalog)throw std::runtime_error("Cannot pin accepted history cleanup metadata.");const auto disk=parseCatalogDocument(readPinnedCatalogText(catalog.h,256*1024*1024));DuplicateRetirementInventory::validateHistoryAccepted(disk,receipt);
  }
  // Release the physical catalog pin before file IO. Unrelated saves may now
  // publish while the exact declared paths remain reserved by this actor.
  observe("history-retirement-before-files");auto report=inventory->execute(current,receipt,observe,true);observe("history-retirement-files-finished");
  Json acknowledged;if(yes(report,"Complete")){acknowledged=receipt;acknowledged["Acknowledged"]=true;acknowledged["AckOperation"]=str(receipt,"Operation");acknowledged["RetirementReport"]=protect(report.dump());}
  relock();if(receiptAt()!=receipt)throw std::runtime_error("History cleanup changed before acknowledgement.");DuplicateRetirementInventory::validateHistoryAccepted(m.snapshot(),receipt);if(!yes(report,"Complete"))return report;
  auto proof=PublicationCatalogProof::prepareHistoryAcknowledgement(m,receipt,acknowledged);lock.unlock();observe("history-ack-private-prepared");std::exception_ptr failure;try{m.save();}catch(...){failure=std::current_exception();}if(!proof.resolve()){if(failure)std::rethrow_exception(failure);throw std::runtime_error("History acknowledgement was not published.");}
  observe("history-ack-before-install");relock();proof.installHistoryAcknowledgement(m);
  report["Acknowledged"]=true;observe("history-retirement-acknowledged");return report;
 }
 static bool ordinary(const Json& row,unsigned depth=0){if(!row.is_object()||depth>64||row.contains("OriginalResponse")||!str(row,"DuplicateOf").empty())return false;for(const char* key:{"Video","Audio"})if(row.contains(key)&&!row.at(key).is_null()&&!ordinary(row.at(key),depth+1))return false;return true;}
 static bool retained(const Json& row){if(row.contains("RetainedMediaOutput"))return true;for(const char* key:{"Video","Audio"})if(row.contains(key)&&row.at(key).is_object()&&retained(row.at(key)))return true;return false;}
 static Json savedSnapshot(const Json& row){Json result=Json::object();for(const char* key:{"Id","Folder","FileName","Status","PreviousPath","Size","Received","Sha256","Finished"})if(row.contains(key))result[key]=row.at(key);for(const char* key:{"Video","Audio"})if(row.contains(key)&&row.at(key).is_object())result[key]=savedSnapshot(row.at(key));return result;}
 static Json bindReceipt(const std::shared_ptr<const DuplicateRetirementInventory>& inventory,const Json& selected,bool cleanup,bool provenance){
  const auto paths=inventory->paths();if(paths.empty()&&!provenance)return Json();const auto id=str(selected,"Id"),operation=guid();
  const auto protectedJob=paths.empty()?protect(savedSnapshot(selected).dump()):protect(selected.dump());Json receipt={{"Version",2},{"Kind","HistoryRemoval"},{"Id",id},{"Operation",operation},{"Removed",true},{"CleanupPrefetch",cleanup},{"Acknowledged",paths.empty()},{"RetiredJob",protectedJob},{"Inventory",inventory->bind(operation)}};if(paths.empty()){receipt["AckOperation"]=operation;receipt["RetirementReport"]=protect(Json{{"Complete",true},{"Files",Json::array()},{"Operation",operation}}.dump());}if(!nativeHistoryRemovalReceipt(receipt,id))throw std::runtime_error("Invalid selected history cleanup identity.");return receipt;
 }
 static bool journalsAbsent(const fs::path& root){if(fs::exists(root/L"file-operation.json"))return false;for(const wchar_t* name:{L"publications",L"replacements",L"restarts"}){const auto path=root/name;if(!fs::exists(path))continue;const auto flags=GetFileAttributesW(path.c_str());if(flags==INVALID_FILE_ATTRIBUTES||(flags&FILE_ATTRIBUTE_REPARSE_POINT))return false;for(const auto& e:fs::directory_iterator(path))if(e.path().extension()==L".json")return false;}return true;}
 static bool otherOwners(Manager& m){if(!PublicationOwnership::idle(m)||m.pendingModelWork())return true;auto pending=m.jobs;std::set<const Job*> seen;while(!pending.empty()){auto job=pending.back();pending.pop_back();if(!job||!seen.insert(job.get()).second||m.isActive(job)||job->data.contains("RetainedMediaOutput"))return true;const auto segments=job->data.find("Segments");if(segments!=job->data.end()&&(!segments->is_array()||!segments->empty()))return true;for(const char* key:{"PartsFolder","MediaFolder","ProtectedAdaptive","ProtectedSabr"}){const auto value=nativeDuplicateString(job->data,key);if(value&&!value->empty())return true;}if(job->video)pending.push_back(job->video);if(job->audio)pending.push_back(job->audio);}for(const char* key:{"HistoryRemovals","PublicationReceipts"}){const auto value=m.state.find(key);if(value!=m.state.end()&&!value->empty())return true;}const auto duplicate=m.state.find("DuplicateDecisions");if(duplicate!=m.state.end()){if(!duplicate->is_object())return true;for(auto i=duplicate->begin();i!=duplicate->end();++i)if(nativeDuplicateOutcomePending(i.value(),i.key()))return true;}return !journalsAbsent(m.root);}
 // Only the single enrolled maintenance worker may prune completed guards.
 // Until every older possible file owner is gone, retain their saved-file
 // provenance even though the corresponding cleanup is acknowledged.
 static Json guardOwnership(const Manager& manager){Json rows=Json::array();for(const auto& job:manager.jobs)rows.push_back(job->snapshot());return HistoryGuardOwnership::capture(manager.state,std::move(rows));}
 static bool pruneAcknowledged(Manager& m,std::unique_lock<ModelMutex>& lock,const std::shared_ptr<ManagedModelWork>& work,const std::function<void(const char*)>& observer){
  if(!lock.owns_lock()||!work)throw std::logic_error("History guard inspection needs its owned model lease.");
  const auto ready=[&]{if(work->isCancelled()||m.catalogTransaction||m.stopping||m.fileInfoDecisionPending)return false;for(const auto& job:m.jobs)if(!job||m.isActive(job))return false;const auto duplicate=m.state.find("DuplicateDecisions");if(duplicate!=m.state.end()){if(!duplicate->is_object())return false;for(auto i=duplicate->begin();i!=duplicate->end();++i)if(nativeDuplicateOutcomePending(i.value(),i.key()))return false;}const auto receipts=m.state.find("PublicationReceipts");return receipts==m.state.end()||(receipts->is_object()&&receipts->empty());};
  if(!ready()||!PublicationOwnership::idle(m))return false;auto history=m.state.find("HistoryRemovals");if(history==m.state.end()||!history->is_object()||history->empty())return false;
  const auto observe=[&](const char* stage){if(work->isCancelled())throw Cancelled();if(observer)observer(stage);if(work->isCancelled())throw Cancelled();};observe("history-guard-ownership-capture");const auto before=guardOwnership(m);const auto root=m.root;auto ownership=PublicationOwnership::discovery(m);
  lock.unlock();observe("history-guard-inspection-started");const bool inspectable=journalsAbsent(root)&&HistoryGuardInspection::inspect(root,before,observe);observe("history-guard-inspection-ready");
  if(!m.mutex.lockUnless([&]{return work->isCancelled();}))throw Cancelled();lock=std::unique_lock<ModelMutex>(m.mutex,std::adopt_lock);if(work->isCancelled())throw Cancelled();
  // Inspection grants no prune authority by itself. Retain the outer model
  // lease through the existing exact accepted guard-removal publication.
  if(!inspectable||!ready()||!ownership.isolatedDiscovery()||!DuplicateChoicePersistence::destinations(m).empty()||PublicationCatalogProof::historyRemovalActive(m))return false;observe("history-guard-ownership-recheck");const bool unchanged=HistoryGuardInspection::matches(before,guardOwnership(m));observe("history-guard-ownership-rechecked");if(!unchanged||!journalsAbsent(root))return false;
  ownership.release();history=m.state.find("HistoryRemovals");const Json original=*history;std::vector<PublicationCatalogProof::ReceiptRow> rows;for(auto i=original.begin();i!=original.end();++i)rows.push_back({i.key(),nullptr});*history=Json::object();
  try{saveControlCatalog(m,{}, {},nullptr,{},nullptr,rows);}catch(...){m.state["HistoryRemovals"]=original;throw;}if(observer)observer("history-guards-pruned");return true;
 }

public:
 static bool eligible(const Json& row){return ordinary(row);}
 // Audited caller holds no outer model lease. Special protocols and unusable
 // legacy destinations return false for the unchanged canonical fallback.
 static bool removeDetached(Manager& m,const JobPtr& job,std::optional<bool> expectedComplete={},bool cleanup=false,const std::function<void(const char*)>& observer={},std::string* warning=nullptr){
  if(observer)observer("history-selection-before-recovery");
  {Lock lock(m.mutex);if(!job||std::find(m.jobs.begin(),m.jobs.end(),job)==m.jobs.end())throw std::runtime_error("Select a download that is still in the list.");if(m.isActive(job))throw std::runtime_error("Pause the download and wait until it stops before removing it.");m.recoverFileOperation(job);}
  m.recoverReplacements(job,true);
  std::unique_lock lock(m.mutex);if(m.catalogTransaction||m.stopping||removalPublicationPermit)return false;
  bool leased=false;const auto validate=[&]{if(std::find(m.jobs.begin(),m.jobs.end(),job)==m.jobs.end()||(leased?m.active.count(job->id())!=0:m.isActive(job)))throw std::runtime_error("The selected download changed before removal.");if(expectedComplete&&(str(job->data,"Status")=="Complete")!=*expectedComplete)throw std::runtime_error("The selected download changed while removal was being confirmed.");for(const auto& other:m.jobs)if(str(other->data,"ReplacementOf")==job->id())throw std::runtime_error("A pending replacement depends on this record. Remove that replacement first.");};
  validate();const auto selected=job->snapshot();if(!ordinary(selected))return false;std::vector<fs::path> destinations;bool usable=true;DuplicateRetirementInventory::rows(selected,[&](const Json& row){auto folder=fs::path(wide(str(row,"Folder")));auto name=str(row,"FileName");if(!folder.is_absolute()||name.empty()||safeName(name)!=name){usable=false;return;}destinations.push_back(folder/wide(name));auto previous=str(row,"PreviousPath");if(!previous.empty()){auto path=fs::path(wide(previous));if(!path.is_absolute()){usable=false;return;}destinations.push_back(path);}});if(!usable)return false;
  auto ownership=PublicationOwnership::discoverySelection(m,{job},destinations);ownership->beginCommit();leased=true;const auto root=m.root;lock.unlock();if(observer)observer("history-selection-capture");auto inventory=DuplicateRetirementInventory::capture(root,selected,cleanup);const auto receipt=bindReceipt(inventory,selected,cleanup,true);if(observer)observer("history-selection-captured");
  lock.lock();validate();if(m.catalogTransaction||m.stopping||job->snapshot()!=selected)throw std::runtime_error("The selected download changed while temporary storage was prepared.");auto paths=inventory->paths();for(const auto& path:paths)if(PublicationOwnership::reserved(m,path,job))throw std::runtime_error("Another file owner is using the selected temporary storage.");paths.insert(paths.end(),destinations.begin(),destinations.end());auto publication=PublicationCatalogProof::prepareHistoryRemoval(m,selected,receipt,paths);lock.unlock();bool accepted=false;
  try{if(observer)observer("history-removal-private-prepared");std::exception_ptr failure;try{m.save();}catch(...){failure=std::current_exception();}accepted=publication.resolve();if(!accepted){if(failure)std::rethrow_exception(failure);throw std::runtime_error("The selected history removal was not published.");}if(observer)observer("history-removal-before-install");lock.lock();publication.installHistoryRemoval(m,[&](const std::string& id){m.existingOffers.erase(id);});if(observer)observer("history-removal-installed");return true;}
  catch(const std::exception& e){if(lock.owns_lock())lock.unlock();if(!accepted)accepted=publication.resolve();if(!accepted)throw;if(warning)try{*warning="History removal was saved; its remaining live recovery is pending: "+std::string(e.what()).substr(0,4096);}catch(...){}return true;}
  catch(...){if(lock.owns_lock())lock.unlock();if(!accepted)accepted=publication.resolve();if(!accepted)throw;if(warning)try{*warning="History removal was saved; its remaining live recovery is pending.";}catch(...){}return true;}
 }
 // Called under the canonical model lock after publication recovery. The
 // bounded inventory captures object identity, never hashes/copies payloads.
 static Json prepare(Manager& m,const Json& selected,bool cleanup){
  if(m.catalogTransaction||m.stopping)throw std::runtime_error("The containing catalog operation owns this history change.");if(!ordinary(selected))throw std::runtime_error("History cleanup needs the selected response or duplicate protocol.");const bool provenance=otherOwners(m);if(!cleanup&&!retained(selected)&&!provenance)return Json();
  auto inventory=DuplicateRetirementInventory::capture(m.root,selected,cleanup);for(const auto& path:inventory->paths())if(PublicationOwnership::reserved(m,path))throw std::runtime_error("Another file owner is still using the selected temporary storage.");return bindReceipt(inventory,selected,cleanup,provenance);
 }
 // Canonical caller holds the model lock. This is also used by the retained
 // background task; there is no dialog, offer, resume or completion replay.
 static Json retire(Manager& m,const std::string& id,const std::function<void(const char*)>& observer={}){
  Lock lock(m.mutex);if(m.catalogTransaction||m.stopping)throw std::runtime_error("Wait for the containing catalog operation before history cleanup.");auto ledger=m.state.find("HistoryRemovals");if(ledger==m.state.end()||!ledger->is_object()||!ledger->contains(id))throw std::runtime_error("Pending history cleanup is missing.");const Json receipt=ledger->at(id);if(!nativeHistoryRemovalReceipt(receipt,id)||num(receipt,"Version")!=2)throw std::runtime_error("History cleanup needs a supported native execution receipt.");if(nativeHistoryRemovalAcknowledged(receipt,id))return {{"Acknowledged",true},{"Operation",str(receipt,"Operation")}};
  auto inventory=DuplicateRetirementInventory::recoverHistory(m.root,receipt);const auto current=m.snapshot();DuplicateRetirementInventory::validateHistoryAccepted(current,receipt);
  auto paths=inventory->paths();paths.push_back(m.root/L"history-removals"/(wide(str(receipt,"Operation"))+L".json"));auto ownership=PublicationOwnership::receiptRetirement(m,{},paths);ownership.beginCommit();Json report;
  {
   Handle catalog(CreateFileW((m.root/L"state.json").c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr));if(!catalog)throw std::runtime_error("Cannot pin accepted history cleanup metadata.");const auto disk=parseCatalogDocument(readPinnedCatalogText(catalog.h,256*1024*1024));DuplicateRetirementInventory::validateHistoryAccepted(disk,receipt);
   if(observer)observer("history-retirement-before-files");report=inventory->execute(current,receipt,observer,true);
  }
  if(observer)observer("history-retirement-files-finished");if(!yes(report,"Complete"))return report;
  if(m.state["HistoryRemovals"].at(id)!=receipt)throw std::runtime_error("History cleanup changed before acknowledgement.");auto acknowledged=receipt;acknowledged["Acknowledged"]=true;acknowledged["AckOperation"]=str(receipt,"Operation");acknowledged["RetirementReport"]=protect(report.dump());m.state["HistoryRemovals"][id]=acknowledged;
  try{saveControlCatalog(m,{{inventory->selected,inventory->selected,false}}, {},nullptr,{},nullptr,{{id,&m.state["HistoryRemovals"].at(id)}});}catch(...){m.state["HistoryRemovals"][id]=receipt;throw;}
  report["Acknowledged"]=true;if(observer)observer("history-retirement-acknowledged");return report;
 }
};
}
