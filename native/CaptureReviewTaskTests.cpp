#include "CaptureReviewTask.hpp"
#include "CaptureReviewFixture.hpp"
#include <iostream>
using namespace udm;
template<class F>static bool until(F fn){auto end=GetTickCount64()+6000;while(!fn()&&GetTickCount64()<end)Sleep(1);return fn();}
static CaptureReviewResult run(CaptureReviewTask& task,CaptureReviewCommand command={},CaptureReviewObserver observer={}){if(!task.start(std::move(command),{},std::move(observer))||!until([&]{return task.ready();}))throw std::runtime_error("Review command timeout");return task.take();}
static CaptureReviewCommand choose(CaptureReviewView view,const std::string& action){return {CaptureReviewAction::Choose,std::move(view),action};}
int wmain(int argc,wchar_t** argv){if(argc!=2)return 2;auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);Json checks=Json::array();std::string failure;const auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{
  for(const std::string kind:{"ordinary","post","media","prepared-media"})for(const std::string action:{"new","refresh","discard"}){
   auto folder=root/wide(kind+"-"+action);Manager manager(folder/L"state");auto fixture=reviewFixture(manager,folder,kind);CaptureReviewTask task(manager,fixture.token);const auto caller=GetCurrentThreadId();std::vector<DWORD> readers;
   auto view=run(task,{},[&](const char* phase){if(std::string(phase)=="before-read")readers.push_back(GetCurrentThreadId());});check(view.view&&!view.view->is_null()&&view.error.empty(),"Read returns the actual retained review through an immutable view");
   for(int i=0;i<2;++i)run(task,{},[&](const char* phase){if(std::string(phase)=="before-read")readers.push_back(GetCurrentThreadId());});check(readers.size()==3&&readers[0]!=caller&&readers[0]==readers[1]&&readers[1]==readers[2],"Repeated review reads use one reusable worker rather than the window thread");
   manager.configure(fixture.original,{{"Description","changed after display"}});auto stale=run(task,choose(view.view,action));check(stale.changed&&!stale.resolved&&stale.view&&*stale.view!=*view.view&&manager.jobs.size()==1,"An obsolete displayed target cannot authorize a new review decision");
   auto result=run(task,choose(stale.view,action));
   if(kind=="post"&&action=="refresh")check(!result.resolved&&!result.error.empty()&&result.view&&!result.view->is_null()&&manager.jobs.size()==1,"POST retained review cannot refresh an ordinary original request");
   else{
    check(result.resolved&&result.error.empty(),"An explicit current choice finishes through the canonical saved resolver");
    if(action=="new"){check(manager.jobs.size()==2&&str(manager.jobs.back()->data,"Status")=="Awaiting confirmation","New creates only one confirmation-owned download");if(kind=="post")check(readPostRequest(manager.jobs.back()->data)==validatePostRequest(fixture.request.at("request"),str(fixture.request,"url")),"POST review retains the exact protected request bytes");}
    else if(action=="refresh")check(manager.jobs.size()==1&&manager.addressRefreshCandidate(fixture.original).is_object(),"Refresh saves only a proposal for the original media/file identity");
    else check(manager.jobs.size()==1&&str(manager.state["BrowserCaptures"][fixture.token],"status")=="discarded","Discard retires the selected capture without removing the original");
    const auto count=manager.jobs.size();auto replay=run(task,choose(stale.view,action));check(replay.handled&&!replay.resolved&&manager.jobs.size()==count,"An already handled token cannot replay its prior mutation");
   }
   check(fileHash(fixture.partial)==fixture.digest&&num(fixture.original->data,"Received")==7,"All review choices preserve the original partial bytes and retained progress");task.finish();manager.stop();
  }
  for(const std::string mode:{"cancel-model","cancel-decision","accepted-decision","save-failure","saved-notify-failure","missing"}){
   auto folder=root/wide(mode);Manager manager(folder/L"state");auto fixture=reviewFixture(manager,folder,"ordinary");CaptureReviewTask task(manager,fixture.token);auto shown=run(task).view;
   if(mode=="cancel-model"){
    Lock lock(manager.mutex);std::atomic_bool waiting=false;check(task.start({}, {},[&](const char* phase){if(std::string(phase)=="waiting-model")waiting=true;}),"Queue an advisory read behind a held model");check(until([&]{return waiting.load();})&&!task.ready(),"The held model does not complete a premature review read");const auto began=GetTickCount64();task.cancelRead();check(until([&]{return task.ready();})&&task.take().cancelled&&GetTickCount64()-began<500,"Advisory read cancellation settles while the model remains held");
   }else if(mode=="cancel-decision"||mode=="accepted-decision"){
    manager.fileInfoDecisionPending=true;struct ResetDecision{Manager& m;~ResetDecision(){m.fileInfoDecisionPending=false;}}decisionGuard{manager};std::atomic_bool waiting=false;const auto command=mode=="accepted-decision"?choose(shown,"discard"):CaptureReviewCommand{};check(task.start(command,{},[&](const char* phase){if(std::string(phase)=="waiting-decision")waiting=true;}),"Queue review work behind a foreign File Info decision");check(until([&]{return waiting.load();})&&!task.ready(),"Review work honors foreign decision ownership");task.cancelRead();
    if(mode=="cancel-decision")check(until([&]{return task.ready();})&&task.take().cancelled,"A waiting advisory read is cancellable without releasing foreign ownership");else check(!task.ready(),"Cancellation cannot drop a choice already accepted by the dialog");manager.fileInfoDecisionPending=false;if(mode=="accepted-decision")check(until([&]{return task.ready();})&&task.take().resolved,"An accepted choice completes after foreign ownership is released");
   }else if(mode=="save-failure"){
    CatalogCheckpointTestAccess::observe(manager,[](const char* phase){if(std::string(phase)=="temporary-flushed")throw std::runtime_error("Owned review save failure");});auto failed=run(task,choose(shown,"new"));CatalogCheckpointTestAccess::observe(manager,{});check(!failed.resolved&&!failed.handled&&!failed.error.empty()&&failed.view&&*failed.view==*shown&&manager.jobs.size()==1,"Actual save failure reclassifies the retained review without enabling a blind mutation replay");check(run(task,choose(failed.view,"new")).resolved&&manager.jobs.size()==2,"A new explicit choice against confirmed current details retries once");
   }else if(mode=="saved-notify-failure"){
    auto saved=run(task,choose(shown,"new"),[](const char* phase){if(std::string(phase)=="choice-saved")throw std::runtime_error("Owned post-save reply failure");});check(saved.resolved&&saved.handled&&!saved.error.empty()&&manager.jobs.size()==2,"A known saved result remains terminal after a notification/reply failure");check(run(task,choose(shown,"new")).handled&&manager.jobs.size()==2,"Post-save error is never permission to create a second copy");
   }else{manager.resolveBrowserCaptureReview(*shown,"discard");auto handled=run(task,choose(shown,"new"));check(handled.changed&&handled.handled&&!handled.resolved&&manager.jobs.size()==1,"Another actor resolving the token is reported as handled rather than this window's successful choice");}
   check(fileHash(fixture.partial)==fixture.digest,"Cancellation and save/reply failures never change original partial contents");task.finish();manager.stop();
  }
  for(const std::string kind:{"ordinary","post","media","prepared-media"})for(const std::string mode:{"flush","failure","containing","competing"}){
   auto folder=root/wide("discard-"+kind+"-"+mode);Manager manager(folder/L"state");auto fixture=reviewFixture(manager,folder,kind);CaptureReviewTask task(manager,fixture.token);auto shown=run(task).view;const auto receipt=manager.state["BrowserCaptures"][fixture.token];
   std::promise<void> entered,release;auto ready=entered.get_future();auto gate=release.get_future().share();std::atomic_bool held=false;DWORD owner=0;
   struct ReleaseGate{std::promise<void>& p;CaptureReviewTask& task;Manager& manager;~ReleaseGate(){try{p.set_value();}catch(...){}task.finish();CatalogCheckpointTestAccess::observe(manager,{});}}releaseGuard{release,task,manager};
   CatalogCheckpointTestAccess::observe(manager,[&](const char* phase){
    const std::string point=phase;if(point=="review-discard-detached")owner=GetCurrentThreadId();
    if(GetCurrentThreadId()!=owner||point!=(mode=="flush"?"temporary-flushed":"review-discard-detached")||held.exchange(true))return;
    entered.set_value();if(gate.wait_for(std::chrono::seconds(8))!=std::future_status::ready)throw std::runtime_error("Owned discard gate expired");
    if(mode=="failure"||mode=="containing")throw std::runtime_error("Owned discard publication failure");
   });
   check(task.start(choose(shown,"discard")),"An exact Discard command is accepted once");check(ready.wait_for(std::chrono::seconds(5))==std::future_status::ready,"Discard reaches its detached save or actual flushed temporary file");
   {std::unique_lock lock(manager.mutex,std::try_to_lock);check(lock.owns_lock(),"Discard holds no model lock during detached or flushed-file IO");check(manager.state["BrowserCaptures"][fixture.token]==receipt&&manager.jobs.size()==1,"An unpublished Discard does not prematurely replace live review or create a job");}
   if(mode=="containing"){
    manager.configure(fixture.original,{{"Description","newer containing edit"}});const auto primary=Json::parse(readText(manager.root/L"state.json"));
    check(str(primary["BrowserCaptures"][fixture.token],"status")=="discarded"&&!primary["BrowserCaptures"][fixture.token].contains("request"),"A containing writer atomically publishes Discard without the protected request");
    check(str(primary["Downloads"][0],"Description")=="newer containing edit"&&manager.state["BrowserCaptures"][fixture.token]==receipt,"Containing publication preserves newer job changes before live receipt installation");
   }else if(mode=="competing"){
    for(const std::string action:{"new","refresh","discard"}){bool rejected=false;try{manager.resolveBrowserCaptureReview(*shown,action);}catch(...){rejected=true;}check(rejected&&manager.jobs.size()==1&&manager.state["BrowserCaptures"][fixture.token]==receipt,"An active Discard rejects competing New, Refresh and Discard without stealing ownership");}
   }
   release.set_value();check(until([&]{return task.ready();}),"Accepted Discard settles after its owned write gate is released");auto result=task.take();CatalogCheckpointTestAccess::observe(manager,{});
   if(mode=="failure"){
    check(!result.resolved&&!result.handled&&!result.error.empty()&&result.view&&*result.view==*shown&&manager.state["BrowserCaptures"][fixture.token]==receipt,"Failed unpublished Discard retains exact request and requires explicit retry");
    check(run(task,choose(result.view,"discard")).resolved,"A failed Discard releases ownership for one explicit current-view retry");
   }else check(result.resolved&&result.error.empty(),"Durable Discard succeeds including a containing write after the owner's failure");
   check(str(manager.state["BrowserCaptures"][fixture.token],"status")=="discarded"&&!manager.state["BrowserCaptures"][fixture.token].contains("request")&&!manager.pendingMediaAdmission(fixture.token),"Settled Discard removes only its protected capture and retires transient ownership");
   if(mode=="containing")check(str(fixture.original->data,"Description")=="newer containing edit","Late Discard installation never rolls back a newer job edit");
   manager.save();const auto primary=Json::parse(readText(manager.root/L"state.json"));check(str(primary["BrowserCaptures"][fixture.token],"status")=="discarded"&&primary["Downloads"].size()==1&&fileHash(fixture.partial)==fixture.digest,"Subsequent saves retain the terminal receipt and unchanged original file");
   task.finish();manager.stop();
  }
 }catch(const std::exception& e){failure=e.what();}atomicText(root/L"results.json",Json{{"passed",failure.empty()},{"checks",checks},{"error",failure}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(failure.empty()?"passed":failure)<<"\n";return failure.empty()?0:1;
}
