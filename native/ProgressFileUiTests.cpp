#define UDM_TOOLBAR_COMPONENT_TEST
#include "App.cpp"
namespace udm {
static Json checks=Json::array();static fs::path output;static std::string failure;
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
static void pump(){MSG message{};unsigned limit=64;while(limit--&&PeekMessageW(&message,nullptr,0,0,PM_REMOVE)){if(message.message!=WM_QUIT){TranslateMessage(&message);DispatchMessageW(&message);}}}
template<class F>static bool until(F fn){auto end=GetTickCount64()+10000;while(!fn()&&GetTickCount64()<end){pump();Sleep(1);}return fn();}
struct Gate {std::promise<void> signal;std::shared_future<void> ready=signal.get_future().share();std::atomic_bool released=false,expired=false;void open(){if(!released.exchange(true))signal.set_value();}void wait(){if(ready.wait_for(std::chrono::seconds(12))!=std::future_status::ready){expired=true;throw std::runtime_error("Owned progress file gate expired");}}~Gate(){open();}};
struct ProgressFileTestAccess {
 static void probe(Progress& p,ListedFileTask::Probe fn){p.fileProbe=std::move(fn);}
 static void launch(Progress& p,ListedFileTask::Launcher fn){p.fileLauncher=std::move(fn);}
 static void errors(Progress& p,std::function<void(const ListedFileResult&)> fn){p.fileErrorPresenter=std::move(fn);}
 static void chooser(Progress& p,std::function<void(const fs::path&)> fn){p.fileChooser=std::move(fn);}
 static void start(Progress& p,bool with){if(with)p.startMenuCommand(ProgressMenuAction::OpenWith);else p.primary();}
 static bool receipt(Progress& p){return p.fileResult.has_value();}
 static bool frozen(Progress& p){return p.commandControlsFrozen;}
 static HWND primary(Progress& p){return p.pauseButton->GetSafeHwnd();}
};
struct PreparationProbe {bool fired=false;std::string error;std::function<void()> run;static LRESULT CALLBACK observe(HWND window,UINT message,WPARAM w,LPARAM l,UINT_PTR id,DWORD_PTR value){auto& state=*reinterpret_cast<PreparationProbe*>(value);if(!state.fired&&message==WM_ENABLE&&w){state.fired=true;try{state.run();}catch(const std::exception& e){state.error=e.what();}}if(message==WM_NCDESTROY)RemoveWindowSubclass(window,observe,id);return DefSubclassProc(window,message,w,l);}};
static std::function<void()> modalTick;
static void CALLBACK modalTimer(HWND,UINT,UINT_PTR,DWORD){if(modalTick)modalTick();}
struct ModalTimerScope {UINT_PTR timer;~ModalTimerScope(){if(timer)KillTimer(nullptr,timer);modalTick={};}};
class ToolbarComponentTest {public:static void run(Manager& manager,const std::string& mode,bool dark){
 Gate probeGate,launchGate,writerGate;PreparationProbe preparation;std::promise<void> writerEntered;std::thread writer;std::exception_ptr writerFailure;std::atomic_uint probes=0,launches=0;std::atomic_bool worker=true;unsigned choosers=0,errors=0,shutdowns=0;const auto caller=GetCurrentThreadId();bool foreign=false;JobPtr job;fs::path expected,launched;Progress* progress=nullptr;HWND window=nullptr;
 MainWindow* frame=new MainWindow(manager);AfxGetApp()->m_pMainWnd=frame;const auto root=frame->GetSafeHwnd();
 struct Cleanup {Gate& probe;Gate& launch;Gate& held;std::thread& writer;Manager& manager;bool& foreign;MainWindow*& frame;HWND root;~Cleanup(){probe.open();launch.open();held.open();if(writer.joinable())writer.join();if(foreign){manager.fileInfoDecisionPending=false;foreign=false;}if(frame&&IsWindow(root))try{closeOwnedMainWindow(frame);}catch(...){}frame=nullptr;AfxGetApp()->m_pMainWnd=nullptr;}}cleanup{probeGate,launchGate,writerGate,writer,manager,foreign,frame,root};
 frame->KillTimer(1);frame->modelMaintenance.stop();frame->presentationAcks.stop();frame->ShowWindow(SW_SHOWNOACTIVATE);uiDark=dark;
 job=manager.add("https://example.invalid/progress-file","",u8"owned-\u03a9.bin","Main queue",true);job->data["Status"]="Complete";job->data["Size"]=4;job->data["Received"]=4;manager.save();expected=job->target();fs::create_directories(expected.parent_path());if(mode!="missing")atomicText(expected,"done",false);
 frame->showProgress(job);check(frame->progress.size()==1,"Create the actual app-owned progress window");progress=frame->progress.back().get();window=progress->GetSafeHwnd();progress->KillTimer(Form::pulseTimer);{MSG message{};while(PeekMessageW(&message,nullptr,WM_TIMER,WM_TIMER,PM_REMOVE)){}}
 frame->completionShutdownObserver=[&]{++shutdowns;};
 const bool with=mode=="with"||mode.rfind("with-",0)==0;
 ProgressFileTestAccess::probe(*progress,[&](const fs::path& path){worker=worker&&GetCurrentThreadId()!=caller;if(probes.fetch_add(1)==0)probeGate.wait();if(mode=="probe-error"||mode=="modal-error")throw std::runtime_error("Owned file probe failure");return ListedFileTask::inspect(path);});
 ProgressFileTestAccess::launch(*progress,[&](const fs::path& path){worker=worker&&GetCurrentThreadId()!=caller;launched=path;++launches;if(mode=="committed-close"||mode=="committed-exit")launchGate.wait();if(mode=="launch-error"||mode=="error-exit")throw std::runtime_error("Owned file launch failure");});
 ProgressFileTestAccess::chooser(*progress,[&](const fs::path& path){check(GetCurrentThreadId()==caller&&path==expected,"The app chooser stays on the UI owner and receives the current inspected path");++choosers;if(mode=="with-chooser-error")throw std::runtime_error("Owned chooser failure");});
 ProgressFileTestAccess::errors(*progress,[&](const ListedFileResult& result){check(GetCurrentThreadId()==caller&&IsWindow(window),"A physical or Windows error belongs to the live progress UI owner");check(!result.error.empty()||(!result.regular&&result.path==expected),"The error retains the inspected path and failure receipt");++errors;if(mode=="error-exit"){frame->SendMessage(WM_COMMAND,CMD_EXIT);check(IsWindow(root)&&shutdowns==0&&frame->completionPhysicalPending(),"Nested Exit retains an executing file-error callback");}});
 if(mode=="prepare-close"||mode=="prepare-exit"){
  preparation.run=[&]{check(progress->handoffPending()&&frame->completionPhysicalPending(),"Physical handoff preparation is owned before control restoration");if(mode=="prepare-exit")frame->SendMessage(WM_COMMAND,CMD_EXIT);else SendMessageW(window,WM_CLOSE,0,0);check(IsWindow(window)&&IsWindow(root)&&shutdowns==0,"Nested close returns without destroying the file-preparation callback");};check(SetWindowSubclass(ProgressFileTestAccess::primary(*progress),PreparationProbe::observe,453,reinterpret_cast<DWORD_PTR>(&preparation))!=FALSE,"Observe actual control-restoration reentrancy");
 }
 const auto began=GetTickCount64();ProgressFileTestAccess::start(*progress,with);check(GetTickCount64()-began<250,"Open selection returns without physical inspection or a Windows launch wait");
 if(mode=="prepare-close"||mode=="prepare-exit"){
  check(until([&]{return preparation.fired&&(mode=="prepare-exit"?!IsWindow(root):!IsWindow(window));}),"Owned messages finish the deferred close after file preparation unwinds");check(preparation.error.empty()&&probes==0&&launches==0&&choosers==0,"Closing before acceptance suppresses inspection and Windows handoffs");if(mode=="prepare-exit"){frame=nullptr;AfxGetApp()->m_pMainWnd=nullptr;check(shutdowns==1,"Nested preparation Exit performs final shutdown exactly once");}return;
 }
 check(until([&]{return probes==1;}),"Owned work messages start the physical worker without either periodic timer");check(IsWindow(window)&&progress->handoffPending()&&frame->completionPhysicalPending()&&ProgressFileTestAccess::frozen(*progress),"Progress and main shutdown retain the accepted physical work");
 {std::unique_lock lock(manager.mutex,std::try_to_lock);check(lock.owns_lock()&&!manager.fileInfoDecisionPending,"Slow file inspection retains no model lock or foreign decision flag");}
 ProgressFileTestAccess::start(*progress,with);check(probes==1&&launches==0&&choosers==0,"Repeated Open cannot duplicate an active physical request");
 const auto move=[&]{job->data["Folder"]=utf8((manager.root/L"current-\u03a9").wstring());job->data["FileName"]=u8"moved-\u03a9.bin";expected=job->target();fs::create_directories(expected.parent_path());atomicText(expected,"done",false);};
 if(mode=="move"){Lock lock(manager.mutex);move();}
 if(mode=="scan"){Lock lock(manager.mutex);job->data["ScanResult"]={{"Status","Pending"}};}
 if(mode=="removed"){Lock lock(manager.mutex);manager.jobs.erase(std::remove(manager.jobs.begin(),manager.jobs.end(),job),manager.jobs.end());}
 if(mode=="writer-close"){
  auto ready=writerEntered.get_future();writer=std::thread([&]{try{Lock lock(manager.mutex);writerEntered.set_value();writerGate.wait();}catch(...){writerFailure=std::current_exception();}});check(ready.wait_for(std::chrono::seconds(2))==std::future_status::ready,"Hold a real foreign model writer during advisory cancellation");
 }
 if(mode=="decision-close"){manager.fileInfoDecisionPending=true;foreign=true;}
 const bool cancel=mode=="close"||mode=="with-close"||mode=="writer-close"||mode=="decision-close";
 if(cancel){const auto start=GetTickCount64();SendMessageW(window,WM_CLOSE,0,0);check(GetTickCount64()-start<250&&IsWindow(window),"Close returns promptly while retaining the unfinished physical acknowledgement");}
 if(mode=="with-modal-move"||mode=="with-modal-scan"||mode=="modal-error"){
  Form modal("Owned progress file modal",250,80,progress);modal.init=[&]{modal.label("Retain the physical receipt",12,12,230);};bool released=false,retained=false;std::string issue;const auto end=GetTickCount64()+10000;
  modalTick=[&]{try{if(GetTickCount64()>end)throw std::runtime_error("File modal expired");if(!released){released=true;check(!progress->IsWindowEnabled(),"A real modal owns progress presentation");probeGate.open();return;}if(ProgressFileTestAccess::receipt(*progress)){check(errors==0&&choosers==0,"A physical receipt and error stay retained behind the owned modal");if(mode=="with-modal-move"){Lock lock(manager.mutex);move();}if(mode=="with-modal-scan"){Lock lock(manager.mutex);job->data["ScanResult"]={{"Status","Pending"}};}retained=true;modal.close();}}catch(const std::exception& e){issue=e.what();probeGate.open();modal.close();}};
  {ModalTimerScope timer{SetTimer(nullptr,0,10,modalTimer)};check(timer.timer!=0,"Create bounded modal inspection");modal.DoModal();}check(retained&&issue.empty(),"Real modal closure preserves the owned physical receipt");progress->wakeHandoff();
 }else probeGate.open();
 if(mode=="committed-close"||mode=="committed-exit"){
  check(until([&]{return launches==1;}),"Windows accepts the launch before the close request");const auto start=GetTickCount64();if(mode=="committed-exit")frame->SendMessage(WM_COMMAND,CMD_EXIT);else SendMessageW(window,WM_CLOSE,0,0);check(GetTickCount64()-start<250&&IsWindow(window)&&IsWindow(root)&&shutdowns==0,"Close and Exit remain responsive while retaining a committed Windows launch");launchGate.open();
 }
 const bool exiting=mode=="committed-exit"||mode=="error-exit";
 if(exiting){check(until([&]{return !IsWindow(root);}),"Windows acknowledgement drives actual app exit and final background work");frame=nullptr;AfxGetApp()->m_pMainWnd=nullptr;check(shutdowns==1,"Final app shutdown runs exactly once");}
 else{
  check(until([&]{return !progress->handoffPending();}),"The owner drains physical work without periodic polling");if(cancel||mode=="committed-close")check(until([&]{return !IsWindow(window);}),"Deferred progress close completes after acknowledgement");else check(IsWindow(window)&&!ProgressFileTestAccess::frozen(*progress),"The retained progress window restores its controls");check(!frame->completionPhysicalPending(),"Main shutdown has no abandoned physical receipt");
 }
 if(mode=="decision-close"){check(manager.fileInfoDecisionPending,"Cancellation never clears the foreign decision flag");manager.fileInfoDecisionPending=false;foreign=false;}
 if(mode=="writer-close"){check(!writerGate.released,"The advisory owner closes before the foreign model writer releases");writerGate.open();writer.join();check(!writerFailure&&!writerGate.expired,"The foreign writer releases without a fixture failure");}
 const bool obsolete=mode=="scan"||mode=="removed"||mode=="with-modal-scan";const bool probeError=mode=="probe-error"||mode=="modal-error";const bool missing=mode=="missing";const bool launchError=mode=="launch-error"||mode=="error-exit";
 check(errors==((probeError||missing||launchError||mode=="with-chooser-error")?1u:0u),"Only the current owned physical or Windows failure is presented");
 check(launches==((!with&&!obsolete&&!cancel&&!probeError&&!missing)?1u:0u),"Physical policy admits exactly the intended file launch");check(choosers==((with&&!obsolete&&!cancel&&!probeError&&!missing)?1u:0u),"Only an eligible current Open with receipt enters the chooser");if(launches)check(launched==expected,"Windows receives the latest canonical Unicode target");if(mode=="move"||mode=="with-modal-move")check(probes>=2,"A changed target is physically reinspected before handoff");check(worker&&!probeGate.expired&&!launchGate.expired,"Physical inspection and noninteractive launch stay on the owned background worker");
 if(frame){closeOwnedMainWindow(frame);frame=nullptr;AfxGetApp()->m_pMainWnd=nullptr;}
 }};
class ProgressFileApplication:public CWinApp {int result=1;std::string mode,theme;public:BOOL InitInstance()override{
 CWinApp::InitInstance();INITCOMMONCONTROLSEX common{sizeof(common),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&common);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);
 try{if(!args||argc!=4)throw std::runtime_error("Pass fresh output, scenario and theme");mode=utf8(args[2]);theme=utf8(args[3]);const std::vector<std::string> modes={"open","with","missing","probe-error","launch-error","move","scan","removed","writer-close","decision-close","close","with-close","committed-close","committed-exit","error-exit","with-modal-move","with-modal-scan","modal-error","with-chooser-error","prepare-close","prepare-exit"};if(std::find(modes.begin(),modes.end(),mode)==modes.end()||(theme!="light"&&theme!="dark"))throw std::runtime_error("Unknown scenario or theme");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}fs::create_directories(output);Manager manager(output/L"state");auto prefs=manager.state["Settings"];prefs["CloseToTray"]=false;prefs["ConfirmExit"]=false;prefs["ClipboardMonitor"]=false;prefs["ShowTipsOnStartup"]=false;prefs["Sound"]=false;prefs["CategoryFolders"]=false;prefs["ProgressStartMode"]="Normal size";prefs["DownloadFolder"]=utf8((manager.root/L"files").wstring());manager.setSettings(prefs);ToolbarComponentTest::run(manager,mode,theme=="dark");manager.stop();result=0;}catch(const std::exception& e){failure=e.what();}if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"error",failure},{"checks",checks},{"scenario",mode},{"theme",theme},{"realFileLaunched",false},{"realChooserLaunched",false}}.dump(2),false);return FALSE;
 }int ExitInstance()override{AfxOleTerm(FALSE);return result;}};ProgressFileApplication application;
}
