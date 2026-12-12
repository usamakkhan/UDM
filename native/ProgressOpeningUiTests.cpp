// Drives only this executable's actual MainWindow, private catalog and progress
// windows. No browser, installed app, physical download or system action runs.
#define UDM_TOOLBAR_COMPONENT_TEST
#ifdef UDM_PROGRESS_OPENING_FROZEN_APP
#include UDM_PROGRESS_OPENING_FROZEN_APP
#else
#include "App.cpp"
#endif
namespace udm {
static fs::path output;static Json checks=Json::array(),observations=Json::object();static std::string failure;
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
static void pump(){MSG message{};unsigned limit=64;while(limit--&&PeekMessageW(&message,nullptr,0,0,PM_REMOVE))if(message.message!=WM_QUIT){TranslateMessage(&message);DispatchMessageW(&message);}}
template<class F>static bool until(F ready){
 const auto end=GetTickCount64()+10000;
 while(!ready()&&GetTickCount64()<end){
  MSG message{};
  if(PeekMessageW(&message,nullptr,0,0,PM_REMOVE)){if(message.message!=WM_QUIT){TranslateMessage(&message);DispatchMessageW(&message);}}
  else MsgWaitForMultipleObjectsEx(0,nullptr,10,QS_ALLINPUT,MWMO_INPUTAVAILABLE);
 }
 return ready();
}
static double clockMs(){LARGE_INTEGER now,frequency;QueryPerformanceCounter(&now);QueryPerformanceFrequency(&frequency);return 1000.0*now.QuadPart/frequency.QuadPart;}
struct Gate {std::promise<void> release;std::shared_future<void> ready=release.get_future().share();std::atomic_bool opened=false;void open(){if(!opened.exchange(true))release.set_value();}void wait(){if(ready.wait_for(std::chrono::seconds(12))!=std::future_status::ready)throw std::runtime_error("Owned opening gate expired.");}~Gate(){open();}};
struct Writer {
 Gate gate;std::promise<void> entered;std::future<void> ready=entered.get_future();std::atomic_bool held=false;std::thread thread;
 Writer(Manager& manager,bool timed,std::function<void()> edit={}):thread([this,&manager,timed,edit]{Lock lock(manager.mutex);held=true;if(edit)edit();entered.set_value();if(timed)gate.ready.wait_for(std::chrono::milliseconds(650));else gate.ready.wait_for(std::chrono::seconds(12));held=false;}){if(ready.wait_for(std::chrono::seconds(3))!=std::future_status::ready){open();join();throw std::runtime_error("The catalog writer did not enter.");}}
 void open(){gate.open();}void join(){if(thread.joinable())thread.join();}~Writer(){open();join();}
};
struct ProgressMenuTestAccess {
 static std::string limit(Progress& p){return text(p.limit);}
 static bool tray(Progress& p){return p.trayVisible;}
 static bool speedTab(Progress& p){return std::find(p.tabPages.begin(),p.tabPages.end(),1)!=p.tabPages.end();}
};
static std::function<void()> modalTick;
static void CALLBACK modalTimer(HWND,UINT,UINT_PTR,DWORD){if(modalTick)modalTick();}
class ToolbarComponentTest {public:static void run(Manager& manager,const std::string& mode,bool dark){
 Gate captured;std::atomic_bool snapshotCaptured=false;std::atomic_uint reads=0;std::unique_ptr<Writer> writer,relock;MainWindow* frame=new MainWindow(manager);AfxGetApp()->m_pMainWnd=frame;const auto root=frame->GetSafeHwnd();
 struct Cleanup{Gate& captured;std::unique_ptr<Writer>& writer;std::unique_ptr<Writer>& relock;MainWindow*& frame;HWND root;~Cleanup(){captured.open();relock.reset();writer.reset();modalTick={};if(frame&&IsWindow(root))try{closeOwnedMainWindow(frame);}catch(...){}frame=nullptr;AfxGetApp()->m_pMainWnd=nullptr;}}cleanup{captured,writer,relock,frame,root};
 frame->KillTimer(1);frame->modelMaintenance.stop();frame->presentationAcks.stop();frame->ShowWindow(SW_SHOWNOACTIVATE);uiDark=dark;pump();
 auto prefs=manager.state["Settings"];prefs["ProgressStartMode"]=(mode=="hidden"||mode=="upgrade"||mode=="warm")?"Don't show":mode=="minimized"?"Show minimized":"Normal size";prefs["QueueProgressMinimized"]=true;prefs["SuppressCompletionDialog"]=true;prefs["Sound"]=false;manager.setSettings(prefs);
 auto job=manager.add("https://opening.test/one.bin",utf8((output/L"files").native()),u8"one-\u03a9.bin","Main queue",true);job->data["LimitKbps"]=321;job->data["QueueOrigin"]=mode=="tray";auto second=manager.add("https://opening.test/two.bin",utf8((output/L"files").native()),"two.bin","Main queue",true);manager.save();
 auto saved=readText(manager.root/L"state.json");
 const auto count=[&]{size_t count=0;for(const auto& p:frame->progress)if(p->GetSafeHwnd())++count;return count;};
 if(mode=="disabled-owner"||mode=="disabled-interleaved"){
  // Modeless helper windows are not evidence of an active modal dialog.
  EnumThreadWindows(GetCurrentThreadId(),[](HWND window,LPARAM owner)->BOOL{for(auto parent=GetWindow(window,GW_OWNER);parent;parent=GetWindow(parent,GW_OWNER))if(parent==reinterpret_cast<HWND>(owner)){ShowWindow(window,SW_HIDE);break;}return TRUE;},reinterpret_cast<LPARAM>(root));
  pump();frame->EnableWindow(FALSE);
  check(!frame->completionModalFence.modalActive(),"A disabled frame alone has no enabled modal witness");
  const auto began=clockMs();frame->showProgress(job,true);observations["dispatchMs"]=clockMs()-began;
  check(frame->progressOpeningRequests.size()==1&&!frame->progressOpeningTask.valid()&&count()==0,"A disabled owner retains the opening without starting a reader or creating controls");
  if(mode=="disabled-interleaved")check(!frame->automaticPresentationAllowed(),"Automatic dialog admission also observes the disabled owner without losing the progress wake");
  frame->EnableWindow(TRUE);
  check(until([&]{return count()==1;}),"Native owner re-enable resumes the queued opening without the periodic timer");
  check(frame->progressOpeningRequests.empty()&&!frame->progressOpeningTask.valid(),"Owner re-enable settles the original opening intent");
  check(frame->progress.front()->downloadId()==job->id(),"Owner re-enable opens the requested download");
  check(readText(manager.root/L"state.json")==saved,"Owner re-enable does not rewrite the catalog");
  observations["mode"]=mode;observations["darkMode"]=dark;observations["mainPeriodicTimerDisabled"]=true;observations["networkDownloads"]=0;return;
 }
#if !defined(UDM_PROGRESS_OPENING_FROZEN_APP) || defined(UDM_PROGRESS_OPENING_FROZEN_ASYNC)
 frame->progressOpeningObserver=[&](const char* stage){if(std::string(stage)=="before-read")++reads;if(std::string(stage)=="captured"){snapshotCaptured=true;if(mode=="prepared-relock")captured.wait();if(mode=="error")throw std::runtime_error("Owned opening failure");}};
#endif
 const bool warm=mode=="warm"||mode=="hidden"||mode=="minimized"||mode=="tray"||mode=="retry-flag"||mode=="view-lifetime";
#if !defined(UDM_PROGRESS_OPENING_FROZEN_APP) || defined(UDM_PROGRESS_OPENING_FROZEN_ASYNC)
 if(mode=="view-lifetime"){
  auto attempt=tryProgressOpening(manager,job);check(attempt&&attempt->view,"Prepare an owned view for the actual progress constructor");auto view=std::move(attempt->view);std::weak_ptr<const ProgressOpeningView> weak=view;
  Progress owned(manager,job,frame,view);check(owned.Create(101,frame)!=FALSE,"Initialize real controls from the owned preparation");view.reset();attempt.reset();check(weak.expired(),"The initialized form releases its full preparation/settings snapshot");owned.DestroyWindow();
 }
#endif
 if(!warm)writer=std::make_unique<Writer>(manager,mode=="held"||mode=="held-hidden",[&]{if(mode=="held-hidden")manager.state["Settings"]["ProgressStartMode"]="Don't show";if(mode=="removed")manager.jobs.erase(std::remove(manager.jobs.begin(),manager.jobs.end(),job),manager.jobs.end());});
 const bool explicitOpen=mode!="hidden"&&mode!="minimized"&&mode!="tray"&&mode!="held-hidden"&&mode!="upgrade"&&mode!="completion"&&mode!="modal-hide"&&mode!="modal-tabs"&&mode!="modal-removed"&&mode!="native-hide";
 if(mode=="retry-flag")frame->automaticPresentationRetryPending=true;
 const auto began=clockMs();frame->showProgress(job,explicitOpen);const auto elapsed=clockMs()-began;observations["dispatchMs"]=elapsed;observations["catalogHeldAfterDispatch"]=writer&&writer->held;observations["mode"]=mode;observations["darkMode"]=dark;
#if defined(UDM_PROGRESS_OPENING_FROZEN_APP) && !defined(UDM_PROGRESS_OPENING_FROZEN_ASYNC)
 if(!warm)check(elapsed>=500,"The exact frozen app route reproduces its catalog wait during progress opening");
#else
 if(!warm){check(elapsed<250&&writer->held,"The actual main-window opening command returns before catalog ownership releases");check(count()==0&&frame->progressOpeningTask.valid(),"A busy opening owns preparation without constructing controls from stale preferences");RedrawWindow(root,nullptr,nullptr,RDW_INVALIDATE|RDW_UPDATENOW|RDW_ALLCHILDREN);check(writer->held,"The main window repaints while the catalog remains owned by its writer");}
 else check(reads==0&&!frame->progressOpeningTask.valid(),"Uncontended opening retains its immediate path without creating a worker");
 if(mode=="duplicate"){frame->showProgress(job);frame->showProgress(job,false);check(frame->progressOpeningTask.valid()&&frame->progressOpeningRequests.empty(),"Repeated explicit/automatic requests retain one active intent");}
 if(mode=="distinct"){frame->showProgress(second);check(frame->progressOpeningRequests.size()==1,"A different download retains its own ordered opening request");}
 if(mode=="upgrade"){frame->showProgress(job,true);check(frame->progressOpeningActive&&frame->progressOpeningActive->explicitOpen,"An explicit click upgrades the waiting automatic intent");}
 if(mode=="cancel"){const auto start=clockMs();frame->closeStoppedProgress({job->id()});check(clockMs()-start<250&&writer->held&&!frame->progressOpeningTask.valid()&&frame->progressOpeningRequests.empty(),"Stopping presentation cancels and joins the advisory opening before its writer releases");}
 if(mode=="shutdown"){
  const auto start=clockMs();frame->SendMessage(WM_COMMAND,CMD_EXIT);check(clockMs()-start<250&&writer->held&&IsWindow(root),"Actual Exit remains responsive while its layout owner waits for the foreign writer");writer->open();writer->join();check(until([&]{return !IsWindow(root);}),"Actual app shutdown joins opening preparation and all final background work");frame=nullptr;AfxGetApp()->m_pMainWnd=nullptr;observations["actualExitCompleted"]=true;return;
 }
 if(mode=="modal"||mode.rfind("modal-",0)==0){
  Form modal("Owned opening modal",260,80,frame);modal.init=[&]{modal.label("Retain pending progress presentation",12,12,230);};bool released=false,retained=false;std::string issue;const auto end=GetTickCount64()+9000;
  modalTick=[&]{try{if(GetTickCount64()>end)throw std::runtime_error("Modal opening observation expired.");if(!released){released=true;writer->open();return;}if(frame->progressOpeningTask.ready()){check(count()==0&&!frame->IsWindowEnabled(),"A prepared progress view stays retained behind the actual modal owner");if(mode!="modal"){
     if(mode=="modal-removed"){Lock lock(manager.mutex);manager.jobs.erase(std::remove(manager.jobs.begin(),manager.jobs.end(),job),manager.jobs.end());manager.save();}
     else{Json changed;{Lock lock(manager.mutex);changed=manager.state["Settings"];}if(mode=="modal-hide")changed["ProgressStartMode"]="Don't show";if(mode=="modal-tabs")changed["ProgressSpeedTab"]=false;manager.setSettings(changed);}
     saved=readText(manager.root/L"state.json");
    }retained=true;modal.close();}}catch(const std::exception& e){issue=e.what();writer->open();modal.close();}};
  const auto timer=SetTimer(nullptr,0,15,modalTimer);check(timer!=0,"Observe an actual secondary modal while the opening completes");modal.DoModal();KillTimer(nullptr,timer);modalTick={};check(retained&&issue.empty(),"Closing the modal releases the same retained opening");
 }
 if(mode=="native-hide"){
  writer->open();writer->join();const auto end=GetTickCount64()+6000;while(!frame->progressOpeningTask.ready()&&GetTickCount64()<end)Sleep(1);
  check(frame->progressOpeningTask.ready()&&count()==0,"Prepare the view without dispatching its native ready message");
  frame->EnableWindow(FALSE);Json changed;{Lock lock(manager.mutex);changed=manager.state["Settings"];}changed["ProgressStartMode"]="Don't show";manager.setSettings(changed);saved=readText(manager.root/L"state.json");frame->EnableWindow(TRUE);
 }
 if(mode=="prepared-relock"){
  writer->open();writer->join();check(until([&]{return snapshotCaptured.load();}),"The worker captures its immutable view before controls are created");
  relock=std::make_unique<Writer>(manager,false);captured.open();check(until([&]{return count()==1;})&&relock->held,"The real progress controls are created while a second writer still owns the model");
  check(ProgressMenuTestAccess::limit(*frame->progress.back())=="321","The progress limiter initializes from the prepared view without a second model read");relock->open();relock->join();
 }
#endif
 if(writer&&writer->thread.joinable()){
  if(mode=="held"||mode=="held-hidden")check(until([&]{return !writer->held.load();}),"The common bounded writer interval finishes while the app dispatches messages");else writer->open();writer->join();
 }
#if !defined(UDM_PROGRESS_OPENING_FROZEN_APP) || defined(UDM_PROGRESS_OPENING_FROZEN_ASYNC)
 if(mode=="completion"){{Lock lock(manager.mutex);job->data["Status"]="Complete";job->data["CloseProgressOnCompletion"]=true;}check(frame->tryComplete(job,false),"The actual automatic completion branch accepts the finished download");check(!frame->progressOpeningTask.valid()&&frame->progressOpeningRequests.empty(),"Completion cancels the obsolete progress-opening transaction before presenting its result");}
 if(mode=="error"){check(until([&]{return !frame->progressOpeningTask.valid();})&&count()==0,"An owned read error settles without inventing a progress window");frame->progressOpeningObserver={};frame->showProgress(job);check(count()==1,"A fresh explicit opening can retry after the acknowledged preparation error");}
#endif
 if(mode=="modal-hide"||mode=="modal-tabs"||mode=="modal-removed"||mode=="native-hide"){
  check(until([&]{return !frame->progressOpeningTask.valid()&&frame->progressOpeningRequests.empty();}),"The owner-return opening transaction finishes without the periodic main timer");
  if(mode=="modal-tabs")check(count()==1&&!ProgressMenuTestAccess::speedTab(*frame->progress.front()),"Updated progress tabs are honored after modal return");
  else if(mode=="modal-removed")check(count()==0,"A download removed during the modal creates no obsolete window");
  else check(count()==0,"Updated hidden policy is honored after owner return");
 }
 const bool absent=mode=="modal-hide"||mode=="modal-removed"||mode=="native-hide"||mode=="hidden"||mode=="held-hidden"||mode=="removed"||mode=="cancel"||mode=="completion";
 if(absent){
#if !defined(UDM_PROGRESS_OPENING_FROZEN_APP) || defined(UDM_PROGRESS_OPENING_FROZEN_ASYNC)
  check(until([&]{return !frame->progressOpeningTask.valid()&&frame->progressOpeningRequests.empty();}),"No discarded or hidden intent retains an unfinished worker");
#endif
  pump();check(count()==0,"Hidden, removed, stopped and completed requests create no obsolete progress window");
 }else{
  const size_t expected=mode=="distinct"?2:1;check(until([&]{return count()==expected;}),"Owned readiness messages create exactly the requested live progress windows");observations["firstWindowObservedMs"]=clockMs()-began;
  if(mode=="distinct")check(frame->progress[0]->downloadId()==job->id()&&frame->progress[1]->downloadId()==second->id(),"Distinct waiting windows retain FIFO order");
  auto& progress=*frame->progress.front();check(ProgressMenuTestAccess::limit(progress)=="321","The actual limiter starts from the same opening snapshot");
  if(mode=="minimized")check(progress.IsIconic(),"The saved minimized policy is retained");
  else if(mode=="tray")check(ProgressMenuTestAccess::tray(progress)?!progress.IsWindowVisible():progress.IsIconic(),"Queue startup uses the tray or its existing minimized fallback");
  else check(progress.IsWindowVisible()&&!progress.IsIconic(),"Explicit opening remains visible even when automatic presentation is hidden");
  if(mode=="duplicate"||mode=="upgrade"){frame->showProgress(job);check(count()==expected,"A later explicit click reuses the existing window");}
 }
 check(readText(manager.root/L"state.json")==saved,"Opening and its cancellation do not save or rewrite download data");observations["networkDownloads"]=0;observations["mainPeriodicTimerDisabled"]=true;
};};
class ProgressOpeningApplication:public CWinApp {
 int result=1;
public:BOOL InitInstance()override{
  CWinApp::InitInstance();INITCOMMONCONTROLSEX controls{sizeof(controls),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&controls);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);
  try{if(!args||argc!=4)throw std::runtime_error("Pass a fresh output folder, case and light/dark.");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required.");}fs::create_directories(output);Manager manager(output/L"catalog");auto prefs=manager.state["Settings"];prefs["DownloadFolder"]=utf8((output/L"files").native());prefs["PrefetchFileInfo"]=false;prefs["ClipboardMonitor"]=false;prefs["ShowTipsOnStartup"]=false;prefs["DarkMode"]=std::wstring(args[3])==L"dark";manager.setSettings(prefs);ToolbarComponentTest::run(manager,utf8(args[2]),std::wstring(args[3])==L"dark");manager.stop();result=0;}catch(const std::exception& e){failure=e.what();m_pMainWnd=nullptr;}
  if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",failure},{"observations",observations},{"liveIdmCompared",false}}.dump(2),false);return FALSE;
 }
 int ExitInstance()override{AfxOleTerm(FALSE);return result;}
};ProgressOpeningApplication application;
}
