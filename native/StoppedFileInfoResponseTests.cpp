#include "FileInfoDecision.hpp"
#include "GuiModels.hpp"
#include "OriginalResponseResumeSeed.hpp"
#include "PublicationOwnership.hpp"
#include "AuthenticationFixture.hpp"
#include <iostream>
using namespace udm;
namespace {
struct Fixture {
 Manager manager;JobPtr job;std::string bytes=std::string(8192,'r');
 explicit Fixture(const fs::path& root,AuthenticationFixture* origin=nullptr,bool complete=false):manager(root){
  manager.state["Settings"]["DownloadFolder"]=utf8((root/L"files").wstring());manager.state["Settings"]["CategoryFolders"]=false;manager.state["Settings"]["ProxyMode"]="Connect directly";manager.state["Queues"][0]["Enabled"]=false;
  if(origin)bytes=origin->payload.substr(0,8192);
  Json offer={{"Id",uint64_t(1)},{"Method","GET"},{"Status",200},{"WasInterceptable",true},{"Host",origin?"127.0.0.1:"+std::to_string(origin->port):"example.invalid"},{"Target",origin?"/basic":"/resume.bin"},{"Length",uint64_t(origin?origin->payload.size():complete?bytes.size():16384)},{"ETag",origin?"\"auth-fixture\"":"\"response-v1\""}};
  Json capture={{"Session",std::string(32,'a')},{"Generation",uint64_t(1)},{"ResponseAdmissionEnabled",true},{"PendingResponses",Json::array({offer})}};
  {auto reserved=manager.reserveOriginalResponse(capture,offer);job=reserved.job;auto body=reserved.body.h,receipt=reserved.receipt.h;reserved.body.h=reserved.receipt.h=INVALID_HANDLE_VALUE;udmnet::DurableResponseSink sink(body,receipt,true,offer.at("Length").get<uint64_t>());sink.write(bytes);if(complete)sink.complete();}
  if(origin){Headers headers;setBasicLogin(headers,"u","p:2");job->data["ProtectedHeaders"]=protect(legacyDictionary(Json(headers)).dump());}
  manager.recoverOriginalResponses();
 }
 Json edit()const{return {{"Folder",utf8((manager.root/L"chosen").wstring())},{"FileName","chosen.bin"},{"Category","Other"},{"Queue","Main queue"},{"Description","draft note"},{"LimitKbps",0}};}
 fs::path body()const{return manager.root/L"responses"/wide(job->id())/L"body";}
 fs::path part()const{return body().parent_path()/L"continuation"/L"0000.part";}
 void finish(const OriginalResponseResumeObserver& observe={},const std::optional<FileInfoLogin>& login={},bool defer=false,const DownloadQueueChoice* queue=nullptr){OriginalResponseResumeContext context(&observe);manager.finishStoppedFileInfo(job,edit(),FileInfoFolderChoice{},login,defer,queue);}
};
struct Release {std::promise<void>& promise;~Release(){try{promise.set_value();}catch(...) {}}};
template<class Predicate>bool until(Predicate ready,unsigned timeout=10000){const auto end=GetTickCount64()+timeout;while(!ready()&&GetTickCount64()<end)Sleep(1);return ready();}
}
int wmain(int argc,wchar_t** argv){
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 2;fs::create_directories(root);Json checks=Json::array();std::string error;
 const auto check=[&](bool ok,const char* message){checks.push_back({{"name",message},{"passed",ok}});if(!ok)throw std::runtime_error(message);};
 const auto rejects=[&](auto action,const char* message){bool rejected=false;try{action();}catch(const std::exception&){rejected=true;}check(rejected,message);};
 try{
  {
   Fixture f(root/L"private-draft");auto& m=f.manager;const auto before=f.job->data,settings=m.state["Settings"];const auto oldTarget=f.job->target();const auto target=m.root/L"chosen"/L"chosen.bin";
   std::promise<void> entered,release;auto ready=entered.get_future();auto released=release.get_future().share();auto worker=std::async(std::launch::async,[&]{f.finish([&](const char* phase){if(std::string(phase)=="copying"){entered.set_value();released.wait();}});});Release guard{release};
   check(ready.wait_for(std::chrono::seconds(5))==std::future_status::ready,"Stopped File Info reaches the actual held prefix-copy phase");
   {std::unique_lock lock(m.mutex,std::try_to_lock);check(lock.owns_lock(),"Independent model access succeeds while stopped File Info copies its prefix");
    check(f.job->data==before&&m.state["Settings"]==settings,"Job edits and folder history remain private during file preparation");
    check(m.isActive(f.job)&&PublicationOwnership::reserved(m,oldTarget)&&PublicationOwnership::reserved(m,target)&&PublicationOwnership::reserved(m,f.part()),"The job, old destination, proposed destination and canonical seed are all reserved");
    auto other=m.add("https://example.invalid/other",utf8((m.root/L"other").wstring()),"other.bin","Main queue",true);
    rejects([&]{m.configure(other,{{"Folder",utf8(target.parent_path().wstring())},{"FileName","chosen.bin"}});},"Another download cannot claim the uncommitted destination");
    m.state["Settings"]["UserAgent"]="newer-agent";m.state["Settings"]["SaveFolderHistory"]=Json::array({"C:\\newer-folder"});m.save();}
   release.set_value();worker.get();check(f.job->target()==target&&str(f.job->data,"Description")=="draft note"&&str(f.job->data,"Status")=="Queued","Revalidated Start adopts one complete File Info draft");
   check(str(m.state["Settings"],"UserAgent")=="newer-agent"&&m.state["Settings"]["SaveFolderHistory"].size()==2&&m.state["Settings"]["SaveFolderHistory"][1]=="C:\\newer-folder","Current settings and newer folder history survive draft commitment");
   check(readText(f.body())==f.bytes&&readText(f.part())==f.bytes&&num(m.state,"QuotaBytes")==8192,"The exact durable prefix and original quota watermark survive adoption");
   check(!m.isActive(f.job)&&!PublicationOwnership::owned(m,f.job)&&Json::parse(readText(m.root/L"state.json"))["Downloads"][0]==f.job->snapshot(),"Successful queue adoption is durable and releases its runtime owners");
  }
  for(const auto* phase:{"opening","hashing-body","copying","flushing-seed","verifying-seed","publishing-seed","verifying-part","flushing-part","prepared"}){
   Fixture f(root/wide(std::string("fault-")+phase));const auto before=f.job->data,settings=f.manager.state["Settings"];
   rejects([&]{f.finish([&](const char* current){if(std::string(current)==phase)throw std::runtime_error("Owned File Info preparation fault");});},"A file preparation fault rejects Start");
   check(f.job->data==before&&f.manager.state["Settings"]==settings&&!f.manager.isActive(f.job)&&!PublicationOwnership::owned(f.manager,f.job),"Every failed phase leaves the draft unapplied and releases ownership");
   check(readText(f.body())==f.bytes,"Every failed phase preserves authoritative response bytes");f.finish();check(readText(f.part())==f.bytes&&!f.job->data.contains("OriginalResponse"),"A fresh Start reuses or reconstructs an exact seed after failure");
  }
  for(bool limit:{false,true}){
   Fixture f(root/(limit?L"newer-limit":L"newer-note"));const auto settings=f.manager.state["Settings"];
   rejects([&]{f.finish([&](const char* phase){if(std::string(phase)=="prepared"){Lock lock(f.manager.mutex);if(limit)f.job->sessionLimit=72;else f.job->data["Description"]="newer note";f.manager.save();}});},"A newer download edit rejects the stale File Info Start");
   check((limit?f.job->sessionLimit==72:str(f.job->data,"Description")=="newer note")&&f.job->data.contains("OriginalResponse")&&f.manager.state["Settings"]==settings&&!f.manager.isActive(f.job),"Rejected Start preserves newer notes or session limits and unedited settings");
  }
  for(const auto* phase:{"copying","flushing-seed","prepared"}){
   Fixture f(root/wide(std::string("pause-")+phase));const auto settings=f.manager.state["Settings"];
   rejects([&]{f.finish([&](const char* current){if(std::string(current)==phase)f.manager.pause(f.job);});},"Pause cancels the in-flight File Info Start");
   check(str(f.job->data,"Status")=="Paused"&&f.job->data.contains("OriginalResponse")&&!yes(f.job->data,"IndividualStart")&&f.manager.state["Settings"]==settings&&!f.manager.isActive(f.job),"Paused File Info preparation cannot publish a late draft or queue start");
  }
  {
   Fixture f(root/L"save-failure");const auto before=f.job->data;auto settings=f.manager.state["Settings"];Handle pin;
   rejects([&]{f.finish([&](const char* phase){if(std::string(phase)=="prepared"){Lock lock(f.manager.mutex);f.manager.state["Settings"]["UserAgent"]="newer-before-save-failure";f.manager.save();settings=f.manager.state["Settings"];pin.h=CreateFileW((f.manager.root/L"state.json").c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr);}});},"An actual catalog sharing violation rejects final Start persistence");
   check(bool(pin)&&f.job->data==before&&f.manager.state["Settings"]==settings&&!f.manager.isActive(f.job)&&readText(f.body())==f.bytes,"Failed persistence restores the draft while preserving newer settings and captured bytes");
   CloseHandle(pin.h);pin.h=INVALID_HANDLE_VALUE;f.finish();check(str(f.job->data,"Status")=="Queued","Start retries after the catalog sharing lock is removed");
  }
  {
   Fixture f(root/L"destination-conflict");const auto before=f.job->data;const auto target=f.manager.root/L"chosen"/L"chosen.bin";
   rejects([&]{f.finish([&](const char* phase){if(std::string(phase)=="prepared"){fs::create_directories(target.parent_path());atomicText(target,"external",false);}});},"A destination appearing during preparation is revalidated before draft adoption");
   check(f.job->data==before&&readText(target)=="external"&&readText(f.body())==f.bytes,"The external destination and original response both survive the conflict");
  }
  {
   Fixture f(root/L"login");std::optional<FileInfoLogin> login=FileInfoLogin{"tester","synthetic-password",true,true};f.finish({},login);
   check(readHeaders(f.job->data).at("Authorization")=="Basic "+b64(Bytes{'t','e','s','t','e','r',':','s','y','n','t','h','e','t','i','c','-','p','a','s','s','w','o','r','d'}),"Revalidated File Info applies the chosen login with the seed");
   check(readText(f.manager.root/L"state.json").find("synthetic-password")==std::string::npos,"Remembered login persistence does not expose its password");
  }
  {
   Fixture f(root/L"ready",nullptr,true);unsigned phases=0;f.finish([&](const char*){++phases;});
   check(until([&]{return !f.manager.isActive(f.job);})&&phases==0&&str(f.job->data,"Status")=="Complete"&&readText(f.job->target())==f.bytes,"A complete response saves locally at the chosen destination without prefix preparation");
  }
  {
   Fixture f(root/L"removed-queue");f.manager.state["Queues"].push_back(defaultQueue("Test queue"));auto edit=f.edit();edit["Queue"]="Test queue";const auto before=f.job->data;
   rejects([&]{OriginalResponseResumeObserver observe=[&](const char* phase){if(std::string(phase)=="prepared"){Lock lock(f.manager.mutex);auto& queues=f.manager.state["Queues"];queues.erase(std::remove_if(queues.begin(),queues.end(),[](const Json& q){return str(q,"Name")=="Test queue";}),queues.end());f.manager.save();}};OriginalResponseResumeContext context(&observe);f.manager.finishStoppedFileInfo(f.job,edit,{},std::nullopt,false);},"A queue removed during preparation is revalidated before adoption");
   check(f.job->data==before&&!f.manager.isActive(f.job),"A deleted queue cannot be resurrected by the old Start draft");
  }
  {
   Fixture f(root/L"shutdown");std::promise<void> entered,release;auto ready=entered.get_future();auto released=release.get_future().share();auto worker=std::async(std::launch::async,[&]{try{f.finish([&](const char* phase){if(std::string(phase)=="copying"){entered.set_value();released.wait();}});return false;}catch(const Cancelled&){return true;}});Release guard{release};
   check(ready.wait_for(std::chrono::seconds(5))==std::future_status::ready,"Shutdown starts with a held File Info preparation worker");auto stop=std::async(std::launch::async,[&]{f.manager.stop();});check(stop.wait_for(std::chrono::milliseconds(30))==std::future_status::timeout,"Shutdown waits for the File Info preparation lifetime owner");release.set_value();check(worker.get(),"Shutdown cancels File Info before its draft can be queued");stop.get();check(!f.manager.isActive(f.job)&&f.job->data.contains("OriginalResponse")&&readText(f.body())==f.bytes,"Joined shutdown retains the response and releases all preparation activity");
  }
  {
   Fixture f(root/L"later");unsigned phases=0;f.finish([&](const char*){++phases;},{},true);
   check(phases==0&&f.job->data.contains("OriginalResponse")&&!fs::exists(f.part())&&str(f.job->data,"Status")=="Paused","Download Later keeps its original paused response and does not prepare a seed");
  }
  {
   Fixture f(root/L"legacy");{Lock lock(f.manager.mutex);f.manager.finishStoppedFileInfo(f.job,f.edit(),{},std::nullopt,false);}
   check(str(f.job->data,"Status")=="Queued"&&readText(f.part())==f.bytes,"A legacy nested caller keeps canonical synchronous Start behavior");
  }
  {
   Fixture f(root/L"actual-task-cancel");FileInfoDecisionDraft draft;draft.edit=f.edit();draft.start=true;FileInfoDecisionTask task;
   task.start(f.manager,f.job,draft,{},[&](const char* phase){if(std::string(phase)=="copying")f.manager.pause(f.job);});check(until([&]{return task.ready();}),"The actual File Info task reaches canceled preparation");
   rejects([&]{task.get();},"The owned task delivers canceled Start to its UI owner");check(f.manager.fileInfoDecisionPending,"The canceled task retains its guard until UI acknowledgement");task.release();check(!f.manager.fileInfoDecisionPending&&str(f.job->data,"Status")=="Paused","Acknowledgement joins canceled work and releases the correct guard");
  }
  {
   WSADATA winsock{};if(WSAStartup(MAKEWORD(2,2),&winsock))throw std::runtime_error("Owned HTTP fixture unavailable");struct Cleanup{~Cleanup(){WSACleanup();}} cleanup;AuthenticationFixture origin;Fixture f(root/L"actual-task-transfer",&origin);FileInfoDecisionDraft draft;draft.edit=f.edit();draft.start=true;draft.loginUnchanged=true;FileInfoDecisionTask task;
   std::atomic<bool> modelAvailable=false;task.start(f.manager,f.job,draft,{},[&](const char* phase){if(std::string(phase)=="copying"){auto probe=std::async(std::launch::async,[&]{std::unique_lock lock(f.manager.mutex,std::try_to_lock);return lock.owns_lock();});modelAvailable=probe.get();}});
   check(until([&]{return task.ready();}),"The actual File Info worker completes Start preparation");check(task.get().warning.empty()&&modelAvailable,"The real Start entry point releases the model during prefix copying");task.release();
   check(until([&]{f.manager.tick();Lock lock(f.manager.mutex);return !f.manager.isActive(f.job)&&str(f.job->data,"Status")=="Complete";},15000),"The accepted File Info Start downloads and completes through the owned HTTP origin");
   check(readText(f.job->target(),origin.payload.size()+1)==origin.payload&&str(f.job->data,"Sha256")==fileHash(f.job->target()),"The completed file contains the full exact payload and verified SHA-256");
   check(origin.accepted==1&&origin.challenges==0,"Start reuses one authenticated overlap continuation without an extra probe or body request");
  }
 }catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
