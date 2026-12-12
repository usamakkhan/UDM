#define UDM_TOOLBAR_COMPONENT_TEST
#include "App.cpp"
#include <condition_variable>
namespace udm {
static Json checks=Json::array();static fs::path output;static std::string linkFailure;
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
template<class F>static bool until(F test){const auto end=GetTickCount64()+10000;while(!test()&&GetTickCount64()<end){MSG message{};while(PeekMessageW(&message,nullptr,0,0,PM_REMOVE)){if(message.message==WM_QUIT)continue;TranslateMessage(&message);DispatchMessageW(&message);}Sleep(1);}return test();}
struct State {
 std::mutex mutex;std::condition_variable wake;bool released=false;std::atomic_bool entered=false,expired=false;std::atomic_uint calls=0;std::vector<std::string> addresses;std::vector<DWORD> threads;
 void launch(const std::string& address,bool fail){unsigned attempt;{std::lock_guard lock(mutex);addresses.push_back(address);threads.push_back(GetCurrentThreadId());attempt=++calls;}if(attempt==1){entered=true;std::unique_lock lock(mutex);expired=!wake.wait_for(lock,std::chrono::seconds(8),[&]{return released;});if(expired)throw std::runtime_error("Owned main link deadline");}if(fail&&attempt==1)throw std::runtime_error("Owned main product failure");}
 void open(){{std::lock_guard lock(mutex);released=true;}wake.notify_all();}
 std::vector<std::string> values(){std::lock_guard lock(mutex);return addresses;}
 ~State(){open();}
};
struct CatalogHold {
 std::promise<void> release;std::thread worker;std::atomic_bool held=false;bool opened=false;
 explicit CatalogHold(Manager& manager){auto gate=release.get_future().share();worker=std::thread([&,gate]{Lock lock(manager.mutex);held=true;gate.wait();});const auto end=GetTickCount64()+3000;while(!held&&GetTickCount64()<end)Sleep(1);if(!held){open();throw std::runtime_error("Owned writer deadline");}}
 void open(){if(!opened){opened=true;release.set_value();}if(worker.joinable())worker.join();}~CatalogHold(){open();}
};
static std::function<void()> modalTick;
static void CALLBACK modalTimer(HWND,UINT,UINT_PTR,DWORD){if(modalTick)modalTick();}
class ToolbarComponentTest {
 static void modal(MainWindow& frame,State& state,unsigned& errors,bool failed){
  Form dialog("Owned product-link modal",300,90,&frame);dialog.init=[&]{dialog.label("Owned modal fence",12,12,270);};bool opened=false,observed=false;std::string failure;const auto end=GetTickCount64()+10000;
  modalTick=[&]{if(!dialog.GetSafeHwnd())return;try{if(GetTickCount64()>end||state.expired)throw std::runtime_error("Owned product modal deadline");if(!opened){check(!frame.IsWindowEnabled()&&frame.completionModalFence.modalActive(),"The actual modal scope disables product-link presentation ownership");opened=true;state.open();return;}if(!frame.productLinkTask.valid()){
   check(state.calls==1&&errors==0&&frame.productLinks.size()==1,"The owned worker can settle behind a modal without launching its follower or presenting an error");
   check(frame.productLinkErrors.size()==(failed?1u:0u),"A late product error is retained until modal ownership releases");observed=true;dialog.close();}}
   catch(const std::exception& e){failure=e.what();state.open();dialog.close();}};
  auto timer=SetTimer(nullptr,0,10,modalTimer);check(timer!=0,"Create owned modal inspection timer");try{dialog.DoModal();}catch(...){KillTimer(nullptr,timer);modalTick={};state.open();throw;}KillTimer(nullptr,timer);modalTick={};check(observed&&failure.empty()&&!state.expired,"The modal closes with its late product result retained exactly once");
 }
public:static void run(Manager& manager,bool dark,const std::string& mode){
 State state;unsigned errors=0,shutdowns=0;MainWindow* frame=new MainWindow(manager);AfxGetApp()->m_pMainWnd=frame;const auto window=frame->GetSafeHwnd();
 struct Cleanup {MainWindow*& frame;HWND window;State& state;~Cleanup(){state.open();if(frame&&IsWindow(window))try{closeOwnedMainWindow(frame);}catch(...){}frame=nullptr;AfxGetApp()->m_pMainWnd=nullptr;productLinkTestLauncher={};}} cleanup{frame,window,state};
 frame->KillTimer(1);{MSG pending{};while(PeekMessageW(&pending,window,WM_TIMER,WM_TIMER,PM_REMOVE)){}}frame->modelMaintenance.stop();frame->presentationAcks.stop();frame->ShowWindow(SW_SHOWNOACTIVATE);uiDark=dark;
 const auto caller=GetCurrentThreadId();const bool fail=mode=="error"||mode=="reentrant-exit";
 productLinkTestLauncher=[&](const std::string& address){state.launch(address,fail);};
 frame->completionShutdownObserver=[&]{++shutdowns;};
 frame->productLinkErrorPresenter=[&](const ProductLinkResult& result){
  ++errors;check(GetCurrentThreadId()==caller&&result.address==productHome&&result.error=="Owned main product failure","The current main owner presents its canonical late error on the window thread");
  check(!frame->pollProductLinks()&&errors==1,"A nested maintenance drain cannot present the same product error twice");
  if(mode=="reentrant-exit"){frame->SendMessage(WM_COMMAND,CMD_EXIT);check(IsWindow(window)&&frame->productLinkClosePending,"An Exit requested from error acknowledgement waits for the outer drain to retire");}
 };
 if(mode=="queue"){
  auto complete=manager.add("https://example.invalid/owned-cli","","owned-cli.bin","Main queue",true);complete->data["Status"]="Complete";complete->data["Size"]=4;complete->data["Received"]=4;manager.save();
  {
   CatalogHold writer(manager);const auto begun=GetTickCount64();frame->SendMessage(WM_COMMAND,CMD_HOME);
   check(GetTickCount64()-begun<250&&writer.held&&frame->productLinkTask.valid(),"Home returns during a real catalog hold without waiting for download selection or settings");
   check(until([&]{return state.entered.load();})&&writer.held,"The browser handoff starts independently of a held download catalog");
   frame->SendMessage(WM_COMMAND,CMD_SUPPORT);frame->SendMessage(WM_COMMAND,CMD_SUPPORT);frame->SendMessage(WM_COMMAND,CMD_TOOLBAR_DISCOVER);frame->SendMessage(WM_COMMAND,CMD_HOME);
   check(writer.held&&frame->productLinks==std::deque<std::string>{productSupport,toolbarGallery},"Distinct pending main links retain FIFO order while repeated active or waiting links collapse");
   frame->quitAfterDownload=complete;check(!frame->postCliCompletionExit(),"CLI completion cannot exit while a product handoff or distinct follower remains owned");frame->quitAfterDownload.reset();writer.open();
  }
  state.open();check(until([&]{return state.calls==3&&!frame->productLinkTask.valid()&&frame->productLinks.empty();}),"Owned completion messages drain all distinct main links with the main timer removed");
  check(state.values()==std::vector<std::string>{productHome,productSupport,toolbarGallery}&&errors==0,"Home, Support and toolbar discovery launch once in their accepted order");
  {std::lock_guard lock(state.mutex);check(std::all_of(state.threads.begin(),state.threads.end(),[&](DWORD worker){return worker!=caller;}),"No accepted main product link executes its Windows launcher on the event thread");}
  frame->quitAfterDownload=complete;check(frame->postCliCompletionExit(),"CLI completion becomes eligible after every product handoff retires");MSG exit{};check(PeekMessageW(&exit,window,WM_COMMAND,WM_COMMAND,PM_REMOVE)&&LOWORD(exit.wParam)==CMD_EXIT,"The eligible CLI path posts exactly the owned Exit command without executing it in the fixture");frame->quitAfterDownload.reset();
 }else{
  frame->SendMessage(WM_COMMAND,CMD_HOME);check(until([&]{return state.entered.load();})&&frame->productLinkTask.valid(),"A controlled Windows handoff remains owned before the lifecycle transition");frame->SendMessage(WM_COMMAND,CMD_SUPPORT);
  if(mode=="modal"||mode=="error"){
   modal(*frame,state,errors,fail);check(until([&]{return state.calls==2&&!frame->productLinkTask.valid()&&frame->productLinks.empty()&&frame->productLinkErrors.empty();}),"Modal release immediately resumes retained links and errors without the main timer");
   check(state.values()==std::vector<std::string>{productHome,productSupport}&&errors==(fail?1u:0u),"A late modal result neither replays the first launch nor discards its valid follower");
  }else if(mode=="exit"||mode=="close"){
   const auto begun=GetTickCount64();if(mode=="exit")frame->SendMessage(WM_COMMAND,CMD_EXIT);else frame->SendMessage(WM_CLOSE);
   check(GetTickCount64()-begun<250&&IsWindow(window)&&frame->productLinkClosePending&&frame->productLinkExplicitExit==(mode=="exit"),"Both explicit Exit and the window close button retain an in-flight handoff without blocking");
   check(frame->productLinks.empty()&&state.calls==1&&shutdowns==0,"A real window close cancels unlaunched link intents and performs no premature background shutdown");
   bool rejected=false;try{frame->requestProductLink(toolbarGallery);}catch(...){rejected=true;}check(rejected,"No new link can be accepted after explicit Exit is pending");state.open();check(until([&]{return !IsWindow(window);}),"The accepted handoff completion drives actual Exit and all final shutdown work with the main timer removed");frame=nullptr;AfxGetApp()->m_pMainWnd=nullptr;check(state.calls==1&&shutdowns==1,"The joined Exit launches no canceled follower and enters final shutdown once");
  }else if(mode=="reentrant-exit"){
   state.open();check(until([&]{return !IsWindow(window);}),"Reentrant Exit from error acknowledgement drains safely before destroying the main owner");frame=nullptr;AfxGetApp()->m_pMainWnd=nullptr;check(errors==1&&state.calls==1&&shutdowns==1,"Reentrant shutdown acknowledges one error and cancels every unlaunched follower");
  }
 }
 if(frame){check(!state.expired&&frame->productLinkErrors.empty()&&!frame->productLinkTask.valid(),"The live main window has no abandoned product handoff or error receipt");closeOwnedMainWindow(frame);AfxGetApp()->m_pMainWnd=nullptr;}
 }
};
class MainProductLinkApplication:public CWinApp {int result=1;public:BOOL InitInstance()override{CWinApp::InitInstance();INITCOMMONCONTROLSEX controls{sizeof(controls),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&controls);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);
 try{if(!args||argc!=2)throw std::runtime_error("Pass a fresh output directory");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}fs::create_directories(output);for(bool dark:{false,true})for(const std::string mode:{"queue","modal","error","exit","close","reentrant-exit"}){Manager manager(output/wide(mode+(dark?"-dark":"-light")));auto settings=manager.state["Settings"];settings["CloseToTray"]=false;settings["ConfirmExit"]=false;settings["ClipboardMonitor"]=false;settings["ShowTipsOnStartup"]=false;settings["Sound"]=false;settings["CategoryFolders"]=false;manager.setSettings(settings);ToolbarComponentTest::run(manager,dark,mode);manager.stop();}result=0;}catch(const std::exception& e){linkFailure=e.what();}if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",linkFailure},{"realBrowserLaunched",false}}.dump(2),false);return FALSE;}
 int ExitInstance()override{AfxOleTerm(FALSE);return result;}
};MainProductLinkApplication application;
}
