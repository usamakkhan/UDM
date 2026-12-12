#define UDM_TOOLBAR_COMPONENT_TEST
#include "App.cpp"
namespace udm {
static Json checks=Json::array();static fs::path output;static std::string failure;
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
static void pump(unsigned count=32){MSG m{};while(count--&&PeekMessageW(&m,nullptr,0,0,PM_REMOVE)){if(m.message==WM_QUIT)continue;TranslateMessage(&m);DispatchMessageW(&m);}}
template<class F>static bool until(F test){auto end=GetTickCount64()+10000;while(!test()&&GetTickCount64()<end){pump();Sleep(1);}return test();}
static HWND control(HWND parent,const wchar_t* label){for(auto child=GetWindow(parent,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT)){wchar_t text[256]{};GetWindowTextW(child,text,256);if(!wcscmp(text,label))return child;}throw std::runtime_error("Missing owned completion control");}
struct ReentrantProbe{
 UINT trigger=WM_ENABLE;bool fired=false;std::string error;std::function<void()> run;
 static LRESULT CALLBACK inspect(HWND window,UINT message,WPARAM w,LPARAM l,UINT_PTR id,DWORD_PTR data){auto& state=*reinterpret_cast<ReentrantProbe*>(data);if(!state.fired&&message==state.trigger&&(message!=WM_ENABLE||!w)){state.fired=true;try{state.run();}catch(const std::exception& e){state.error=e.what();}}if(message==WM_NCDESTROY)RemoveWindowSubclass(window,inspect,id);return DefSubclassProc(window,message,w,l);}
};
class ToolbarComponentTest{
public:static void run(Manager& manager,bool dark,const std::string& trigger,const std::string& action,const std::string& closing){
 ReentrantProbe reentrant;std::atomic_uint probes=0,launches=0,folders=0;std::atomic_bool worker=true;unsigned dispatches=0,shutdowns=0;auto caller=GetCurrentThreadId();
 MainWindow* frame=new MainWindow(manager);AfxGetApp()->m_pMainWnd=frame;auto root=frame->GetSafeHwnd();
 struct Cleanup{MainWindow*& frame;HWND root;~Cleanup(){if(frame&&IsWindow(root))try{closeOwnedMainWindow(frame);}catch(...){}frame=nullptr;AfxGetApp()->m_pMainWnd=nullptr;}}cleanup{frame,root};
 frame->KillTimer(1);{MSG m{};while(PeekMessageW(&m,root,WM_TIMER,WM_TIMER,PM_REMOVE)){}}frame->modelMaintenance.stop();frame->presentationAcks.stop();frame->ShowWindow(SW_SHOWNOACTIVATE);uiDark=dark;
 auto job=manager.add("https://example.invalid/completion-preparation","","owned.bin","Main queue",true);job->data["Status"]="Complete";job->data["Size"]=4;job->data["Received"]=4;manager.save();auto expected=job->target();fs::create_directories(expected.parent_path());atomicText(expected,"done",false);
 frame->completionShutdownObserver=[&]{++shutdowns;};
 frame->completionPhysicalProbe=[&](const fs::path& path){worker=worker&&GetCurrentThreadId()!=caller;++probes;return path==expected&&fs::is_regular_file(path);};
 frame->completionPhysicalLauncher=[&](const fs::path& path){worker=worker&&GetCurrentThreadId()!=caller;if(path!=expected)throw std::runtime_error("Wrong prepared completion file");++launches;};
 frame->shellFolderLauncher=[&](const fs::path& path){worker=worker&&GetCurrentThreadId()!=caller;if(path!=expected.parent_path())throw std::runtime_error("Wrong prepared completion folder");++folders;};
 frame->showCompletionDialog(job,false);auto form=frame->completions.back().get();auto dialog=form->GetSafeHwnd();form->KillTimer(Form::pulseTimer);{MSG m{};while(PeekMessageW(&m,dialog,WM_TIMER,WM_TIMER,PM_REMOVE)){}}
 const auto label=action=="open"?L"Open":action=="with"?L"Open with...":L"Open folder";auto button=control(dialog,label);auto close=control(dialog,L"Close");bool retained=false;
 reentrant.run=[&]{
  check(GetCurrentThreadId()==caller&&IsWindow(dialog)&&IsWindow(root),"The nested close starts on the live completion owner's window thread");
  frame->quitAfterDownload=job;check(!frame->postCliCompletionExit(),"CLI completion cannot exit during uncommitted completion preparation or field synchronization");frame->quitAfterDownload.reset();
  const auto began=GetTickCount64();
  if(closing=="button")SendMessageW(close,BM_CLICK,0,0);else if(closing=="cancel")SendMessageW(dialog,WM_COMMAND,IDCANCEL,0);else if(closing=="exit")frame->SendMessage(WM_COMMAND,CMD_EXIT);else frame->SendMessage(WM_CLOSE);
  check(GetTickCount64()-began<250&&IsWindow(dialog)&&IsWindow(root)&&shutdowns==0,"Nested Close, Cancel or main Exit returns promptly without destroying an active completion callback");
  check(frame->completionPhysicalPending(),"Preparation remains owned before any physical worker or Windows handoff starts");
  if(closing=="exit"||closing=="window-close")check(frame->completionPhysicalClosePending,"A real main-window close waits for its uncommitted completion owner");
  if(closing=="hide")check(!IsWindowVisible(root)&&!frame->completionPhysicalClosePending,"Close-to-tray preserves the pending completion command without starting shutdown");
  // Deliberately pump nested notifications while the callback is still active.
  SendMessageW(dialog,WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(button),BN_CLICKED),reinterpret_cast<LPARAM>(button));form->SendMessage(WM_TIMER,Form::pulseTimer,0);check(!frame->pollCompletionPhysicalClose(),"A reentrant maintenance drain cannot finish main Exit before preparation returns");pump();
  retained=IsWindow(dialog)&&IsWindow(root)&&shutdowns==0;check(retained,"Nested message dispatch keeps both owners alive until their outer callback returns");
 };
 frame->completionActionObserver=[&](const char*,const fs::path& path){++dispatches;if(path!=expected)throw std::runtime_error("Wrong preparation snapshot");if(trigger=="dispatch"&&!reentrant.fired){reentrant.fired=true;try{reentrant.run();}catch(const std::exception& e){reentrant.error=e.what();}}};
 if(trigger=="freeze"){
  check(SetWindowSubclass(control(dialog,L"Open"),ReentrantProbe::inspect,1,reinterpret_cast<DWORD_PTR>(&reentrant))!=FALSE,"Observe completion control disabling before task acceptance");
 }else if(trigger=="sync"){
  std::vector<HWND> edits;for(auto child=GetWindow(dialog,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT)){wchar_t kind[32]{};GetClassNameW(child,kind,32);if(!_wcsicmp(kind,L"Edit"))edits.push_back(child);}check(edits.size()==2,"The completion dialog retains its address and saved-location edits");
  reentrant.trigger=WM_SETTEXT;check(SetWindowSubclass(edits[1],ReentrantProbe::inspect,1,reinterpret_cast<DWORD_PTR>(&reentrant))!=FALSE,"Observe a nested close during canonical saved-location refresh");
  {Lock lock(manager.mutex);job->data["FileName"]="refreshed Unicode 文件.bin";expected=job->target();atomicText(expected,"done",false);}
 }
 if(trigger=="sync")form->SendMessage(WM_TIMER,Form::pulseTimer,0);else SendMessageW(button,BM_CLICK,0,0);
 check(reentrant.fired&&reentrant.error.empty()&&retained,"The requested preparation or synchronization callback completed its nested close checks");
 if(closing=="exit"||closing=="window-close"){
  check(until([&]{return !IsWindow(root);}),"Owned notifications resume actual main Exit and final shutdown after preparation returns");frame=nullptr;AfxGetApp()->m_pMainWnd=nullptr;check(shutdowns==1,"Deferred main Exit performs all final shutdown work exactly once");
 }else if(closing=="hide"){
  if(trigger=="sync"){check(IsWindow(dialog)&&!IsWindowVisible(root)&&probes==0&&launches==0,"A hide during refresh leaves the completion dialog intact without creating a file action");SendMessageW(close,BM_CLICK,0,0);}
  else check(until([&]{return !IsWindow(dialog)&&probes==1&&launches==1&&!frame->completionPhysicalPending();}),"A tray hide retains and completes the user's accepted Open exactly once");
  check(IsWindow(root)&&!IsWindowVisible(root)&&shutdowns==0,"A tray hide never masquerades as application shutdown");
 }else check(until([&]{return !IsWindow(dialog)&&!frame->completionPhysicalPending();}),"Close or Cancel retires the preparation with both periodic timers removed");
 if(closing!="hide")check(probes==0&&launches==0&&folders==0,"A pre-acceptance Close starts no physical inspection, app chooser or Explorer handoff");
 if(frame){check(frame->shellFolders.empty()&&!frame->shellFolderTask.valid(),"No canceled completion leaves a queued folder handoff");closeOwnedMainWindow(frame);AfxGetApp()->m_pMainWnd=nullptr;}
 check(worker,"Every retained Windows or physical operation remains off the interface thread");
 }
};
class CompletionPreparationApplication:public CWinApp{int result=1;public:BOOL InitInstance()override{
 CWinApp::InitInstance();INITCOMMONCONTROLSEX controls{sizeof(controls),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&controls);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);
 try{if(!args||argc!=2)throw std::runtime_error("Pass fresh output");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}fs::create_directories(output);
 for(bool dark:{false,true})for(const std::string trigger:{"freeze","dispatch","sync"})for(const std::string action:{"open","with","folder"}){if(trigger=="sync"&&action!="open")continue;for(const std::string closing:{"button","cancel","exit","window-close","hide"}){if(closing=="hide"&&action!="open")continue;Manager manager(output/wide(trigger+"-"+action+"-"+closing+(dark?"-dark":"-light")));auto settings=manager.state["Settings"];settings["CloseToTray"]=closing=="hide";settings["ConfirmExit"]=false;settings["ClipboardMonitor"]=false;settings["ShowTipsOnStartup"]=false;settings["Sound"]=false;settings["CategoryFolders"]=false;settings["DownloadFolder"]=utf8((manager.root/L"files").wstring());manager.setSettings(settings);ToolbarComponentTest::run(manager,dark,trigger,action,closing);manager.stop();}}
 result=0;}catch(const std::exception& e){failure=e.what();}if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",failure},{"realFileLaunched",false},{"realExplorerLaunched",false}}.dump(2),false);return FALSE;}
 int ExitInstance()override{AfxOleTerm(FALSE);return result;}};CompletionPreparationApplication application;
}
