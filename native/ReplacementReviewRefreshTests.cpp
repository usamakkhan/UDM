#include "CaptureReviewTask.hpp"
#include "CaptureReviewFixture.hpp"
#include <iostream>
using namespace udm;
static bool waitReady(CaptureReviewTask& task){const auto end=GetTickCount64()+8000;while(!task.ready()&&GetTickCount64()<end)Sleep(1);return task.ready();}
static CaptureReviewResult run(CaptureReviewTask& task,CaptureReviewCommand command={}){if(!task.start(std::move(command))||!waitReady(task))throw std::runtime_error("Replacement review timeout");return task.take();}
int wmain(int argc,wchar_t** argv){
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);Json checks=Json::array(),cases=Json::array();std::string error;
 const auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{
  for(const std::string kind:{"ordinary","media","prepared-media","media-dash","media-direct","media-sabr","media-audio"})for(const std::string mode:{"flush","failure","containing","progress","hash","backup","dependency","request","status","remove","stale-hash","stale-backup"}){
   const auto folder=root/wide(kind+"-"+mode);Manager manager(folder/L"state");auto f=reviewFixture(manager,folder,kind);
   auto saved=manager.add("https://example.invalid/saved/original.bin","","saved.bin","Main queue",true);atomicText(saved->target(),"saved-original",false);saved->data["Status"]="Complete";saved->data["Size"]=14;saved->data["Received"]=14;saved->data["Sha256"]=fileHash(saved->target());
   const auto savedHash=fileHash(saved->target());const auto savedBefore=saved->snapshot();const auto retained=folder/L"parts"/L"0000.part";fs::create_directories(retained.parent_path());fs::rename(f.partial,retained);f.partial=retained;f.original->data["PartsFolder"]=utf8(retained.parent_path().wstring());f.original->data["DuplicateOf"]=saved->id();f.original->data["Status"]="Awaiting duplicate choice";manager.save();
   check(manager.resolveDuplicate(f.original,"Replace")==f.original&&str(f.original->data,"ReplacementOf")==saved->id(),"Canonical duplicate choice creates the pending replacement without overwriting the saved file");
   const auto ownership=f.original->data;const auto destination=f.original->target();const auto backup=fs::path(wide(str(ownership,"PreviousPath")));
   check(destination==saved->target()&&!fs::exists(backup)&&fileHash(destination)==savedHash&&fileHash(f.partial)==f.digest,"Pending replacement retains both original bytes and separate staged bytes");
   CaptureReviewTask task(manager,f.token);auto shown=run(task).view;check(shown&&yes(*shown,"canRefresh"),"The actual replacement review offers an explicit Refresh choice");
   if(mode=="stale-hash"||mode=="stale-backup"){
    {Lock lock(manager.mutex);f.original->data[mode=="stale-hash"?"ReplacementHash":"PreviousPath"]=mode=="stale-hash"?"newer proof":utf8((folder/L"newer-backup.bin").wstring());manager.save();}
    const auto before=f.original->snapshot();auto stale=run(task,{CaptureReviewAction::Choose,shown,"refresh"});check(stale.changed&&!stale.resolved&&stale.view&&*stale.view!=*shown&&f.original->snapshot()==before,"A replacement ownership change after display requires a fresh explicit choice");task.finish();manager.stop();cases.push_back({{"kind",kind},{"mode",mode}});continue;
   }
   const auto before=f.original->snapshot(),receipt=manager.state["BrowserCaptures"][f.token],route=CatalogCheckpointTestAccess::routing(manager);
   std::promise<void> entered,release;auto enteredFuture=entered.get_future();auto gate=release.get_future().share();std::atomic_bool held=false;DWORD owner=0;
   struct Release {std::promise<void>& p;CaptureReviewTask& task;Manager& m;~Release(){try{p.set_value();}catch(...){}task.finish();CatalogCheckpointTestAccess::observe(m,{});}}guard{release,task,manager};
   CatalogCheckpointTestAccess::observe(manager,[&](const char* phase){const std::string point=phase;if(point=="review-refresh-detached")owner=GetCurrentThreadId();if(GetCurrentThreadId()!=owner||point!=(mode=="flush"?"temporary-flushed":"review-refresh-detached")||held.exchange(true))return;entered.set_value();if(gate.wait_for(std::chrono::seconds(10))!=std::future_status::ready)throw std::runtime_error("Replacement gate expired");if(mode=="failure"||mode=="containing")throw std::runtime_error("Owned replacement save failure");});
   check(task.start({CaptureReviewAction::Choose,shown,"refresh"}),"Submit the exact explicit replacement decision");check(enteredFuture.wait_for(std::chrono::seconds(6))==std::future_status::ready,"Replacement Refresh reaches detached or actual flushed-file IO");
   {std::unique_lock lock(manager.mutex,std::try_to_lock);check(lock.owns_lock(),"The main model remains available while the replacement save is blocked");check(f.original->snapshot()==before&&saved->snapshot()==savedBefore&&CatalogCheckpointTestAccess::routing(manager)==route,"Detached preparation leaves both jobs and the active route unchanged");}
   bool conflict=mode=="hash"||mode=="backup"||mode=="dependency"||mode=="request"||mode=="status"||mode=="remove";
   if(mode=="containing")manager.configure(f.original,{{"Description","newer replacement description"}});
   else if(mode=="progress"){Lock lock(manager.mutex);f.original->data["Received"]=19;manager.save();}
   else if(mode=="remove")manager.remove(f.original);
   else if(conflict){Lock lock(manager.mutex);if(mode=="hash")f.original->data["ReplacementHash"]="newer proof";else if(mode=="backup")f.original->data["PreviousPath"]=utf8((folder/L"newer-backup.bin").wstring());else if(mode=="dependency")f.original->data["ReplacementOf"]=guid();else if(mode=="request")f.original->data["Url"]="https://example.invalid/newer-request.bin";else f.original->data["Status"]="Downloading";manager.save();}
   if(mode=="containing"||mode=="progress"||conflict){const auto primary=Json::parse(readText(manager.root/L"state.json"));check(str(primary["BrowserCaptures"][f.token],"status")== (conflict?"review":"accepted"),"Containing publication revalidates the exact replacement identity before accepting");}
   release.set_value();check(waitReady(task),"Accepted replacement work drains after its disk gate releases");auto result=task.take();CatalogCheckpointTestAccess::observe(manager,{});
   if(mode=="failure"){check(!result.resolved&&!result.error.empty()&&result.view&&*result.view==*shown&&f.original->snapshot()==before&&manager.state["BrowserCaptures"][f.token]==receipt,"An unproved save failure preserves exact ownership and retained capture for retry");result=run(task,{CaptureReviewAction::Choose,result.view,"refresh"});}
   if(conflict){check(result.changed&&!result.resolved&&result.view&&str(manager.state["BrowserCaptures"][f.token],"status")=="review"&&!manager.state["BrowserCaptures"][f.token].contains("presentation"),"A newer replacement identity or control state retains the capture for review");check(!f.original->data.contains("ProtectedRefreshOffer"),"A conflict cannot install its stale proposed address");}
   else{
    check(result.resolved&&result.error.empty()&&str(manager.state["BrowserCaptures"][f.token],"status")=="accepted"&&!str(f.original->data,"ProtectedRefreshOffer").empty(),"Successful or independently proved replacement acceptance installs only the captured proposal");
    for(const auto* field:{"ReplacementOf","ReplacementHash","PreviousPath"})check(f.original->data.at(field)==ownership.at(field),"Address proposal preserves replacement dependency, original hash and backup destination");
    check(mode!="progress"||num(f.original->data,"Received")==19,"Proposal installation preserves newer progress");check(mode!="containing"||str(f.original->data,"Description")=="newer replacement description","Containing acceptance preserves newer metadata");
    const auto candidate=manager.addressRefreshCandidate(f.original);if(kind=="ordinary")manager.refreshAddress(f.original,str(candidate,"url"),candidate.at("headers").get<Headers>());else manager.applyMediaRefresh(f.original);
    for(const auto* field:{"ReplacementOf","ReplacementHash","PreviousPath"})check(f.original->data.at(field)==ownership.at(field),"Applying the captured address retains all replacement publication guards");
    check(!f.original->data.contains("ProtectedRefreshOffer")&&!str(f.original->data,"AddressRefreshed").empty(),"Applying a replacement address consumes only its proposal through the canonical ordinary or media path");
   }
   check(saved->snapshot()==savedBefore&&fileHash(destination)==savedHash&&!fs::exists(backup)&&fileHash(f.partial)==f.digest,"Review, conflict, apply and retry never overwrite or move either saved file");task.finish();manager.stop();cases.push_back({{"kind",kind},{"mode",mode}});
  }
 }catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"cases",cases},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
