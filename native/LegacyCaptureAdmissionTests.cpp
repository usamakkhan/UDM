#include "CaptureReceipts.hpp"
#include "BrowserAdmissionContext.hpp"
#include "MediaAdmission.hpp"
#include "FileInfoDecision.hpp"
#include "AuthenticationFixture.hpp"
#include <future>
#include <iostream>
using namespace udm;
static std::string token(){auto value=guid();for(int at:{20,16,12,8})value.insert(at,"-");return std::to_string(epoch())+"-"+value;}
static Json request(const std::string& operation){return {{"action","add"},{"captureToken",operation},{"url","https://example.invalid/legacy.bin"},{"filename","legacy.bin"},{"headers",{{"Cookie","legacy_session=synthetic-secret"}}}};}
static void configure(Manager& m,const fs::path& root){auto settings=m.state["Settings"];settings["PrefetchFileInfo"]=false;settings["SkipBrowserFileInfo"]=false;settings["CategoryFolders"]=false;settings["Connections"]=1;settings["ProxyMode"]="Connect directly";settings["DownloadFolder"]=utf8((root/L"files").wstring());settings["DuplicatePolicy"]="Numbered";m.setSettings(settings);}
static JobPtr receive(Manager& m,const Json& message,const std::function<void(const char*)>& checkpoint={}){BrowserAdmissionContext context;return m.receiveLegacyBrowserCapture(message,checkpoint);}
struct Release {std::promise<void>& promise;~Release(){try{promise.set_value();}catch(...) {}}};
static DWORD crash(const fs::path& folder,const std::string& operation,const std::string& phase){wchar_t executable[32768];const auto n=GetModuleFileNameW(nullptr,executable,32768);std::wstring command=L"\""+std::wstring(executable,n)+L"\" --crash \""+folder.wstring()+L"\" "+wide(operation)+L" "+wide(phase);STARTUPINFOW startup{};startup.cb=sizeof(startup);PROCESS_INFORMATION process{};if(!CreateProcessW(executable,command.data(),nullptr,nullptr,FALSE,CREATE_NO_WINDOW,nullptr,nullptr,&startup,&process))throw std::runtime_error("Cannot create owned legacy crash actor");Handle thread(process.hThread),child(process.hProcess);if(WaitForSingleObject(child.h,15000)!=WAIT_OBJECT_0)throw std::runtime_error("Legacy crash child is still live; inspect PID "+std::to_string(process.dwProcessId));DWORD result=0;if(!GetExitCodeProcess(child.h,&result))throw std::runtime_error("Cannot inspect owned crash result");return result;}
int wmain(int argc,wchar_t** argv){
 if(argc==5&&std::wstring(argv[1])==L"--crash"){
  const auto root=fs::absolute(argv[2]);Manager m(root/L"state");std::string current;receive(m,request(utf8(argv[3])),[&](const char* point){const std::string phase=point;if(phase=="legacy-pending-detached")current="pending";if(phase=="legacy-admission-detached")current="admission";const auto target=utf8(argv[4]);if(phase==target||(phase=="temporary-flushed"&&target==current+"-flushed")){TerminateProcess(GetCurrentProcess(),197);ExitProcess(198);}});return 9;
 }
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);Json checks=Json::array();std::string error;
 const auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 const auto rejects=[&](auto action,const char* name){bool rejected=false;try{action();}catch(const std::exception&){rejected=true;}check(rejected,name);};
 try{
  for(const std::string stage:{"pending","admission"})for(const std::string mode:{"flush","failure","containing","notes","destination","shutdown"}){
   const auto folder=root/wide(stage+"-"+mode);Manager m(folder/L"state");configure(m,folder);const auto operation=token();auto message=request(operation);std::promise<void> entered,release;auto ready=entered.get_future();auto gate=release.get_future().share();std::string phase;std::atomic_bool held=false;std::future<JobPtr> worker;Release guard{release};
   worker=std::async(std::launch::async,[&]{return receive(m,message,[&](const char* point){const std::string current=point;if(current=="legacy-pending-detached")phase="pending";if(current=="legacy-admission-detached")phase="admission";if(phase!=stage||current!=(mode=="flush"?"temporary-flushed":"legacy-"+stage+"-detached")||held.exchange(true))return;entered.set_value();if(gate.wait_for(std::chrono::seconds(10))!=std::future_status::ready)throw std::runtime_error("Legacy phase gate expired");if(mode=="failure"||mode=="containing")throw std::runtime_error("Owned legacy phase save failure");});});
   check(ready.wait_for(std::chrono::seconds(5))==std::future_status::ready,"Legacy admission reaches its exact pending or accepted IO gate");
   {std::unique_lock lock(m.mutex,std::try_to_lock);check(lock.owns_lock(),"The catalog remains available through both legacy persistence stages");check(m.jobs.empty()&&m.pendingMediaAdmission(operation),"Neither ownership reservation nor pending acceptance exposes an unaccepted live job");check(str(reconcileCapture(m,operation),"status")=="uncertain","Reconciliation cannot release an active missing or pending legacy owner");check(str(releaseLegacyCapture(m,{{"captureToken",operation},{"confirmed",true}}),"status")=="uncertain","Manual release cannot cross an in-flight legacy owner");rejects([&]{receive(m,message);},"A concurrent legacy Add cannot acquire or replay the same token");}
   JobPtr unrelated;
   if(mode=="containing"||mode=="notes"||mode=="destination"){const auto name=mode=="destination"?"legacy.bin":"unrelated.bin";unrelated=m.add("https://example.invalid/unrelated",utf8((folder/L"files").wstring()),name,"Main queue",true);m.configure(unrelated,{{"Description","newer unrelated edit"}});}
   std::future<void> stopping;if(mode=="shutdown"){stopping=std::async(std::launch::async,[&]{m.stop();});check(stopping.wait_for(std::chrono::milliseconds(30))==std::future_status::timeout,"Manager shutdown joins its legacy operation lifetime");}
   release.set_value();JobPtr accepted;bool failed=false;try{accepted=worker.get();}catch(...){failed=true;}if(stopping.valid())stopping.get();
   if(mode=="failure"){
    check(failed&&!accepted&&m.jobs.empty()&&!m.pendingMediaAdmission(operation),"An unproved phase failure creates no accepted job and releases token ownership");
    check(str(reconcileCapture(m,operation),"status")== (stage=="pending"?"released":"uncertain"),"Failed pending reservation can release, while failed acceptance remains conservatively pending");
    if(stage=="admission"){rejects([&]{receive(m,message);},"A retained pending legacy request cannot be silently replayed");check(str(releaseLegacyCapture(m,{{"captureToken",operation},{"confirmed",true}}),"status")=="released","Explicit legacy review may release an owner after its failed operation settles");}
   }else if(mode=="shutdown"&&stage=="pending")check(failed&&!accepted&&m.jobs.empty()&&str(reconcileCapture(m,operation),"status")=="uncertain","Shutdown after pending ownership cannot silently admit its job");
   else{
    check(!failed&&accepted&&str(reconcileCapture(m,operation),"status")=="accepted"&&str(m.state["BrowserCaptures"][operation],"id")==accepted->id(),"Successful or independently proved legacy acceptance installs the exact job identity");
    check(str(accepted->data,"Status")=="Awaiting confirmation"&&!fs::exists(accepted->target()),"Legacy acceptance alone starts no body request or destination file");
    if(unrelated)check(std::find(m.jobs.begin(),m.jobs.end(),unrelated)!=m.jobs.end()&&str(unrelated->data,"Description")=="newer unrelated edit","Acceptance preserves newer unrelated jobs and metadata");
    if(mode=="destination"&&stage=="admission")check(unrelated->target()!=accepted->target(),"An invisible accepted-job reservation prevents a competing destination claim");
    const auto disk=Json::parse(readText(m.root/L"state.json"));check(str(disk["BrowserCaptures"][operation],"status")=="accepted"&&disk["Downloads"].size()==m.jobs.size(),"Published primary bytes contain the accepted receipt and current complete history");
   }
  }
  {
   const auto folder=root/L"replay";Manager m(folder/L"state");configure(m,folder);const auto operation=token();auto message=request(operation);unsigned writes=0;auto job=receive(m,message,[&](const char* phase){if(std::string(phase)=="temporary-flushed")++writes;});
   check(writes==2&&m.jobs.size()==1,"New legacy admission uses exactly one pending write and one atomic job/receipt write");auto retried=message;retried["requestId"]="new transport request";check(receive(m,retried)==job&&m.jobs.size()==1,"A lost reply and changed transport ID replay only the accepted identity");
   retried["url"]="https://example.invalid/changed.bin";rejects([&]{receive(m,retried);},"A new legacy receipt cannot be rebound to a different captured request");
   check(readText(m.root/L"state.json").find("synthetic-secret")==std::string::npos&&!m.state["BrowserCaptures"][operation].contains("request"),"Legacy pending/accepted receipts retain only protected binding and never raw credentials or a replayable body");
   m.remove(job);rejects([&]{receive(m,message);},"Replay cannot recreate accepted history that the user removed");check(str(reconcileCapture(m,operation),"status")=="accepted"&&m.jobs.empty(),"Removed accepted history remains an ownership receipt without resurrection");
  }
  {
   const auto folder=root/L"post";Manager m(folder/L"state");configure(m,folder);auto message=request(token());const Bytes body{0,255,'l','e','g','a','c','y'};message["request"]={{"method","POST"},{"contentType","application/octet-stream"},{"body",b64(body)}};auto job=receive(m,message);
   const auto post=readPostRequest(job->data);check(str(post,"method")=="POST"&&str(post,"url")==str(message,"url")&&str(post,"contentType")=="application/octet-stream"&&unb64(str(post,"body"))==body&&str(job->data,"Status")=="Awaiting confirmation"&&!fs::exists(job->target()),"Legacy POST admission preserves the exact protected request without speculative replay");
   check(readText(m.root/L"state.json").find(b64(body))==std::string::npos,"The legacy receipt and saved job never expose the POST body in plaintext");
  }
  {
   const auto folder=root/L"conditional-pruning";Manager m(folder/L"state");configure(m,folder);for(unsigned i=0;i<2048;++i)m.state["BrowserCaptures"]["old-"+std::to_string(i)]={{"created",epoch()-2*86400000LL},{"status","released"}};m.save();const auto operation=token();bool changed=false;
   auto job=receive(m,request(operation),[&](const char* point){if(std::string(point)=="legacy-pending-detached"&&!changed){changed=true;Lock lock(m.mutex);m.state["BrowserCaptures"]["old-0"]["created"]=epoch();m.state["BrowserCaptures"]["old-0"]["newer"]=true;m.save();}});
   check(job&&m.state["BrowserCaptures"].size()==2&&yes(m.state["BrowserCaptures"]["old-0"],"newer"),"Capacity pruning retires only exact old receipt values and preserves a newer containing update");
  }
  {
   const auto folder=root/L"release-between-phases";Manager m(folder/L"state");configure(m,folder);const auto operation=token();
   rejects([&]{receive(m,request(operation),[&](const char* phase){if(std::string(phase)=="legacy-pending-written")releaseLegacyCapture(m,{{"captureToken",operation},{"confirmed",true}});});},"An explicit release between the two registered phases supersedes admission");check(m.jobs.empty()&&str(reconcileCapture(m,operation),"status")=="released","A newer release wins without a native job or request replay");
  }
  {
   const auto folder=root/L"historical-receipt";Manager m(folder/L"state");configure(m,folder);auto job=m.add("https://example.invalid/historical","","old.bin","Main queue",true);const auto operation=token();m.state["BrowserCaptures"][operation]={{"created",captureTime(operation)},{"status","accepted"},{"id",job->id()}};m.save();check(receive(m,request(operation))==job&&m.jobs.size()==1,"Historical accepted legacy receipts preserve their existing identity-only replay policy");
  }
  for(const std::string policy:{"Ask","Existing","Replace"}){
   const auto folder=root/wide("existing-"+policy);Manager m(folder/L"state");configure(m,folder);auto settings=m.state["Settings"];settings["DuplicatePolicy"]=policy;m.setSettings(settings);auto original=m.add("https://example.invalid/legacy.bin","","saved.bin","Main queue",true,{{"Cookie","legacy_session=synthetic-secret"}});const auto before=original->data;auto accepted=receive(m,request(token()));check(accepted&&(policy=="Existing"?accepted==original:policy=="Ask"?str(accepted->data,"DuplicateOf")==original->id():accepted==original),"Existing, duplicate-choice and automatic-restart policies retain canonical legacy admission");
   if(policy!="Replace")check(original->data==before,"Non-overwriting duplicate handling preserves the existing job");
  }
  {
   WSADATA winsock{};if(WSAStartup(MAKEWORD(2,2),&winsock))throw std::runtime_error("Owned legacy origin unavailable");struct Cleanup{~Cleanup(){WSACleanup();}} cleanup;AuthenticationFixture origin;const auto folder=root/L"complete-workflow";Manager m(folder/L"state");configure(m,folder);auto message=request(token());message["url"]=origin.url("/basic");message["headers"]["Authorization"]="Basic "+b64(Bytes{'u',':','p',':','2'});auto job=receive(m,message);
   check(origin.requests==0&&str(job->data,"Status")=="Awaiting confirmation","Legacy ownership/admission produces no speculative origin request");
   FileInfoDecisionDraft draft;draft.start=true;draft.loginUnchanged=true;draft.edit={{"Folder",str(job->data,"Folder")},{"FileName",str(job->data,"FileName")},{"Category",str(job->data,"Category")},{"Queue",str(job->data,"Queue")}};FileInfoDecisionTask task;task.start(m,job,draft);auto deadline=GetTickCount64()+10000;while(!task.ready()&&GetTickCount64()<deadline)Sleep(1);check(task.ready()&&task.get().warning.empty(),"The actual File Info worker accepts Start for the legacy-admitted job");task.release();
   deadline=GetTickCount64()+15000;bool complete=false;while(GetTickCount64()<deadline){m.tick();{Lock lock(m.mutex);complete=!m.isActive(job)&&str(job->data,"Status")=="Complete";}if(complete)break;Sleep(1);}check(complete&&readText(job->target(),origin.payload.size()+1)==origin.payload&&str(job->data,"Sha256")==fileHash(job->target()),"Legacy Add through File Info Start publishes every exact payload byte and verified SHA-256");
   check(origin.accepted==1&&origin.challenges==0,"The complete legacy workflow uses one authenticated body response without an extra probe");check(m.pendingBrowserPresentations(job).empty(),"Accepted Start consumes the legacy presentation instead of reopening File Info");
  }
  {
   const auto folder=root/L"impure-append";Manager m(folder/L"state");configure(m,folder);bool perturbed=false,detached=false;
   auto job=receive(m,request(token()),[&](const char* point){if(std::string(point)=="deferred-save"&&!perturbed){m.state["Settings"]["UserAgent"]="owned canonical-state perturbation";perturbed=true;}if(std::string(point)=="legacy-admission-detached")detached=true;});
   check(job&&perturbed&&!detached&&m.jobs.size()==1,"An Add with additional catalog effects uses canonical admission instead of a false append reservation");
  }
  {
   const auto folder=root/L"nested";Manager m(folder/L"state");configure(m,folder);auto message=request(token());{Lock lock(m.mutex);check(m.receive(message)!=nullptr,"Nested in-process legacy admission retains its synchronous recursive-lock contract");}
  }
  for(const std::string phase:{"pending-flushed","legacy-pending-written","legacy-admission-detached","admission-flushed","legacy-accepted"}){
   const auto folder=root/wide("crash-"+phase);const auto operation=token();{Manager m(folder/L"state");configure(m,folder);m.stop();}
   check(crash(folder,operation,phase)==197,"Owned process loss occurs at the requested legacy ownership boundary");Manager reopened(folder/L"state");const auto status=str(reconcileCapture(reopened,operation),"status");
   check(status==(phase=="pending-flushed"?"released":phase=="legacy-accepted"?"accepted":"uncertain"),"Real restart distinguishes absent, pending and accepted ownership without guessing replay");check(reopened.jobs.size()==(phase=="legacy-accepted"?1:0),"Only a durably accepted legacy job survives process loss");
   if(phase=="legacy-accepted"){auto job=receive(reopened,request(operation));check(job==reopened.jobs.front()&&!fs::exists(job->target()),"Accepted crash recovery reuses its exact confirmation-only identity");}
  }
 }catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
