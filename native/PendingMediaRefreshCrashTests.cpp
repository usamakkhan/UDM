#include "CaptureTransactions.hpp"
#include "MediaAdmission.hpp"
#include "BrowserAdmissionContext.hpp"
#include "ExistingCaptureTarget.hpp"
#include "PendingMediaRefreshFixture.hpp"
#include "PreparedRefreshView.hpp"
#include <future>
#include <iostream>
using namespace udm;
namespace udm {struct CatalogCheckpointTestAccess {static void observe(Manager& m,std::function<void(const char*)> f){Lock lock(m.mutex);m.catalogCheckpoint=std::move(f);}};}
static Json checks=Json::array(),cases=Json::array();
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
static std::string token(){auto s=guid();for(int p:{20,16,12,8})s.insert(p,"-");return std::to_string(epoch())+"-"+s;}
static Json proposal(const Json& row){const auto found=row.find("ProtectedRefreshOffer");return found==row.end()?Json():*found;}
static Json media(const std::string& kind,const char* revision){auto m=pendingMediaRequest(kind=="dash"?"adaptive":kind,revision);if(kind=="dash"){m["plan"]["type"]="dash";m["plan"]["tracks"][0]["segments"][0]["url"]=std::string("https://cdn.example.test/segment.mp4?revision=")+revision;}m["headers"]={{"Cookie","synthetic-crash-private-cookie=secret"}};return m;}
static void die(){if(!TerminateProcess(GetCurrentProcess(),197))ExitProcess(198);Sleep(INFINITE);}
static bool markerMode(const std::string& mode){return mode.rfind("containing-",0)==0||mode.rfind("rejected-",0)==0||mode=="cancel-committed"||mode=="cancel-accepted"||mode=="cancel-before-owner-install"||mode=="retry-conflict";}
static bool seeded(const std::string& mode){return mode.rfind("retry-",0)==0||mode=="cancel-temporary-flushed"||mode=="cancel-committed";}
static std::string expected(const std::string& mode){
 if(mode=="temporary-opened"||mode=="bytes-written"||mode=="temporary-flushed"||mode=="rejected-unsaved")return "missing";
 if(mode=="rejected-persisted"||mode=="retry-temporary-flushed"||mode=="cancel-temporary-flushed")return "prepared";
 if(mode=="containing-review"||mode=="containing-remove"||mode=="containing-child"||mode=="containing-proposal"||mode=="retry-conflict")return "review";
 if(mode=="cancel-committed")return "discarded";return "accepted";
}
static void ready(const fs::path& folder,Manager& manager,const JobPtr& original,const Json& fixture,bool ownerWaiting=false,bool cancelWaiting=false){
 Lock lock(manager.mutex);const auto id=str(fixture,"token");const auto& row=manager.state["BrowserCaptures"][id];const bool present=std::find(manager.jobs.begin(),manager.jobs.end(),original)!=manager.jobs.end();
 Json marker={{"token",id},{"liveStatus",str(row,"status")},{"ownerWaiting",ownerWaiting},{"cancelWaiting",cancelWaiting},{"originalPresent",present},{"currentTarget",present?existingCaptureTarget(*original):Json()},{"currentProposal",proposal(original->data)},{"oldProposalStillLive",proposal(original->data)==fixture["oldProposal"]},{"pendingOwner",manager.pendingMediaAdmission(id)}};
 if(!str(fixture,"priorToken").empty())marker["priorStillPending"]=manager.state["BrowserCaptures"][str(fixture,"priorToken")].contains("presentation");atomicText(folder/L"ready.json",marker.dump(),false);
}
static int child(const fs::path& folder,const std::string& mode){
 const auto fixture=Json::parse(readText(folder/L"fixture.json"));Manager manager(folder/L"state");auto original=manager.jobs.at(0);manager.beginAddressRefresh(original,true);auto message=fixture.at("message");const auto id=str(fixture,"token"),fingerprint=str(fixture,"fingerprint");
 manager.pendingRefreshReady=[&]{auto views=manager.tryPendingRefreshViews();if(!views)return;for(const auto& view:*views)if(view->token==id&&view->protocol==3&&view->media)atomicText(folder/L"preview.json",Json{{"token",id},{"protocol",3},{"id",view->jobId},{"format",view->media->format},{"output",view->media->output},{"sabr",view->media->sabr}}.dump(),false);};
 if(mode.rfind("containing-",0)==0||mode=="cancel-before-owner-install"){
  std::promise<void> entered,release;auto atGate=entered.get_future();auto gate=release.get_future().share();std::future<JobPtr> owner;std::future<void> cancel;
  struct Release{std::promise<void>& p;~Release(){try{p.set_value();}catch(...){}}}guard{release};
  owner=std::async(std::launch::async,[&]{BrowserAdmissionContext context;try{return manager.receiveBrowserMedia(message,[&](const char* phase){if(std::string(phase)=="detached-ready"){entered.set_value();if(gate.wait_for(std::chrono::seconds(25))!=std::future_status::ready)throw std::runtime_error("Crash owner gate expired");}});}catch(...){return JobPtr{};}});
  if(atGate.wait_for(std::chrono::seconds(8))!=std::future_status::ready)throw std::runtime_error("Owner did not reach detached publication");
  if(mode=="cancel-before-owner-install")cancel=std::async(std::launch::async,[&]{manager.cancelPendingRefreshPresentation(id,fingerprint,original->id());});
  if(mode=="containing-review")manager.configure(original,{{"ProtectedHeaders",protect(legacyDictionary(Json(Headers{{"User-Agent","newer containing parent session"}})).dump())}});
  else if(mode=="containing-remove")manager.remove(original);
  else if(mode=="containing-proposal")manager.receive(media(str(fixture,"kind"),"newer"));
  else if(mode=="containing-child"){Lock lock(manager.mutex);auto track=original->video?original->video:original->audio;if(!track)throw std::runtime_error("Missing child fixture");track->data["ProtectedHeaders"]=protect(legacyDictionary(Json(Headers{{"User-Agent","newer containing child session"}})).dump());manager.save();}
  else if(mode=="containing-progress"){Lock lock(manager.mutex);original->data["Received"]=32;manager.save();}
  else manager.save();
  ready(folder,manager,original,fixture,owner.wait_for(std::chrono::seconds(0))!=std::future_status::ready,cancel.valid()&&cancel.wait_for(std::chrono::seconds(0))!=std::future_status::ready);
  Sleep(20000);return 11;
 }
 if(mode.rfind("rejected-",0)==0){
  bool failed=false;{BrowserAdmissionContext context;try{manager.receiveBrowserMedia(message,[](const char* phase){if(std::string(phase)=="temporary-flushed")throw std::runtime_error("Owned crash rejection");});}catch(...){failed=true;}}
  if(!failed||str(manager.state["BrowserCaptures"][id],"status")!="prepared"||manager.pendingMediaAdmission(id))throw std::runtime_error("Failed preparation did not settle");if(mode=="rejected-persisted")manager.save();ready(folder,manager,original,fixture);Sleep(20000);return 11;
 }
 if(mode=="cancel-temporary-flushed"||mode=="cancel-committed"){
  if(mode=="cancel-temporary-flushed")CatalogCheckpointTestAccess::observe(manager,[](const char* phase){if(std::string(phase)=="temporary-flushed")die();});
  manager.cancelPendingRefreshPresentation(id,fingerprint,original->id());CatalogCheckpointTestAccess::observe(manager,{});ready(folder,manager,original,fixture);Sleep(20000);return 11;
 }
 if(mode=="cancel-accepted"){
  {BrowserAdmissionContext context;manager.receiveBrowserMedia(message);}manager.cancelPendingRefreshPresentation(id,fingerprint,original->id());ready(folder,manager,original,fixture);Sleep(20000);return 11;
 }
 if(mode=="retry-conflict"){
  manager.configure(original,{{"ProtectedHeaders",protect(legacyDictionary(Json(Headers{{"User-Agent","changed before explicit retry"}})).dump())}});bool refused=false;{BrowserAdmissionContext context(true,nullptr,nullptr,true);try{manager.receiveBrowserMedia(message);}catch(...){refused=true;}}
  if(!refused||str(manager.state["BrowserCaptures"][id],"status")!="review")throw std::runtime_error("Conflicting retry did not retain review");ready(folder,manager,original,fixture);Sleep(20000);return 11;
 }
 BrowserAdmissionContext context(true,nullptr,nullptr,seeded(mode));const auto boundary=mode=="retry-temporary-flushed"?"temporary-flushed":mode=="retry-committed"?"committed":mode;
 manager.receiveBrowserMedia(message,[&](const char* phase){if(boundary==phase)die();});return 9;
}
struct OwnedChild{Handle process,thread;~OwnedChild(){if(process&&WaitForSingleObject(process.h,0)==WAIT_TIMEOUT){TerminateProcess(process.h,199);WaitForSingleObject(process.h,5000);}}};
static void runChild(const fs::path& folder,const std::string& mode){
 wchar_t path[32768]{};if(!GetModuleFileNameW(nullptr,path,32768))throw std::runtime_error("Own executable missing");fs::path executable(path);auto command=quote(executable.wstring())+L" --pending-media-crash-child "+quote(folder.wstring())+L" "+quote(wide(mode));STARTUPINFOW startup{sizeof(startup)};PROCESS_INFORMATION info{};
 if(!CreateProcessW(executable.c_str(),command.data(),nullptr,nullptr,FALSE,CREATE_NO_WINDOW,nullptr,executable.parent_path().c_str(),&startup,&info))throw std::runtime_error("Cannot create owned media crash child");OwnedChild owned{Handle(info.hProcess),Handle(info.hThread)};
 if(markerMode(mode)){
  auto deadline=GetTickCount64()+15000;while(!fs::exists(folder/L"ready.json")&&GetTickCount64()<deadline&&WaitForSingleObject(owned.process.h,0)==WAIT_TIMEOUT)Sleep(5);
  check(fs::exists(folder/L"ready.json")&&WaitForSingleObject(owned.process.h,0)==WAIT_TIMEOUT,"The exact owned child reaches its inspection marker while still alive");auto marker=Json::parse(readText(folder/L"ready.json")),fixture=Json::parse(readText(folder/L"fixture.json"));check(marker["token"]==fixture["token"],"The live inspection marker belongs to this exact media capture");
  const auto disk=Json::parse(readText(folder/L"state/state.json"));const auto rows=disk.value("BrowserCaptures",Json::object());auto found=rows.find(str(fixture,"token"));const auto status=found==rows.end()?"missing":str(*found,"status");check(status==expected(mode),"Primary bytes prove the exact ownership result before the parent terminates the child");
  if(mode.rfind("containing-",0)==0||mode=="cancel-before-owner-install")check(str(marker,"liveStatus")=="prepared"&&yes(marker,"ownerWaiting")&&yes(marker,"pendingOwner"),"Containing publication precedes live receipt/proposal installation by the waiting owner");
  if(mode=="containing-accepted"||mode=="containing-progress"||mode=="containing-supersede"||mode=="cancel-before-owner-install")check(yes(marker,"oldProposalStillLive"),"Accepted containing bytes do not prematurely install the proposal in live state");
  if(mode=="containing-supersede")check(yes(marker,"priorStillPending"),"Known prior prompt retirement remains detached until owner installation");
  if(mode=="cancel-before-owner-install")check(yes(marker,"cancelWaiting")&&found!=rows.end()&&found->contains("presentation"),"Pending cancellation cannot discard an accepted-but-uninstalled media owner");
  check(TerminateProcess(owned.process.h,197)!=FALSE,"Terminate only the explicitly created media-test process handle");
 }
 check(WaitForSingleObject(owned.process.h,20000)==WAIT_OBJECT_0,"The owned abrupt media process exits within its bound");DWORD code=0;check(GetExitCodeProcess(owned.process.h,&code)&&code==197,"The fixture exits abruptly without Manager shutdown or normal worker cleanup");
}
int wmain(int argc,wchar_t** argv){
 if(argc==4&&std::wstring(argv[1])==L"--pending-media-crash-child"){try{return child(fs::absolute(argv[2]),utf8(argv[3]));}catch(...){return 12;}}
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);std::string failure;
 try{for(const std::string kind:{"adaptive","dash","direct","sabr","audio"})for(const std::string mode:{"temporary-opened","bytes-written","temporary-flushed","committed","containing-accepted","containing-progress","containing-review","containing-remove","containing-child","containing-proposal","containing-supersede","rejected-unsaved","rejected-persisted","retry-temporary-flushed","retry-committed","cancel-temporary-flushed","cancel-committed","cancel-before-owner-install","cancel-accepted","retry-conflict"}){
  if(mode=="containing-child"&&(kind=="adaptive"||kind=="dash"))continue;const auto folder=root/wide(kind+"-"+mode);fs::create_directories(folder);Json fixture;
  {Manager manager(folder/L"state");auto settings=manager.state["Settings"];settings["CategoryFolders"]=false;settings["PrefetchFileInfo"]=false;settings["SkipBrowserFileInfo"]=false;settings["DownloadFolder"]=utf8((folder/L"files").wstring());manager.setSettings(settings);auto original=manager.receive(media(kind,"old"));original->data["Status"]="Paused";original->data["Received"]=7;original->data["Size"]=128;for(auto track:{original->video,original->audio})if(track){track->data["Status"]="Paused";track->data["Received"]=7;track->data["Size"]=128;}manager.save();Json files=Json::array();for(auto track:{original,original->video,original->audio})if(track){atomicText(track->target(),"partial",false);files.push_back({{"path",utf8(track->target().wstring())},{"sha256",fileHash(track->target())}});}manager.beginAddressRefresh(original);
   std::string prior,priorFingerprint;if(mode=="containing-supersede"){auto first=media(kind,"prior");prior=token();first["mediaToken"]=prior;auto canonical=first;canonical.erase("mediaToken");priorFingerprint=mediaAdmissionDigest(canonical);BrowserAdmissionContext context;manager.receiveBrowserMedia(first);}
   auto message=media(kind,"fresh");auto capture=token();message["mediaToken"]=capture;auto canonical=message;canonical.erase("mediaToken");auto fingerprint=mediaAdmissionDigest(canonical);
   if(seeded(mode)){bool failed=false;{BrowserAdmissionContext context;try{manager.receiveBrowserMedia(message,[](const char* phase){if(std::string(phase)=="temporary-flushed")throw std::runtime_error("Seeded rejected media preparation");});}catch(...){failed=true;}}check(failed&&str(manager.state["BrowserCaptures"][capture],"status")=="prepared","Retry/cancel seed is produced by a real failed media publication");manager.save();}
   fixture={{"kind",kind},{"token",capture},{"id",original->id()},{"message",message},{"fingerprint",fingerprint},{"target",existingCaptureTarget(*original)},{"oldProposal",proposal(original->data)},{"files",files},{"priorToken",prior},{"priorFingerprint",priorFingerprint}};atomicText(folder/L"fixture.json",fixture.dump(),false);manager.stop();
  }
  runChild(folder,mode);
  // The primary is inspected before any new Manager can recover, checkpoint or
  // otherwise change the saved result. Abandoned temporaries are not authority.
  const auto text=readText(folder/L"state/state.json"),capture=str(fixture,"token"),id=str(fixture,"id");const auto raw=Json::parse(text);const auto rows=raw.value("BrowserCaptures",Json::object());const auto found=rows.find(capture);const Json row=found==rows.end()?Json():*found;const auto state=expected(mode);
  check((row.is_null()?"missing":str(row,"status"))==state,"Raw primary receipt agrees with the interruption boundary before restart");check(raw["Downloads"].size()==(mode=="containing-remove"?0u:1u),"Abrupt media exit cannot append or resurrect an original job");const Json* stored=nullptr;for(const auto& record:raw["Downloads"])if(str(record,"Id")==id)stored=&record;
  if(stored)check(num(*stored,"Received")== (mode=="containing-progress"?32:7),"Primary bytes preserve the current retained-byte counter instead of reverting newer progress");
  if(state=="prepared"||state=="review")check(mediaAdmissionDigest(preparedCaptureEnvelope(row).at("download"))==str(fixture,"fingerprint"),"An unaccepted durable media request retains its complete protected identity");
  if(state=="missing"||state=="prepared"||state=="discarded")check(stored&&existingCaptureTarget(*stored)==fixture["target"]&&proposal(*stored)==fixture["oldProposal"],"Unpublished or discarded media capture cannot alter original request/child identities or proposal");
  if(state=="accepted"){check(stored&&existingCaptureTarget(*stored)==fixture["target"]&&str(row,"owner")=="refresh-proposal"&&reveal(str(row,"fingerprint"))==str(fixture,"fingerprint"),"Accepted primary bytes bind the unchanged original media target and capture fingerprint");auto selected=Json::parse(reveal(str(*stored,"ProtectedRefreshOffer")));auto selectedRequest=fixture.at("message");selectedRequest.erase("mediaToken");check(selected.at("message")==selectedRequest,"The accepted protected proposal contains exactly the selected session");check(row.contains("presentation")==(mode!="cancel-accepted"),"Only a committed accepted cancellation retires its native prompt");}
  if(state=="review"){const auto marker=Json::parse(readText(folder/L"ready.json"));check((!stored&&!yes(marker,"originalPresent"))||(stored&&existingCaptureTarget(*stored)==marker["currentTarget"]&&proposal(*stored)==marker["currentProposal"]),"A retained media review preserves the containing writer's current parent/child state");}
  check(text.find("synthetic-crash-private-cookie")==std::string::npos,"No captured cookie is exposed in the primary catalog bytes");for(const auto& file:fixture["files"])check(fileHash(fs::path(wide(str(file,"path"))))==str(file,"sha256"),"Every original parent/track partial remains byte-identical across forced process death");
  if(mode=="containing-supersede")check(str(rows.at(str(fixture,"priorToken")),"status")=="accepted"&&!rows.at(str(fixture,"priorToken")).contains("presentation"),"Durable supersession preserves prior acceptance and retires only the known prior prompt");
  if(!seeded(mode)&&mode!="cancel-committed"&&mode!="retry-conflict")check(fs::exists(folder/L"preview.json")&&Json::parse(readText(folder/L"preview.json"))["token"]==capture,"The actual producer supplied typed media metadata before its interrupted publication");
  {Manager restarted(folder/L"state");auto wire=mediaAdmissionStatus(restarted,capture);check(str(wire,"status")== (state=="missing"||state=="discarded"?"released":state=="prepared"?"uncertain":state),"Restart reports only the proved media ownership outcome and never accepts a preparation");
   if(state=="missing"||state=="discarded"){bool refused=false;try{restarted.receiveBrowserMedia(fixture.at("message"));}catch(...){refused=true;}check(refused&&restarted.jobs.size()==1,"A release/discard barrier rejects a delayed old submission without duplicating the original");}
   else if(state=="review"){check(!restarted.browserCaptureReview(capture).is_null(),"Durable captured-session review survives abrupt exit and remains actionable");bool refused=false;try{BrowserAdmissionContext context(true,nullptr,nullptr,true);restarted.receiveBrowserMedia(fixture.at("message"));}catch(...){refused=true;}check(refused&&restarted.jobs.size()==(mode=="containing-remove"?0u:1u),"Review cannot be implicitly replayed or resurrect a removed original");}
   else{JobPtr original=restarted.jobs.front();if(state=="prepared"){check(!restarted.browserCaptureReview(capture).is_null(),"A persisted failed preparation is available for explicit native review after crash");BrowserAdmissionContext context(true,nullptr,nullptr,true);check(restarted.receiveBrowserMedia(fixture.at("message"))==original,"Explicit post-crash retry accepts only its bound original media identity");}
    else check(restarted.receiveBrowserMedia(fixture.at("message"))==original,"Historical accepted replay returns the original identity without reapplying the captured session");
    const auto count=restarted.jobs.size();const auto current=proposal(original->data);check(restarted.receiveBrowserMedia(fixture.at("message"))==original&&restarted.jobs.size()==count&&proposal(original->data)==current,"Repeated receipt recovery cannot mutate the proposal twice or create another media job");
    auto offers=restarted.pendingBrowserPresentations(original);check(mode=="cancel-accepted"?offers.empty():offers.size()==1&&restarted.restoreBrowserPresentation(offers.front())==original,"Post-crash routing honors committed prompt retirement and protected target/proposal bindings");
    if(mode=="containing-supersede"){restarted.cancelBrowserMediaPresentation(str(fixture,"priorToken"),str(fixture,"priorFingerprint"));check(restarted.pendingBrowserPresentations(original).front()["tokens"]==Json::array({capture})&&proposal(original->data)==current,"An old cancellation after crash cannot remove the newer accepted session prompt");}
   }restarted.stop();
  }
  cases.push_back({{"kind",kind},{"boundary",mode},{"primaryStatusBeforeRestart",state},{"primaryBytes",text.size()},{"retainedBytesBeforeRestart",stored?Json(num(*stored,"Received")):Json()},{"verifiedPartialFiles",fixture["files"].size()},{"forcedExitCode",197}});
 }}catch(const std::exception& e){failure=e.what();}
 atomicText(root/L"results.json",Json{{"passed",failure.empty()},{"checks",checks},{"cases",cases},{"error",failure},{"powerLossSimulated",false},{"externalAppsControlled",false},{"installedAppChanged",false}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(failure.empty()?"passed":failure)<<"\n";return failure.empty()?0:1;
}
