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
 Gate probe,launch;std::atomic_uint probes=0,launches=0;std::atomic_bool worker=true;unsigned errors=0,shutdowns=0;auto caller=GetCurrentThreadId();
 MainWindow* frame=new MainWindow(manager);AfxGetApp()->m_pMainWnd=frame;auto window=frame->GetSafeHwnd();
 struct Cleanup{MainWindow*& frame;HWND window;Gate& probe;Gate& launch;Manager& manager;~Cleanup(){probe.open();launch.open();manager.fileInfoDecisionPending=false;if(frame&&IsWindow(window))try{closeOwnedMainWindow(frame);}catch(...){}frame=nullptr;AfxGetApp()->m_pMainWnd=nullptr;}} cleanup{frame,window,probe,launch,manager};
 frame->KillTimer(1);{MSG m{};while(PeekMessageW(&m,window,WM_TIMER,WM_TIMER,PM_REMOVE)){}}frame->modelMaintenance.stop();frame->presentationAcks.stop();frame->ShowWindow(SW_SHOWNOACTIVATE);uiDark=dark;
 auto path=manager.root/L"owned-completed.bin";atomicText(path,"owned fixture bytes",false);
 const bool followingExit=mode=="sequence"||mode=="failure"||mode=="missing"||mode=="stale";
 Json event;
 {Lock lock(manager.mutex);auto& q=manager.state["Queues"][0];setQueueCompletionSteps(q,followingExit?std::vector<std::string>{"Open file","Exit UDM"}:std::vector<std::string>{"Open file"},false);q["FinishFile"]=utf8(path.wstring());q["CompletionCanceled"]=false;q["CompletionCycle"]=guid();manager.state["CompletionWorkEpoch"]=guid();event=queueCompletionEvent(q);event["WorkEpoch"]=str(manager.state,"CompletionWorkEpoch");}
 frame->pendingQueueActions.emplace_back(event);frame->pendingQueueActions.back().confirmed=true;
 frame->queueCompletionFileProbe=[&](const fs::path& target){worker=worker&&GetCurrentThreadId()!=caller;++probes;probe.wait();if(mode=="failure"||mode=="error-exit"||mode=="modal-error")throw std::runtime_error("Owned queue inspection failure");return mode!="missing"&&target==path&&fs::is_regular_file(target);};
 frame->queueCompletionFileLauncher=[&](const fs::path& target){worker=worker&&GetCurrentThreadId()!=caller;if(target!=path)throw std::runtime_error("Wrong queue file launched");++launches;if(mode=="launch-exit")launch.wait();};
 frame->completionShutdownObserver=[&]{++shutdowns;};
 frame->queueCompletionFileErrorPresenter=[&](const ListedFileResult& result){++errors;check(GetCurrentThreadId()==caller&&result.path==path&&!result.error.empty(),"Queue file errors return to the current window owner with the detached path");check(!frame->pollQueueCompletionFile()&&errors==1,"A nested completion drain cannot replay the queue error receipt");if(mode=="error-exit"){frame->SendMessage(WM_COMMAND,CMD_EXIT);check(IsWindow(window)&&frame->queueCompletionFileClosePending,"Exit from queue error acknowledgement waits for its outer drain");}};
 auto begun=GetTickCount64();frame->queueCompletionActions();check(GetTickCount64()-begun<250,"Confirmed queue Open returns without waiting for physical inspection");
 check(until([&]{return probe.entered.load();})&&frame->queueCompletionFileTask.valid(),"The queue owns its outstanding physical file inspection");
 frame->queueCompletionActions();frame->queueCompletionActions();
 check(probes==1&&launches==0&&frame->pendingQueueActions.size()==1&&frame->pendingQueueActions.front().nextStep==1,"Repeated drains preserve the exact action cursor and never replay the accepted Open");
 if(mode=="stale"){Lock lock(manager.mutex);manager.state["Queues"][0]["CompletionCycle"]=guid();}
 if(mode=="decision"){manager.fileInfoDecisionPending=true;probe.open();Sleep(30);check(frame->queueCompletionFileTask.valid()&&!frame->queueCompletionFileTask.ready()&&launches==0&&manager.fileInfoDecisionPending,"A foreign File Info decision delays revalidation without stealing its ownership");manager.fileInfoDecisionPending=false;}
 else if(mode=="modal"||mode=="modal-error"){
  Form dialog("Owned queue file modal",300,90,frame);dialog.init=[&]{dialog.label("Owned modal fence",12,12,270);};bool released=false,observed=false;std::string modalFailure;auto end=GetTickCount64()+10000;
  modalTick=[&]{if(!dialog.GetSafeHwnd())return;try{if(GetTickCount64()>end)throw std::runtime_error("Queue modal deadline");if(!released){check(!frame->IsWindowEnabled()&&frame->completionModalFence.modalActive(),"An actual modal owns presentation while queue file inspection finishes");released=true;probe.open();return;}if(!frame->queueCompletionFileTask.valid()){check(errors==0&&frame->queueCompletionFileResult.has_value()&&frame->pendingQueueActions.size()==1,"The completed queue handoff and continuation remain retained behind the modal");observed=true;dialog.close();}}catch(const std::exception& e){modalFailure=e.what();probe.open();dialog.close();}};
  auto timer=SetTimer(nullptr,0,10,modalTimer);check(timer!=0,"Create bounded modal inspection timer");try{dialog.DoModal();}catch(...){KillTimer(nullptr,timer);modalTick={};throw;}KillTimer(nullptr,timer);modalTick={};check(observed&&modalFailure.empty(),"Modal inspection completes with the main timer removed");
 }else if(mode=="exit"){
  begun=GetTickCount64();frame->SendMessage(WM_COMMAND,CMD_EXIT);check(GetTickCount64()-begun<250&&IsWindow(window)&&frame->queueCompletionFileClosePending&&shutdowns==0,"Explicit Exit retains its accepted queue handoff without blocking the interface");probe.open();
 }else{probe.open();if(mode=="launch-exit"){check(until([&]{return launch.entered.load();}),"Explorer handoff begins only after the owned file inspection and policy read");frame->SendMessage(WM_COMMAND,CMD_EXIT);check(IsWindow(window)&&frame->queueCompletionFileClosePending&&shutdowns==0,"Exit retains a committed Windows file handoff");launch.open();}}
 if(mode=="exit"||mode=="launch-exit"||mode=="error-exit"||mode=="sequence"){
  check(until([&]{return !IsWindow(window);}),"The handoff acknowledgement resumes the queued or explicit Exit and all final background shutdown work");frame=nullptr;AfxGetApp()->m_pMainWnd=nullptr;check(shutdowns==1&&launches==(mode=="error-exit"?0u:1u)&&errors==(mode=="error-exit"?1u:0u),"Shutdown performs the accepted launch and error acknowledgement exactly once");
 }else{
  check(until([&]{return !frame->queueCompletionFileActive&&!frame->queueCompletionFileTask.valid()&&!frame->queueCompletionFileResult&&frame->pendingQueueActions.empty();}),"Owned completion messages consume the action and its cursor without the main timer");
  const bool failed=mode=="failure"||mode=="missing"||mode=="modal-error";
  check(IsWindow(window)&&shutdowns==0&&launches==((failed||mode=="stale")?0u:1u)&&errors==(failed?1u:0u),"Failed or stale Open never executes a following Exit or launches the wrong file");
  frame->pollQueueCompletionFile();check(probes==1,"A repeated wake cannot replay a consumed queue action");
  closeOwnedMainWindow(frame);AfxGetApp()->m_pMainWnd=nullptr;
 }
 check(worker&&!probe.expired&&!launch.expired&&!manager.fileInfoDecisionPending,"Physical inspection and Windows launch run off the event thread and release no foreign decision");
 }
};
class QueueFileApplication:public CWinApp{int result=1;public:BOOL InitInstance()override{CWinApp::InitInstance();INITCOMMONCONTROLSEX controls{sizeof(controls),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&controls);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);try{if(!args||argc!=2)throw std::runtime_error("Pass a fresh output directory");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}fs::create_directories(output);for(bool dark:{false,true})for(const std::string mode:{"success","sequence","failure","missing","stale","decision","modal","modal-error","exit","launch-exit","error-exit"}){Manager manager(output/wide(mode+(dark?"-dark":"-light")));auto settings=manager.state["Settings"];settings["CloseToTray"]=false;settings["ConfirmExit"]=false;settings["ClipboardMonitor"]=false;settings["ShowTipsOnStartup"]=false;settings["Sound"]=false;settings["CategoryFolders"]=false;manager.setSettings(settings);ToolbarComponentTest::run(manager,dark,mode);manager.stop();}result=0;}catch(const std::exception& e){failure=e.what();}if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",failure},{"realFileLaunched",false}}.dump(2),false);return FALSE;}int ExitInstance()override{AfxOleTerm(FALSE);return result;}};QueueFileApplication application;
}
