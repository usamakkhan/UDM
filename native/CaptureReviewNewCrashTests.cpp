#include "CaptureReviewFixture.hpp"
#include <iostream>
using namespace udm;
static void abrupt(){TerminateProcess(GetCurrentProcess(),197);ExitProcess(198);}
static int child(const fs::path& folder,const std::string& kind,const std::string& mode){
 Manager manager(folder/L"state");const auto fixture=reviewFixture(manager,folder,kind);const auto shown=manager.browserCaptureReview(fixture.token);
 atomicText(folder/L"fixture.json",Json{{"token",fixture.token},{"partial",utf8(fixture.partial.wstring())},{"digest",fixture.digest},{"originalStatus",str(manager.state["BrowserCaptures"][fixture.token],"status")},{"id",fixture.original->id()}}.dump(),false);
 if(mode=="containing"){
  std::promise<void> entered,release;auto ready=entered.get_future();auto gate=release.get_future().share();std::future<void> owner;
  struct Release{std::promise<void>& p;~Release(){try{p.set_value();}catch(...){}}}guard{release};
  CatalogCheckpointTestAccess::observe(manager,[&](const char* point){if(std::string(point)=="review-new-detached"){entered.set_value();if(gate.wait_for(std::chrono::seconds(10))!=std::future_status::ready)throw std::runtime_error("Crash new gate expired");}});
  owner=std::async(std::launch::async,[&]{BrowserAdmissionContext context;manager.resolveBrowserCaptureReview(shown,"new");});
  if(ready.wait_for(std::chrono::seconds(5))!=std::future_status::ready)throw std::runtime_error("Crash new did not detach");
  manager.configure(fixture.original,{{"Description","newer containing crash edit"}});
  if(manager.state["BrowserCaptures"][fixture.token]!=shown["receiptRevision"]||!manager.pendingMediaAdmission(fixture.token)||owner.wait_for(std::chrono::seconds(0))==std::future_status::ready)throw std::runtime_error("Containing crash did not retain live pending ownership");
  abrupt();
 }
 if(mode=="temporary-flushed")CatalogCheckpointTestAccess::observe(manager,[](const char* point){if(std::string(point)=="temporary-flushed")abrupt();});
 BrowserAdmissionContext context;manager.resolveBrowserCaptureReview(shown,"new");if(mode=="installed")abrupt();return 4;
}
int wmain(int argc,wchar_t** argv){
 if(argc==5&&std::wstring(argv[1])==L"--owned-child"){try{return child(fs::absolute(argv[2]),utf8(argv[3]),utf8(argv[4]));}catch(...){return 5;}}
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);Json checks=Json::array(),cases=Json::array();std::string error;
 const auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{
  wchar_t executable[32768];const auto count=GetModuleFileNameW(nullptr,executable,32768);if(!count||count>=32768)throw std::runtime_error("Own actor path missing");
  for(const std::string kind:{"ordinary","post","media","prepared-media","media-dash","media-direct","media-sabr","media-audio","direct-audio"})for(const std::string mode:{"temporary-flushed","containing","installed"}){
   const auto folder=root/wide(kind+"-"+mode);fs::create_directories(folder);auto command=L"\""+std::wstring(executable,count)+L"\" --owned-child \""+folder.wstring()+L"\" "+wide(kind)+L" "+wide(mode);
   STARTUPINFOW startup{};startup.cb=sizeof(startup);PROCESS_INFORMATION process{};check(CreateProcessW(executable,command.data(),nullptr,nullptr,FALSE,CREATE_NO_WINDOW,nullptr,nullptr,&startup,&process),"Launch only the test's own bounded crash child");Handle thread(process.hThread),handle(process.hProcess);
   const auto waited=WaitForSingleObject(handle.h,20000);if(waited!=WAIT_OBJECT_0){TerminateProcess(handle.h,199);WaitForSingleObject(handle.h,3000);}DWORD code=0;GetExitCodeProcess(handle.h,&code);check(waited==WAIT_OBJECT_0&&code==197,"Owned child exits abruptly without Manager shutdown");
   const auto fixture=Json::parse(readText(folder/L"fixture.json"));const auto token=str(fixture,"token");auto primary=Json::parse(readText(folder/L"state/state.json"));const bool saved=mode!="temporary-flushed";const auto expected=saved?"accepted":str(fixture,"originalStatus");
   check(str(primary["BrowserCaptures"][token],"status")==expected,"Inspect raw primary before restart for the exact publication boundary");
   check(primary["Downloads"].size()==(saved?2u:1u)&&str(primary["Downloads"][0],"Id")==str(fixture,"id")&&num(primary["Downloads"][0],"Received")==7,"Abrupt New publishes exactly one new job while preserving the original identity");
   if(saved)check(!primary["BrowserCaptures"][token].contains("request"),"Published New removes the retained protected request from its accepted receipt");else check(primary["BrowserCaptures"][token].contains("request"),"A flushed but unpublished temporary file does not accept the primary request");
   if(mode=="containing")check(str(primary["Downloads"][0],"Description")=="newer containing crash edit","Containing primary preserves a newer edit before owner installation");
   if(saved){const auto accepted=primary["BrowserCaptures"][token];const auto added=str(accepted,"id");const auto found=std::find_if(primary["Downloads"].begin(),primary["Downloads"].end(),[&](const Json& row){return str(row,"Id")==added;});check(!added.empty()&&added!=str(fixture,"id")&&found!=primary["Downloads"].end()&&str(*found,"Status")=="Awaiting confirmation"&&!yes(*found,"QueueMember"),"Raw primary binds acceptance to the exact new confirmation-owned job");}
   Manager recovered(folder/L"state");check(recovered.jobs.size()==(saved?2u:1u)&&recovered.jobs[0]->id()==str(fixture,"id")&&!recovered.pendingMediaAdmission(token),"Restart retains the original and exactly the durably published new job without a transient owner");
   check(recovered.browserCaptureReview(token).is_null()==saved,"Restart exposes only an unpublished review and never replays a durable New");
   check(fileHash(wide(str(fixture,"partial")))==str(fixture,"digest"),"Original partial contents survive the abrupt decision boundary");
   if(saved){bool rejected=false;try{BrowserAdmissionContext context;recovered.resolveBrowserCaptureReview(Json{{"token",token}},"new");}catch(...){rejected=true;}check(rejected&&recovered.jobs.size()==2,"A stale native New command cannot create another copy after restart");}
   recovered.save();const auto nextPrimary=Json::parse(readText(folder/L"state/state.json"));check(str(nextPrimary["BrowserCaptures"][token],"status")==expected,"The first recovery save preserves the authoritative New outcome");recovered.stop();cases.push_back({{"kind",kind},{"phase",mode},{"expected",expected}});
  }
 }catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"error",error},{"checks",checks},{"cases",cases}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
