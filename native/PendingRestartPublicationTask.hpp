#pragma once
#include "RetainedRestartPublication.hpp"
#include "RecoveredRestartPublication.hpp"
#include "ReopenedRestartAncestry.hpp"
#include "ManagedModelWork.hpp"
#include "GroupedRestartInventoryResolution.hpp"
#include "GroupedRestartSourceRetirement.hpp"
#include <future>

namespace udm {
struct PendingRestartPublicationResult {
 std::string attempt, descriptor, hint, error;
 bool attempted=false, completed=false, published=false;
};

// The publisher family owns the private idle checks. No new general Manager
// access, source adoption, catalog write or retirement right is exposed.
class RetainedRestartPublication::MaintenanceTask {
 Manager* owner=nullptr;
 std::weak_ptr<const void> lifetime;
 std::shared_ptr<ManagedModelWork> work;
 std::future<PendingRestartPublicationResult> future;
 fs::path root;
 std::chrono::steady_clock::time_point next{};
 struct Retry {unsigned failures=0;std::chrono::steady_clock::time_point until{};};
 std::map<std::string,Retry> retries;
 std::map<std::string,std::string> completed;
 std::string cursor;
 PendingRestartPublicationResult last;
 size_t attempts=0,publications=0;

 static bool idle(Manager& manager) {
  if(manager.stopping||manager.catalogTransaction||manager.fileInfoDecisionPending||
     !PublicationOwnership::idle(manager)||!PublicationCatalogProof::resolutionInputsIdle(manager))return false;
  auto pending=manager.jobs;std::set<const Job*> seen;
  while(!pending.empty()) {
   auto job=pending.back();pending.pop_back();if(!job)return false;
   if(!seen.insert(job.get()).second)continue;
   if(manager.isActive(job))return false;
   const auto flag=job->data.find("ConfirmationPending");
   if(flag!=job->data.end()&&(!flag->is_boolean()||flag->get<bool>()))return false;
   if(job->video)pending.push_back(job->video);
   if(job->audio)pending.push_back(job->audio);
  }
  return true;
 }
 static PendingRestartPublicationResult recover(Manager& manager,
  const std::shared_ptr<ManagedModelWork>& work,const fs::path& root,
  const std::string& attempt,const std::string& descriptor,const std::string& hint,
  const std::function<void(const char*)>& observer) {
  PendingRestartPublicationResult result;result.attempt=attempt;result.descriptor=descriptor;result.hint=hint;
  try {
   if(!manager.mutex.lockUnless([&]{return work->isCancelled();}))throw Cancelled();
   std::unique_lock lock(manager.mutex,std::adopt_lock);
   const auto checkpoint=[&] {
    if(work->isCancelled()||manager.stopping)throw Cancelled();
    if(manager.root!=root||!idle(manager))throw std::runtime_error("Restart publication is waiting for an idle input scope.");
   };
   const auto observe=[&](const char* phase) {checkpoint();if(observer)observer(phase);checkpoint();};
   checkpoint();if(!CatalogAdmissionRegistry::immutableRestartOf(manager))return result;
   result.attempted=true;observe("restart-maintenance-before-inspection");
   // The live row is a scheduling hint. Authority always comes from the
   // independently inspected current containing catalog and its physical root.
   auto catalog=RecoveryJournal::snapshot(root/L"state.json");
   auto physical=CatalogRootOrigin::inspect(root,parseCatalogDocument(catalog->text()));
   const auto admitted=CatalogAdmissionRegistry::admittedRestartsOf(manager);
   if(!physical||!physical->admittedRestarts()||!admitted||
      physical->admittedRestarts()->physicalRoot()!=admitted->physicalRoot())
    throw std::runtime_error("Restart publication lost its admitted physical root.");
   const auto& rows=physical->admittedRestarts()->preparations();
   if(!rows.contains(attempt)||RecoveryFingerprint::digestBytes(rows.at(attempt).dump())!=descriptor)
    throw std::runtime_error("The scheduled restart descriptor is not durably acknowledged.");
   auto row=rows.at(attempt);bool historical=false;
   for(const auto& node:row.at("Chain")){const auto key=str(node,"Attempt");if(physical->admittedRestarts()->sourceRetirements().contains(key)||physical->admittedRestarts()->retiredSources().contains(key)||physical->admittedRestarts()->groupedSourceRetirements().contains(key)||physical->admittedRestarts()->groupedRetiredSources().contains(key)){historical=true;break;}}
   const bool grouped=physical->catalogFormat()==CatalogFormat::GroupedSourceRetirement;
   const bool resolved=physical->admittedRestarts()->groupedResolutions().contains(attempt);
   catalog.reset();physical.reset();checkpoint();
   const auto stage=root/L"acceptances"/wide(str(row,"Stage"));
   const auto final=root/L"acceptances"/wide(str(row,"Final"));
   const auto exists=[](const fs::path& path) {
    const auto flags=GetFileAttributesW(path.c_str());if(flags!=INVALID_FILE_ATTRIBUTES)return true;
    const auto error=GetLastError();if(error==ERROR_FILE_NOT_FOUND)return false;
    throw std::system_error(static_cast<int>(error),std::system_category(),"Cannot inspect pending acceptance");
   };
   const bool staged=exists(stage),published=exists(final);
   if(staged==published)throw std::runtime_error("Restart publication names are missing or ambiguous. Both are preserved.");
   if(published) {
    // Observation of the exact recorded final is not a recovered cohort or
    // source-retirement permit. It merely prevents polling a completed name.
    auto finalPin=RecoveryJournal::snapshot(final,RestartAcceptanceDescriptor::maximumBytes);
    if(!finalPin->fingerprint(checkpoint).same(RecoveryFingerprint::parse(row.at("Acceptance"))))
     throw std::runtime_error("A different object occupies the final acceptance name.");
    observe("restart-maintenance-final-observed");
   }else{
    std::unique_ptr<ReopenedRestartAcceptance> original;
    original=historical?ReopenedRestartAncestry::open(manager,attempt,checkpoint,observe):ReopenedRestartAcceptance::open(manager,attempt,checkpoint,observe);
    auto publication=RecoveredRestartPublication::prepare(manager,original,checkpoint);
    observe("restart-maintenance-before-publication");
    publication->publish(manager,checkpoint,observe);checkpoint();
    result.published=publication->isPinned();
    if(!result.published)return result;
   }
   // Release the publication reader before claiming any source. Only the
   // consuming owners can prove coverage and authorize individual deletions.
   if(grouped){
    checkpoint();
    // Discovery and containing saves temporarily own the model. Their own
    // scope checks replace idle() while that ownership is active.
    const auto cancel=[&]{if(work->isCancelled()||manager.stopping)throw Cancelled();};
    if(!resolved){
     auto inventory=GroupedRestartInventoryResolution::prepareAccepted(manager,attempt,cancel,observer);
     GroupedRestartInventoryResolution::commit(manager,inventory,cancel,observer);
    }
    checkpoint();
    auto retirement=GroupedRestartSourceRetirement::prepare(manager,attempt,cancel,observer);
    retirement->retire(manager,cancel,observer);
    if(retirement->phase()!=RestartSourceRetirement::Phase::Durable)return result;
   }
   result.completed=true;
  }catch(const std::exception& error) {result.error=std::string_view(error.what()).substr(0,4096);}
   catch(...) {result.error="Pending restart publication could not finish.";}
  return result;
 }
 void record(PendingRestartPublicationResult value,std::chrono::steady_clock::time_point now) {
  if(!value.attempted) {if(!value.error.empty())last=std::move(value);return;}
  last=std::move(value);cursor=last.attempt;++attempts;
  if(last.completed) {completed[last.attempt]=last.hint;retries.erase(last.attempt);if(last.published)++publications;}
  else {auto& retry=retries[last.attempt];retry.failures=std::min(7u,retry.failures+1);retry.until=now+std::chrono::seconds(std::min(300u,5u<<(retry.failures-1)));}
 }
 void collect(std::chrono::steady_clock::time_point now) {
  work->join();if(owner&&!lifetime.expired())owner->releaseModelWork(work);
  auto result=std::move(future);work.reset();
  try {record(result.get(),now);}catch(const std::exception& error) {last={};last.error=std::string_view(error.what()).substr(0,4096);}
 }
public:
 MaintenanceTask()=default;
 MaintenanceTask(const MaintenanceTask&)=delete;
 ~MaintenanceTask(){finish();}
 bool active()const noexcept{return bool(work);}
 size_t attempted()const noexcept{return attempts;}
 size_t published()const noexcept{return publications;}
 const PendingRestartPublicationResult& latest()const noexcept{return last;}
 void pulse(Manager& manager,std::chrono::steady_clock::time_point now=std::chrono::steady_clock::now(),std::function<void(const char*)> observer={}) {
  if(work) {if(!work->isComplete())return;collect(now);next=now;}
  if(owner&&lifetime.expired()) {owner=nullptr;root.clear();cursor.clear();completed.clear();retries.clear();next={};last={};attempts=publications=0;}
  if(owner&&owner!=&manager)throw std::logic_error("One restart publication task belongs to one live manager.");
  if(now<next||manager.fileInfoDecisionPending||!CatalogAdmissionRegistry::immutableRestartOf(manager))return;
  std::string attempt,descriptor,hint;fs::path expectedRoot;
  {
   std::unique_lock lock(manager.mutex,std::try_to_lock);next=now+std::chrono::seconds(2);
   if(!lock.owns_lock()||!idle(manager))return;
   if(root!=manager.root) {root=manager.root;cursor.clear();completed.clear();retries.clear();}
   const auto ledger=manager.state.find("RestartAcceptancePreparations");
   if(ledger==manager.state.end()||!ledger->is_object()||ledger->size()>128)return;
   const auto eligible=[&](const std::string& key,const Json& row) {
    if(!RecoveryFingerprint::hex(key,32))return false;
    const auto retry=retries.find(key);if(retry!=retries.end()&&now<retry->second.until)return false;
    if(!row.is_object()||!row.contains("Acceptance"))return false;
    std::string identity;try {identity=RecoveryFingerprint::parse(row.at("Acceptance")).json().dump()+str(row,"Stage")+str(row,"Final")+str(row,"RootOrigin");}catch(const std::exception&) {return false;}
    const auto digest=RecoveryFingerprint::digestBytes(identity);const auto done=completed.find(key);
    if(done!=completed.end()&&done->second==digest)return false;
    // Hash the bounded complete descriptor only for the selected worker; an
    // unchanged completed final uses its small non-authoritative hint above.
    attempt=key;descriptor=RecoveryFingerprint::digestBytes(row.dump());hint=digest;return true;
   };
   for(auto i=ledger->begin();i!=ledger->end();++i)if(i.key()>cursor&&eligible(i.key(),i.value()))break;
   if(attempt.empty())for(auto i=ledger->begin();i!=ledger->end();++i)if(i.key()<=cursor&&eligible(i.key(),i.value()))break;
   if(attempt.empty())return;expectedRoot=root;
  }
  auto pending=std::make_shared<ManagedModelWork>([&manager]{manager.mutex.wakeWaiters();});
  auto promise=std::make_shared<std::promise<PendingRestartPublicationResult>>();auto result=promise->get_future();
  manager.retainModelWork(pending);
  try {pending->start([&manager,pending,promise,expectedRoot,attempt,descriptor,hint,observer=std::move(observer)] {
   try {promise->set_value(recover(manager,pending,expectedRoot,attempt,descriptor,hint,observer));}
   catch(...) {promise->set_exception(std::current_exception());}
  });}catch(...) {pending->cancel();pending->join();manager.releaseModelWork(pending);throw;}
  owner=&manager;lifetime=CatalogAdmissionRegistry::lifetimeOf(manager);work=std::move(pending);future=std::move(result);
 }
 void finish()noexcept {
  if(!work)return;
  try {if(!lifetime.expired())work->cancel();collect(std::chrono::steady_clock::now());}
  catch(...) {std::terminate();}
 }
};
using PendingRestartPublicationTask=RetainedRestartPublication::MaintenanceTask;
}
