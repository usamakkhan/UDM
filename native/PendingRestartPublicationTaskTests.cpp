#include "RestartCatalogTestFixture.hpp"
#include "PendingRestartPublicationTask.hpp"
#include <future>

static RecoveryFingerprint inspect(const fs::path& path){Handle file(CreateFileW(path.c_str(),GENERIC_READ,7,nullptr,OPEN_EXISTING,0,nullptr));FILE_ID_INFO id{};LARGE_INTEGER size{};if(!file||!GetFileInformationByHandleEx(file.h,FileIdInfo,&id,sizeof(id))||!GetFileSizeEx(file.h,&size)||size.QuadPart<0||size.QuadPart>1024*1024)throw std::runtime_error("Cannot inspect private publication object");std::string bytes(static_cast<size_t>(size.QuadPart),'\0');for(size_t offset=0;offset<bytes.size();){DWORD read=0;if(!ReadFile(file.h,bytes.data()+offset,static_cast<DWORD>(bytes.size()-offset),&read,nullptr)||!read)throw std::runtime_error("Cannot read private publication bytes");offset+=read;}std::string hex;const char* digits="0123456789abcdef";for(auto byte:id.FileId.Identifier){hex+=digits[byte>>4];hex+=digits[byte&15];}return RecoveryFingerprint::parse(Json{{"Schema",1},{"Volume",id.VolumeSerialNumber},{"FileId",hex},{"Bytes",bytes.size()},{"Sha256",RecoveryFingerprint::digestBytes(bytes)}});}
static Json seed(const fs::path& folder,CatalogFormat format=CatalogFormat::RetiredRestart,bool final=false,bool retiredParent=false) {
 Fixture fixture(folder,format);auto& manager=fixture.manager;
 auto proof=RetainedRestartPublication::prepare(manager,fixture.prepared);manager.save();
 if(!proof.resolve())throw std::runtime_error("Containing fixture acknowledgement failed");
 auto row=fixture.prepared->descriptor().json();
 if(final||retiredParent)RetainedRestartPublication::publish(manager,proof,fixture.prepared);
 if(!retiredParent)return row;
 proof.release();fixture.prepared.reset();
 auto resolution=RestartInventoryResolution::prepareAccepted(manager,str(row,"Attempt"));
 if(!RestartInventoryResolution::commit(manager,resolution))throw std::runtime_error("Parent inventory was not acknowledged");
 resolution.reset();auto retirement=RestartSourceRetirement::prepare(manager,str(row,"Attempt"));retirement->retire(manager);retirement.reset();
 manager.save();auto parent=RetiredRestartParent::capture(manager,str(row,"Attempt"));
 const auto before=fixture.job->snapshot();auto generation=before;const auto attempt=guid();
 generation["RestartAttempt"]=attempt;generation["PartsFolder"]=utf8((manager.root/L"parts"/wide(attempt)).wstring());
 Json operation={{"Schema",1},{"Id",fixture.job->id()},{"Attempt",attempt},{"Before",before},{"Parts",before.at("PartsFolder")},{"Files",Json::array()},{"Committed",false}};
 auto creator=std::shared_ptr<CreatedRestartDraft>(CreatedRestartDraft::create(manager.root/L"restarts"/wide(attempt+".json"),operation,generation));
 creator->pinGeneration(generation);fixture.job->data=generation;manager.save();
 auto catalog=RecoveryJournal::snapshot(manager.root/L"state.json");
 auto prepared=std::shared_ptr<PreparedRestartAcceptance>(PreparedRestartAcceptance::prepareNextFromRetired(manager,*catalog,creator,parent));catalog.reset();
 row=prepared->descriptor().json();manager.state["RestartAcceptancePreparations"][attempt]=row;
 auto accepted=RetainedRestartPublication::prepare(manager,prepared);manager.save();
 if(!accepted.resolve())throw std::runtime_error("Successor containing acknowledgement failed");return row;
}
static void cycle(PendingRestartPublicationTask& task,Manager& manager,
 std::chrono::steady_clock::time_point now=std::chrono::steady_clock::now(),std::function<void(const char*)> observer={}) {
 task.pulse(manager,now,observer);const auto deadline=GetTickCount64()+20000;
 while(task.active()) {if(GetTickCount64()>deadline)throw std::runtime_error("Managed publication did not finish");Sleep(1);task.pulse(manager,now,observer);}
}
static DWORD child(const fs::path& folder,const std::string& phase) {
 wchar_t image[32768]{};if(!GetModuleFileNameW(nullptr,image,32768))throw std::runtime_error("Cannot locate test actor");
 auto command=quote(image)+L" --cut "+quote(folder.wstring())+L" "+wide(phase);STARTUPINFOW startup{sizeof(startup)};PROCESS_INFORMATION info{};
 if(!CreateProcessW(nullptr,command.data(),nullptr,nullptr,FALSE,CREATE_NO_WINDOW,nullptr,nullptr,&startup,&info))throw std::runtime_error("Cannot start owned process-loss child");
 Handle process(info.hProcess),thread(info.hThread);
 if(WaitForSingleObject(process.h,30000)!=WAIT_OBJECT_0){TerminateProcess(process.h,198);WaitForSingleObject(process.h,5000);throw std::runtime_error("Owned child exceeded its bound");}
 DWORD code=0;GetExitCodeProcess(process.h,&code);return code;
}
int wmain(int argc,wchar_t** argv) {
 if(argc==4&&std::wstring_view(argv[1])==L"--cut") {
  try {const auto folder=fs::absolute(argv[2]);auto row=seed(folder);atomicText(folder/L"descriptor.json",row.dump(),false);
   Manager manager(folder/L"state");PendingRestartPublicationTask task;const auto phase=utf8(argv[3]);
   cycle(task,manager,std::chrono::steady_clock::now(),[&](const char* point){if(phase==point){TerminateProcess(GetCurrentProcess(),197);ExitProcess(198);}});return 199;
  }catch(...){return 198;}
 }
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);
 Json checks=Json::array(),cases=Json::array();std::string error;
 const auto check=[&](bool good,const char* name){checks.push_back({{"name",name},{"passed",good}});std::cerr<<checks.size()<<" "<<(good?"PASS ":"FAIL ")<<name<<std::endl;if(!good)throw std::runtime_error(name);};
 try {
  {Manager manager(root/L"ordinary");PendingRestartPublicationTask task;bool observed=false;cycle(task,manager,std::chrono::steady_clock::now(),[&](const char*){observed=true;});check(!observed&&!task.attempted()&&manager.pendingModelWork()==0,"Ordinary default roots launch no publication worker and perform no observer IO");manager.stop();}
  for(auto format:{CatalogFormat::ImmutableRestart,CatalogFormat::ResolvedRestart,CatalogFormat::RetiredRestart}) {
   const auto folder=root/(L"format-"+std::to_wstring(static_cast<int>(format)));const auto row=seed(folder,format);
   Manager manager(folder/L"state");const auto stage=manager.root/L"acceptances"/wide(str(row,"Stage")),final=manager.root/L"acceptances"/wide(str(row,"Final"));
   const auto original=inspect(stage);const auto source=manager.root/L"restarts"/wide(str(row,"Attempt")+".json");const auto sourceHash=fileHash(source),catalogHash=fileHash(manager.root/L"state.json");const auto job=manager.jobs.front()->snapshot();
   const auto saved=folder/L"saved.bin",part=manager.root/L"parts/unclaimed/0000.part";atomicText(saved,"saved user bytes",false);atomicText(part,"unclaimed original parts",false);
   PendingRestartPublicationTask task;const auto caller=GetCurrentThreadId();bool background=false;cycle(task,manager,std::chrono::steady_clock::now(),[&](const char*){background=GetCurrentThreadId()!=caller;});
   check(task.latest().completed&&task.published()==1&&background,"The desktop maintenance task actually publishes an acknowledged original stage on a managed background thread");
   check(!fs::exists(stage)&&inspect(final).same(original),"Final publication retains the original full file identity and raw-byte fingerprint");
   check(fileHash(source)==sourceHash&&fileHash(manager.root/L"state.json")==catalogHash&&manager.jobs.front()->snapshot()==job,"Publication does not adopt a generation, mutate its source or save a different catalog");
   check(readText(saved)=="saved user bytes"&&readText(part)=="unclaimed original parts"&&manager.pendingModelWork()==0,"User files and unknown partials remain unchanged and the managed participant is joined");
   const auto count=task.attempted();bool polled=false;cycle(task,manager,std::chrono::steady_clock::now()+std::chrono::seconds(3),[&](const char*){polled=true;});check(task.attempted()==count&&!polled,"An unchanged completed final is cached without another worker or filesystem observer");manager.stop();
  }
  {const auto folder=root/L"retired-parent";auto row=seed(folder,CatalogFormat::RetiredRestart,false,true);Manager manager(folder/L"state");PendingRestartPublicationTask task;const auto source=manager.root/L"restarts"/wide(str(row,"Attempt")+".json");const auto before=fileHash(source);cycle(task,manager);check(task.published()==1&&task.latest().completed&&fileHash(source)==before,"The actual managed task recovers a genuine successor through its completely retired parent evidence");check(fs::exists(manager.root/L"acceptances"/wide(str(row,"Final")))&&manager.snapshot().at("RestartRetiredSources").size()==1,"Recovered successor publication preserves the durable parent retirement without retiring the new head");manager.stop();}
  {const auto folder=root/L"unacknowledged";Fixture fixture(folder,CatalogFormat::RetiredRestart);const auto row=fixture.prepared->descriptor().json();const auto stage=fixture.prepared->stagePath();const auto before=inspect(stage);PendingRestartPublicationTask task;cycle(task,fixture.manager);check(!task.latest().completed&&!task.latest().error.empty()&&fs::exists(stage)&&inspect(stage).same(before),"A mutable live hint without actual containing acknowledgement cannot publish a private stage");fixture.manager.state["RestartAcceptancePreparations"]=Json::object();}
  for(const std::string mode:{"foreign-stage","competing-final","busy-stage"}) {
   const auto folder=root/L"conflicts"/wide(mode);const auto row=seed(folder);Manager manager(folder/L"state");const auto stage=manager.root/L"acceptances"/wide(str(row,"Stage")),final=manager.root/L"acceptances"/wide(str(row,"Final")),kept=folder/L"original-kept";const auto original=inspect(stage);const auto bytes=readText(stage);std::optional<Handle> writer;
   if(mode=="foreign-stage"){fs::rename(stage,kept);atomicText(stage,bytes,false);}else if(mode=="competing-final")atomicText(final,bytes,false);else writer.emplace(CreateFileW(stage.c_str(),GENERIC_WRITE,7,nullptr,OPEN_EXISTING,0,nullptr));
   PendingRestartPublicationTask task;const auto now=std::chrono::steady_clock::now();cycle(task,manager,now);check(!task.latest().completed&&!task.latest().error.empty()&&fs::exists(stage),"Foreign, ambiguous or busy acceptance objects are preserved instead of guessed or replaced");
   const auto attempts=task.attempted();cycle(task,manager,now+std::chrono::seconds(1));check(task.attempted()==attempts,"A refused record uses bounded backoff rather than a tight retry loop");
   if(mode=="foreign-stage"){fs::remove(stage);fs::rename(kept,stage);}else if(mode=="competing-final")fs::remove(final);else writer.reset();
   cycle(task,manager,now+std::chrono::seconds(6));check(task.latest().completed&&inspect(final).same(original),"Repairing only the owned fixture conflict permits exact-original publication on a later pass");manager.stop();
  }
  {const auto folder=root/L"confirmation";auto row=seed(folder);Manager manager(folder/L"state");PendingRestartPublicationTask task;manager.jobs.front()->data["ConfirmationPending"]=true;cycle(task,manager);check(!task.attempted()&&manager.pendingModelWork()==0,"A pending File Info confirmation defers maintenance before launching a participant");manager.jobs.front()->data["ConfirmationPending"]="unknown";cycle(task,manager,std::chrono::steady_clock::now()+std::chrono::seconds(3));check(!task.attempted(),"Unknown confirmation representations remain protected");manager.jobs.front()->data["ConfirmationPending"]=false;auto nested=std::make_shared<Job>(manager.jobs.front()->snapshot());nested->data["Id"]=guid();nested->data["OriginalResponse"]={{"State","Receiving"}};manager.jobs.front()->video=nested;cycle(task,manager,std::chrono::steady_clock::now()+std::chrono::seconds(6));check(!task.attempted(),"An active nested media consumer also defers publication");manager.jobs.front()->video.reset();cycle(task,manager,std::chrono::steady_clock::now()+std::chrono::seconds(9));check(task.published()==1,"A fresh idle input scope can retry without changing the accepted descriptor");manager.stop();}
  {const auto folder=root/L"already-final";auto row=seed(folder,CatalogFormat::RetiredRestart,true);Manager manager(folder/L"state");PendingRestartPublicationTask task;cycle(task,manager);check(task.latest().completed&&!task.published(),"An already published exact final is observed without another rename or a recreated source capability");manager.stop();}
  {const auto folder=root/L"finish-cancel";auto row=seed(folder);Manager manager(folder/L"state");PendingRestartPublicationTask task;std::promise<void> entered,release;auto ready=entered.get_future();auto gate=release.get_future().share();task.pulse(manager,std::chrono::steady_clock::now(),[&](const char* point){if(std::string_view(point)=="restart-maintenance-before-publication"){entered.set_value();gate.wait();}});if(ready.wait_for(std::chrono::seconds(10))!=std::future_status::ready){release.set_value();task.finish();throw std::runtime_error("Worker did not reach cancellation boundary");}auto finishing=std::async(std::launch::async,[&]{task.finish();});check(finishing.wait_for(std::chrono::milliseconds(30))==std::future_status::timeout,"Task teardown waits for the actual managed worker instead of detaching it");release.set_value();finishing.get();check(!task.active()&&manager.pendingModelWork()==0&&fs::exists(manager.root/L"acceptances"/wide(str(row,"Stage"))),"Cancellation before final publication leaves the original stage and joins the participant");cycle(task,manager,std::chrono::steady_clock::now()+std::chrono::seconds(6));check(task.latest().completed,"A fresh pass can recover the preserved original after cancellation");manager.stop();}
  {const auto folder=root/L"reply-loss";auto row=seed(folder);Manager manager(folder/L"state");PendingRestartPublicationTask task;const auto now=std::chrono::steady_clock::now();cycle(task,manager,now,[](const char* point){if(std::string_view(point)=="recovered-acceptance-published")throw std::runtime_error("Owned lost reply");});check(!task.latest().completed&&fs::exists(manager.root/L"acceptances"/wide(str(row,"Final"))),"A lost reply after the real rename preserves the published original for later observation");cycle(task,manager,now+std::chrono::seconds(6));check(task.latest().completed&&manager.pendingModelWork()==0,"A later managed pass recognizes the exact published original without renaming again");manager.stop();}
  {const auto folder=root/L"manager-stop";auto row=seed(folder);Manager manager(folder/L"state");PendingRestartPublicationTask task;std::promise<void> entered,release;auto ready=entered.get_future();auto gate=release.get_future().share();std::atomic<const ManagedModelWork*> participant{nullptr};task.pulse(manager,std::chrono::steady_clock::now(),[&](const char* point){if(std::string_view(point)=="restart-maintenance-before-publication"){participant=static_cast<const ManagedModelWork*>(currentModelWorkIdentity);entered.set_value();gate.wait();}});if(ready.wait_for(std::chrono::seconds(10))!=std::future_status::ready){release.set_value();task.finish();throw std::runtime_error("Stop fixture worker did not enter");}auto stopping=std::async(std::launch::async,[&]{manager.stop();});const auto until=GetTickCount64()+5000;while(!participant.load()->isCancelled()&&GetTickCount64()<until)Sleep(1);const bool cancelled=participant.load()->isCancelled();release.set_value();stopping.get();task.finish();check(cancelled,"Manager stop cancels the actual participant while its worker still owns the model lease");check(!task.active()&&manager.pendingModelWork()==0&&fs::exists(manager.root/L"acceptances"/wide(str(row,"Stage"))),"Manager stop joins outside the model lock and preserves an unpublished original stage");}
  for(const std::string phase:{"restart-maintenance-before-inspection","restart-maintenance-before-publication","recovered-acceptance-published","recovered-acceptance-pinned"}) {
   const auto folder=root/L"process-loss"/wide(phase);const auto code=child(folder,phase);check(code==197,"The maintenance child really exits at an inspection, preparation or final-publication boundary");
   auto row=Json::parse(readText(folder/L"descriptor.json"));Manager manager(folder/L"state");PendingRestartPublicationTask task;cycle(task,manager);
   check(task.latest().completed&&inspect(manager.root/L"acceptances"/wide(str(row,"Final"))).same(RecoveryFingerprint::parse(row.at("Acceptance"))),"Fresh managed startup converges on the actual original final after process loss");
   check(fs::exists(manager.root/L"restarts"/wide(str(row,"Attempt")+".json"))&&manager.snapshot().at("RestartRetiredSources").empty(),"Process-loss recovery never promotes final publication into source-retirement rights");manager.stop();cases.push_back({{"phase",phase},{"exitCode",code}});
  }
 }catch(const std::exception& failure){error=failure.what();}
 if(error.empty()&&!fixtureCleanupError.empty())error=fixtureCleanupError;
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"processLossCases",cases},{"error",error},{"scope","Actual managed publication through fresh formats five/six/seven, current containing provenance, retired-parent successor, conflict/backoff, confirmation/consumer fences, cancellation/join and real process loss. No source/inventory deletion, producer adoption, default-root activation, installed UI/browser or IDM timing claim."}}.dump(2),false);
 std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<std::endl;return error.empty()?0:1;
}
