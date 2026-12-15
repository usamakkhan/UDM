#pragma once
#include "CatalogAdmissionReservation.hpp"
#include "CatalogFormat.hpp"
#include "CatalogRootLease.hpp"
#include "CatalogCompatibility.hpp"
#include "CatalogRootOrigin.hpp"
namespace udm {
// Runtime ownership and a manager-lifetime catalog format floor.
// Durable BrowserCaptures remains the authority after
// retirement/restart. Only root initialization and compatibility checks perform IO;
// observation/lease methods never take Manager locks or perform filesystem IO.
class CatalogAdmissionRegistry {
 struct Entry {std::string binding,selection;std::shared_ptr<const CatalogAdmissionReservation> prepared;std::atomic<unsigned long long> durable{0};size_t publications=0;bool owner=true,installed=false,resolving=false;Entry(std::string value,std::string identity):binding(std::move(value)),selection(std::move(identity)){};};
 static std::atomic<size_t>& immutableRootCount(){static std::atomic<size_t> value{0};return value;}
 struct State {std::shared_ptr<const RestartAdmissionLedger> restartLedger;~State(){if(restartLedger)immutableRootCount().fetch_sub(1,std::memory_order_release);}std::mutex mutex;std::condition_variable changed;std::map<std::string,std::shared_ptr<Entry>> entries;std::atomic<int> catalogFormatFloor{1};std::atomic_bool compatibilityBlocked{false};};
 std::shared_ptr<State> state=std::make_shared<State>();
 const Manager* attachedOwner=nullptr;std::unique_ptr<CatalogRootLease> rootOwner;std::unique_ptr<CatalogRootOrigin> rootOrigin;
 struct Owners {std::mutex mutex;std::map<const Manager*,std::weak_ptr<State>> values;};
 static Owners& owners(){static auto* value=new Owners;return *value;}

