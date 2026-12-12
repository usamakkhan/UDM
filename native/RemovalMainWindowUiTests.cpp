#define UDM_TOOLBAR_COMPONENT_TEST
#include "App.cpp"
namespace udm {
static fs::path output;static Json removalMainChecks=Json::array();static std::string removalMainError;static bool prototype=false;
static void check(bool ok,const char* name){removalMainChecks.push_back({{"passed",ok},{"name",name}});if(!ok)throw std::runtime_error(name);}
struct ReleaseRemoval{std::promise<void>& gate;bool done=false;void open(){if(!done){done=true;gate.set_value();}}~ReleaseRemoval(){open();}};
class ToolbarComponentTest {
public:
 static void run(MainWindow& frame,Manager& manager,bool timer){
  frame.KillTimer(1);auto job=manager.add("https://example.invalid/removal","","saved.bin","Main queue",true);const auto saved=job->target();atomicText(saved,"saved main-window bytes",false);const auto hash=fileHash(saved);job->data["Status"]="Paused";manager.save();const HWND window=frame.GetSafeHwnd();std::promise<void> entered,release;auto ready=entered.get_future();auto gate=release.get_future().share();ReleaseRemoval unlock{release};std::atomic_bool held=false;
  frame.removalTask.start(manager,{{{job,false}},false,false},frame.maintenanceSignal->notifier(),[&](const char* stage){if(std::string_view(stage)=="history-selection-capture"&&!held.exchange(true)){entered.set_value();gate.wait();}});const bool arrived=ready.wait_for(std::chrono::seconds(5))==std::future_status::ready;if(!arrived)unlock.open();check(arrived&&frame.removalTask.active(),"Real hidden MainWindow owns a held asynchronous removal");
  frame.quitting=true;frame.OnClose();check(::IsWindow(window)&&frame.removalClosePending&&frame.removalExplicitExit&&manager.fileInfoDecisionPending,"Actual explicit Exit defers destruction while its removal command is live");
  unlock.open();const auto deadline=GetTickCount64()+10000;while(!frame.removalTask.ready()&&GetTickCount64()<deadline)Sleep(1);check(frame.removalTask.ready(),"Owned command completes without requiring control input or owner-thread execution");
  // Keep this window alive for assertions after the handler. The actual Exit
  // deferral above is tested; final normal teardown uses the production path.
  frame.removalClosePending=false;frame.removalExplicitExit=false;
  bool dispatched=false;if(timer){frame.SendMessage(WM_TIMER,1,0);dispatched=true;}else{frame.maintenanceSignal->notifier()();MSG message{};while(PeekMessageW(&message,window,UiTaskSignal::message,UiTaskSignal::message,PM_REMOVE)){if(!frame.maintenanceSignal->matches(message.wParam))continue;frame.SendMessage(message.message,message.wParam,message.lParam);dispatched=true;break;}}
  check(dispatched,"Real MainWindow receives the command wake or timer fallback");const bool blocked=frame.removalTask.active()&&manager.fileInfoDecisionPending;check(prototype?blocked:(!frame.removalTask.active()&&!manager.fileInfoDecisionPending),prototype?"Pre-review MainWindow ignores the ready removal wake after entering quitting":"Current MainWindow consumes ready removal before quitting/other poll gates");if(prototype)frame.removalTask.finish();
  check(::IsWindow(window)&&manager.jobs.empty()&&fileHash(saved)==hash,"Handler preserves the accepted removal and saved-file bytes while the inspection owner stays alive");frame.quitting=false;
 }
 static void cleanup(MainWindow*& frame){if(frame){frame->removalClosePending=false;frame->removalExplicitExit=false;frame->removalTask.finish();frame->quitting=false;closeOwnedMainWindow(frame);}}
};
class RemovalWindowApplication:public CWinApp {
 int code=1;
public:BOOL InitInstance()override{CWinApp::InitInstance();INITCOMMONCONTROLSEX common{sizeof(common),ICC_WIN95_CLASSES|ICC_DATE_CLASSES|ICC_PROGRESS_CLASS};InitCommonControlsEx(&common);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);
 try{prototype=argc==3&&std::wstring(args[1])==L"--prototype";if(!args||argc!=(prototype?3:2))throw std::runtime_error("Fresh output required");output=args[prototype?2:1];if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}fs::create_directories(output);
  const int cases=prototype?1:2;for(int index=0;index<cases;++index){const auto root=output/(index?L"timer":L"signal");Manager manager(root/L"state");auto settings=manager.snapshot().at("Settings");settings["DownloadFolder"]=utf8((root/L"files").wstring());settings["CategoryFolders"]=false;settings["PrefetchFileInfo"]=false;settings["CloseToTray"]=false;settings["ClipboardMonitor"]=false;settings["DropBasket"]=false;settings["ShowTipsOnStartup"]=false;settings["TrayIcon"]="Hidden";settings["Sound"]=false;manager.setSettings(settings);MainWindow* frame=new MainWindow(manager);m_pMainWnd=frame;const auto window=frame->GetSafeHwnd();try{ToolbarComponentTest::run(*frame,manager,index!=0);}catch(...){m_pMainWnd=nullptr;ToolbarComponentTest::cleanup(frame);throw;}m_pMainWnd=nullptr;ToolbarComponentTest::cleanup(frame);check(!::IsWindow(window),"Production main-window teardown joins the command and completes without a visible dialog");manager.stop();}
  code=0;
 }catch(const std::exception& e){removalMainError=e.what();}if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",code==0},{"checks",removalMainChecks},{"error",removalMainError},{"prototype",prototype},{"scope","Actual hidden MainWindow OnClose, matching maintenance wake and real WM_TIMER handler, window-owned removal lifetime and production teardown. No physical screen rendering, user input, confirmation/recycle UI, browser or IDM timing measurement."}}.dump(2),false);return FALSE;}
 int ExitInstance()override{AfxOleTerm(FALSE);return code;}
};RemovalWindowApplication removalWindowApplication;
}
