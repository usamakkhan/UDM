#define UDM_TOOLBAR_COMPONENT_TEST
#include "App.cpp"
#include <condition_variable>
namespace udm {
static Json checks=Json::array();static fs::path output;static std::string failure;
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
template<class F>static bool until(F test){auto end=GetTickCount64()+10000;while(!test()&&GetTickCount64()<end){MSG m{};while(PeekMessageW(&m,nullptr,0,0,PM_REMOVE)){if(m.message==WM_QUIT)continue;TranslateMessage(&m);DispatchMessageW(&m);}Sleep(1);}return test();}
struct Gate {
 std::mutex mutex;std::condition_variable wake;bool released=false;std::atomic_bool entered=false,expired=false;
 void wait(){entered=true;std::unique_lock lock(mutex);expired=!wake.wait_for(lock,std::chrono::seconds(8),[&]{return released;});if(expired)throw std::runtime_error("Folder gate deadline");}
 void open(){{std::lock_guard lock(mutex);released=true;}wake.notify_all();}
};
static std::function<void()> modalTick;
static void CALLBACK modalTimer(HWND,UINT,UINT_PTR,DWORD){if(modalTick)modalTick();}
class ToolbarComponentTest {
public:static void run(Manager& manager,bool dark,const std::string& mode){
 Gate prepare,launch;std::atomic_uint preparations=0,launches=0;std::atomic_bool worker=true;unsigned errors=0,shutdowns=0;auto caller=GetCurrentThreadId();
 MainWindow* frame=new MainWindow(manager);AfxGetApp()->m_pMainWnd=frame;auto window=frame->GetSafeHwnd();
 struct Cleanup{MainWindow*& frame;HWND window;Gate& prepare;Gate& launch;~Cleanup(){prepare.open();launch.open();if(frame&&IsWindow(window))try{closeOwnedMainWindow(frame);}catch(...){}frame=nullptr;AfxGetApp()->m_pMainWnd=nullptr;}} cleanup{frame,window,prepare,launch};
 frame->KillTimer(1);{MSG m{};while(PeekMessageW(&m,window,WM_TIMER,WM_TIMER,PM_REMOVE)){}}frame->modelMaintenance.stop();frame->presentationAcks.stop();frame->ShowWindow(SW_SHOWNOACTIVATE);uiDark=dark;
 auto path=manager.root/L"Toolbar";const bool failing=mode=="retry"||mode=="error-exit"||mode=="modal-error";
 frame->shellFolderCreator=[&](const fs::path& target){worker=worker&&GetCurrentThreadId()!=caller;auto attempt=++preparations;if(attempt==1)prepare.wait();if(failing&&attempt==1)throw std::runtime_error("Owned toolbar preparation failure");fs::create_directories(target);};
 frame->shellFolderLauncher=[&](const fs::path& target){worker=worker&&GetCurrentThreadId()!=caller;if(target!=path||!fs::is_directory(target))throw std::runtime_error("Folder launch before preparation");++launches;if(mode=="launch-exit")launch.wait();};
 frame->completionShutdownObserver=[&]{++shutdowns;};
 frame->shellFolderErrorPresenter=[&](const ShellFolderResult& result){++errors;check(GetCurrentThreadId()==caller&&result.path==path&&result.error=="Owned toolbar preparation failure","Preparation errors return to the current owner on its window thread");check(!frame->pollShellFolders()&&errors==1,"Reentrant maintenance cannot present the same folder receipt twice");if(mode=="error-exit"){frame->SendMessage(WM_COMMAND,CMD_EXIT);check(IsWindow(window)&&frame->shellFolderClosePending,"Exit from error acknowledgement waits for the outer drain");}};
 auto begun=GetTickCount64();frame->SendMessage(WM_COMMAND,CMD_TOOLBAR_FOLDER);check(GetTickCount64()-begun<250,"Toolbar folder command returns without waiting for directory creation");
 check(until([&]{return prepare.entered.load();})&&frame->shellFolderTask.valid(),"Directory preparation remains an owned off-thread operation");
 frame->SendMessage(WM_COMMAND,CMD_TOOLBAR_FOLDER);frame->SendMessage(WM_COMMAND,CMD_TOOLBAR_FOLDER);
 check(preparations==1&&frame->shellFolders.empty()&&launches==0&&!fs::exists(path),"Repeated toolbar clicks coalesce before creation and Explorer launch");
 if(mode=="modal"||mode=="modal-error"){
  Form dialog("Owned toolbar folder modal",300,90,frame);dialog.init=[&]{dialog.label("Owned modal fence",12,12,270);};bool released=false,observed=false;std::string modalFailure;auto end=GetTickCount64()+10000;
  modalTick=[&]{if(!dialog.GetSafeHwnd())return;try{if(GetTickCount64()>end)throw std::runtime_error("Folder modal deadline");if(!released){check(!frame->IsWindowEnabled()&&frame->completionModalFence.modalActive(),"An actual modal owns presentation while folder preparation finishes");released=true;prepare.open();return;}if(!frame->shellFolderTask.valid()){check(errors==0&&frame->shellFolderErrors.size()==(failing?1u:0u),"Owned completion retires behind the modal and retains any error");observed=true;dialog.close();}}catch(const std::exception& e){modalFailure=e.what();prepare.open();dialog.close();}};
  auto timer=SetTimer(nullptr,0,10,modalTimer);check(timer!=0,"Create bounded modal inspection timer");try{dialog.DoModal();}catch(...){KillTimer(nullptr,timer);modalTick={};throw;}KillTimer(nullptr,timer);modalTick={};check(observed&&modalFailure.empty(),"Modal inspection completed without a timer-driven main drain");
 }else if(mode=="exit"){
  begun=GetTickCount64();frame->SendMessage(WM_COMMAND,CMD_EXIT);check(GetTickCount64()-begun<250&&IsWindow(window)&&frame->shellFolderClosePending&&shutdowns==0,"Exit remains responsive and preserves accepted directory preparation");prepare.open();
 }else{prepare.open();if(mode=="launch-exit"){check(until([&]{return launch.entered.load();}),"Explorer handoff begins after actual directory preparation");frame->SendMessage(WM_COMMAND,CMD_EXIT);check(IsWindow(window)&&frame->shellFolderClosePending&&shutdowns==0,"Exit retains the in-flight Explorer handoff");launch.open();}}
 if(mode=="exit"||mode=="launch-exit"||mode=="error-exit"){
  check(until([&]{return !IsWindow(window);}),"Owned completion drives actual shutdown with the main timer removed");frame=nullptr;AfxGetApp()->m_pMainWnd=nullptr;check(shutdowns==1&&launches==(mode=="error-exit"?0u:1u)&&errors==(mode=="error-exit"?1u:0u),"Final shutdown joins each accepted operation and acknowledges its error once");
 }else{
  check(until([&]{return !frame->shellFolderTask.valid()&&frame->shellFolderErrors.empty()&&frame->shellFolders.empty();}),"Owned completion messages drain the folder request without the main timer");
  if(mode=="retry"){check(errors==1&&launches==0&&!fs::exists(path),"Failed preparation never opens Explorer or creates a false success");frame->SendMessage(WM_COMMAND,CMD_TOOLBAR_FOLDER);check(until([&]{return preparations==2&&launches==1&&!frame->shellFolderTask.valid();}),"An explicit retry creates and opens the folder exactly once");}
  check(fs::is_directory(path)==(mode!="modal-error")&&launches==(mode=="modal-error"?0u:1u)&&errors==(failing?1u:0u),"Final folder state matches preparation and launch outcomes");
  closeOwnedMainWindow(frame);AfxGetApp()->m_pMainWnd=nullptr;
 }
 check(worker&&!prepare.expired&&!launch.expired,"All directory and Explorer work ran off the event thread and joined before teardown");
 }
};
class ToolbarFolderApplication:public CWinApp{int result=1;public:BOOL InitInstance()override{CWinApp::InitInstance();INITCOMMONCONTROLSEX controls{sizeof(controls),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&controls);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);try{if(!args||argc!=2)throw std::runtime_error("Pass a fresh output directory");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}fs::create_directories(output);for(bool dark:{false,true})for(const std::string mode:{"success","retry","modal","modal-error","exit","launch-exit","error-exit"}){Manager manager(output/wide(mode+(dark?"-dark":"-light")));auto settings=manager.state["Settings"];settings["CloseToTray"]=false;settings["ConfirmExit"]=false;settings["ClipboardMonitor"]=false;settings["ShowTipsOnStartup"]=false;settings["Sound"]=false;settings["CategoryFolders"]=false;manager.setSettings(settings);ToolbarComponentTest::run(manager,dark,mode);manager.stop();}result=0;}catch(const std::exception& e){failure=e.what();}if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",failure},{"realExplorerLaunched",false}}.dump(2),false);return FALSE;}int ExitInstance()override{AfxOleTerm(FALSE);return result;}};ToolbarFolderApplication application;
}
