#pragma once
#include "DuplicateChoiceBinding.hpp"
#include "WindowsPath.hpp"
#include "NativeDuplicateOutcome.hpp"
#include "DuplicateRemovalPlan.hpp"
#include "CatalogAdmissionRegistry.hpp"
#include "NativeAcknowledgementBinding.hpp"
namespace udm {
// Native decisions are private until a snapshot containing the complete owned
// delta is published. Factories/installers may take Manager::mutex; storage IO
// belongs to the caller outside its outer model lock.
// Numbered and completed Replace retain their candidate. Removal has a separate
// immutable plan; installation grants no cleanup, acknowledgement or resume.
class DuplicateChoicePersistence {
 enum class Kind {Numbered,CompletedReplace,Removal,RetirementRecovery,Acknowledgement};
 struct Entry {
  Kind kind=Kind::Numbered;Json before,after,receipt,original;std::string job,operation,originalId;bool remember=false;
  std::shared_ptr<const DuplicateRemovalPlan> removal;
  std::shared_ptr<const DuplicateRetirementInventory> retirement;
  std::atomic<unsigned long long> durable{0};size_t publications=0;
  bool owner=true,installed=false,resolving=false;
 };
 struct State {std::mutex mutex;std::condition_variable changed;std::map<const Manager*,std::shared_ptr<Entry>> entries;};
 static State& state(){static auto* value=new State;return *value;}
 static void retire(State& s,const Manager* m,const std::shared_ptr<Entry>& e){if(e->owner||e->publications||(e->durable.load(std::memory_order_acquire)&&!e->installed))return;auto i=s.entries.find(m);if(i!=s.entries.end()&&i->second==e)s.entries.erase(i);}
 static const char* choice(const Entry& e){return e.kind==Kind::Numbered?"Numbered":e.kind==Kind::CompletedReplace?"Replace":e.originalId.empty()?"Cancel":"Existing";}
 static void checkOriginal(const Json& catalog,const Entry& e){
  if(e.kind!=Kind::CompletedReplace)return;auto rows=catalog.find("Downloads");size_t count=0;bool matches=false;if(rows!=catalog.end()&&rows->is_array())for(const auto& row:*rows)if(str(row,"Id")==e.originalId){++count;matches=duplicateContextMatches(row,e.original);}
  if(count!=1||!matches)throw std::runtime_error("The original download changed while its replacement choice was being saved. Review it again.");
 }
 static void applyRow(Json& row,const Entry& e){
  if(!duplicateContextMatches(row,e.before))throw std::runtime_error("The duplicate download changed while its choice was being saved. Review it again.");
  row.erase("DuplicateOf");row.erase("DuplicateQueue");row["Status"]=e.after.at("Status");
  if(e.kind==Kind::CompletedReplace)for(const auto* key:{"Folder","FileName","ReplacementOf","ReplacementHash","PreviousPath"})row[key]=e.after.at(key);
 }
 static void applyAcknowledgement(Json& catalog,const Entry& e){
  if(validateCatalogFormat(catalog)<CatalogFormat::RemovalTransactions||readCatalogFormat(catalog)<CatalogFormat::RemovalTransactions)throw std::runtime_error("Invalid acknowledgement catalog format.");
  for(const auto& row:catalog.at("Downloads"))if(str(row,"Id")==e.job)throw std::runtime_error("The retired download is live again.");
  auto ledger=catalog.find("DuplicateDecisions");if(ledger==catalog.end()||!ledger->is_object()||!ledger->contains(e.job))throw std::runtime_error("The acknowledged removal outcome is missing.");
  const auto& current=ledger->at(e.job);if(current==e.receipt)return;if(current!=e.original)throw std::runtime_error("The removal changed before acknowledgement.");acknowledgeNativeRemoval(catalog,e.original);
 }
 static void apply(Json& catalog,const Entry& e){
  if(e.kind==Kind::Acknowledgement){applyAcknowledgement(catalog,e);return;}
  if(e.kind==Kind::RetirementRecovery){DuplicateRetirementInventory::validateAccepted(catalog,e.receipt);return;}
  if(e.kind==Kind::Removal){catalog=e.removal->apply(catalog);return;}
  checkOriginal(catalog,e);
  auto rows=catalog.find("Downloads");if(rows==catalog.end()||!rows->is_array())throw std::runtime_error("The duplicate download is missing.");
  Json* selected=nullptr;for(auto& row:*rows)if(str(row,"Id")==e.job){if(selected)throw std::runtime_error("The duplicate download identity is ambiguous.");selected=&row;}
  if(!selected)throw std::runtime_error("The duplicate download was removed while its choice was being saved.");
  applyRow(*selected,e);
  auto& decisions=catalog["DuplicateDecisions"];if(decisions.is_null())decisions=Json::object();if(!decisions.is_object())throw std::runtime_error("The saved duplicate choices are invalid.");decisions[e.job]=e.receipt;
  if(e.remember)catalog.at("Settings")["DuplicatePolicy"]=choice(e);
 }
 static DuplicateRetirementPermit retirementPermit(Manager& m,const Manager* owner,const std::shared_ptr<Entry>& entry){
  Lock model(m.mutex);auto current=m.snapshot();auto& s=state();std::lock_guard lock(s.mutex);
  if(!entry||owner!=&m||(entry->kind!=Kind::Removal&&entry->kind!=Kind::RetirementRecovery)||!entry->installed||!entry->durable.load(std::memory_order_acquire)||!entry->retirement||!windowsPath::equal(windowsPath::key(entry->retirement->dataRoot()),windowsPath::key(m.root)))throw std::runtime_error("File retirement needs exact durable installation proof.");
  DuplicateRetirementInventory::validateAccepted(current,entry->receipt);auto lifetime=CatalogAdmissionRegistry::lifetimeOf(m);if(lifetime.expired())throw std::runtime_error("The retirement owner has ended.");return DuplicateRetirementPermit(m,std::move(lifetime),entry->retirement,entry->receipt);
 }
public:
 enum class RecoveryAction {InstallRemoval,InstallRetirement,InstallAcknowledgement};
 class Lease {
  friend class DuplicateChoicePersistence;const Manager* manager=nullptr;std::shared_ptr<Entry> entry;
  Lease(const Manager& m,std::shared_ptr<Entry> e):manager(&m),entry(std::move(e)){}
 public:
  Lease()=default;Lease(const Lease&)=delete;Lease& operator=(const Lease&)=delete;Lease(Lease&&)=default;
  ~Lease(){if(!entry)return;auto& s=state();{std::lock_guard lock(s.mutex);entry->owner=false;retire(s,manager,entry);}s.changed.notify_all();}
  std::string selectedId()const{if(!entry)throw std::runtime_error("Missing native recovery owner.");return entry->job;}
  RecoveryAction recoveryAction()const{if(!entry||entry->installed||!entry->durable.load(std::memory_order_acquire))throw std::runtime_error("Recovery needs an accepted uninstalled outcome.");if(entry->kind==Kind::Removal)return RecoveryAction::InstallRemoval;if(entry->kind==Kind::RetirementRecovery)return RecoveryAction::InstallRetirement;if(entry->kind==Kind::Acknowledgement)return RecoveryAction::InstallAcknowledgement;throw std::runtime_error("This native outcome needs its own recovery protocol.");}
  bool resolve(){if(!entry)return false;auto& s=state();std::unique_lock lock(s.mutex);entry->resolving=true;s.changed.wait(lock,[&]{return entry->durable.load(std::memory_order_acquire)||!entry->publications;});return entry->durable.load(std::memory_order_acquire)!=0;}
  DuplicateRetirementPermit retirementPermit(Manager& m)const{return DuplicateChoicePersistence::retirementPermit(m,manager,entry);}
  void installRetirementRecovery(Manager& m){Lock model(m.mutex);if(!entry||manager!=&m||entry->kind!=Kind::RetirementRecovery||!entry->durable.load(std::memory_order_acquire))throw std::runtime_error("Storage recovery has not been durably accepted.");DuplicateRetirementInventory::validateAccepted(m.snapshot(),entry->receipt);auto& s=state();{std::lock_guard lock(s.mutex);entry->installed=true;}s.changed.notify_all();}
  void installAcknowledgement(Manager& m,const std::function<void(const char*)>& observer={}){
   if(!entry||manager!=&m||entry->kind!=Kind::Acknowledgement||!entry->durable.load(std::memory_order_acquire))throw std::runtime_error("Native acknowledgement has not been durably published.");
   auto replacement=entry->receipt;if(observer)observer("acknowledgement-install-prepared");
   {Lock model(m.mutex);NativeAcknowledgementBinding::validate(m,entry->original,entry->receipt);m.state.at("DuplicateDecisions").at(entry->job).swap(replacement);auto& s=state();{std::lock_guard lock(s.mutex);entry->installed=true;}s.changed.notify_all();}
   // The previous protected receipt is destroyed only after releasing the lock.
  }
  // Caller holds Manager::mutex. Prepare all allocating values before swapping
  // any live field; a durable result must never be half-installed in memory.
  void install(Manager& m,const JobPtr& candidate){
   if(!entry||!entry->durable.load(std::memory_order_acquire)||&m!=manager||!candidate||candidate->id()!=entry->job||std::find(m.jobs.begin(),m.jobs.end(),candidate)==m.jobs.end())throw std::runtime_error("The saved duplicate choice cannot be installed.");
   if(entry->kind==Kind::Removal){
    // Derive the accepted delta against current live state before any swap.
    // Preserve unrelated rows/progress and require the exact capture group.
    auto next=entry->removal->apply(m.snapshot());auto jobs=m.jobs;jobs.erase(std::remove(jobs.begin(),jobs.end(),candidate),jobs.end());
    // Live jobs own row storage, as after normal catalog loading. Retaining
    // serialized Downloads here would deep-copy the entire history twice on
    // each later snapshot and retain stale duplicate request/body inventories.
    next.at("Downloads").clear();
    m.state.swap(next);m.jobs.swap(jobs);auto& s=state();{std::lock_guard lock(s.mutex);entry->installed=true;}s.changed.notify_all();return;
   }
   checkOriginal(m.snapshot(),*entry);auto row=candidate->data;applyRow(row,*entry);auto next=m.state;auto& decisions=next["DuplicateDecisions"];if(decisions.is_null())decisions=Json::object();if(!decisions.is_object())throw std::runtime_error("The saved duplicate choices are invalid.");decisions[entry->job]=entry->receipt;if(entry->remember)next.at("Settings")["DuplicatePolicy"]=choice(*entry);
   candidate->data.swap(row);m.state.swap(next);auto& s=state();{std::lock_guard lock(s.mutex);entry->installed=true;}s.changed.notify_all();
  }
 };
 class Publication {
  friend class DuplicateChoicePersistence;const Manager* manager=nullptr;std::shared_ptr<Entry> entry;
  Publication(const Manager& m,std::shared_ptr<Entry> e):manager(&m),entry(std::move(e)){}
  void release(){if(!entry)return;auto& s=state();{std::lock_guard lock(s.mutex);--entry->publications;retire(s,manager,entry);}s.changed.notify_all();entry.reset();}
 public:
  Publication()=default;Publication(const Publication&)=delete;Publication& operator=(const Publication&)=delete;Publication(Publication&&)=default;
  Publication& operator=(Publication&& other){if(this!=&other){release();manager=other.manager;entry=std::move(other.entry);}return *this;}
  ~Publication(){release();}explicit operator bool()const noexcept{return bool(entry);}
  void published(unsigned long long sequence)noexcept{if(!entry||!sequence)return;auto& s=state();std::lock_guard lock(s.mutex);auto old=entry->durable.load(std::memory_order_relaxed);while(old<sequence&&!entry->durable.compare_exchange_weak(old,sequence,std::memory_order_release,std::memory_order_relaxed)){}s.changed.notify_all();}
 };
 static Lease numbered(const Manager& m,const JobPtr& candidate,bool remember){
  if(!candidate||str(candidate->data,"DuplicateOf").empty())throw std::runtime_error("There is no pending duplicate choice.");
  auto e=std::make_shared<Entry>();e->before=duplicateContextKey(candidate->data);e->after=e->before;e->after.erase("DuplicateOf");e->after.erase("DuplicateQueue");e->after["Status"]=yes(candidate->data,"DuplicateQueue")?"Queued":"Paused";e->job=candidate->id();e->operation=guid();e->remember=remember;e->receipt={{"Schema",1},{"Operation",e->operation},{"Choice","Numbered"},{"Candidate",e->job},{"RememberRequested",remember}};
  return enroll(m,std::move(e));
 }
 static Lease completedReplacement(const Manager& m,const JobPtr& candidate,const JobPtr& original,const Json& after,bool remember){
  if(!candidate||!original||candidate==original||str(candidate->data,"DuplicateOf")!=original->id()||str(original->data,"Status")!="Complete"||str(after,"ReplacementOf")!=original->id()||str(after,"Id")!=candidate->id()||str(after,"Folder")!=str(original->data,"Folder")||str(after,"FileName")!=str(original->data,"FileName")||!std::regex_match(str(after,"ReplacementHash"),std::regex("[a-fA-F0-9]{64}")))throw std::runtime_error("The completed replacement choice is invalid.");
  const auto backup=fs::path(wide(str(after,"PreviousPath")));if(!backup.is_absolute()||backup.parent_path().lexically_normal()!=original->target().parent_path().lexically_normal()||backup.lexically_normal()==original->target().lexically_normal()||after.contains("DuplicateOf")||after.contains("DuplicateQueue")||(str(after,"Status")!="Paused"&&str(after,"Status")!="Queued"))throw std::runtime_error("The replacement backup or pending state is invalid.");
  auto e=std::make_shared<Entry>();e->kind=Kind::CompletedReplace;e->before=duplicateContextKey(candidate->data);e->after=duplicateContextKey(after);e->original=duplicateContextKey(original->data);e->originalId=original->id();e->job=candidate->id();e->operation=guid();e->remember=remember;e->receipt={{"Schema",1},{"Operation",e->operation},{"Choice","Replace"},{"Candidate",e->job},{"Original",e->originalId},{"RememberRequested",remember}};return enroll(m,std::move(e));
 }
 // Caller owns Manager's lock and the candidate/publication lifetime. This
 // prepares only private state; live UI activation additionally needs retained
 // incoming captures, owned file retirement and the exact presentation handoff.
 static Lease removal(const Manager& m,const JobPtr& candidate,DuplicateRemovalPlan::Choice selected,bool remember=false,std::shared_ptr<const DuplicateRetirementInventory> inventory={}){
  if(!candidate||std::find(m.jobs.begin(),m.jobs.end(),candidate)==m.jobs.end()||str(candidate->data,"DuplicateOf").empty())throw std::runtime_error("There is no pending duplicate removal.");
  if(inventory&&!windowsPath::equal(windowsPath::key(inventory->dataRoot()),windowsPath::key(m.root)))throw std::runtime_error("The retirement inventory belongs to another catalog.");
  auto e=std::make_shared<Entry>();e->kind=Kind::Removal;e->retirement=std::move(inventory);e->removal=std::make_shared<const DuplicateRemovalPlan>(m.snapshot(),candidate->id(),selected,remember,e->retirement);e->receipt=e->removal->receipt();e->before=duplicateContextKey(candidate->data);e->after=e->before;e->job=candidate->id();e->operation=str(e->receipt,"Operation");e->originalId=str(e->receipt,"Original");e->remember=remember;return enroll(m,std::move(e));
 }
 // Decode the account-protected inventory outside this function's model
 // critical sections. Revalidate exact current acceptance before enrollment.
 static Lease recoverRetirement(Manager& m,const Json& receipt,std::shared_ptr<const DuplicateRetirementInventory> inventory){
  fs::path root;{Lock model(m.mutex);DuplicateRetirementInventory::validateAccepted(m.snapshot(),receipt);root=m.root;}
  if(!inventory||!windowsPath::equal(windowsPath::key(inventory->dataRoot()),windowsPath::key(root)))throw std::runtime_error("The storage recovery belongs to another catalog.");
  auto expected=DuplicateRetirementInventory::recover(root,receipt);if(!inventory->equivalent(*expected))throw std::runtime_error("The storage recovery inventory changed.");
  auto e=std::make_shared<Entry>();e->kind=Kind::RetirementRecovery;e->retirement=std::move(inventory);e->receipt=receipt;e->job=str(receipt,"Candidate");e->operation=str(receipt,"Operation");e->before=duplicateContextKey(Json::parse(reveal(str(receipt,"RetiredCandidate"))));e->after=e->before;
  Lock model(m.mutex);if(!windowsPath::equal(windowsPath::key(root),windowsPath::key(m.root)))throw std::runtime_error("The storage recovery catalog changed.");DuplicateRetirementInventory::validateAccepted(m.snapshot(),receipt);return enroll(m,std::move(e));
 }
 // Caller holds the model lock. This resumes only an already durable orphan,
 // never a running owner, a new choice, or a different operation's permission.
 static std::optional<Lease> acquireAcceptedRecovery(Manager& m){
  auto& s=state();std::lock_guard lock(s.mutex);auto found=s.entries.find(&m);if(found==s.entries.end())return {};const auto& e=found->second;
  if(e->owner||e->installed||e->publications||!e->durable.load(std::memory_order_acquire)||(e->kind!=Kind::Removal&&e->kind!=Kind::RetirementRecovery&&e->kind!=Kind::Acknowledgement))return {};
  e->owner=true;return Lease(m,e);
 }
 // Only the unforgeable completed worker result grants acknowledgement.
 // A published orphan keeps overlaying this exact transition until installed.
 static Lease acknowledgement(Manager& m,const DuplicateRetirementResult& result,const std::function<bool()>& cancelled={},const std::function<void(const char*)>& observer={}){
  if(cancelled&&cancelled())throw Cancelled();auto lifetime=CatalogAdmissionRegistry::lifetimeOf(m);
  if(!result.complete()||result.manager!=&m||!result.inventory||result.lifetime.expired()||lifetime.expired()||lifetime.owner_before(result.lifetime)||result.lifetime.owner_before(lifetime)||str(result.summary,"Operation")!=str(result.outcome,"Operation"))throw std::runtime_error("Native acknowledgement needs this manager's completed retirement result.");
  const auto id=str(result.outcome,"Candidate");if(!nativeRemovalOutcome(result.outcome,id)||!nativeDuplicateOutcomePending(result.outcome,id))throw std::runtime_error("Missing pending retirement outcome.");
  auto e=std::make_shared<Entry>();e->kind=Kind::Acknowledgement;e->job=id;e->operation=str(result.outcome,"Operation");e->original=result.outcome;e->receipt=e->original;e->receipt["NativeAcknowledged"]=true;e->receipt["NativeAckOperation"]=e->operation;e->retirement=result.inventory;
  if(observer)observer("acknowledgement-private-prepared");if(!m.mutex.lockUnless([&]{return cancelled&&cancelled();}))throw Cancelled();std::unique_lock lock(m.mutex,std::adopt_lock);if(cancelled&&cancelled())throw Cancelled();
  if(!windowsPath::equal(windowsPath::key(result.inventory->dataRoot()),windowsPath::key(m.root)))throw std::runtime_error("The acknowledgement catalog root changed.");NativeAcknowledgementBinding::validate(m,e->original,e->receipt);return enroll(m,e);
 }

private:
 static Lease enroll(const Manager& m,std::shared_ptr<Entry> e){
  auto& s=state();std::lock_guard lock(s.mutex);auto found=s.entries.find(&m);
  if(found!=s.entries.end()){
   const auto& prior=found->second;
   if(prior->installed&&e->kind==Kind::Acknowledgement&&((prior->kind==Kind::Removal||prior->kind==Kind::RetirementRecovery)&&prior->receipt==e->original&&prior->retirement&&prior->retirement->equivalent(*e->retirement))){found->second=e;return Lease(m,std::move(e));}
   // A lost live-install reply or allocation failure can leave an accepted
   // operation awaiting reconciliation. Reuse its identity, never replay it as
   // a fresh decision or let a different displayed request consume its proof.
   if(!prior->owner&&!prior->installed&&prior->durable.load(std::memory_order_acquire)&&prior->job==e->job&&prior->before==e->before&&prior->remember==e->remember&&prior->kind==e->kind&&prior->after==e->after&&prior->original==e->original&&prior->originalId==e->originalId&&(prior->kind!=Kind::Removal||prior->removal->sameSelection(*e->removal))&&((prior->kind!=Kind::RetirementRecovery&&prior->kind!=Kind::Acknowledgement)||(prior->receipt==e->receipt&&prior->retirement->equivalent(*e->retirement)))){prior->owner=true;return Lease(m,prior);}
   throw std::runtime_error("Another duplicate choice is still being saved.");
  }
  s.entries.emplace(&m,e);return Lease(m,std::move(e));
 }
public:
 // A row leaving the catalog is not a reusable incoming-capture target. Keep
 // candidate-retaining choices eligible and include durable orphan lifetimes.
 static bool retiring(const Manager& m,const JobPtr& job){if(!job)return false;auto& s=state();std::lock_guard lock(s.mutex);auto i=s.entries.find(&m);return i!=s.entries.end()&&!i->second->installed&&i->second->kind==Kind::Removal&&i->second->job==job->id();}
 // A durable orphan has no running worker to join, but must keep excluding
 // conflicting commands and path allocation until exact reconciliation/restart.
 static bool busy(const Manager& m,const JobPtr& job){if(!job)return false;auto& s=state();std::lock_guard lock(s.mutex);auto i=s.entries.find(&m);return i!=s.entries.end()&&!i->second->installed&&(job->id()==i->second->job||(i->second->kind!=Kind::Removal&&job->id()==i->second->originalId));}
 static bool reconcilable(const Manager& m,const JobPtr& job){
  if(!job)return false;auto& s=state();std::lock_guard lock(s.mutex);auto i=s.entries.find(&m);if(i==s.entries.end())return false;const auto& e=*i->second;if(e.owner||e.installed||!e.durable.load(std::memory_order_acquire))return false;
  return job->id()==e.job?duplicateContextMatches(job->data,e.before):(e.kind==Kind::CompletedReplace&&job->id()==e.originalId&&duplicateContextMatches(job->data,e.original));
 }
 static bool reserves(const Manager& m,const fs::path& path,const std::string& ignoreCandidate={}){
  auto& s=state();std::lock_guard lock(s.mutex);auto i=s.entries.find(&m);if(i==s.entries.end()||i->second->installed||i->second->kind==Kind::Acknowledgement||i->second->job==ignoreCandidate)return false;const auto& e=*i->second;const auto key=windowsPath::key(path);
  for(const auto* row:{&e.before,&e.after})if(windowsPath::equal(key,windowsPath::key(fs::path(wide(str(*row,"Folder")))/wide(str(*row,"FileName")))))return true;
  return e.kind==Kind::CompletedReplace&&windowsPath::equal(key,windowsPath::key(fs::path(wide(str(e.after,"PreviousPath")))));
 }
 static windowsPath::Keys destinations(const Manager& m,const std::string& ignoreCandidate={}){
  windowsPath::Keys result;auto& s=state();std::lock_guard lock(s.mutex);auto i=s.entries.find(&m);if(i==s.entries.end()||i->second->installed||i->second->kind==Kind::Acknowledgement||i->second->job==ignoreCandidate)return result;const auto& e=*i->second;
  for(const auto* row:{&e.before,&e.after})result.insert(windowsPath::key(fs::path(wide(str(*row,"Folder")))/wide(str(*row,"FileName"))));if(e.kind==Kind::CompletedReplace)result.insert(windowsPath::key(fs::path(wide(str(e.after,"PreviousPath")))));return result;
 }
 static bool requiresDirectory(const Manager& m,const fs::path& path,const std::string& ignoreCandidate={}){const auto prefix=windowsPath::key(path);for(const auto& target:destinations(m,ignoreCandidate))if(windowsPath::descendant(target,prefix))return true;return false;}
 // Reject only conflicting policy changes before mutation. Other settings and
 // all browser presentation/token updates remain independent of this delta.
 static void checkPolicyChange(const Manager& m,const std::string& current,const std::string& requested){if(current==requested)return;auto& s=state();std::lock_guard lock(s.mutex);auto i=s.entries.find(&m);if(i!=s.entries.end()&&!i->second->installed&&i->second->remember)throw std::runtime_error("Wait for the duplicate choice to finish saving before changing its remembered policy.");}
 static Publication overlay(const Manager& m,Json& catalog){
  auto& s=state();std::lock_guard lock(s.mutex);auto i=s.entries.find(&m);if(i==s.entries.end()||i->second->installed)return {};const auto& e=i->second;
  if(e->resolving&&!e->durable.load(std::memory_order_acquire)){if(e->publications)throw std::runtime_error("The duplicate choice is being reconciled. Try again shortly.");return {};}
  apply(catalog,*e);++e->publications;return Publication(m,e);
 }
 // Manager teardown calls this only after stop has joined publication owners.
 // An accepted but uninstalled record remains authoritative on disk; retaining
 // its obsolete Manager address would poison a later manager at that address.
 static void forget(const Manager& m)noexcept{auto& s=state();std::lock_guard lock(s.mutex);auto i=s.entries.find(&m);if(i!=s.entries.end()&&!i->second->owner&&!i->second->publications)s.entries.erase(i);}
 // Browser ids remain historical after a candidate leaves Downloads. Keep its
 // decision while any retained receipt or presentation still names it. This
 // does not retarget receipts or treat a missing row as a new user choice.
 // An uninspectable inventory cannot prove that a decision is unreferenced.
 // Capture identities may be borrowed while the caller holds its source lease.
 // The view is read only, is never retained, and supplies no file authority.
 static void prune(Json& catalog,const Json* captures){
  auto decisions=catalog.find("DuplicateDecisions");if(decisions==catalog.end()||!decisions->is_object())return;
  std::set<std::string> ids;auto rows=catalog.find("Downloads");if(rows==catalog.end()||!rows->is_array())return;
  const auto retain=[&](const Json& row,const char* key){auto value=row.find(key);if(value==row.end())return true;if(!value->is_string())return false;const auto& id=value->get_ref<const std::string&>();if(!id.empty())ids.insert(id);return true;};
  for(const auto& row:*rows)if(!row.is_object()||!row.contains("Id")||!retain(row,"Id"))return;
  bool allRetained=true;for(auto row=decisions->begin();row!=decisions->end();++row)if(!ids.count(row.key())&&!nativeDuplicateOutcomePending(row.value(),row.key())){allRetained=false;break;}if(allRetained&&!decisions->empty())return;
  if(captures){
   if(!captures->is_object())return;
   for(const auto& row:*captures){
    if(!row.is_object()||!retain(row,"id"))return;
    auto presentation=row.find("presentation");if(presentation!=row.end()&&(!presentation->is_object()||!presentation->contains("id")||!retain(*presentation,"id")))return;
   }
  }
  for(auto row=decisions->begin();row!=decisions->end();)if(!ids.count(row.key())&&!nativeDuplicateOutcomePending(row.value(),row.key()))row=decisions->erase(row);else ++row;
  if(decisions->empty())catalog.erase(decisions);
 }
 static void prune(Json& catalog){auto captures=catalog.find("BrowserCaptures");prune(catalog,captures==catalog.end()?nullptr:&*captures);}
};
}
