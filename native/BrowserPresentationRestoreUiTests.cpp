#define UDM_TOOLBAR_COMPONENT_TEST
#include "App.cpp"
namespace udm {
static Json checks=Json::array();static fs::path output;static std::string failure;
static void check(bool value,const char* name){checks.push_back({{"name",name},{"passed",value}});if(!value)throw std::runtime_error(name);}
template<class F>static bool until(F test){const auto end=GetTickCount64()+8000;while(!test()&&GetTickCount64()<end){MSG message{};while(PeekMessageW(&message,nullptr,0,0,PM_REMOVE)){if(message.message==WM_QUIT)continue;TranslateMessage(&message);DispatchMessageW(&message);}Sleep(1);}return test();}
class ToolbarComponentTest {
public:static void run(Manager& manager,const std::string& mode){
 // Each case owns a different main frame. A previous frame's completed Exit
 // can leave WM_QUIT queued after the bounded close loop has already returned.
 MSG retiredQuit{};while(PeekMessageW(&retiredQuit,nullptr,WM_QUIT,WM_QUIT,PM_REMOVE)){}
 MainWindow* frame=new MainWindow(manager);AfxGetApp()->m_pMainWnd=frame;const auto hwnd=frame->GetSafeHwnd();
 struct Cleanup{MainWindow*& frame;~Cleanup(){if(frame)try{closeOwnedMainWindow(frame);}catch(...){}AfxGetApp()->m_pMainWnd=nullptr;}}cleanup{frame};
 frame->KillTimer(1);frame->modelMaintenance.stop();frame->ShowWindow(SW_SHOWNOACTIVATE);
 auto job=manager.add("https://example.invalid/restore.bin","","restore.bin","Main queue",true);job->data["Status"]="Complete";const auto token=guid();Json offer={{"id",job->id()},{"kind",mode=="refresh"?"refresh":"existing"},{"tokens",Json::array({token})}};
 manager.state["BrowserCaptures"]={{token,{{"protocol",2},{"status","accepted"},{"created",epoch()},{"id",job->id()},{"presentation",{{"id",job->id()},{"kind",str(offer,"kind")}}}}}};
 if(mode=="obsolete"){frame->browserRestoreDismissed.push_back(offer);offer["tokens"].push_back("not-offered");}
 if(mode=="finish-hold"||mode=="finish-exit")manager.rememberAutomaticCapture(job,token,"https://example.invalid/restore.bin");
 unsigned shown=0,errors=0;std::atomic_uint reads=0;std::atomic_bool waiting=false,offThread=true;const auto caller=GetCurrentThreadId();
 std::promise<void> modalRelease;auto modalGate=modalRelease.get_future().share();
 std::future<void> finishHold;bool finishObserved=false;
 struct ReleaseModal{std::promise<void>& release;~ReleaseModal(){try{release.set_value();}catch(...){}}}releaseModal{modalRelease};
 frame->browserRestoreObserver=[&](const char* phase){offThread=offThread&&GetCurrentThreadId()!=caller;if(std::string(phase)=="waiting-model"){waiting=true;if(mode=="modal"&&modalGate.wait_for(std::chrono::seconds(8))!=std::future_status::ready)throw std::runtime_error("Modal gate expired");}if(std::string(phase)=="before-restore"&&++reads==1&&mode=="retry")throw std::runtime_error("Owned restore failure");};
 frame->browserRestorePresenter=[&](const Json& exact,JobPtr selected){++shown;check(GetCurrentThreadId()==caller&&exact==offer&&selected==job,"Presentation returns to its owner with exact identity and tokens");frame->queueBrowserRestore(offer,{});frame->pollBrowserRestores();check(frame->browserRestoreRequests.empty()&&shown==1,"Nested presentation cannot duplicate the active route");if(mode=="finish-hold"||mode=="finish-exit"){auto entered=std::make_shared<std::promise<void>>();auto ready=entered->get_future();finishHold=std::async(std::launch::async,[&,entered]{Lock lock(manager.mutex);entered->set_value();Sleep(350);});ready.wait();if(mode=="finish-exit"){const auto closing=GetTickCount64();frame->SendMessage(WM_COMMAND,CMD_EXIT);check(GetTickCount64()-closing<250&&IsWindow(hwnd)&&frame->browserRestoreClosePending,"Exit from presentation defers until owned capture accounting drains");}}};
 frame->browserRestoreErrorPresenter=[&](const std::string& message){++errors;check(message=="Owned restore failure"&&shown==0,"Owned errors are surfaced before presentation");return true;};
 struct FinishOwned{MainWindow*& frame;std::promise<void>& release;~FinishOwned(){try{release.set_value();}catch(...){}if(frame)frame->browserRestoreTask.finish();}}finishOwned{frame,modalRelease};
 {
  Lock lock(manager.mutex);const auto began=GetTickCount64();frame->queueBrowserRestore(offer,{});frame->queueBrowserRestore(offer,{});frame->pollBrowserRestores();check(GetTickCount64()-began<250&&frame->browserRestoreRequests.empty(),"Repeated UI requests coalesce without waiting for the held model");
  const auto end=GetTickCount64()+2000;while(!waiting&&GetTickCount64()<end)Sleep(1);check(waiting&&shown==0,"Real catalog contention leaves the owner available");
  frame->SendMessage(WM_NULL);check(IsWindow(hwnd)&&frame->browserRestoreTask.valid(),"The main window handles input while validation waits");
  if(mode=="exit"){
   const auto closing=GetTickCount64();frame->SendMessage(WM_COMMAND,CMD_EXIT);
   check(GetTickCount64()-closing<250&&(!IsWindow(hwnd)||frame->quitting),"Actual Exit is accepted without waiting for the model, including other owned close stages");
  }
 }
 if(mode=="exit"){
  check(until([&]{return !IsWindow(hwnd);}),"Completion notification finishes actual Exit without the refresh timer");frame=nullptr;
  check(shown==0&&errors==0&&manager.jobs.size()==1&&!fs::exists(job->target()),"Exit before restoration shows no dialog and leaves the original download intact");return;
 }
 if(mode=="modal"){
  Form modal("UDM owned restore modal",300,80,frame);bool deferred=false;const auto deadline=GetTickCount64()+8000;modal.init=[&]{check(!frame->IsWindowEnabled()&&frame->completionModalFence.modalActive(),"The actual modal owns presentation before releasing validation");modalRelease.set_value();modal.SetTimer(Form::pulseTimer,10,nullptr);};modal.pulse=[&]{if(frame->browserRestoreTask.ready()){frame->pollBrowserRestores();deferred=shown==0&&frame->browserRestoreTask.valid();modal.close();}else if(GetTickCount64()>deadline)modal.close();};modal.DoModal();check(deferred,"A ready result survives a real modal without stealing presentation");
 }
 if(mode=="finish-exit"){
  check(until([&]{if(IsWindow(hwnd))frame->pollBrowserRestores();return !IsWindow(hwnd);}),"Owned capture accounting drives actual Exit after the catalog writer finishes");frame=nullptr;finishHold.get();check(shown==1&&errors==0&&manager.jobs.size()==1&&!fs::exists(job->target()),"Exit after presentation preserves the original job and joins background work");return;
 }
 check(until([&]{frame->pollBrowserRestores();if(mode=="finish-hold"&&!finishObserved&&frame->browserCaptureFinishTask.valid()&&!frame->browserCaptureFinishTask.ready()){const auto began=GetTickCount64();frame->SendMessage(WM_NULL);finishObserved=GetTickCount64()-began<250;}return !frame->browserRestoreTask.valid()&&!frame->browserFinishRequest&&!frame->browserCaptureFinishTask.valid()&&frame->browserRestoreRequests.empty();}),"Completion drains without the main refresh timer");
 if(mode=="finish-hold"){finishHold.get();check(finishObserved,"The window handles input while automatic capture accounting waits behind a real writer");}
 check(offThread&&shown==(mode=="obsolete"?0u:1u)&&errors==(mode=="retry"?1u:0u),"Each current route is shown once off-thread; obsolete tokens remain unseen");
 if(mode=="modal")check(reads==1,"A modal does not replay an already accepted route command");
 check(until([&]{std::unique_lock lock(manager.mutex,std::try_to_lock);return lock.owns_lock()&&manager.state["BrowserCaptures"].contains(token)&&manager.state["BrowserCaptures"][token].contains("presentation")== (mode=="obsolete");}),"Only successfully presented exact tokens are acknowledged after capture accounting");check(manager.jobs.size()==1&&!fs::exists(job->target()),"Route preparation creates no duplicate job or transfer body");
 closeOwnedMainWindow(frame);check(!IsWindow(hwnd),"Normal Exit joins owned restore work");
 }
};
class RestoreUiApplication:public CWinApp {int result=1;public:BOOL InitInstance()override{CWinApp::InitInstance();INITCOMMONCONTROLSEX common{sizeof(common),ICC_WIN95_CLASSES};InitCommonControlsEx(&common);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);try{if(!args||argc!=2)throw std::runtime_error("Fresh output required");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}fs::create_directories(output);for(const std::string mode:{"existing","refresh","modal","retry","obsolete","exit","finish-hold","finish-exit"}){Manager manager(output/wide(mode));auto settings=manager.state["Settings"];settings["CloseToTray"]=false;settings["ConfirmExit"]=false;settings["ClipboardMonitor"]=false;settings["PrefetchFileInfo"]=false;settings["ShowTipsOnStartup"]=false;settings["CategoryFolders"]=false;settings["DownloadFolder"]=utf8((output/wide(mode)/L"files").wstring());manager.setSettings(settings);ToolbarComponentTest::run(manager,mode);manager.stop();}result=0;}catch(const std::exception& e){failure=e.what();}if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",failure},{"externalAppsControlled",false}}.dump(2),false);return FALSE;}int ExitInstance()override{AfxOleTerm(FALSE);return result;}};RestoreUiApplication application;
}