 static void retire(State& state,const std::string& token,const std::shared_ptr<Entry>& entry){
  if(entry->owner||entry->publications||(entry->durable.load(std::memory_order_acquire)&&!entry->installed))return;auto found=state.entries.find(token);if(found!=state.entries.end()&&found->second==entry)state.entries.erase(found);
 }
 using Pending=std::vector<std::pair<std::string,std::shared_ptr<Entry>>>;
 // The caller holds State::mutex. Preview and publication must select exactly
 // the same immutable reservations and refuse the same unresolved outcomes.
 static Pending pendingLocked(const State& current){
  Pending included;included.reserve(current.entries.size());
  for(const auto& item:current.entries){const auto& entry=*item.second;if(entry.prepared&&!entry.installed&&entry.resolving&&!entry.durable.load(std::memory_order_acquire)&&entry.publications)throw std::runtime_error("A media acceptance outcome is still being resolved. Retry shortly.");}
  for(const auto& item:current.entries){const auto& entry=*item.second;if(entry.prepared&&!entry.installed&&(!entry.resolving||entry.durable.load(std::memory_order_acquire)))included.push_back(item);}
  return included;
 }
public:
 // Type-erased weak ownership for native capabilities. The owner index, not a
 // recycled Manager address, decides whether a capability still belongs here.
 static std::weak_ptr<const void> lifetimeOf(const Manager& manager){auto& index=owners();std::lock_guard lock(index.mutex);auto found=index.values.find(&manager);return found==index.values.end()?std::weak_ptr<const void>{}:std::weak_ptr<const void>(found->second);}
 static bool anyImmutableRestarts()noexcept{return immutableRootCount().load(std::memory_order_acquire)!=0;}
 static std::shared_ptr<const RestartAdmissionLedger> admittedRestartsOf(const Manager& manager){if(!anyImmutableRestarts())return {};auto& index=owners();std::lock_guard lock(index.mutex);auto found=index.values.find(&manager);if(found==index.values.end())return {};auto current=found->second.lock();return current?current->restartLedger:nullptr;}
 static bool immutableRestartOf(const Manager& manager){return static_cast<bool>(admittedRestartsOf(manager));}
 // Manager-lifetime format floor is independent of mutable catalog rollback.
 // The shared state also expires on constructor failure and address reuse.
 CatalogFormat catalogFormat()const noexcept{return static_cast<CatalogFormat>(state->catalogFormatFloor.load(std::memory_order_acquire));}
 void requireCatalogFormat(CatalogFormat format){if(format>=CatalogFormat::OriginBound&&(!rootOrigin||rootOrigin->catalogFormat()!=format))throw std::runtime_error("This Manager cannot promote its admitted physical-root protocol. Data preserved.");const auto required=static_cast<int>(format);auto current=state->catalogFormatFloor.load(std::memory_order_acquire);while(current<required&&!state->catalogFormatFloor.compare_exchange_weak(current,required,std::memory_order_acq_rel,std::memory_order_acquire)) {}}
 void refuseCompatibility(){state->compatibilityBlocked.store(true,std::memory_order_release);throw CatalogCompatibility::Incompatible("The data folder's compatibility changed. Close UDM and reopen with a compatible version.");}
 std::unique_ptr<CatalogCompatibility> checkCompatibility(const fs::path& path,int schema){if(state->compatibilityBlocked.load(std::memory_order_acquire))refuseCompatibility();try{return CatalogCompatibility::pin(path,schema);}catch(const CatalogCompatibility::Incompatible&){state->compatibilityBlocked.store(true,std::memory_order_release);throw;}}
 void establishRootOrigin(const fs::path& path,const Json& catalog,HANDLE file=nullptr){if(!rootOwner)throw std::logic_error("Root initialization requires this Manager's ownership.");if(rootOrigin)throw std::logic_error("A Manager cannot replace its admitted physical-root contract.");auto admitted=CatalogRootOrigin::activate(path,catalog,file);auto ledger=admitted?admitted->admittedRestarts():nullptr;rootOrigin=std::move(admitted);if(ledger){state->restartLedger=std::move(ledger);immutableRootCount().fetch_add(1,std::memory_order_release);}}
 void validateRootCatalog(const Json& catalog)const{if(rootOrigin)rootOrigin->validateCatalog(catalog);else if(readCatalogFormat(catalog)>=CatalogFormat::OriginBound)throw std::runtime_error("This Manager cannot promote an unbound root. Data preserved.");}
 void claimRoot(const fs::path& path){if(rootOwner)throw std::logic_error("This manager already owns a catalog root.");rootOwner=std::make_unique<CatalogRootLease>(path);}
 CatalogAdmissionRegistry()=default;CatalogAdmissionRegistry(const CatalogAdmissionRegistry&)=delete;CatalogAdmissionRegistry& operator=(const CatalogAdmissionRegistry&)=delete;
 ~CatalogAdmissionRegistry(){if(!attachedOwner)return;auto& index=owners();std::lock_guard lock(index.mutex);auto i=index.values.find(attachedOwner);if(i!=index.values.end()&&i->second.lock()==state)index.values.erase(i);}
 void attach(const Manager& manager){auto& index=owners();std::lock_guard lock(index.mutex);if(attachedOwner&&attachedOwner!=&manager)throw std::logic_error("Capture ownership is already attached.");auto i=index.values.find(&manager);if(i!=index.values.end()&&!i->second.expired()&&i->second.lock()!=state)throw std::logic_error("Another capture registry owns this manager.");index.values[&manager]=state;attachedOwner=&manager;}
 static void retainPostBodyReferences(const Manager& manager,PostBodyReferences& refs){std::shared_ptr<State> current;{auto& index=owners();std::lock_guard lock(index.mutex);auto i=index.values.find(&manager);if(i==index.values.end())return;current=i->second.lock();}if(!current)return;std::lock_guard lock(current->mutex);for(const auto& item:current->entries)if(item.second->prepared&&!item.second->installed)item.second->prepared->retainPostBodyReferences(refs);}
 enum class Phase { Missing, Preparing, Prepared, Resolving, Committed };
 struct Status {Phase phase=Phase::Missing;unsigned long long durableSequence=0;};
 // Read-only ownership observation. This never acquires a lease, publishes a
 // receipt or releases another caller's reservation. Wait outside Manager's
 // lock; durable publication alone is insufficient until live installation or
 // terminal owner/publication retirement.
 class Observation {
  friend class CatalogAdmissionRegistry;
  std::shared_ptr<State> state;std::shared_ptr<Entry> entry;
  Observation(std::shared_ptr<State> owner,std::shared_ptr<Entry> value):state(std::move(owner)),entry(std::move(value)){}
 public:
  Observation()=default;
  explicit operator bool()const noexcept{return entry!=nullptr;}
  bool wait()const{
   if(!entry||!state)throw std::runtime_error("Missing media admission observation.");
   std::unique_lock<std::mutex> lock(state->mutex);
   state->changed.wait(lock,[&]{return entry->installed||(!entry->owner&&!entry->publications);});
   return entry->durable.load(std::memory_order_acquire)!=0;
  }
 };
 Observation observe(const std::string& token,const std::string& selection)const{
  std::lock_guard<std::mutex> lock(state->mutex);auto found=state->entries.find(token);if(found==state->entries.end())return {};
  if(selection.empty()||found->second->selection!=selection)throw std::runtime_error("The pending media selection changed. Do not reuse its token.");
  return Observation(state,found->second);
 }
 class Lease {
  friend class CatalogAdmissionRegistry;
  std::shared_ptr<State> state;std::shared_ptr<Entry> entry;std::string token;
  Lease(std::shared_ptr<State> owner,std::string operation,std::shared_ptr<Entry> value):state(std::move(owner)),entry(std::move(value)),token(std::move(operation)){}
 public:
  Lease()=default;Lease(const Lease&)=delete;Lease& operator=(const Lease&)=delete;
  Lease(Lease&&)=default;
  Lease& operator=(Lease&& other){if(this!=&other){release();state=std::move(other.state);entry=std::move(other.entry);token=std::move(other.token);}return *this;}
  ~Lease(){release();}
  void release(){if(!state||!entry)return;{std::lock_guard<std::mutex> lock(state->mutex);entry->owner=false;retire(*state,token,entry);}state->changed.notify_all();entry.reset();state.reset();}
  bool committed()const noexcept{return entry&&entry->durable.load(std::memory_order_acquire)!=0;}
  // Caller must not hold Manager's lock: a captured writer may need it before
  // retiring its ticket. Freeze new uncommitted captures, then resolve success
  // or wait for all already-captured writes to become terminal.
  bool resolve(){if(!state||!entry)return false;std::unique_lock<std::mutex> lock(state->mutex);entry->resolving=true;state->changed.wait(lock,[&]{return committed()||entry->publications==0;});return committed();}
  // Caller holds Manager's lock and has installed the accepted job/receipt in
  // live state. Until this handoff, even a committed entry remains an overlay.
  void installed(){if(!state||!entry||!committed())throw std::runtime_error("Media acceptance has not been published.");{std::lock_guard<std::mutex> lock(state->mutex);entry->installed=true;}state->changed.notify_all();}
  // A legacy pending barrier and its final acceptance need distinct durability
  // proofs. Drain the installed first phase outside Manager before reacquiring
  // the token; an older pending snapshot must not prove the accepted phase.
  void retireInstalled(){
   if(!state||!entry)return;auto shared=state;auto value=entry;const auto operation=token;
   {std::unique_lock<std::mutex> lock(shared->mutex);if(!value->installed)throw std::runtime_error("The capture barrier is not installed.");value->owner=false;shared->changed.wait(lock,[&]{return value->publications==0;});retire(*shared,operation,value);}
   shared->changed.notify_all();entry.reset();state.reset();
  }
  void prepare(std::shared_ptr<const CatalogAdmissionReservation> candidate){
   if(!state||!entry||!candidate||candidate->operation()!=token||candidate->binding()!=entry->binding)throw std::runtime_error("The selected media operation changed.");
   std::lock_guard<std::mutex> lock(state->mutex);
   if(!entry->owner)throw std::runtime_error("This media operation is no longer active.");
   if(entry->prepared){if(entry->prepared==candidate)return;throw std::runtime_error("This media operation is already prepared.");}
   for(const auto& item:state->entries){const auto& other=item.second;if(other==entry||!other->prepared||other->installed)continue;
    const bool sharedReuse=candidate->existingReuse()&&other->prepared->existingReuse();
    if((!sharedReuse&&!candidate->jobId().empty()&&candidate->jobId()==other->prepared->jobId())||(candidate->exclusiveDestination()&&other->prepared->exclusiveDestination()&&candidate->sharesDestination(*other->prepared)))throw std::runtime_error("Another pending media operation is using this download or destination.");
   }
   entry->prepared=std::move(candidate);
  }
 };
 struct CaptureProjection {std::string token;Json before,after;};
 class Publication {
  friend class CatalogAdmissionRegistry;
  std::shared_ptr<State> state;std::vector<std::pair<std::string,std::shared_ptr<Entry>>> entries;std::vector<CaptureProjection> projections;
  Publication(std::shared_ptr<State> owner,std::vector<std::pair<std::string,std::shared_ptr<Entry>>> included,std::vector<CaptureProjection> changes={}):state(std::move(owner)),entries(std::move(included)),projections(std::move(changes)){}
  void finish(){if(!state)return;{std::lock_guard<std::mutex> lock(state->mutex);for(const auto& item:entries){--item.second->publications;retire(*state,item.first,item.second);}}state->changed.notify_all();entries.clear();projections.clear();state.reset();}
 public:
  explicit operator bool()const noexcept{return !entries.empty();}
  Publication()=default;Publication(const Publication&)=delete;Publication& operator=(const Publication&)=delete;Publication(Publication&&)=default;
  Publication& operator=(Publication&& other){if(this!=&other){finish();state=std::move(other.state);entries=std::move(other.entries);projections=std::move(other.projections);}return *this;}
  ~Publication(){finish();}
  // Only this actual enrolled snapshot can witness a native transformation.
  // A JSON preview, another Manager or a default ticket grants no such proof.
  bool projectsCapture(const Manager& manager,const std::string& token,const Json& before,const Json& after)const{
   if(!state||entries.empty()||CatalogAdmissionRegistry::lifetimeOf(manager).lock().get()!=state.get())return false;
   return std::any_of(projections.begin(),projections.end(),[&](const auto& value){return value.token==token&&value.before==before&&value.after==after;});
  }
  // Call only after these exact snapshot bytes have been durably published.
  // Preallocated entry references make this post-write proof allocation-free.
  void published(unsigned long long sequence)noexcept{
   if(!sequence)return;
   for(const auto& item:entries){auto& value=item.second->durable;auto old=value.load(std::memory_order_relaxed);while(old<sequence&&!value.compare_exchange_weak(old,sequence,std::memory_order_release,std::memory_order_relaxed)){};}
   // Synchronize with resolve's predicate/wait boundary so a successful write
   // cannot notify just before the resolver begins sleeping.
   if(state){std::lock_guard<std::mutex> lock(state->mutex);state->changed.notify_all();}
  }
 };
 Lease acquire(std::string token,std::string binding,std::string selection={}){
  if(token.empty()||binding.empty())throw std::runtime_error("Invalid media operation identity.");
  std::lock_guard<std::mutex> lock(state->mutex);if(state->entries.count(token))throw std::runtime_error("This media operation is already being processed.");
  if(!selection.empty())for(const auto& item:state->entries)if(!item.second->installed&&item.second->selection==selection)throw std::runtime_error("This video selection is already being accepted. Wait for its download to appear.");
  auto entry=std::make_shared<Entry>(std::move(binding),std::move(selection));state->entries.emplace(token,entry);return Lease(state,std::move(token),std::move(entry));
 }
 // Canonical controls hold Manager::mutex while changing capture notices.
 // Preview the same native-owned projections used by their eventual save.
 // This is expected output, not a publication ticket or acceptance witness.
 static Json controlCaptureOutcomes(const Manager& manager){
  std::shared_ptr<State> current;{auto& index=owners();std::lock_guard lock(index.mutex);auto found=index.values.find(&manager);if(found!=index.values.end())current=found->second.lock();}
  Pending pending;if(current){std::lock_guard lock(current->mutex);pending=pendingLocked(*current);}
  // The canonical caller already holds Manager::mutex. Without an eligible
  // admission, no projection can change these receipt bytes. Avoid cloning
  // Settings and every job merely to return the same capture store.
  if(pending.empty())return manager.state.value("BrowserCaptures",Json::object());
  auto snapshot=manager.snapshot();for(const auto& item:pending)item.second->prepared->overlay(snapshot);
  return snapshot.value("BrowserCaptures",Json::object());
 }
 Publication overlay(Json& snapshot,const std::set<std::string>& controlledCaptures={}){
  std::lock_guard<std::mutex> lock(state->mutex);auto included=pendingLocked(*state);std::vector<CaptureProjection> changes;
  // Copy only the explicitly controlled receipt rows, and only when an actual
  // native overlay is enrolled. Ordinary saves incur no capture-store clone.
  if(!included.empty()&&!controlledCaptures.empty()){
   changes.reserve(controlledCaptures.size());const auto rows=snapshot.find("BrowserCaptures");
   for(const auto& token:controlledCaptures)changes.push_back({token,rows!=snapshot.end()&&rows->is_object()&&rows->contains(token)?rows->at(token):Json(),Json()});
  }
  for(const auto& item:included)item.second->prepared->overlay(snapshot);
  const auto rows=snapshot.find("BrowserCaptures");
  for(auto& value:changes){const Json* after=rows!=snapshot.end()&&rows->is_object()&&rows->contains(value.token)?&rows->at(value.token):nullptr;if(after?*after==value.before:value.before.is_null())value.token.clear();else if(after)value.after=*after;}
  changes.erase(std::remove_if(changes.begin(),changes.end(),[](const auto& value){return value.token.empty();}),changes.end());
  for(const auto& item:included)++item.second->publications;
  return Publication(state,std::move(included),std::move(changes));
 }
 Status lookup(const std::string& token)const{
  std::lock_guard<std::mutex> lock(state->mutex);auto found=state->entries.find(token);if(found==state->entries.end())return {};
  const auto& entry=*found->second;const auto durable=entry.durable.load(std::memory_order_acquire);return {durable?Phase::Committed:entry.resolving?Phase::Resolving:entry.prepared?Phase::Prepared:Phase::Preparing,durable};
 }
 std::optional<std::vector<PreparedRefreshViewPtr>> tryPendingRefreshViews()const{
  std::unique_lock<std::mutex> lock(state->mutex,std::try_to_lock);if(!lock.owns_lock())return std::nullopt;
  std::vector<PreparedRefreshViewPtr> result;for(const auto& item:state->entries)if(item.second->prepared&&!item.second->installed)if(auto view=item.second->prepared->preparedRefreshView())result.push_back(std::move(view));return result;
 }
 bool ownsPendingJob(const std::string& id)const{std::lock_guard<std::mutex> lock(state->mutex);for(const auto& item:state->entries){const auto& entry=*item.second;if(entry.prepared&&!entry.installed&&entry.prepared->jobId()==id)return true;}return false;}
 bool reservesDirectory(const fs::path& path)const{std::lock_guard<std::mutex> lock(state->mutex);for(const auto& item:state->entries){const auto& entry=*item.second;if(entry.prepared&&!entry.installed&&entry.prepared->exclusiveDestination()&&entry.prepared->requiresDirectory(path))return true;}return false;}
 bool reserves(const fs::path& path,const std::string& ignoreJob={})const{
  std::lock_guard<std::mutex> lock(state->mutex);for(const auto& item:state->entries){const auto& entry=*item.second;
   if(entry.prepared&&!entry.installed&&entry.prepared->jobId()!=ignoreJob&&entry.prepared->exclusiveDestination()&&entry.prepared->ownsDestination(path))return true;
  }return false;
 }
};
}
