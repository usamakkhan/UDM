#pragma once
#include "Core.hpp"
#include "CatalogAdmissionRegistry.hpp"
#include <exception>
#include <algorithm>
#include <utility>
namespace udm {
// Runtime intent, observed only while an explicit Existing choice is in flight.
// A later accepted control invalidates the old optional resume, including ABA
// or a successful no-op Pause. No job layout/catalog schema field is added.
class ExistingOfferIntent {
 struct Token{std::atomic_bool current=true;};
 struct Key{const Manager* manager;const Job* job;bool operator<(const Key& other)const{return std::less<const Manager*>{}(manager,other.manager)||(manager==other.manager&&std::less<const Job*>{}(job,other.job));}};
 struct State{std::mutex mutex;std::map<Key,std::vector<std::weak_ptr<Token>>> watches;};
 static std::atomic_size_t& watchCount(){static std::atomic_size_t value{0};return value;}
 static State& state(){static auto* value=new State;return *value;}
 const Manager* manager=nullptr;std::weak_ptr<const void> lifetime;std::weak_ptr<Job> target;std::shared_ptr<Token> token;
 Key key{};
public:
 ExistingOfferIntent()=default;ExistingOfferIntent(const ExistingOfferIntent&)=delete;ExistingOfferIntent& operator=(const ExistingOfferIntent&)=delete;
 ExistingOfferIntent(ExistingOfferIntent&& other)noexcept:manager(other.manager),lifetime(std::move(other.lifetime)),target(std::move(other.target)),token(std::move(other.token)),key(other.key){}
 ExistingOfferIntent(const Manager& owner,const JobPtr& job):manager(&owner),lifetime(CatalogAdmissionRegistry::lifetimeOf(owner)),target(job),token(std::make_shared<Token>()),key{&owner,job.get()}{if(!job||lifetime.expired())throw std::runtime_error("Missing existing-download intent owner.");auto& s=state();std::lock_guard lock(s.mutex);auto& rows=s.watches[key];rows.erase(std::remove_if(rows.begin(),rows.end(),[](const auto& v){return v.expired();}),rows.end());rows.push_back(token);++watchCount();}
 ~ExistingOfferIntent(){if(!token)return;auto& s=state();std::lock_guard lock(s.mutex);--watchCount();auto found=s.watches.find(key);if(found==s.watches.end())return;auto& rows=found->second;rows.erase(std::remove_if(rows.begin(),rows.end(),[&](const auto& v){auto p=v.lock();return !p||p==token;}),rows.end());if(rows.empty())s.watches.erase(found);}
 bool current(const Manager& owner,const JobPtr& job)const{auto now=CatalogAdmissionRegistry::lifetimeOf(owner);return token&&token->current.load()&&manager==&owner&&target.lock()==job&&!lifetime.expired()&&!now.expired()&&!lifetime.owner_before(now)&&!now.owner_before(lifetime);}
 static void invalidate(const Manager& owner,const JobPtr& job)noexcept{if(!job||watchCount().load(std::memory_order_acquire)==0)return;try{auto& s=state();std::lock_guard lock(s.mutex);auto found=s.watches.find({&owner,job.get()});if(found==s.watches.end())return;for(const auto& weak:found->second)if(auto token=weak.lock())token->current=false;}catch(...){std::terminate();}}
 static void invalidateQueue(const Manager& owner,const std::string& name)noexcept{if(watchCount().load(std::memory_order_acquire)==0)return;for(const auto& job:owner.jobs){auto queue=job->data.find("Queue");if(queue!=job->data.end()&&queue->is_string()&&queue->get_ref<const std::string&>()==name)invalidate(owner,job);}}
};
// Construct after acquiring the model lock; successful Pause includes no-op
// commands. During unwinding a failed command grants no new accepted intent.
struct AcceptedExistingOfferControl {
 const Manager& manager;JobPtr job;int exceptions=std::uncaught_exceptions();
 ~AcceptedExistingOfferControl(){if(std::uncaught_exceptions()==exceptions)ExistingOfferIntent::invalidate(manager,job);}
};
struct ExistingOfferPresentationPermit{std::function<bool()> allowed;std::function<void(const char*)> observer;bool explicitExisting=false;};
inline thread_local const ExistingOfferPresentationPermit* existingOfferPresentationPermit=nullptr;
class ExistingOfferPresentationContext {
 ExistingOfferPresentationPermit permit;const ExistingOfferPresentationPermit* previous;
public:
 ExistingOfferPresentationContext(std::function<bool()> allowed,std::function<void(const char*)> observer,bool explicitExisting=false):permit{std::move(allowed),std::move(observer),explicitExisting},previous(existingOfferPresentationPermit){existingOfferPresentationPermit=&permit;}
 ~ExistingOfferPresentationContext(){existingOfferPresentationPermit=previous;}
 ExistingOfferPresentationContext(const ExistingOfferPresentationContext&)=delete;
};
class ConsumeExistingOfferPresentationContext {
 const ExistingOfferPresentationPermit* previous;
public:
 ConsumeExistingOfferPresentationContext()noexcept:previous(std::exchange(existingOfferPresentationPermit,nullptr)){}
 ~ConsumeExistingOfferPresentationContext(){existingOfferPresentationPermit=previous;}
 const ExistingOfferPresentationPermit* get()const noexcept{return previous;}
};
}
