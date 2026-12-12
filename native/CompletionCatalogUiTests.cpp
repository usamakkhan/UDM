#define UDM_TOOLBAR_COMPONENT_TEST
#include "App.cpp"
#include <condition_variable>
namespace udm {
static Json checks=Json::array();static fs::path output;static std::string failure;
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
template<class F>static bool until(F test){auto end=GetTickCount64()+10000;while(!test()&&GetTickCount64()<end){MSG m{};while(PeekMessageW(&m,nullptr,0,0,PM_REMOVE)){if(m.message==WM_QUIT)continue;TranslateMessage(&m);DispatchMessageW(&m);}Sleep(1);}return test();}
static HWND control(HWND parent,const wchar_t* label){for(auto child=GetWindow(parent,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT)){wchar_t text[256]{};GetWindowTextW(child,text,256);if(!wcscmp(text,label))return child;}throw std::runtime_error("Missing owned completion control");}
struct Gate{std::mutex mutex;std::condition_variable wake;bool released=false;std::atomic_bool entered=false,expired=false;void wait(){entered=true;std::unique_lock lock(mutex);expired=!wake.wait_for(lock,std::chrono::seconds(8),[&]{return released;});if(expired)throw std::runtime_error("Owned completion deadline");}void open(){{std::lock_guard lock(mutex);released=true;}wake.notify_all();}};
static std::function<void()> modalTick;static void CALLBACK modalTimer(HWND,UINT,UINT_PTR,DWORD){if(modalTick)modalTick();}
static void pump(){MSG m{};while(PeekMessageW(&m,nullptr,0,0,PM_REMOVE)){if(m.message==WM_QUIT)continue;TranslateMessage(&m);DispatchMessageW(&m);}}
struct CatalogHold{
 Gate gate;std::thread thread;std::atomic_bool held=false;std::string error;
 CatalogHold(Manager& manager,std::function<void()> change={}){thread=std::thread([this,&manager,change=std::move(change)]{try{Lock lock(manager.mutex);held=true;gate.wait();if(change)change();held=false;}catch(const std::exception& e){error=e.what();held=false;}});auto end=GetTickCount64()+3000;while(!held&&GetTickCount64()<end)Sleep(1);if(!held){open();throw std::runtime_error("Catalog fixture deadline");}}
 void open(){gate.open();if(thread.joinable())thread.join();}~CatalogHold(){open();}
};
class ToolbarComponentTest{
public:static void run(Manager& manager,bool dark,const std::string& mode){
 Gate available;std::unique_ptr<CatalogHold> first,second;std::atomic_uint waiting=0,readable=0,probes=0,launches=0,folders=0;std::atomic_bool worker=true;unsigned actions=0,errors=0,shutdowns=0;auto caller=GetCurrentThreadId();JobPtr job;fs::path expected;std::function<void()> relocate;Form* form=nullptr;HWND dialog=nullptr;
 MainWindow* frame=new MainWindow(manager);AfxGetApp()->m_pMainWnd=frame;auto root=frame->GetSafeHwnd();
 struct Cleanup{MainWindow*& frame;HWND root;Gate& available;std::unique_ptr<CatalogHold>& first;std::unique_ptr<CatalogHold>& second;Manager& manager;~Cleanup(){available.open();if(first)first->open();if(second)second->open();manager.fileInfoDecisionPending=false;if(frame&&IsWindow(root))try{closeOwnedMainWindow(frame);}catch(...){}frame=nullptr;AfxGetApp()->m_pMainWnd=nullptr;}}cleanup{frame,root,available,first,second,manager};
 frame->KillTimer(1);{MSG m{};while(PeekMessageW(&m,root,WM_TIMER,WM_TIMER,PM_REMOVE)){}}frame->modelMaintenance.stop();frame->presentationAcks.stop();frame->ShowWindow(SW_SHOWNOACTIVATE);uiDark=dark;
 job=manager.add("https://example.invalid/completion-catalog","","owned.bin","Main queue",true);job->data["Status"]="Complete";job->data["Size"]=4;job->data["Received"]=4;manager.save();expected=job->target();fs::create_directories(expected.parent_path());atomicText(expected,"done",false);
 relocate=[&]{job->data["Folder"]=utf8((manager.root/L"latest Unicode 文件").wstring());job->data["FileName"]="current.bin";expected=job->target();fs::create_directories(expected.parent_path());atomicText(expected,"done",false);};
 frame->completionShutdownObserver=[&]{++shutdowns;};
 frame->completionCatalogObserver=[&](const char* stage){worker=worker&&GetCurrentThreadId()!=caller;if(std::string_view(stage)=="waiting-model")++waiting;if(std::string_view(stage)=="available"){auto attempt=++readable;if(mode=="reacquire"&&attempt==1)available.wait();if((mode=="modal-error"||mode=="error-retry")&&attempt==1)throw std::runtime_error("Owned catalog availability failure");}};
 frame->completionPhysicalProbe=[&](const fs::path& path){worker=worker&&GetCurrentThreadId()!=caller;++probes;return mode!="with"&&path==expected&&fs::is_regular_file(path);};
 frame->completionPhysicalLauncher=[&](const fs::path& path){worker=worker&&GetCurrentThreadId()!=caller;if(path!=expected)throw std::runtime_error("Stale completion file opened");++launches;};
 frame->shellFolderLauncher=[&](const fs::path& path){worker=worker&&GetCurrentThreadId()!=caller;if(path!=expected.parent_path())throw std::runtime_error("Stale completion folder opened");++folders;};
 frame->completionActionObserver=[&](const char*,const fs::path& path){++actions;check(GetCurrentThreadId()==caller&&path==expected,"Action dispatch uses a fresh canonical target on the completion owner thread");};
 frame->showCompletionDialog(job,false);form=frame->completions.back().get();dialog=form->GetSafeHwnd();form->KillTimer(Form::pulseTimer);{MSG m{};while(PeekMessageW(&m,dialog,WM_TIMER,WM_TIMER,PM_REMOVE)){}}
 frame->completionCatalogErrorPresenter=[&](Form* owner,const std::string& error){++errors;check(owner==form&&GetCurrentThreadId()==caller&&error=="Owned catalog availability failure","The catalog preparation error returns to its current completion owner");form->SendMessage(WM_TIMER,Form::pulseTimer,0);check(errors==1&&IsWindow(dialog),"A nested pulse cannot replay or destroy the catalog error presenter");};
 frame->completionPhysicalErrorPresenter=[&](Form* owner,const ListedFileResult& result){++errors;check(mode=="with"&&owner==form&&result.path==expected&&!result.regular,"Open with receives the freshly inspected missing-file result without opening a chooser");};
 auto button=control(dialog,mode=="folder"?L"Open folder":mode=="with"?L"Open with...":L"Open");auto close=control(dialog,L"Close");
 if(mode=="foreign"||mode=="decision-close")manager.fileInfoDecisionPending=true;
 else first=std::make_unique<CatalogHold>(manager,[&]{if(mode=="move"||mode=="folder"||mode=="with")relocate();if(mode=="scan")job->data["ScanResult"]={{"Status","Pending"}};if(mode=="removed")manager.jobs.erase(std::remove(manager.jobs.begin(),manager.jobs.end(),job),manager.jobs.end());});
 auto began=GetTickCount64();SendMessageW(button,BM_CLICK,0,0);check(GetTickCount64()-began<250,"Completion commands return while another owner holds the catalog or a File Info decision");
 check(until([&]{return waiting.load()>0;})&&frame->completionPhysicalPending()&&probes==0&&launches==0&&folders==0,"An owned availability waiter starts without physical inspection or Windows work");
 SendMessageW(dialog,WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(button),BN_CLICKED),reinterpret_cast<LPARAM>(button));check(!IsWindowEnabled(button)&&IsWindowEnabled(close)&&actions==0,"Duplicate commands collapse while the original action remains cancellable");
 if(mode=="writer-close"||mode=="decision-close"){
  began=GetTickCount64();SendMessageW(close,BM_CLICK,0,0);check(GetTickCount64()-began<250&&!IsWindow(dialog)&&(!first||first->held),"Close cancels and joins its advisory waiter before the unrelated owner releases");
  if(mode=="decision-close")check(manager.fileInfoDecisionPending,"Canceling the catalog waiter never releases another File Info decision");
  manager.fileInfoDecisionPending=false;if(first)first->open();pump();check(probes==0&&launches==0&&folders==0&&actions==0&&!frame->completionPhysicalPending(),"A canceled completion cannot replay its action after catalog release");
 }else if(mode=="exit"){
  began=GetTickCount64();frame->SendMessage(WM_COMMAND,CMD_EXIT);check(GetTickCount64()-began<250&&IsWindow(root)&&first->held&&shutdowns==0,"Main Exit cancels advisory admission without waiting for catalog ownership");
  check(until([&]{return !IsWindow(dialog)&&frame->exitLayoutTask.valid();})&&first->held&&IsWindow(root),"The dialog retires its waiter before the accepted final layout save can acquire the catalog");
  first->open();check(until([&]{return !IsWindow(root);}),"Catalog release drives actual main Exit and all final background shutdown work");frame=nullptr;AfxGetApp()->m_pMainWnd=nullptr;check(shutdowns==1&&actions==0&&probes==0&&launches==0,"Exit performs final shutdown once without accepting the canceled file action");
 }else{
  if(mode=="modal"||mode=="modal-error"||mode=="modal-revalidate"){
   Form modal("Owned catalog admission modal",300,90,form);modal.init=[&]{modal.label("Owned modal fence",12,12,270);};bool released=false,seen=false;std::string issue;auto end=GetTickCount64()+10000;
   modalTick=[&]{if(!modal.GetSafeHwnd())return;try{if(GetTickCount64()>end)throw std::runtime_error("Catalog modal deadline");if(!released){check(!form->IsWindowEnabled(),"A real modal owns completion presentation during catalog admission");released=true;first->open();return;}bool retained=false;for(auto& entry:frame->completionPhysicalActions)if(auto state=entry.lock())retained=state->catalogResult.has_value();if(retained){check(actions==0&&errors==0&&probes==0&&launches==0,"Availability and preparation errors remain owned behind the modal without dispatching the action");if(mode=="modal-revalidate"){Lock lock(manager.mutex);relocate();}seen=true;modal.close();}}catch(const std::exception& e){issue=e.what();if(first)first->open();modal.close();}};
   auto timer=SetTimer(nullptr,0,10,modalTimer);check(timer!=0,"Create bounded catalog-modal inspection timer");try{modal.DoModal();}catch(...){KillTimer(nullptr,timer);modalTick={};throw;}KillTimer(nullptr,timer);modalTick={};check(seen&&issue.empty(),"Modal release resumes the exact catalog receipt without either periodic timer");
  }else if(mode=="reacquire"){
   first->open();check(until([&]{return available.entered.load();}),"Availability is observed after releasing the catalog lock");second=std::make_unique<CatalogHold>(manager,relocate);available.open();
   check(until([&]{return waiting.load()>=2;})&&second->held&&actions==0&&probes==0,"A later writer causes another owned wait instead of using the earlier availability as stale permission");second->open();
  }else{if(first)first->open();manager.fileInfoDecisionPending=false;}
  if(mode=="error-retry"){
   check(until([&]{return errors==1&&!frame->completionPhysicalPending();})&&IsWindow(dialog)&&IsWindowEnabled(button)&&actions==0,"An availability failure remains explicitly retryable and starts no physical action");SendMessageW(button,BM_CLICK,0,0);
  }
  if(mode=="modal-error"||mode=="scan"||mode=="removed"||mode=="with"){
   check(until([&]{return !frame->completionPhysicalPending();})&&IsWindow(dialog),"The invalidated or failed preparation retires without closing its completion owner");
   const bool invalid=mode=="scan"||mode=="removed";check(actions==(mode=="with"?1u:0u)&&probes==(mode=="with"?1u:0u)&&launches==0&&folders==0&&errors==(invalid?0u:1u),"Scanner, membership and preparation failures cannot launch a stale file or chooser");if(invalid)check(!IsWindowEnabled(button)&&IsWindowEnabled(control(dialog,L"Open folder")),"An invalid Open still leaves the saved folder and Close available");SendMessageW(close,BM_CLICK,0,0);
  }else{
   check(until([&]{return !IsWindow(dialog)&&!frame->completionPhysicalPending()&&!frame->shellFolderTask.valid();}),"Owned availability and handoff messages complete the action with both periodic timers removed");
   check(actions==1&&probes==(mode=="folder"?0u:1u)&&launches==(mode=="folder"?0u:1u)&&folders==(mode=="folder"?1u:0u)&&errors==(mode=="error-retry"?1u:0u),"The current canonical file or folder action is accepted exactly once after availability");
  }
 }
 if(first)check(first->error.empty()&&!first->gate.expired,"The first catalog owner releases without fixture failure");if(second)check(second->error.empty()&&!second->gate.expired,"The later writer releases without fixture failure");check(worker&&!available.expired,"Catalog availability and physical work run off the interface thread and retain no foreign decision");
 if(frame){check(!frame->completionPhysicalPending(),"The live main owner retains no catalog waiter or receipt after completion");closeOwnedMainWindow(frame);AfxGetApp()->m_pMainWnd=nullptr;}
 }
};
class CompletionCatalogApplication:public CWinApp{int result=1;std::string scenario,theme;public:BOOL InitInstance()override{
 CWinApp::InitInstance();INITCOMMONCONTROLSEX controls{sizeof(controls),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&controls);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);
 try{if(!args||argc!=4)throw std::runtime_error("Pass fresh output, scenario and light/dark");scenario=utf8(args[2]);theme=utf8(args[3]);const std::vector<std::string> modes={"open","move","scan","removed","foreign","writer-close","decision-close","exit","modal","modal-error","modal-revalidate","error-retry","reacquire","folder","with"};if(std::find(modes.begin(),modes.end(),scenario)==modes.end()||(theme!="light"&&theme!="dark"))throw std::runtime_error("Unknown catalog scenario or theme");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}fs::create_directories(output);Manager manager(output/L"state");auto settings=manager.state["Settings"];settings["CloseToTray"]=false;settings["ConfirmExit"]=false;settings["ClipboardMonitor"]=false;settings["ShowTipsOnStartup"]=false;settings["Sound"]=false;settings["CategoryFolders"]=false;settings["DownloadFolder"]=utf8((manager.root/L"files").wstring());manager.setSettings(settings);ToolbarComponentTest::run(manager,theme=="dark",scenario);manager.stop();result=0;}catch(const std::exception& e){failure=e.what();}if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",failure},{"singleCase",true},{"scenario",scenario},{"theme",theme},{"realFileLaunched",false},{"realExplorerLaunched",false}}.dump(2),false);return FALSE;}
 int ExitInstance()override{AfxOleTerm(FALSE);return result;}};CompletionCatalogApplication application;
}
