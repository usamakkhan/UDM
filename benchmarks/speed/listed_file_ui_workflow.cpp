#include <afxwin.h>
#include <shellapi.h>
#include <shlobj.h>
#include <filesystem>
#include <vector>
struct QueuedOpen {bool chooser;std::filesystem::path path;};
static std::vector<QueuedOpen> queuedOpens;
static HINSTANCE WINAPI queuedOpen(HWND,LPCWSTR,LPCWSTR path,LPCWSTR,LPCWSTR,INT){queuedOpens.push_back({false,path});return reinterpret_cast<HINSTANCE>(33);}
static HRESULT WINAPI queuedChooser(HWND,const OPENASINFO* info){queuedOpens.push_back({true,info->pcszFile});return S_OK;}
#define ShellExecuteW queuedOpen
#define SHOpenWithDialog queuedChooser
#define UDM_TOOLBAR_COMPONENT_TEST
#include "App.cpp"
#undef ShellExecuteW
#undef SHOpenWithDialog
namespace udm {
static fs::path output;static Json checks=Json::array(),cases=Json::array();
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
static void pump(){MSG message{};while(PeekMessageW(&message,nullptr,0,0,PM_REMOVE))if(message.message!=WM_QUIT){TranslateMessage(&message);DispatchMessageW(&message);}}
class ToolbarComponentTest {
 static void select(MainWindow* frame,JobPtr job){frame->table.DeleteAllItems();frame->visible={job};frame->table.InsertItem(0,L"owned.bin");frame->table.SetItemState(0,LVIS_SELECTED,LVIS_SELECTED);frame->historyRefreshDeferred=true;}
 static void exercisePolicyWaits(MainWindow* frame,Manager& manager,bool dark){
  for(const auto* mode:{"release-model-open","release-model-chooser","cancel-model","release-decision","cancel-decision"}){
   const std::string name=mode;const bool decision=name.find("decision")!=std::string::npos,cancelling=name.find("cancel")==0;
   const auto folder=output/(dark?L"dark-policy":L"light-policy")/wide(name);fs::create_directories(folder);writeBytes(folder/L"owned.bin",Bytes{1,2,3,4});
   auto job=manager.add("https://example.invalid/policy/"+name,"","owned.bin","Main queue",true);job->data["Status"]="Complete";job->data["Folder"]=utf8(folder.wstring());select(frame,job);
   std::promise<void> probeEntered,probeRelease,policyEntered,ownerEntered,ownerRelease;auto probeReady=probeEntered.get_future(),policyReady=policyEntered.get_future(),ownerReady=ownerEntered.get_future();auto probeReleased=probeRelease.get_future().share(),ownerReleased=ownerRelease.get_future().share();std::thread holder;std::atomic_bool first{true};
   struct Cleanup {MainWindow* frame;Manager& manager;std::promise<void>& probe;std::promise<void>& owner;std::thread& holder;~Cleanup(){frame->listedFileTask.cancel();try{probe.set_value();}catch(...){}try{owner.set_value();}catch(...){}if(holder.joinable())holder.join();manager.fileInfoDecisionPending=false;const auto until=GetTickCount64()+5000;while(frame->listedFileTask.valid()&&!frame->listedFileTask.ready()&&GetTickCount64()<until)Sleep(1);}}cleanup{frame,manager,probeRelease,ownerRelease,holder};
   frame->listedFileProbe=[&](const auto& path){probeEntered.set_value();probeReleased.wait();return ListedFileTask::inspect(path);};
   frame->listedFilePolicyEntered=[&]{if(first.exchange(false))policyEntered.set_value();};frame->listedFileLauncher=[](const auto& path){queuedOpens.push_back({false,path});};
   const auto before=queuedOpens.size();frame->command(name=="release-model-chooser"?CMD_OPENWITH:CMD_OPEN);check(probeReady.wait_for(std::chrono::seconds(3))==std::future_status::ready,"The policy-wake case reaches its owned probe barrier");
   if(decision)manager.fileInfoDecisionPending=true;
   else{holder=std::thread([&]{Lock lock(manager.mutex);ownerEntered.set_value();ownerReleased.wait();});check(ownerReady.wait_for(std::chrono::seconds(3))==std::future_status::ready,"A separate thread owns the catalog before the policy recheck");}
   probeRelease.set_value();check(policyReady.wait_for(std::chrono::seconds(3))==std::future_status::ready,"The production policy starts while its owner or decision is still held");
   if(cancelling){const auto began=GetTickCount64();frame->cancelListedOpen();const auto admission=GetTickCount64()-began;auto until=GetTickCount64()+3000;while(!frame->listedFileTask.ready()&&GetTickCount64()<until)Sleep(1);check(admission<250&&frame->listedFileTask.ready(),"Cancellation acknowledges without requiring the model or decision owner to release");check(queuedOpens.size()==before,"A cancelled policy wait never reaches Windows");}
   if(decision)manager.fileInfoDecisionPending=false;else{ownerRelease.set_value();holder.join();}
   auto until=GetTickCount64()+5000;while((frame->listedOpenJob||frame->listedFileTask.valid()||frame->listedFileResult)&&GetTickCount64()<until){pump();Sleep(1);}
   check(!frame->listedOpenJob&&!frame->listedFileTask.valid()&&!frame->listedFileResult,"Owner release or cancellation retires through a wake with the main timer disabled");
   check(queuedOpens.size()==before+(cancelling?0:1),"Only the live accepted action reaches the Windows boundary");
   if(!cancelling)check(queuedOpens.back().chooser==(name=="release-model-chooser"),"A release wake preserves the requested action kind");
   cases.push_back({{"dark",dark},{"mode",mode},{"passed",true},{"mainTimerDisabled",true},{"cancelAcknowledgedBeforeOwnerRelease",cancelling}});
   frame->listedFilePolicyEntered={};
  }
 }
 static void exerciseReceipts(MainWindow* frame,Manager& manager,bool dark){
  for(const auto* mode:{"relocated-error","removed-error","modal-error","modal-missing-open","modal-missing-chooser","committed-modal-error"}){
   const std::string name=mode;const bool missing=name.find("missing")!=std::string::npos,committed=name=="committed-modal-error",modalCase=name.find("modal")!=std::string::npos;
   const auto folder=output/(dark?L"dark-receipts":L"light-receipts")/wide(name);fs::create_directories(folder);
   auto job=manager.add("https://example.invalid/receipt/"+name,"","receipt.bin","Main queue",true);job->data["Status"]="Complete";job->data["Folder"]=utf8(folder.wstring());if(!missing)writeBytes(folder/L"receipt.bin",Bytes{1,2,3,4});select(frame,job);
   const auto oldPath=folder/L"receipt.bin",newFolder=folder/L"new \u6587\u4ef6";
   fs::create_directories(newFolder);writeBytes(newFolder/L"receipt.bin",Bytes{4,3,2,1});
   unsigned errors=0;std::string reported;std::atomic<unsigned> probes{0},attempts{0};
   frame->listedFileErrorPresenter=[&](const auto& message){++errors;reported=message;};
   std::promise<void> entered,release;auto held=entered.get_future();auto released=release.get_future().share();
   struct Release{std::promise<void>& promise;~Release(){try{promise.set_value();}catch(...){}}}releaseGuard{release};
   frame->listedFileProbe=[&](const auto& path){const auto count=++probes;if(!committed&&count==1){entered.set_value();released.wait();}if(!missing&&!committed&&path==oldPath)throw std::runtime_error("old inspection failure");return ListedFileTask::inspect(path);};
   frame->listedFileLauncher=[&](const auto& path){++attempts;if(committed){entered.set_value();released.wait();throw std::runtime_error("accepted Windows failure");}queuedOpens.push_back({false,path});};
   const auto before=queuedOpens.size();frame->command(name=="modal-missing-chooser"?CMD_OPENWITH:CMD_OPEN);
   check(held.wait_for(std::chrono::seconds(3))==std::future_status::ready,"The receipt test reaches its owned probe or launch barrier");
   std::unique_ptr<CompletionModalFence::ModalScope> modal;if(modalCase)modal=std::make_unique<CompletionModalFence::ModalScope>(frame->GetSafeHwnd());
   if(name=="relocated-error"){Lock lock(manager.mutex);job->data["Folder"]=utf8(newFolder.wstring());}
   if(name=="removed-error"){Lock lock(manager.mutex);manager.jobs.erase(std::remove(manager.jobs.begin(),manager.jobs.end(),job),manager.jobs.end());}
   release.set_value();
   if(modal){const auto until=GetTickCount64()+3000;while(!frame->listedFileResult&&GetTickCount64()<until){pump();Sleep(1);}check(frame->listedFileResult&&errors==0&&queuedOpens.size()==before,"Neither inspection errors nor chooser results bypass a modal");
    if(missing){check(!frame->listedFileResult->regular,"The first receipt genuinely reports the physical file missing");writeBytes(oldPath,Bytes{1,2,3,4});}
    if(committed){check(frame->listedFileResult->launchCommitted,"A failed Windows invocation retains its committed boundary");Lock lock(manager.mutex);job->data["Folder"]=utf8(newFolder.wstring());}
    modal.reset();
   }
   const auto until=GetTickCount64()+5000;while((frame->listedOpenJob||frame->listedFileTask.valid()||frame->listedFileResult||frame->listedOpenResult)&&GetTickCount64()<until){pump();Sleep(1);}
   check(!frame->listedOpenJob&&!frame->listedFileTask.valid()&&!frame->listedFileResult&&!frame->listedOpenResult,"The refreshed receipt retires without a main timer");
   if(name=="relocated-error")check(errors==0&&probes==2&&queuedOpens.size()==before+1&&queuedOpens.back().path==newFolder/L"receipt.bin","An old-path inspection error retries the new destination without a stale warning");
   else if(name=="removed-error")check(errors==0&&probes==1&&queuedOpens.size()==before,"A removed download discards its obsolete inspection error");
   else if(name=="modal-error")check(errors==1&&reported=="old inspection failure"&&probes==2&&attempts==0,"An unchanged inspection failure is refreshed and shown exactly once after the modal");
   else if(missing)check(errors==0&&probes==2&&queuedOpens.size()==before+1&&queuedOpens.back().chooser==(name=="modal-missing-chooser"),"A formerly missing file is freshly inspected and opened with its requested action");
   else check(errors==1&&reported=="accepted Windows failure"&&probes==1&&attempts==1&&queuedOpens.size()==before,"A committed Windows failure is reported once without retrying a relocated destination");
   cases.push_back({{"dark",dark},{"mode",mode},{"passed",true},{"probes",probes.load()},{"launchAttempts",attempts.load()},{"presentedErrors",errors}});
  }
  frame->listedFileErrorPresenter={};
 }
public:
 static void cleanup(MainWindow*& frame){if(frame){frame->cancelListedOpen();closeOwnedMainWindow(frame);}pump();}
 static void run(MainWindow*& frame,Manager& manager,bool dark,bool committedExit,bool failCommitted){
  frame->modelMaintenance.stop();frame->presentationAcks.stop();frame->KillTimer(1);uiDark=dark;frame->listedFileLauncher=[](const auto& path){queuedOpens.push_back({false,path});};
  if(!committedExit)for(const auto* mode:{"scanner","removed","paused","relocated"}){
   auto folder=output/(dark?L"dark \u6587\u4ef6":L"light \u6587\u4ef6")/wide(mode);fs::create_directories(folder);
   std::vector<JobPtr> jobs;for(const auto* name:{"A.bin","B.bin","C.bin"}){auto job=manager.add("https://example.invalid/invalid-queue/"+std::string(mode)+"/"+name,"",name,"Main queue",true);job->data["Status"]="Complete";job->data["Size"]=4;job->data["Received"]=4;job->data["Folder"]=utf8(folder.wstring());writeBytes(folder/wide(name),Bytes{1,2,3,4});jobs.push_back(std::move(job));}
   auto relocated=folder/L"moved \u6587\u4ef6";fs::create_directories(relocated);writeBytes(relocated/L"B.bin",Bytes{5,6,7,8});
   std::promise<void> entered,release;auto held=entered.get_future(),released=release.get_future();
   std::thread holder([&]{Lock lock(manager.mutex);entered.set_value();released.wait_for(std::chrono::seconds(5));
    if(std::string(mode)=="scanner")jobs[1]->data["ScanResult"]={{"Status","Running"}};
    else if(std::string(mode)=="removed")manager.jobs.erase(std::remove(manager.jobs.begin(),manager.jobs.end(),jobs[1]),manager.jobs.end());
    else if(std::string(mode)=="paused")jobs[1]->data["Status"]="Paused";
    else jobs[1]->data["Folder"]=utf8(relocated.wstring());
   });
   struct Join{std::promise<void>& release;std::thread& holder;~Join(){if(holder.joinable()){try{release.set_value();}catch(...){}holder.join();}}}join{release,holder};held.wait();
   const auto before=queuedOpens.size(),began=GetTickCount64();select(frame,jobs[0]);frame->command(CMD_OPEN);select(frame,jobs[1]);frame->command(CMD_OPEN);select(frame,jobs[2]);frame->command(CMD_OPENWITH);const auto admission=GetTickCount64()-began;
   const bool owned=frame->listedOpenTask.valid()&&frame->listedOpenQueue.size()==2;release.set_value();holder.join();check(owned&&admission<250,"Three distinct actions are admitted before the catalog releases");
   auto until=GetTickCount64()+5000;while((frame->listedOpenTask.valid()||frame->listedOpenResult||frame->listedOpenJob||frame->listedFileTask.valid()||frame->listedFileResult||!frame->listedOpenQueue.empty())&&GetTickCount64()<until){pump();Sleep(1);}
   check(!frame->listedOpenTask.valid()&&!frame->listedOpenResult&&!frame->listedOpenJob&&!frame->listedFileTask.valid()&&!frame->listedFileResult&&frame->listedOpenQueue.empty(),"A changed queued action retires and the queue drains without a main timer");
   const bool moved=std::string(mode)=="relocated";check(queuedOpens.size()==before+(moved?3:2),"Only current eligible actions reach Windows");
   check(!queuedOpens[before].chooser&&queuedOpens[before].path==folder/L"A.bin"&&queuedOpens.back().chooser&&queuedOpens.back().path==folder/L"C.bin","The valid action after the changed entry retains its FIFO position and action kind");
   if(moved)check(!queuedOpens[before+1].chooser&&queuedOpens[before+1].path==relocated/L"B.bin","A queued relocation uses the live Unicode destination");
   else check(std::none_of(queuedOpens.begin()+before,queuedOpens.end(),[&](const QueuedOpen& action){return action.path.filename()==L"B.bin";}),"An ineligible or removed middle action never reaches the launcher");
   cases.push_back({{"dark",dark},{"mode",mode},{"passed",true},{"acceptedIntents",3},{"actualHandoffs",moved?3:2},{"admissionMs",admission},{"mainTimerDisabled",true}});
  }
  if(!committedExit){exerciseReceipts(frame,manager,dark);exercisePolicyWaits(frame,manager,dark);}
  unsigned closeErrors=0;frame->listedFileErrorPresenter=[&](const auto& message){check(message=="committed launch failure","Shutdown reports the committed failure verbatim");++closeErrors;};
  // Hold only this fixture's disk probe. Both commands and shutdown must remain responsive.
  for(const auto& modeValue:committedExit?std::vector<std::string>{"exit-during-launch"}:std::vector<std::string>{"scanner-during-probe","relocate-during-probe","chooser-modal","exit-during-probe"}){
   const auto* mode=modeValue.c_str();auto folder=output/(dark?L"dark-probe":L"light-probe")/wide(mode);fs::create_directories(folder);
   auto job=manager.add("https://example.invalid/probe/"+std::string(mode),"","probe.bin","Main queue",true);job->data["Status"]="Complete";job->data["Folder"]=utf8(folder.wstring());writeBytes(folder/L"probe.bin",Bytes{1,2,3,4});select(frame,job);
   std::promise<void> entered,release;auto held=entered.get_future();auto released=release.get_future().share();std::atomic_bool first{true};
   struct Release{std::promise<void>& promise;~Release(){try{promise.set_value();}catch(...){}}}releaseGuard{release};
   const bool committed=std::string(mode)=="exit-during-launch",exiting=std::string(mode).find("exit-")==0;
   frame->listedFileProbe=[&](const auto& path){if(!committed&&first.exchange(false)){entered.set_value();released.wait();}return ListedFileTask::inspect(path);};
   frame->listedFileLauncher=[&](const auto& path){if(committed){entered.set_value();released.wait();if(failCommitted)throw std::runtime_error("committed launch failure");}queuedOpens.push_back({false,path});};
   auto before=queuedOpens.size();const auto start=GetTickCount64();frame->command(std::string(mode)=="chooser-modal"?CMD_OPENWITH:CMD_OPEN);const auto admission=GetTickCount64()-start;
   check(held.wait_for(std::chrono::seconds(3))==std::future_status::ready,"The physical probe or launch belongs to the worker");check(admission<250,"Physical work never blocks command admission");
   const auto window=frame->GetSafeHwnd();
   if(std::string(mode)=="scanner-during-probe"){Lock lock(manager.mutex);job->data["ScanResult"]={{"Status","Running"}};}
   if(std::string(mode)=="relocate-during-probe"){auto moved=folder/L"new \u6587\u4ef6";fs::create_directories(moved);writeBytes(moved/L"probe.bin",Bytes{4,3,2,1});Lock lock(manager.mutex);job->data["Folder"]=utf8(moved.wstring());}
   std::unique_ptr<CompletionModalFence::ModalScope> modal;if(std::string(mode)=="chooser-modal")modal=std::make_unique<CompletionModalFence::ModalScope>(window);
   if(exiting){auto began=GetTickCount64();frame->command(CMD_EXIT);check(GetTickCount64()-began<250&&IsWindow(window)&&frame->listedFileClosePending,"Exit returns and owns the pending acknowledgement");frame->requestListedOpen(job,CMD_OPENWITH);check(frame->listedOpenQueue.empty(),"Closing rejects new file intents");}
   release.set_value();
   if(modal){auto until=GetTickCount64()+3000;while(!frame->listedFileResult&&GetTickCount64()<until){pump();Sleep(1);}check(frame->listedFileResult&&queuedOpens.size()==before,"A finished chooser probe cannot bypass a modal");modal.reset();}
   auto until=GetTickCount64()+10000;while(IsWindow(window)&&GetTickCount64()<until){pump();if(!exiting&&!frame->listedOpenJob&&!frame->listedFileTask.valid()&&!frame->listedFileResult)break;Sleep(1);}
   if(exiting){const auto gone=!IsWindow(window);if(gone)frame=nullptr;check(gone,"Shutdown waits for and consumes the physical-work acknowledgement");check(queuedOpens.size()==before+(committed&&!failCommitted?1:0),"Exit cancels a probe but preserves an already committed handoff");check(closeErrors==(failCommitted?1u:0u),"A committed launch failure is acknowledged once before shutdown");}
   else if(std::string(mode)=="scanner-during-probe")check(queuedOpens.size()==before,"Scanner admission is checked after physical inspection");
   else if(std::string(mode)=="relocate-during-probe")check(queuedOpens.size()==before+1&&queuedOpens.back().path==folder/L"new \u6587\u4ef6"/L"probe.bin","Relocation repeats inspection at the current destination");
   else check(queuedOpens.size()==before+1&&queuedOpens.back().chooser,"The modal chooser resumes on the UI thread after a fresh probe");
   cases.push_back({{"dark",dark},{"mode",mode},{"passed",true},{"admissionMs",admission},{"realShellInvoked",false}});
  }

 }
};
class InvalidQueueApplication:public CWinApp {int result=1;public:BOOL InitInstance()override{CWinApp::InitInstance();AfxOleInit();INITCOMMONCONTROLSEX controls{sizeof(controls),ICC_WIN95_CLASSES|ICC_DATE_CLASSES|ICC_PROGRESS_CLASS};InitCommonControlsEx(&controls);int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);std::string error;
 try{if(!args||argc!=2)throw std::runtime_error("Pass a fresh owned folder");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}fs::create_directories(output);
  for(bool dark:{false,true})for(int variant:{0,1,2}){const bool committedExit=variant!=0,failCommitted=variant==2;Manager manager(output/(std::wstring(dark?L"dark-state":L"light-state")+std::to_wstring(variant)));auto prefs=manager.state["Settings"];prefs["DownloadFolder"]=utf8((output/L"files").wstring());prefs["CategoryFolders"]=false;prefs["ClipboardMonitor"]=false;prefs["Sound"]=false;prefs["CloseToTray"]=false;manager.setSettings(prefs);auto frame=new MainWindow(manager);m_pMainWnd=frame;try{ToolbarComponentTest::run(frame,manager,dark,committedExit,failCommitted);}catch(...){ToolbarComponentTest::cleanup(frame);m_pMainWnd=nullptr;throw;}ToolbarComponentTest::cleanup(frame);m_pMainWnd=nullptr;manager.stop();}result=0;
 }catch(const std::exception& e){error=e.what();}if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"error",error},{"checks",checks},{"cases",cases},{"realShellInvoked",false},{"installed",false},{"actualIdmComparison",false}}.dump(2),false);return FALSE;}int ExitInstance()override{AfxOleTerm(FALSE);return result;}};InvalidQueueApplication application;
}
