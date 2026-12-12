#pragma once
#include "ControlCatalogSave.hpp"
#include "CapturePresentation.hpp"
#include "MediaPublication.hpp"
#include "RestartDraftScope.hpp"
#include <unordered_map>
#include <unordered_set>
namespace udm {
// Canonical synchronous fallback only. Callers hold the model lock, while
// deferred/token/outer transactions retain their own acceptance authority.
class CanonicalAdmission {
public:
 struct Runtime {bool& transaction;std::vector<JobPtr>& pending;std::set<std::string>& existing;std::string& refresh;i64& until;std::string& stream;};
private:
 struct Before {JobPtr job;Json data;JobPtr video,audio;std::vector<Worker> workers;double speed;SpeedMeter meter;std::optional<i64> limit;};
 Manager& manager;RestartDraftScope restarts;Runtime runtime;CanonicalAdmission* previous;inline static thread_local CanonicalAdmission* current=nullptr;
 std::vector<JobPtr> jobs,pending;std::unordered_set<const Job*> original;
 std::vector<Before> before;std::unordered_map<const Job*,size_t> touched;
 std::set<std::string> existing;std::string refresh,stream; i64 until;
 Json captures;bool capturesTouched=false,capturesPresent=false,accepted=false;
 void touch(const JobPtr& job,bool routes){
  if(!job||!original.count(job.get()))return;
  if(!touched.count(job.get())){touched.emplace(job.get(),before.size());before.push_back({job,job->data,job->video,job->audio,job->workers,job->speed,job->speedMeter,job->sessionLimit});}
  if(routes&&!capturesTouched){capturesPresent=manager.state.contains("BrowserCaptures");captures=manager.state.value("BrowserCaptures",Json());capturesTouched=true;}
 }
 void rollback()noexcept{try{
  runtime.transaction=false;
  for(auto& row:before){row.job->data.swap(row.data);row.job->video.swap(row.video);row.job->audio.swap(row.audio);row.job->workers.swap(row.workers);row.job->speed=row.speed;std::swap(row.job->speedMeter,row.meter);row.job->sessionLimit.swap(row.limit);}
  manager.jobs.swap(jobs);runtime.pending.swap(pending);runtime.existing.swap(existing);
  runtime.refresh.swap(refresh);runtime.until=until;runtime.stream.swap(stream);
  if(capturesTouched){if(capturesPresent){auto row=manager.state.find("BrowserCaptures");if(row!=manager.state.end())row->swap(captures);else manager.state["BrowserCaptures"]=std::move(captures);}else manager.state.erase("BrowserCaptures");}
  restarts.release();manager.recoverRestarts();
 }catch(...){/* Preserve remaining receipts; failure must not escape unwinding. */}}
public:
 CanonicalAdmission(Manager& owner,Runtime state):manager(owner),restarts(owner),runtime(state),previous(current),until(state.until){
  if(runtime.transaction)throw std::runtime_error("The containing admission owns this save.");
  if(str(owner.state["Settings"],"DuplicatePolicy","Ask")=="Replace")owner.recoverRestarts();
  jobs=owner.jobs;pending=runtime.pending;existing=runtime.existing;refresh=runtime.refresh;until=runtime.until;stream=runtime.stream;
  original.reserve(jobs.size());before.reserve(jobs.size());for(const auto& job:jobs)original.insert(job.get());
  if(!runtime.refresh.empty())for(const auto& job:jobs)if(job->id()==runtime.refresh)touch(job,false);
  current=this;runtime.transaction=true;
 }
 CanonicalAdmission(const CanonicalAdmission&)=delete;CanonicalAdmission& operator=(const CanonicalAdmission&)=delete;
 ~CanonicalAdmission(){if(!accepted)rollback();current=previous;}
 static void observe(Manager& owner,const JobPtr& job,bool routes=false){if(current && &current->manager==&owner && !current->accepted)current->touch(job,routes);}
 void commit(const JobPtr& result){
  if(!result||std::find(manager.jobs.begin(),manager.jobs.end(),result)==manager.jobs.end())throw std::runtime_error("The admitted download was removed before saving.");
  std::unordered_set<std::string> related;for(const auto& job:manager.jobs)if(!original.count(job.get())||job==result)for(const char* key:{"DuplicateOf","ReplacementOf"})if(!str(job->data,key).empty())related.insert(str(job->data,key));
  std::vector<Json> identities,records;identities.reserve(manager.jobs.size());records.reserve(manager.jobs.size());
  std::vector<PublicationCatalogProof::ControlRow> controls;controls.reserve(manager.jobs.size());
  for(const auto& job:manager.jobs){const bool created=!original.count(job.get());auto prior=touched.find(job.get());const bool changed=prior!=touched.end()&&before[prior->second].data!=job->data;
   if(!created&&job!=result&&!related.count(job->id())&&!changed)continue;
   identities.push_back(Json{{"Id",job->id()}});records.push_back(job->snapshot());
   const auto& predecessor=created||related.count(job->id())?identities.back():changed?before[prior->second].data:records.back();
   controls.push_back({predecessor,records.back(),true,true});
  }
  std::vector<PublicationCatalogProof::ReceiptRow> receipts;
  if(capturesTouched){const Json empty=Json::object();const auto& prior=captures.is_null()?empty:captures;auto now=manager.state.find("BrowserCaptures");const auto& after=now==manager.state.end()||now->is_null()?empty:*now;
   if(!prior.is_object()||!after.is_object())throw std::runtime_error("Invalid fallback capture inventory.");receipts.reserve(prior.size()+after.size());
   for(auto row=after.begin();row!=after.end();++row){auto old=prior.find(row.key());if(old==prior.end()||*old!=row.value())receipts.push_back({row.key(),&row.value()});}
   for(auto row=prior.begin();row!=prior.end();++row)if(!after.contains(row.key()))receipts.push_back({row.key(),nullptr});
  }
  runtime.transaction=false;saveEnclosingRestartCatalog(manager,restarts,controls,{},receipts);accepted=true;
  bool restarted=false;for(const auto& row:before)if(str(row.data,"RestartAttempt")!=str(row.job->data,"RestartAttempt")){discardRetainedMediaOutput(manager,row.data);restarted=true;}
  if(restarted)manager.recoverRestarts();
 }
};
}
