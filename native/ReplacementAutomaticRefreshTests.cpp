#include "CaptureTransactions.hpp"
#include "MediaAdmission.hpp"
#include "BrowserAdmissionContext.hpp"
#include "PendingMediaRefreshFixture.hpp"
#include <future>
#include <iostream>
namespace udm {struct CatalogCheckpointTestAccess {static Json routing(Manager& m){Lock lock(m.mutex);return Json::array({m.refreshId,m.refreshUntil,m.streamRefreshToken});}};}
using namespace udm;
static std::string token(){auto s=guid();for(int at:{20,16,12,8})s.insert(at,"-");return std::to_string(epoch())+"-"+s;}
static Json requestFor(const std::string& kind,const char* revision){
 if(kind=="ordinary")return {{"action","add"},{"url",std::string("https://example.invalid/")+revision+"/saved-original.bin"},{"filename","saved-original.bin"}};
 auto request=pendingMediaRequest(kind=="dash"?"adaptive":kind,revision);if(kind=="dash"){request["plan"]["type"]="dash";request["plan"]["tracks"][0]["segments"][0]["url"]=std::string("https://cdn.example.test/segment.mp4?revision=")+revision;}return request;
}
int wmain(int argc,wchar_t** argv){
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);Json checks=Json::array(),cases=Json::array();std::string error;
 const auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{
  for(const std::string kind:{"ordinary","adaptive","dash","direct","sabr","audio"})for(const std::string mode:{"flush","failure","containing","progress","hash","backup","dependency","request","status","remove","cancel","sequential"}){
   const auto folder=root/wide(kind+"-"+mode);auto catalogWriter=std::make_unique<Manager>(folder/L"state");auto& manager=*catalogWriter;auto settings=manager.state["Settings"];settings["PrefetchFileInfo"]=false;settings["CategoryFolders"]=false;settings["SkipBrowserFileInfo"]=false;settings["DownloadFolder"]=utf8((folder/L"files").wstring());manager.setSettings(settings);
   const bool media=kind!="ordinary";auto old=requestFor(kind,"old");auto job=media?manager.receive(old):manager.add(str(old,"url"),"",str(old,"filename"),"Main queue",true);
   job->data["Status"]="Paused";job->data["Received"]=7;const auto partial=folder/L"parts"/L"0000.part";atomicText(partial,"partial",false);job->data["PartsFolder"]=utf8(partial.parent_path().wstring());
   auto extension=job->target().extension().wstring();auto original=manager.add("https://example.invalid/original/saved","",utf8(L"saved-original"+extension),"Main queue",true);atomicText(original->target(),"saved-original",false);original->data["Status"]="Complete";original->data["Size"]=14;original->data["Received"]=14;original->data["Sha256"]=fileHash(original->target());
   job->data["DuplicateOf"]=original->id();job->data["Status"]="Awaiting duplicate choice";manager.save();check(manager.resolveDuplicate(job,"Replace")==job,"Canonical duplicate choice creates a pending replacement before address capture");
   const auto ownership=job->data,originalBefore=original->snapshot();const auto destination=job->target(),backup=fs::path(wide(str(job->data,"PreviousPath")));const auto originalHash=fileHash(destination),partialHash=fileHash(partial);manager.beginAddressRefresh(job);
   auto request=requestFor(kind,"captured");if(!media){request["filename"]=str(job->data,"FileName");}
   const auto operation=token();if(!media){prepareCapture(manager,{{"captureToken",operation},{"download",request}});check(str(preparedCaptureEnvelope(manager.state["BrowserCaptures"][operation]).at("context"),"refreshId")==job->id(),"The ordinary browser preparation binds the actual replacement target");}else request["mediaToken"]=operation;
   const auto before=job->snapshot(),route=CatalogCheckpointTestAccess::routing(manager);std::promise<void> entered,release;auto ready=entered.get_future();auto gate=release.get_future().share();std::atomic_bool held=false;std::future<bool> worker;unsigned provisional=0;
   struct Release{std::promise<void>& p;~Release(){try{p.set_value();}catch(...) {}}}guard{release};
   worker=std::async(std::launch::async,[&]{PreparedFileInfoSink sink=[&](auto){++provisional;};BrowserAdmissionContext context(true,&sink);try{
    const auto checkpoint=[&](const char* phase){if(std::string(phase)!=(mode=="flush"?"temporary-flushed":"detached-ready")||held.exchange(true))return;entered.set_value();if(gate.wait_for(std::chrono::seconds(10))!=std::future_status::ready)throw std::runtime_error("Replacement automatic refresh gate expired");if(mode!="flush"&&mode!="cancel"&&mode!="sequential")throw std::runtime_error("Owned automatic replacement save failure");};
    if(media)return manager.receiveBrowserMedia(request,checkpoint)==job;return str(manager.commitBrowserCapture(operation,checkpoint),"status")=="accepted";
   }catch(...){return false;}});
   check(ready.wait_for(std::chrono::seconds(6))==std::future_status::ready,"The automatic replacement proposal reaches detached or actual flushed-file IO");
   {std::unique_lock lock(manager.mutex,std::try_to_lock);check(lock.owns_lock(),"The catalog remains available during automatic replacement proposal persistence");check(job->snapshot()==before&&original->snapshot()==originalBefore&&CatalogCheckpointTestAccess::routing(manager)==route,"Unaccepted proposal persistence changes neither job nor active refresh routing");auto views=manager.tryPendingRefreshViews();check(views&&views->size()==1&&manager.pendingBrowserPresentations(job).empty(),"Pending replacement exposes one immutable provisional refresh view without accepted presentation");}
   const bool conflict=mode=="hash"||mode=="backup"||mode=="dependency"||mode=="request"||mode=="status"||mode=="remove";
   if(mode=="containing")manager.configure(job,{{"Description","newer replacement note"}});
   else if(mode=="remove")manager.remove(job);
   else if(mode=="progress"||conflict){Lock lock(manager.mutex);if(mode=="progress")job->data["Received"]=19;else if(mode=="hash")job->data["ReplacementHash"]=std::string(64,'f');else if(mode=="backup")job->data["PreviousPath"]=utf8((folder/L"newer-backup.bin").wstring());else if(mode=="dependency")job->data["ReplacementOf"]=guid();else if(mode=="request")job->data["Url"]="https://example.invalid/newer/file.bin";else job->data["Status"]="Complete";manager.save();}
   if(mode=="containing"||mode=="progress"||conflict){const auto primary=Json::parse(readText(manager.root/L"state.json"));check(str(primary["BrowserCaptures"][operation],"status")== (conflict?"review":"accepted"),"A containing writer binds current replacement identity before accepting the proposal");}
   release.set_value();bool accepted=worker.get();check(provisional==0,"A replacement address never creates a provisional new-download File Info");
   if(mode=="failure"){
    check(!accepted&&str(manager.state["BrowserCaptures"][operation],"status")=="prepared"&&job->snapshot()==before,"An unproved save failure preserves the old replacement and exact retained request");BrowserAdmissionContext context(true,nullptr,nullptr,true);accepted=media?manager.receiveBrowserMedia(request)==job:str(manager.commitBrowserCapture(operation),"status")=="accepted";check(accepted,"Explicit retry accepts the same pending replacement after save failure");
   }
   if(conflict){check(!accepted&&str(manager.state["BrowserCaptures"][operation],"status")=="review"&&!manager.state["BrowserCaptures"][operation].contains("presentation"),"Changed replacement ownership, request, completion or removal retains the capture for review");check(!job->data.contains("ProtectedRefreshOffer")&&manager.jobs.size()==(mode=="remove"?1:2),"A stale proposal neither installs its address nor resurrects another job");}
   else{
    check(accepted&&str(manager.state["BrowserCaptures"][operation],"owner")=="refresh-proposal"&&!str(job->data,"ProtectedRefreshOffer").empty(),"Successful or independently proved automatic refresh owns only the proposal and receipt");
    for(const auto* field:{"ReplacementOf","ReplacementHash","PreviousPath"})check(job->data.at(field)==ownership.at(field),"Automatic proposal preserves dependency, original-file hash and backup destination");
    check((mode!="containing"||str(job->data,"Description")=="newer replacement note")&&(mode!="progress"||num(job->data,"Received")==19),"Proposal installation preserves newer notes and transfer progress");auto offers=manager.pendingBrowserPresentations(job);check(offers.size()==1&&manager.restoreBrowserPresentation(offers.front())==job,"Accepted replacement restores its exact protected refresh target");
    auto fingerprint=media?mediaAdmissionDigest([&]{auto value=request;value.erase("mediaToken");return value;}()):reveal(str(manager.state["BrowserCaptures"][operation],"fingerprint"));
    if(mode=="cancel"){const auto saved=job->snapshot();manager.cancelPendingRefreshPresentation(operation,fingerprint,job->id(),false);check(job->snapshot()==saved&&!manager.state["BrowserCaptures"][operation].contains("presentation"),"Cancel acknowledges only the exact replacement token without pausing or rewriting either job");}
    if(mode=="sequential"){
     auto next=requestFor(kind,"latest");const auto newer=token();if(media)next["mediaToken"]=newer;else{next["filename"]=str(job->data,"FileName");prepareCapture(manager,{{"captureToken",newer},{"download",next}});}BrowserAdmissionContext context;check(media?manager.receiveBrowserMedia(next)==job:str(manager.commitBrowserCapture(newer),"status")=="accepted","A subsequent automatic replacement proposal is accepted for the same owner");manager.cancelPendingRefreshPresentation(operation,fingerprint,job->id(),false);check(!manager.state["BrowserCaptures"][operation].contains("presentation")&&manager.pendingBrowserPresentations(job).front()["tokens"]==Json::array({newer}),"Supersession and old-token cancellation preserve the newer replacement presentation");
    }
    const auto candidate=manager.addressRefreshCandidate(job);if(media)manager.applyMediaRefresh(job);else manager.refreshAddress(job,str(candidate,"url"),candidate.at("headers").get<Headers>());
    for(const auto* field:{"ReplacementOf","ReplacementHash","PreviousPath"})check(job->data.at(field)==ownership.at(field),"Applying the captured address retains the canonical replacement publication guards");
   }
   check(original->snapshot()==originalBefore&&fileHash(destination)==originalHash&&!fs::exists(backup)&&fileHash(partial)==partialHash,"Admission, failure, conflict, cancellation and Apply preserve the original and all staged bytes");manager.stop();const auto expectedStatus=str(manager.state["BrowserCaptures"][operation],"status");catalogWriter.reset();
   Manager reopened(folder/L"state");check(str(reopened.state["BrowserCaptures"][operation],"status")==expectedStatus&&fileHash(destination)==originalHash&&fileHash(partial)==partialHash,"Restart retains the terminal receipt and exact original/staged files");reopened.stop();cases.push_back({{"kind",kind},{"mode",mode}});
  }
 }catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"cases",cases},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
