#define UDM_TOOLBAR_COMPONENT_TEST
#include "App.cpp"
namespace udm {
static Json checks=Json::array();static fs::path output;static std::string failure;
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
static void pump(){MSG m{};unsigned n=64;while(n--&&PeekMessageW(&m,nullptr,0,0,PM_REMOVE)){if(m.message!=WM_QUIT){TranslateMessage(&m);DispatchMessageW(&m);}}}
template<class F>static bool until(F fn){auto end=GetTickCount64()+10000;while(!fn()&&GetTickCount64()<end){pump();Sleep(1);}return fn();}
struct Gate {std::promise<void> signal;std::shared_future<void> ready=signal.get_future().share();std::atomic_bool released=false,expired=false;
 void open(){if(!released.exchange(true))signal.set_value();}void wait(){if(ready.wait_for(std::chrono::seconds(10))!=std::future_status::ready){expired=true;throw std::runtime_error("Owned folder gate expired");}}~Gate(){open();}};
struct ProgressFolderTestAccess {
 static void launch(Progress& p,ShellFolderTask::Launcher fn){p.folderLauncher=std::move(fn);}
 static void errors(Progress& p,std::function<void(const ShellFolderResult&)> fn){p.folderErrorPresenter=std::move(fn);}
 static void start(Progress& p){p.startMenuCommand(ProgressMenuAction::OpenFolder);}
 static bool receipt(Progress& p){return p.folderResult.has_value();}
 static bool frozen(Progress& p){return p.commandControlsFrozen;}
 static HWND primary(Progress& p){return p.pauseButton->GetSafeHwnd();}
};
struct PreparationProbe {bool fired=false;std::string error;std::function<void()> run;static LRESULT CALLBACK observe(HWND w,UINT msg,WPARAM wp,LPARAM lp,UINT_PTR id,DWORD_PTR data){auto& p=*reinterpret_cast<PreparationProbe*>(data);if(!p.fired&&msg==WM_ENABLE&&wp){p.fired=true;try{p.run();}catch(const std::exception& e){p.error=e.what();}}if(msg==WM_NCDESTROY)RemoveWindowSubclass(w,observe,id);return DefSubclassProc(w,msg,wp,lp);}};
static std::function<void()> modalTick;
static void CALLBACK modalTimer(HWND,UINT,UINT_PTR,DWORD){if(modalTick)modalTick();}
struct ModalTimerScope {UINT_PTR timer;~ModalTimerScope(){if(timer)KillTimer(nullptr,timer);modalTick={};}};
class ToolbarComponentTest {public:static void run(Manager& manager,const std::string& mode,bool dark){
 PreparationProbe preparationProbe;Gate gate;std::atomic_uint launches=0;std::atomic_bool worker=true,rightPath=true;unsigned errors=0,shutdowns=0;const auto caller=GetCurrentThreadId();
 MainWindow* frame=new MainWindow(manager);AfxGetApp()->m_pMainWnd=frame;const auto root=frame->GetSafeHwnd();
 struct Cleanup {Gate& gate;MainWindow*& frame;HWND root;~Cleanup(){gate.open();if(frame&&IsWindow(root))try{closeOwnedMainWindow(frame);}catch(...){}frame=nullptr;AfxGetApp()->m_pMainWnd=nullptr;}}cleanup{gate,frame,root};
 frame->KillTimer(1);frame->modelMaintenance.stop();frame->presentationAcks.stop();frame->ShowWindow(SW_SHOWNOACTIVATE);uiDark=dark;
 auto job=manager.add("https://example.invalid/progress-folder","",u8"owned-\u03a9.bin","Main queue",true);job->data["Status"]="Complete";job->data["Size"]=4;job->data["Received"]=4;manager.save();const auto expected=job->target().parent_path();
 frame->showProgress(job);check(frame->progress.size()==1,"Create the actual app-owned progress window");auto& progress=*frame->progress.back();const auto window=progress.GetSafeHwnd();progress.KillTimer(Form::pulseTimer);
 {MSG m{};while(PeekMessageW(&m,nullptr,WM_TIMER,WM_TIMER,PM_REMOVE)){}}
 frame->completionShutdownObserver=[&]{++shutdowns;};
 ProgressFolderTestAccess::launch(progress,[&,expected](const fs::path& path){worker=worker&&GetCurrentThreadId()!=caller;rightPath=path==expected;++launches;gate.wait();if(mode=="failure"||mode=="modal-failure"||mode=="error-exit")throw std::runtime_error("Owned progress folder failure");});
 ProgressFolderTestAccess::errors(progress,[&,window](const ShellFolderResult& result){check(GetCurrentThreadId()==caller&&IsWindow(window)&&result.error=="Owned progress folder failure","A Windows handoff failure is presented once on its live UI owner");++errors;if(mode=="error-exit"){frame->SendMessage(WM_COMMAND,CMD_EXIT);check(IsWindow(root)&&shutdowns==0&&frame->completionPhysicalPending(),"Nested Exit cannot destroy an executing folder-error callback");}});
 if(mode=="prepare-close"||mode=="prepare-exit"){
  preparationProbe.run=[&,window]{check(progress.handoffPending()&&frame->completionPhysicalPending(),"Folder preparation is owned before synchronous control-restoration messages");if(mode=="prepare-exit")frame->SendMessage(WM_COMMAND,CMD_EXIT);else SendMessageW(window,WM_CLOSE,0,0);check(IsWindow(window)&&IsWindow(root)&&shutdowns==0,"Nested close cannot destroy an executing folder-preparation callback");};
  check(SetWindowSubclass(ProgressFolderTestAccess::primary(progress),PreparationProbe::observe,452,reinterpret_cast<DWORD_PTR>(&preparationProbe))!=FALSE,"Observe actual control-restoration reentrancy");
 }
 const auto began=GetTickCount64();ProgressFolderTestAccess::start(progress);check(GetTickCount64()-began<250,"Folder selection returns without waiting for Explorer");
 if(mode=="prepare-close"||mode=="prepare-exit"){
  check(until([&]{return preparationProbe.fired&&(mode=="prepare-exit"?!IsWindow(root):!IsWindow(window));}),"Owned messages finish the deferred close after preparation unwinds");check(preparationProbe.error.empty()&&launches==0,"A close before acceptance suppresses the Windows handoff");if(mode=="prepare-exit"){frame=nullptr;AfxGetApp()->m_pMainWnd=nullptr;check(shutdowns==1,"Nested preparation Exit performs final shutdown once");}return;
 }
 check(until([&]{return launches==1;}),"Owned work messages start the folder handoff without either periodic timer");
 check(IsWindow(window)&&progress.handoffPending()&&frame->completionPhysicalPending()&&ProgressFolderTestAccess::frozen(progress),"Progress and main shutdown both retain the accepted Windows handoff");
 {std::unique_lock lock(manager.mutex,std::try_to_lock);check(lock.owns_lock()&&!manager.fileInfoDecisionPending,"Slow Explorer work retains no model lock or foreign decision flag");}
 ProgressFolderTestAccess::start(progress);check(launches==1,"A repeated folder selection cannot duplicate an active handoff");
 if(mode=="close"){SendMessageW(window,WM_CLOSE,0,0);check(IsWindow(window),"Progress close defers destruction while Windows owns the handoff");}
 if(mode=="completion-close"){progress.requestCompletionClose();check(IsWindow(window),"Automatic completion close retains accepted folder work");}
 if(mode=="exit"){const auto start=GetTickCount64();frame->SendMessage(WM_COMMAND,CMD_EXIT);check(GetTickCount64()-start<250&&IsWindow(root)&&IsWindow(window)&&shutdowns==0,"Main Exit returns promptly and waits for actual background acknowledgement");}
 if(mode=="modal"||mode=="modal-failure"){
  Form modal("Owned progress folder modal",240,80,&progress);modal.init=[&]{modal.label("Retain the folder receipt",12,12,220);};bool released=false,retained=false;std::string issue;const auto end=GetTickCount64()+10000;
  modalTick=[&]{try{if(GetTickCount64()>end)throw std::runtime_error("Folder modal expired");if(!released){released=true;check(!progress.IsWindowEnabled(),"A real modal owns the progress window");gate.open();return;}if(ProgressFolderTestAccess::receipt(progress)){check(errors==0&&progress.handoffPending(),"The completed receipt and error stay retained behind the modal");retained=true;modal.close();}}catch(const std::exception& e){issue=e.what();gate.open();modal.close();}};
  {ModalTimerScope timer{SetTimer(nullptr,0,10,modalTimer)};check(timer.timer!=0,"Create the bounded modal inspector");modal.DoModal();}check(retained&&issue.empty(),"Real modal closure preserves the owned receipt");progress.wakeHandoff();
 }else gate.open();
 const bool exiting=mode=="exit"||mode=="error-exit";
 if(exiting){check(until([&]{return !IsWindow(root);}),"Acknowledgement drives actual app exit and its final background work");frame=nullptr;AfxGetApp()->m_pMainWnd=nullptr;check(shutdowns==1,"Final shutdown runs exactly once");}
 else{check(until([&]{return !progress.handoffPending();}),"The owner drains the Windows receipt without periodic polling");check(!frame->completionPhysicalPending(),"The main owner has no abandoned handoff after acknowledgement");if(mode=="close"||mode=="completion-close")check(until([&]{return !IsWindow(window);}),"Deferred progress close completes after acknowledgement");else check(IsWindow(window)&&!ProgressFolderTestAccess::frozen(progress),"The progress window restores its controls after the handoff");}
 check(launches==1&&worker&&rightPath&&!gate.expired,"Exactly one background handoff completes without a gate timeout");check(errors==((mode=="failure"||mode=="modal-failure"||mode=="error-exit")?1u:0u),"Only the owned failing handoff produces an error");
 if(frame){closeOwnedMainWindow(frame);frame=nullptr;AfxGetApp()->m_pMainWnd=nullptr;}
 }};
class ProgressFolderApplication:public CWinApp {int result=1;std::string mode,theme;public:BOOL InitInstance()override{
 CWinApp::InitInstance();INITCOMMONCONTROLSEX common{sizeof(common),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&common);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);
 try{if(!args||argc!=4)throw std::runtime_error("Pass fresh output, scenario and theme");mode=utf8(args[2]);theme=utf8(args[3]);const std::vector<std::string> modes={"success","failure","close","completion-close","exit","modal","modal-failure","error-exit","prepare-close","prepare-exit"};if(std::find(modes.begin(),modes.end(),mode)==modes.end()||(theme!="light"&&theme!="dark"))throw std::runtime_error("Unknown scenario or theme");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}fs::create_directories(output);Manager manager(output/L"state");auto prefs=manager.state["Settings"];prefs["CloseToTray"]=false;prefs["ConfirmExit"]=false;prefs["ClipboardMonitor"]=false;prefs["ShowTipsOnStartup"]=false;prefs["Sound"]=false;prefs["CategoryFolders"]=false;prefs["ProgressStartMode"]="Normal size";prefs["DownloadFolder"]=utf8((manager.root/L"files").wstring());manager.setSettings(prefs);ToolbarComponentTest::run(manager,mode,theme=="dark");manager.stop();result=0;}catch(const std::exception& e){failure=e.what();}if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"error",failure},{"checks",checks},{"scenario",mode},{"theme",theme},{"realExplorerLaunched",false}}.dump(2),false);return FALSE;
 }int ExitInstance()override{AfxOleTerm(FALSE);return result;}};ProgressFolderApplication application;
}
