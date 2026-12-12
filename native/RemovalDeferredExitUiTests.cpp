#define UDM_TOOLBAR_COMPONENT_TEST
#include "App.cpp"
namespace udm {
static fs::path output;static Json removalExitChecks=Json::array();static std::string removalExitError;
static void check(bool ok,const char* name){removalExitChecks.push_back({{"passed",ok},{"name",name}});if(!ok)throw std::runtime_error(name);}
struct ReleaseRemovalExit{std::promise<void>& gate;bool done=false;void open(){if(!done){done=true;gate.set_value();}}~ReleaseRemovalExit(){open();}};
class ToolbarComponentTest {
public:
 static void run(MainWindow*& frame,Manager& manager){
  frame->KillTimer(1);auto job=manager.add("https://example.invalid/deferred-exit","","saved.bin","Main queue",true);const auto saved=job->target();atomicText(saved,"saved deferred-exit bytes",false);const auto hash=fileHash(saved);job->data["Status"]="Paused";manager.save();const auto window=frame->GetSafeHwnd();std::promise<void> entered,release;auto ready=entered.get_future();auto gate=release.get_future().share();ReleaseRemovalExit unlock{release};std::atomic_bool held=false;
  frame->removalTask.start(manager,{{{job,false}},false,false},frame->maintenanceSignal->notifier(),[&](const char* stage){if(std::string_view(stage)=="history-selection-capture"&&!held.exchange(true)){entered.set_value();gate.wait();}});const bool arrived=ready.wait_for(std::chrono::seconds(5))==std::future_status::ready;if(!arrived)unlock.open();check(arrived&&frame->removalTask.active(),"Actual main window owns a held removal before deferred Exit");frame->quitting=true;frame->OnClose();check(::IsWindow(window)&&frame->removalClosePending&&frame->removalExplicitExit,"Explicit Exit retains its pending-close flag while removal is live");unlock.open();
  // Neither the pending-close flag nor the decision owner is changed by this
  // fixture. Production wake handlers must consume the result and resume Exit.
  const auto deadline=GetTickCount64()+15000;while(::IsWindow(window)&&GetTickCount64()<deadline){MSG message{};while(PeekMessageW(&message,nullptr,0,0,PM_REMOVE)){if(message.message==WM_QUIT)continue;TranslateMessage(&message);DispatchMessageW(&message);}Sleep(1);}const bool closed=!::IsWindow(window);if(closed)frame=nullptr;check(closed,"Owned wake resumes the actual deferred Exit and destroys the main window with the timer disabled");check(manager.jobs.empty()&&!manager.fileInfoDecisionPending&&manager.pendingModelWork()==0&&fileHash(saved)==hash,"Complete production shutdown joins removal/model work and preserves accepted absence and final bytes");
 }
 static void cleanup(MainWindow*& frame){if(frame){frame->removalClosePending=false;frame->removalExplicitExit=false;frame->removalTask.finish();frame->quitting=false;closeOwnedMainWindow(frame);}}
};
class RemovalExitApplication:public CWinApp {
 int code=1;
public:BOOL InitInstance()override{CWinApp::InitInstance();INITCOMMONCONTROLSEX common{sizeof(common),ICC_WIN95_CLASSES|ICC_DATE_CLASSES|ICC_PROGRESS_CLASS};InitCommonControlsEx(&common);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);
 try{if(!args||argc!=2)throw std::runtime_error("Fresh output required");output=args[1];if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}fs::create_directories(output);Manager manager(output/L"state");auto settings=manager.snapshot().at("Settings");settings["DownloadFolder"]=utf8((output/L"files").wstring());settings["CategoryFolders"]=false;settings["PrefetchFileInfo"]=false;settings["CloseToTray"]=false;settings["ClipboardMonitor"]=false;settings["DropBasket"]=false;settings["ShowTipsOnStartup"]=false;settings["TrayIcon"]="Hidden";settings["Sound"]=false;manager.setSettings(settings);MainWindow* frame=new MainWindow(manager);m_pMainWnd=nullptr;try{ToolbarComponentTest::run(frame,manager);}catch(...){ToolbarComponentTest::cleanup(frame);throw;}manager.stop();code=0;}catch(const std::exception& e){removalExitError=e.what();}if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",code==0},{"checks",removalExitChecks},{"error",removalExitError},{"scope","Actual hidden MainWindow explicit Exit while removal is held, unchanged pending-close flags, production owned-wake dispatch with timer disabled, accepted row absence, full shutdown/join and saved-file hash. No physical screen/input/browser/IDM timing."}}.dump(2),false);return FALSE;}
 int ExitInstance()override{AfxOleTerm(FALSE);return code;}
};RemovalExitApplication removalExitApplication;
}
