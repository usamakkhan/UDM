#include "Core.hpp"
#include "CaptureTransactions.hpp"
#include "BrowserAdmissionContext.hpp"
#include "ExistingCaptureTarget.hpp"
#include "MediaAdmission.hpp"
#include <future>
#include <iostream>
using namespace udm;
static Json checks=Json::array(),cases=Json::array();
static void check(bool value,const char* name){checks.push_back({{"name",name},{"passed",value}});if(!value)throw std::runtime_error(name);}
static std::string token(){auto id=guid();for(int p:{20,16,12,8})id.insert(p,"-");return std::to_string(epoch())+"-"+id;}
static Json request(const char* part){return {{"action","add"},{"url",std::string("https://example.invalid/")+part+"/file.bin"},{"filename","file.bin"},{"headers",{{"User-Agent","UDM owned crash fixture"}}}};}
static Json proposal(const Json& data){const auto found=data.find("ProtectedRefreshOffer");return found==data.end()?Json():*found;}
static void die(){if(!TerminateProcess(GetCurrentProcess(),197))ExitProcess(198);Sleep(INFINITE);}
static int child(const fs::path& folder,const std::string& mode){
 const auto fixture=Json::parse(readText(folder/L"fixture.json"));Manager manager(folder/L"state");auto original=manager.jobs.at(0);manager.beginAddressRefresh(original,true);
 const auto capture=str(fixture,"token");
 if(mode.rfind("containing-",0)!=0){BrowserAdmissionContext context;manager.commitBrowserCapture(capture,[&](const char* phase){if(mode==phase)die();});return 9;}
 std::promise<void> entered,release;auto ready=entered.get_future();auto gate=release.get_future().share();
 auto owner=std::async(std::launch::async,[&]{BrowserAdmissionContext context;return manager.commitBrowserCapture(capture,[&](const char* phase){if(std::string(phase)=="detached-ready"){entered.set_value();if(gate.wait_for(std::chrono::seconds(25))!=std::future_status::ready)throw std::runtime_error("Owner gate expired");}});});
 if(ready.wait_for(std::chrono::seconds(8))!=std::future_status::ready){release.set_value();owner.get();return 10;}
 try{
  if(mode=="containing-review")manager.configure(original,{{"Url","https://example.invalid/newer/file.bin"}});
  else if(mode=="containing-remove")manager.remove(original);
  else if(mode=="containing-proposal")manager.captureAddressRefresh("https://example.invalid/newer-proposal/file.bin",{},"file.bin","");
  else manager.save();
  Json marker;
  {Lock lock(manager.mutex);const bool present=std::find(manager.jobs.begin(),manager.jobs.end(),original)!=manager.jobs.end();
   marker={{"token",capture},{"livePrepared",str(manager.state["BrowserCaptures"][capture],"status")=="prepared"},{"ownerWaiting",owner.wait_for(std::chrono::seconds(0))!=std::future_status::ready},{"originalPresent",present},{"currentTarget",present?existingCaptureTarget(*original):Json()},{"currentProposal",proposal(original->data)},{"oldProposalStillLive",proposal(original->data)==fixture["oldProposal"]}};
   if(!str(fixture,"priorToken").empty())marker["priorStillPending"]=manager.state["BrowserCaptures"][str(fixture,"priorToken")].contains("presentation");
  }
  atomicText(folder/L"ready.json",marker.dump(),false);
  // The parent kills this exact process handle. If it disappears, retire the
  // bounded fixture without leaving a permanent worker or broker behind.
  Sleep(20000);release.set_value();owner.get();return 11;
 }catch(...){try{release.set_value();}catch(...){}try{owner.get();}catch(...){}throw;}
}
struct OwnedChild {
 Handle process,thread;
 ~OwnedChild(){if(process&&WaitForSingleObject(process.h,0)==WAIT_TIMEOUT){TerminateProcess(process.h,199);WaitForSingleObject(process.h,5000);}}
};
static void runChild(const fs::path& folder,const std::string& mode){
 wchar_t path[32768]{};if(!GetModuleFileNameW(nullptr,path,32768))throw std::runtime_error("Cannot identify owned crash executable.");const fs::path executable(path);
 auto command=quote(executable.wstring())+L" --refresh-crash-child "+quote(folder.wstring())+L" "+quote(wide(mode));STARTUPINFOW startup{sizeof(startup)};PROCESS_INFORMATION info{};
 if(!CreateProcessW(executable.c_str(),command.data(),nullptr,nullptr,FALSE,CREATE_NO_WINDOW,nullptr,executable.parent_path().c_str(),&startup,&info))throw std::runtime_error("Cannot start owned refresh crash process.");
 OwnedChild owned{Handle(info.hProcess),Handle(info.hThread)};
 if(mode.rfind("containing-",0)==0){
  const auto deadline=GetTickCount64()+15000;while(!fs::exists(folder/L"ready.json")&&GetTickCount64()<deadline&&WaitForSingleObject(owned.process.h,0)==WAIT_TIMEOUT)Sleep(5);
  check(fs::exists(folder/L"ready.json")&&WaitForSingleObject(owned.process.h,0)==WAIT_TIMEOUT,"The containing writer reaches its marker in the live owned process");
  const auto marker=Json::parse(readText(folder/L"ready.json")),fixture=Json::parse(readText(folder/L"fixture.json"));
  check(marker["token"]==fixture["token"]&&yes(marker,"livePrepared")&&yes(marker,"ownerWaiting"),"A containing publication is observed before the owner can install acceptance");
  const auto disk=Json::parse(readText(folder/L"state/state.json"));const auto expected=mode=="containing-review"||mode=="containing-remove"||mode=="containing-proposal"?"review":"accepted";
  check(str(disk["BrowserCaptures"][str(fixture,"token")],"status")==expected,"Published primary bytes prove acceptance or review before forced process death");
  if(mode=="containing-accepted"||mode=="containing-supersede")check(yes(marker,"oldProposalStillLive"),"The containing snapshot did not prematurely install its proposal in live state");
  if(mode=="containing-supersede")check(yes(marker,"priorStillPending"),"Superseded presentation retirement is still detached from the owner's live state");
  check(TerminateProcess(owned.process.h,197)!=FALSE,"Terminate only the explicitly created crash process handle");
 }
 check(WaitForSingleObject(owned.process.h,20000)==WAIT_OBJECT_0,"The owned crash process exits within its bound");DWORD code=0;check(GetExitCodeProcess(owned.process.h,&code)&&code==197,"The process died abruptly without normal Manager shutdown");
}
int wmain(int argc,wchar_t** argv){
 if(argc==4&&std::wstring(argv[1])==L"--refresh-crash-child"){try{return child(fs::absolute(argv[2]),utf8(argv[3]));}catch(...){return 12;}}
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);std::string error;
 try{
  for(const std::string mode:{"temporary-opened","bytes-written","temporary-flushed","containing-accepted","containing-review","containing-remove","containing-proposal","containing-supersede","committed"}){
   const auto folder=root/wide(mode);fs::create_directories(folder);Json fixture;
   {Manager manager(folder/L"state");auto settings=manager.state["Settings"];settings["DownloadFolder"]=utf8((folder/L"files").wstring());settings["CategoryFolders"]=false;settings["PrefetchFileInfo"]=false;manager.setSettings(settings);
    auto original=manager.add("https://example.invalid/old/file.bin","","file.bin","Main queue",true);original->data["Status"]="Paused";original->data["Size"]=128;original->data["Received"]=7;original->data["Segments"]=Json::array({{{"Index",0},{"Start",0},{"End",127},{"Done",7}}});manager.save();atomicText(original->target(),"partial",false);manager.beginAddressRefresh(original);
    std::string prior,priorDigest;if(mode=="containing-supersede"){prior=token();prepareCapture(manager,{{"captureToken",prior},{"download",request("first")}});priorDigest=mediaAdmissionDigest(preparedCaptureEnvelope(manager.state["BrowserCaptures"][prior]));BrowserAdmissionContext context;manager.commitBrowserCapture(prior);}
    const auto capture=token();prepareCapture(manager,{{"captureToken",capture},{"download",request("captured")}});
    fixture={{"token",capture},{"id",original->id()},{"target",existingCaptureTarget(*original)},{"oldProposal",proposal(original->data)},{"fingerprint",mediaAdmissionDigest(preparedCaptureEnvelope(manager.state["BrowserCaptures"][capture]))},{"file",utf8(original->target().wstring())},{"fileSha256",fileHash(original->target())},{"priorToken",prior},{"priorFingerprint",priorDigest}};
    atomicText(folder/L"fixture.json",fixture.dump(),false);manager.stop();
   }
   runChild(folder,mode);
   const auto rawText=readText(folder/L"state/state.json");const auto raw=Json::parse(rawText);const auto capture=str(fixture,"token"),id=str(fixture,"id");const auto row=raw["BrowserCaptures"][capture];
   const bool uncommitted=mode=="temporary-opened"||mode=="bytes-written"||mode=="temporary-flushed";
   const bool review=mode=="containing-review"||mode=="containing-remove"||mode=="containing-proposal";
   const auto expected=uncommitted?"prepared":review?"review":"accepted";
   check(str(row,"status")==expected,"Primary receipt state agrees with the exact interruption boundary before restart");
   check(raw["Downloads"].size()==(mode=="containing-remove"?0u:1u),"Forced death cannot duplicate or resurrect the original job");
   const Json* stored=nullptr;for(const auto& record:raw["Downloads"])if(str(record,"Id")==id)stored=&record;
   if(uncommitted||review)check(mediaAdmissionDigest(preparedCaptureEnvelope(row))==str(fixture,"fingerprint"),"An unaccepted capture retains its exact protected preparation across process death");
   if(uncommitted)check(stored&&proposal(*stored)==fixture["oldProposal"]&&existingCaptureTarget(*stored)==fixture["target"],"Unpublished temporary bytes cannot change the original request or proposal");
   if(!uncommitted&&!review){check(stored&&existingCaptureTarget(*stored)==fixture["target"]&&str(Json::parse(reveal(str(*stored,"ProtectedRefreshOffer"))),"url")=="https://example.invalid/captured/file.bin","Accepted primary bytes contain the exact proposal and unchanged original request");}
   if(review){const auto marker=Json::parse(readText(folder/L"ready.json"));check((!stored&&!yes(marker,"originalPresent"))||(stored&&existingCaptureTarget(*stored)==marker["currentTarget"]&&proposal(*stored)==marker["currentProposal"]),"A crash preserves the containing writer's newer canonical state");}
   check(fileHash(fs::path(wide(str(fixture,"file"))))==str(fixture,"fileSha256"),"The original partial file is unchanged by every forced-death case");
   if(mode=="containing-supersede")check(str(raw["BrowserCaptures"][str(fixture,"priorToken")],"status")=="accepted"&&!raw["BrowserCaptures"][str(fixture,"priorToken")].contains("presentation"),"Durable supersession retains old acceptance while removing only its prior presentation");
   {Manager restarted(folder/L"state");const auto status=captureTransactionStatus(restarted,capture);check(str(status,"status")==expected,"Startup reads the primary ownership result without trusting abandoned temporaries");
    if(review){check(restarted.commitBrowserCapture(capture)==status&&!restarted.browserCaptureReview(capture).is_null(),"A retained review remains actionable and replay cannot reapply its stale proposal");}
    else {BrowserAdmissionContext context;const auto accepted=restarted.commitBrowserCapture(capture);check(str(accepted,"status")=="accepted"&&str(accepted,"id")==id&&restarted.jobs.size()==1,"Retry/replay after process death accepts only the original identity");auto original=restarted.jobs.at(0);auto offer=restarted.pendingBrowserPresentations(original).at(0);check(restarted.restoreBrowserPresentation(offer)==original&&str(restarted.addressRefreshCandidate(original),"url")=="https://example.invalid/captured/file.bin","Recovered target/proposal binding routes the correct captured address");
     const auto current=proposal(original->data);check(restarted.commitBrowserCapture(capture)==accepted&&proposal(original->data)==current&&restarted.jobs.size()==1,"Repeated recovery cannot replay a proposal mutation or create another job");
     if(mode=="containing-supersede"){restarted.cancelPendingBrowserPresentation(str(fixture,"priorToken"),str(fixture,"priorFingerprint"),2);check(restarted.pendingBrowserPresentations(original).at(0)["tokens"]==Json::array({capture})&&proposal(original->data)==current,"An older cancellation after crash preserves the newer proposal and its pending token");}
    }
    restarted.stop();
   }
   cases.push_back({{"boundary",mode},{"primaryStatusBeforeRestart",expected},{"primaryBytes",rawText.size()},{"forcedExitCode",197}});
  }
 }catch(const std::exception& failure){error=failure.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"cases",cases},{"error",error},{"powerLossSimulated",false},{"installedAppChanged",false}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
