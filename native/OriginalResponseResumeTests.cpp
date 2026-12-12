#include "Core.hpp"
#include "OriginalResponseResumeSeed.hpp"
#include "PublicationOwnership.hpp"
#include <future>
#include <iostream>
using namespace udm;
namespace {
struct Fixture {
 Manager manager;JobPtr job;std::string bytes=std::string(8192,'r');
 explicit Fixture(const fs::path& root):manager(root){
  manager.state["Settings"]["DownloadFolder"]=utf8((root/L"files").wstring());manager.state["Settings"]["CategoryFolders"]=false;manager.state["Queues"][0]["Enabled"]=false;
  Json offer={{"Id",uint64_t(1)},{"Method","GET"},{"Status",200},{"WasInterceptable",true},{"Host","example.invalid"},{"Target","/resume.bin"},{"Length",uint64_t(16384)},{"ETag","\"resume-v1\""}};
  Json capture={{"Session",std::string(32,'a')},{"Generation",uint64_t(1)},{"ResponseAdmissionEnabled",true},{"PendingResponses",Json::array({offer})}};
  {auto reserved=manager.reserveOriginalResponse(capture,offer);job=reserved.job;auto body=reserved.body.h,receipt=reserved.receipt.h;reserved.body.h=reserved.receipt.h=INVALID_HANDLE_VALUE;udmnet::DurableResponseSink sink(body,receipt,true,16384);sink.write(bytes);}
  manager.recoverOriginalResponses();
 }
 fs::path body()const{return manager.root/L"responses"/wide(job->id())/L"body";}
 fs::path part()const{return manager.root/L"responses"/wide(job->id())/L"continuation"/L"0000.part";}
 bool resume(const OriginalResponseResumeObserver& observer={},const std::function<bool()>& allowed={}){OriginalResponseResumeContext context(&observer);return manager.resumeIf(job,allowed);}
};
struct Release {std::promise<void>& promise;~Release(){try{promise.set_value();}catch(...) {}}};
}
int wmain(int argc,wchar_t** argv){
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 2;fs::create_directories(root);Json checks=Json::array();std::string error;
 const auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 const auto rejects=[&](auto action,const char* name){bool rejected=false;try{action();}catch(const std::exception&){rejected=true;}check(rejected,name);};
 try{
  {
   Fixture f(root/L"unlocked");auto& m=f.manager;const auto quota=num(m.state,"QuotaBytes");std::promise<void> entered,release;auto ready=entered.get_future();auto released=release.get_future().share();
   auto worker=std::async(std::launch::async,[&]{return f.resume([&](const char* phase){if(std::string(phase)=="copying"){entered.set_value();released.wait();}});});Release guard{release};
   check(ready.wait_for(std::chrono::seconds(5))==std::future_status::ready,"Preparation reaches a held real prefix-copy checkpoint");
   {std::unique_lock lock(m.mutex,std::try_to_lock);check(lock.owns_lock(),"Independent caller acquires the catalog while prefix copying is held");
    check(m.isActive(f.job)&&PublicationOwnership::owned(m,f.job)&&PublicationOwnership::reserved(m,f.part()),"Preparation retains job and seed-destination ownership");
    f.job->data["Description"]="newer note";f.job->data["LimitKbps"]=57;f.job->sessionLimit=73;m.save();
    rejects([&]{PublicationOwnership conflict(m,{f.job},{f.job->target()});},"Competing publication cannot acquire the held download");}
   release.set_value();check(worker.get(),"Prepared response is accepted once");
   check(!m.isActive(f.job)&&!PublicationOwnership::owned(m,f.job),"Accepted preparation releases both runtime ownership records");
   check(!f.job->data.contains("OriginalResponse")&&f.job->data.contains("OriginalResponseHistory")&&str(f.job->data,"Status")=="Queued","Queue adoption records original-response history");
   check(readText(f.body())==f.bytes&&readText(f.part())==f.bytes&&num(f.job->data,"Received")==8192&&num(f.job->data["Segments"][0],"Done")==8192,"Adopted seed and source contain the exact captured prefix");
   check(str(f.job->data,"Description")=="newer note"&&num(f.job->data,"LimitKbps")==57&&f.job->sessionLimit==73,"Concurrent notes and both rate limits survive adoption");
   check(num(m.state,"QuotaBytes")==quota&&quota==8192,"Preparation never charges captured bytes twice");
   const auto disk=Json::parse(readText(m.root/L"state.json"));check(disk["Downloads"][0]==f.job->snapshot(),"Accepted prefix metadata is durable before any request");
  }
  for(const auto* phase:{"opening","hashing-body","copying","flushing-seed","verifying-seed","publishing-seed","verifying-part","flushing-part","prepared"}){
   Fixture f(root/wide(std::string("fault-")+phase));const auto before=f.job->data;bool reached=false;
   rejects([&]{f.resume([&](const char* current){if(std::string(current)==phase){reached=true;throw std::runtime_error("Owned preparation fault");}});},"Every preparation phase reports failure without accepting a retry");
   check(reached&&f.job->data==before&&!f.manager.isActive(f.job)&&!PublicationOwnership::owned(f.manager,f.job),"Preparation failure preserves the complete record and releases ownership");
   check(readText(f.body())==f.bytes&&fs::exists(f.body().parent_path()/L"receipt"),"Preparation failure retains the authoritative body and receipt");
   check(f.resume()&&readText(f.part())==f.bytes,"Retry reuses or recreates an exact durable seed after a phase failure");
  }
  for(const auto* phase:{"copying","flushing-seed","verifying-part","flushing-part","prepared"}){
   Fixture f(root/wide(std::string("pause-")+phase));bool paused=false;
   check(!f.resume([&](const char* current){if(std::string(current)==phase){f.manager.pause(f.job);paused=true;}}),"Pause cancels prefix preparation before queue adoption");
   check(paused&&str(f.job->data,"Status")=="Paused"&&f.job->data.contains("OriginalResponse")&&!f.manager.isActive(f.job)&&!yes(f.job->data,"IndividualStart"),"Canceled preparation acknowledges durable Pause without a late start");
   check(readText(f.body())==f.bytes&&f.resume(),"Canceled preparation retains bytes for a later explicit Resume");
  }
  {
   Fixture f(root/L"stale");rejects([&]{f.resume([&](const char* phase){if(std::string(phase)=="prepared"){Lock lock(f.manager.mutex);f.job->data["ETag"]="\"new-v2\"";f.manager.save();}});},"Changed request identity rejects a prepared seed");
   check(str(f.job->data,"ETag")=="\"new-v2\""&&f.job->data.contains("OriginalResponse")&&!f.manager.isActive(f.job),"Stale preparation cannot overwrite a newer validator or retain activity");
  }
  {
   Fixture f(root/L"veto");bool prepared=false;const auto before=f.job->data;
   check(!f.resume([&](const char* phase){if(std::string(phase)=="prepared")prepared=true;},[&]{return !prepared;}),"Advisory guard may veto adoption after file preparation");
   check(prepared&&f.job->data==before&&!f.manager.isActive(f.job),"Late veto leaves the original record unchanged");
  }
  {
   Fixture f(root/L"save-failure");const auto before=f.job->data;Handle pin;
   rejects([&]{f.resume([&](const char* phase){if(std::string(phase)=="prepared")pin.h=CreateFileW((f.manager.root/L"state.json").c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr);});},"A real catalog sharing violation rejects queue adoption");
   check(bool(pin)&&f.job->data==before&&!f.manager.isActive(f.job)&&readText(f.body())==f.bytes,"Queue-save failure restores original metadata and retains its bytes");
   CloseHandle(pin.h);pin.h=INVALID_HANDLE_VALUE;check(f.resume(),"Queue adoption retries after the catalog lock is released");
  }
  {
   Fixture f(root/L"conflicting-seed");fs::create_directories(f.part().parent_path());atomicText(f.part(),"foreign-seed",false);const auto before=f.job->data;
   rejects([&]{f.resume();},"A mismatching existing seed is refused");check(f.job->data==before&&readText(f.part())=="foreign-seed"&&readText(f.body())==f.bytes,"Conflicting seed failure preserves both files and the catalog");
  }
  {
   Fixture f(root/L"held-body");Handle pin;rejects([&]{f.resume([&](const char* phase){if(std::string(phase)=="opening")pin.h=CreateFileW(f.body().c_str(),GENERIC_READ,0,nullptr,OPEN_EXISTING,0,nullptr);});},"An exclusively held response body prevents unsafe seed reads");
   check(bool(pin)&&f.job->data.contains("OriginalResponse")&&!f.manager.isActive(f.job),"Open failure cannot adopt or orphan the response");
  }
  {
   Fixture f(root/L"shutdown");std::promise<void> entered,release;auto ready=entered.get_future();auto released=release.get_future().share();
   auto worker=std::async(std::launch::async,[&]{return f.resume([&](const char* phase){if(std::string(phase)=="copying"){entered.set_value();released.wait();}});});Release guard{release};
   check(ready.wait_for(std::chrono::seconds(5))==std::future_status::ready,"Shutdown fixture holds an actual preparation worker");
   auto stopping=std::async(std::launch::async,[&]{f.manager.stop();});check(stopping.wait_for(std::chrono::milliseconds(30))==std::future_status::timeout,"Manager shutdown waits for its live preparation owner");
   release.set_value();check(!worker.get(),"Shutdown cancels the held preparation without queuing it");stopping.get();check(!f.manager.isActive(f.job)&&f.job->data.contains("OriginalResponse"),"Joined shutdown retains the original receipt and releases activity");
  }
  {
   Fixture f(root/L"legacy");check(!originalResponseResumePermit.allowed,"Preparation opt-in is absent outside an audited scope");
   {OriginalResponseResumeContext context;check(originalResponseResumePermit.allowed,"Audited scope enables preparation");ConsumeOriginalResponseResumeContext consumed;check(consumed.permit().allowed&&!originalResponseResumePermit.allowed,"A consumed permit cannot leak into nested callbacks");}
   check(!originalResponseResumePermit.allowed,"Nested context restores the caller's previous permission");
   {Lock lock(f.manager.mutex);check(f.manager.resumeIf(f.job,{}),"Legacy nested callers retain synchronous recursive-lock behavior");}
  }
 }catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
