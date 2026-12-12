#include "Core.hpp"
#include "CaptureTransactions.hpp"
#include "BrowserAdmissionContext.hpp"
#include "FileInfoInitialView.hpp"
#include "PendingFileInfoInbox.hpp"
#include "PostAdmissionFixture.hpp"
#include "DownloadPreview.hpp"
#include <future>
#include <iostream>
using namespace udm;
namespace udm {struct CatalogCheckpointTestAccess {static void observe(Manager& m,std::function<void(const char*)> callback){Lock lock(m.mutex);m.catalogCheckpoint=std::move(callback);}};}
static Json checks=Json::array();
static void check(bool ok,const std::string& name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
template<class Action>static void rejects(Action&& action,const std::string& name){bool rejected=false;try{action();}catch(...){rejected=true;}check(rejected,name);}
static std::string token(){auto id=guid();for(int i:{20,16,12,8})id.insert(i,"-");return std::to_string(epoch())+"-"+id;}
static Json request(){return {{"action","add"},{"url","https://example.invalid/owned.bin"},{"filename","owned.bin"},{"request",{{"method","POST"},{"contentType","application/octet-stream"},{"body",b64(Bytes{0,255,'f','o','r','m'})}}}};}
static void configure(Manager& m,const fs::path& root){auto s=m.state["Settings"];s["DownloadFolder"]=utf8((root/L"files").wstring());s["CategoryFolders"]=false;s["PrefetchFileInfo"]=false;s["SkipBrowserFileInfo"]=false;s["DuplicatePolicy"]="Numbered";m.setSettings(s);}

int wmain(int argc,wchar_t** argv){if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);std::string error;
 try{
  {Manager m(root/L"held/state");configure(m,root/L"held");auto t=token();prepareCapture(m,{{"captureToken",t},{"download",request()}});std::promise<void> entered,release;auto ready=entered.get_future();auto gate=release.get_future().share();std::shared_ptr<const FileInfoInitialView> view;
   auto work=std::async(std::launch::async,[&]{PreparedFileInfoSink sink=[&](auto input){view=std::move(input);};BrowserAdmissionContext context(true,&sink);return m.commitBrowserCapture(t,[&](const char* phase){if(std::string(phase)=="temporary-flushed"){entered.set_value();if(gate.wait_for(std::chrono::seconds(10))!=std::future_status::ready)throw std::runtime_error("Release expired");}});});
   const bool held=ready.wait_for(std::chrono::seconds(5))==std::future_status::ready;auto reader=std::async(std::launch::async,[&]{return m.snapshot();});const bool readable=reader.wait_for(std::chrono::milliseconds(500))==std::future_status::ready;Json during;if(readable)during=reader.get();const bool early=held&&bool(view);release.set_value();auto accepted=work.get();if(!readable)during=reader.get();
   check(str(accepted,"status")=="accepted"&&m.jobs.size()==1,"Prepared POST commits one job and accepted receipt");
   check(early,"Prepared POST delivers immutable File Info before its catalog write finishes");
   check(readable&&during["Downloads"].empty()&&str(during["BrowserCaptures"][t],"status")=="prepared","Readers remain responsive and see only the durable prepared request during admission");
   check(view->directResponse&&!view->media&&view->formRequest&&!view->admissionFingerprint.empty(),"The prepared POST view retains ordinary controls and private receipt ownership");
   check(m.commitBrowserCapture(t)==accepted&&m.jobs.size()==1,"Accepted prepared POST replay returns its exact original identity");check(view->admissionProtocol==2,"The pending view carries its protocol independently of media receipts");m.stop();
  }
  {
   const auto folder=root/L"containing";Manager m(folder/L"state");configure(m,folder);auto t=token();prepareCapture(m,{{"captureToken",t},{"download",request()}});std::promise<void> entered,release,newer;auto ready=entered.get_future();auto gate=release.get_future().share();auto captured=newer.get_future();std::shared_ptr<const FileInfoInitialView> view;
   auto work=std::async(std::launch::async,[&]{PreparedFileInfoSink sink=[&](auto input){view=std::move(input);};BrowserAdmissionContext context(true,&sink);return m.commitBrowserCapture(t,[&](const char* phase){if(std::string(phase)=="temporary-flushed"){entered.set_value();if(gate.wait_for(std::chrono::seconds(10))!=std::future_status::ready)throw std::runtime_error("Release expired");throw std::runtime_error("Owned original write failure");}});});
   const bool held=ready.wait_for(std::chrono::seconds(5))==std::future_status::ready;bool uncertain=false;std::future<void> second;bool prepared=false;
   if(held&&view){uncertain=str(captureTransactionStatus(m,t),"status")=="uncertain"&&str(releasePreparedCapture(m,t),"status")=="uncertain";CatalogCheckpointTestAccess::observe(m,[&](const char* stage){if(std::string(stage)=="snapshot-prepared")newer.set_value();});second=std::async(std::launch::async,[&]{Lock lock(m.mutex);auto s=m.state["Settings"];s["UserAgent"]="Concurrent prepared POST";m.setSettings(s);});prepared=captured.wait_for(std::chrono::seconds(5))==std::future_status::ready;}
   release.set_value();auto accepted=work.get();if(second.valid())second.get();CatalogCheckpointTestAccess::observe(m,{});
   check(held&&view&&uncertain,"An active prepared POST is uncertain to status/release and cannot lose its owned request");check(prepared&&str(accepted,"status")=="accepted","A newer containing write accepts POST even if its original writer fails");check(m.jobs.size()==1&&str(m.state["Settings"],"UserAgent")=="Concurrent prepared POST","Detached installation preserves concurrent settings and one job");auto rows=m.state["BrowserCaptures"];m.stop();Manager reopened(folder/L"state");check(reopened.state["BrowserCaptures"]==rows&&reopened.jobs.size()==1,"Restart observes the same accepted transition as live POST history");reopened.stop();
  }
  {
   const auto folder=root/L"retry";Manager m(folder/L"state");configure(m,folder);auto t=token();prepareCapture(m,{{"captureToken",t},{"download",request()}});const auto before=m.snapshot();const auto disk=readText(m.root/L"state.json");unsigned delivered=0,rejected=0;PreparedFileInfoSink sink=[&](auto){++delivered;};RejectedFileInfoSink fail=[&](const auto&){++rejected;};BrowserAdmissionContext context(true,&sink,&fail);
   rejects([&]{m.commitBrowserCapture(t,[](const char* stage){if(std::string(stage)=="temporary-flushed")throw std::runtime_error("Owned POST rejection");});},"A failed POST write does not report accepted ownership");check(delivered==1&&rejected==1&&m.snapshot()==before&&readText(m.root/L"state.json")==disk,"Failure rejects its exact provisional identity and preserves protected preparation on disk and in memory");check(str(m.commitBrowserCapture(t),"status")=="accepted"&&m.jobs.size()==1&&delivered==2,"Explicit retry uses the saved prepared request and one new accepted identity");m.stop();
  }
  {
   const auto folder=root/L"lost-reply";Manager m(folder/L"state");configure(m,folder);auto t=token();prepareCapture(m,{{"captureToken",t},{"download",request()}});BrowserAdmissionContext context;
   rejects([&]{m.commitBrowserCapture(t,[](const char* stage){if(std::string(stage)=="committed")throw std::runtime_error("Owned lost acknowledgement");});},"A lost POST acknowledgement remains observable as a failure");auto accepted=m.commitBrowserCapture(t);check(str(accepted,"status")=="accepted"&&m.jobs.size()==1,"Lost reply cannot authorize a second POST job");m.stop();
  }
  for(bool failed:{false,true}){
   const auto folder=root/(failed?L"cancel-rejected":L"cancel-accepted");Manager m(folder/L"state");configure(m,folder);auto t=token();prepareCapture(m,{{"captureToken",t},{"download",request()}});std::promise<void> entered,release,waiting;auto ready=entered.get_future();auto gate=release.get_future().share();auto joined=waiting.get_future();std::shared_ptr<const FileInfoInitialView> view;
   auto work=std::async(std::launch::async,[&]{PreparedFileInfoSink sink=[&](auto input){view=std::move(input);};BrowserAdmissionContext context(true,&sink);return m.commitBrowserCapture(t,[&](const char* phase){if(std::string(phase)=="temporary-flushed"){entered.set_value();if(gate.wait_for(std::chrono::seconds(10))!=std::future_status::ready)throw std::runtime_error("Release expired");if(failed)throw std::runtime_error("Owned rejected cancellation");}});});
   const bool held=ready.wait_for(std::chrono::seconds(5))==std::future_status::ready;std::future<void> cancellation;bool observed=false;if(held&&view){cancellation=std::async(std::launch::async,[&]{m.cancelPendingBrowserPresentation(t,view->admissionFingerprint,2,[&](const char* phase){if(std::string(phase)=="cancel-owner-waiting")waiting.set_value();});});observed=joined.wait_for(std::chrono::seconds(5))==std::future_status::ready;}release.set_value();try{work.get();}catch(...){if(!failed)throw;}if(cancellation.valid())cancellation.get();
   check(held&&view&&observed&&m.jobs.empty(),"POST cancellation joins its original admission before touching accepted history");auto status=captureTransactionStatus(m,t);check(str(status,"status")== (failed?"released":"accepted")&&num(m.state["BrowserCaptures"][t],"protocol")==2,"Cancel preserves accepted ownership or writes the exact prepared-release barrier");check(m.commitBrowserCapture(t)==status&&m.jobs.empty(),"Late POST commit cannot recreate a cancelled provisional download");m.stop();
  }
  for(const std::string kind:{"existing","legacy","side-effect"}){
   const auto folder=root/wide(kind);Manager m(folder/L"state");configure(m,folder);auto t=token();auto r=request();
   if(kind=="existing"){auto s=m.state["Settings"];s["DuplicatePolicy"]="Existing";m.setSettings(s);m.receive(r);}
   prepareCapture(m,{{"captureToken",t},{"download",r}});unsigned delivered=0;PreparedFileInfoSink sink=[&](auto){++delivered;};Json accepted;bool changed=false;const auto commit=[&]{BrowserAdmissionContext context(kind!="legacy",&sink);accepted=m.commitBrowserCapture(t,[&](const char* phase){if(kind=="side-effect"&&!changed&&std::string(phase)=="deferred-save"){changed=true;m.state["Settings"]["UserAgent"]="Keep transaction side effect";}});};if(kind=="legacy"){Lock outer(m.mutex);commit();}else commit();
   check(str(accepted,"status")=="accepted"&&delivered==0,"Existing reuse and retained legacy/side-effect routes create no provisional new-download view");if(kind=="side-effect")check(str(m.state["Settings"],"UserAgent")=="Keep transaction side effect","Fallback preserves a non-receipt transaction side effect");m.stop();
  }
  {
   SetEnvironmentVariableW(L"UDM_INSTANCE_TAG",wide(guid()).c_str());const auto folder=root/L"pipe-retry";Manager m(folder/L"state");configure(m,folder);auto inbox=std::make_shared<PendingFileInfoInbox>();inbox->startWorker([&](const auto& operation){cancelPendingFileInfoOffer(m,operation);});std::promise<void> delivered,release;auto ready=delivered.get_future();auto gate=release.get_future().share();PendingFileInfoInbox::Key key=0;std::atomic_uint shows=0,presentations=0,notifications=0;
   {PipeServer server(m,[&]{++shows;},[&]{++presentations;},{},inbox,[&](auto value){key=value;if(notifications.fetch_add(1)==0){delivered.set_value();return gate.wait_for(std::chrono::seconds(8))==std::future_status::ready;}return true;});
    auto t=token();auto prepared=send({{"action","capture-prepare"},{"captureToken",t},{"download",request()}},3000);check(str(prepared,"status")=="prepared"&&shows==0&&presentations==0,"The isolated production pipe prepares POST without requesting any window");
    auto commit=std::async(std::launch::async,[&]{return send({{"action","capture-commit"},{"captureToken",t}},10000);});const bool reached=ready.wait_for(std::chrono::seconds(5))==std::future_status::ready;auto operation=reached?inbox->take(key):nullptr;const bool provisional=operation&&operation->view->admissionProtocol==2&&operation->outcome()==PendingFileInfoInbox::Outcome::Pending&&m.snapshot()["Downloads"].empty();
    const auto blocked=m.root/L"state.json.tmp";if(reached)fs::create_directory(blocked);release.set_value();auto reply=commit.get();
    check(reached&&provisional&&!yes(reply,"ok")&&shows==0,"The real pipe publishes the provisional POST outside the model lock and never activates the main window on failure");
    const auto deadline=GetTickCount64()+5000;while(operation&&!operation->canRetry()&&GetTickCount64()<deadline)Sleep(1);check(operation&&operation->canRetry()&&str(captureTransactionStatus(m,t),"status")=="prepared","A failed production pipe commit exposes explicit retry while retaining protected preparation");
    check(fs::is_empty(blocked)&&fs::remove(blocked),"Remove only the owned empty failure-injection directory");check(operation->requestRetry(),"The actual pipe retry handler accepts one user retry");
    const auto end=GetTickCount64()+7000;while(operation->latest()->outcome()!=PendingFileInfoInbox::Outcome::Accepted&&GetTickCount64()<end)Sleep(1);auto child=operation->latest();check(child!=operation&&child->outcome()==PendingFileInfoInbox::Outcome::Accepted&&child->view->admissionProtocol==2&&m.jobs.size()==1,"Production retry binds a new accepted POST generation in the same session");
    check(shows==0&&presentations==0,"Retry does not request main-window activation or a second generic presentation");child->requestCancel();const auto cancelEnd=GetTickCount64()+5000;while(!child->cancelFinished&&GetTickCount64()<cancelEnd)Sleep(1);check(child->cancelFinished&&!child->cancelFailed&&m.jobs.empty()&&str(captureTransactionStatus(m,t),"status")=="accepted","Production inbox cancellation removes the unconfirmed POST and preserves exact accepted ownership");
    auto next=token();check(str(send({{"action","capture-prepare"},{"captureToken",next},{"download",request()}},3000),"status")=="prepared","The real pipe prepares a second independent POST after cancellation");auto normal=send({{"action","capture-commit"},{"captureToken",next}},5000);auto offered=inbox->take(key);
    check(str(normal,"status")=="accepted"&&offered&&offered->outcome()==PendingFileInfoInbox::Outcome::Accepted&&offered->view->jobId==str(normal,"id")&&notifications==2,"A successful production handoff posts and accepts exactly one ordinary POST identity");check(shows==0&&presentations==1,"Successful POST handoff requests File Info presentation once without activating the main window");offered->requestCancel();const auto normalEnd=GetTickCount64()+5000;while(!offered->cancelFinished&&GetTickCount64()<normalEnd)Sleep(1);check(offered->cancelFinished&&!offered->cancelFailed&&m.jobs.empty(),"The second real-pipe POST can be cancelled without leaving an unexpected job");
   }inbox->close();inbox->stopWorker();m.stop();SetEnvironmentVariableW(L"UDM_INSTANCE_TAG",nullptr);
  }

  {
   PostAdmissionFixture origin;const auto folder=root/L"one-real-post";Manager m(folder/L"state");configure(m,folder);auto settings=m.state["Settings"];settings["PrefetchFileInfo"]=true;settings["ProxyMode"]="Connect directly";settings["Retries"]=0;settings["Connections"]=4;settings["StopOnWebPage"]=false;settings["CorrectFileExtensions"]=false;m.setSettings(settings);
   const Bytes body={0,255,'P','O','S','T','_','P','R','I','V','A','T','E','_','8','4'};auto r=request();r["url"]=origin.url();r["request"]["body"]=b64(body);const auto t=token();prepareCapture(m,{{"captureToken",t},{"download",r}});std::shared_ptr<const FileInfoInitialView> view;PreparedFileInfoSink sink=[&](auto input){view=std::move(input);};BrowserAdmissionContext context(true,&sink);auto accepted=m.commitBrowserCapture(t);auto job=m.jobs.front();
   check(str(accepted,"status")=="accepted"&&view&&view->formRequest&&origin.requests==0,"Opening and accepting form File Info ownership sends no request to the local origin");
   check(!canPreviewDownload(*job,false)&&m.beginPrefetch(job)==PrefetchAdmission::Unavailable&&!yes(job->data,"PostAttempted")&&origin.requests==0,"Fresh POST preview and prefetch remain unavailable even when prefetch is enabled");
   check(!view->data.contains("ProtectedRequest")&&view->data.dump().find(b64(body))==std::string::npos&&readText(m.root/L"state.json").find(b64(body))==std::string::npos,"The form body stays out of render data and plaintext catalog bytes");
   m.resume(job);const auto end=GetTickCount64()+15000;while(GetTickCount64()<end){m.tick();if(!m.isActive(job))break;Sleep(5);}check(str(job->data,"Status")=="Complete"&&fs::file_size(job->target())==origin.response.size()&&readText(job->target())==std::string(origin.response.begin(),origin.response.end()),"Explicit Start downloads the complete 8 KiB POST response byte-for-byte");
   check(origin.requests==1&&origin.method()=="POST"&&origin.body()==body,"Exactly one POST carries the original binary body after explicit Start");m.stop();
  }
 }catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;}





