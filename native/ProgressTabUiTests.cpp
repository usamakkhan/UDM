// Private progress controls/catalogs only; no browser or download is started.
#include <afxwin.h>
#include <afxcmn.h>
#include <afxdlgs.h>
#include <afxole.h>
#include <atlimage.h>
#ifdef UDM_PROGRESS_TABS_FROZEN_UI
#include UDM_PROGRESS_TABS_FROZEN_UI
#else
#include "Ui.hpp"
#endif
namespace udm {
struct CatalogCheckpointTestAccess {static void observe(Manager& m,std::function<void(const char*)> fn){Lock lock(m.mutex);m.catalogCheckpoint=std::move(fn);}};
struct ProgressMenuTestAccess {
 static void hide(Progress& p,int page){p.hidePage(page);}
 static void clickHide(Progress& p,int page){p.pages[page].back()->SendMessage(BM_CLICK);}
 static bool has(Progress& p,int page){return std::find(p.tabPages.begin(),p.tabPages.end(),page)!=p.tabPages.end();}
 static bool pending(Progress& p){return p.commandTask.valid();}
 static int selected(Progress& p){return p.tabs->GetCurSel();}
 static bool cached(Progress& p,const char* key){return yes(p.displayedProgressPreferences,key,true);}
};
static Json checks=Json::array(),observations=Json::object();
static void check(bool value,const char* name){checks.push_back({{"name",name},{"passed",value}});if(!value)throw std::runtime_error(name);}
static double clockMs(){LARGE_INTEGER n,f;QueryPerformanceCounter(&n);QueryPerformanceFrequency(&f);return 1000.0*n.QuadPart/f.QuadPart;}
template<class F>static bool until(F ready){const auto end=GetTickCount64()+6000;while(!ready()&&GetTickCount64()<end){MSG msg{};if(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){if(msg.message!=WM_QUIT){TranslateMessage(&msg);DispatchMessageW(&msg);}}else MsgWaitForMultipleObjectsEx(0,nullptr,10,QS_ALLINPUT,MWMO_INPUTAVAILABLE);}return ready();}
struct Writer {
 std::promise<void> entered,release;std::future<void> ready=entered.get_future();std::shared_future<void> wait=release.get_future().share();std::atomic_bool held=false;bool opened=false;std::thread thread;
 explicit Writer(Manager& m):thread([this,&m]{Lock lock(m.mutex);m.state["Settings"]["ProgressHideTabButtons"]=false;held=true;entered.set_value();wait.wait_for(std::chrono::milliseconds(650));held=false;}){if(ready.wait_for(std::chrono::seconds(3))!=std::future_status::ready)throw std::runtime_error("Writer did not enter");}
 void open(){if(!opened){opened=true;release.set_value();}}
 void join(){if(thread.joinable())thread.join();}~Writer(){open();join();}
};
class Owner:public CFrameWnd {void PostNcDestroy()override{}};
static unsigned warnings=0;
static bool warningMatched=true;static HWND acknowledged=nullptr;
static fs::path diagnosticRoot;static ULONGLONG warningStarted=0;
static void CALLBACK acknowledge(HWND,UINT,UINT_PTR,DWORD){
 HWND found=nullptr;EnumWindows([](HWND window,LPARAM value)->BOOL{DWORD pid=0;GetWindowThreadProcessId(window,&pid);wchar_t title[80]{};GetWindowTextW(window,title,80);if(pid==GetCurrentProcessId()&&!wcscmp(title,L"UDM"))*reinterpret_cast<HWND*>(value)=window;return TRUE;},reinterpret_cast<LPARAM>(&found));
 if(found&&found!=acknowledged){HWND ok=nullptr;bool body=false;for(auto child=GetWindow(found,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT)){wchar_t text[256]{};GetWindowTextW(child,text,256);if(!wcscmp(text,L"OK"))ok=child;if(!wcscmp(text,L"Forced tab preference failure"))body=true;}
  if(ok){acknowledged=found;++warnings;warningMatched&=body;SendMessageW(ok,BM_CLICK,0,0);return;}
 }
 if(!warnings&&warningStarted&&GetTickCount64()-warningStarted>10000){try{atomicText(diagnosticRoot/L"error-ack-timeout.json",Json{{"ownedErrorWindowFound",found!=nullptr},{"warnings",warnings}}.dump(2),false);}catch(...){}warningStarted=0;PostQuitMessage(2);}
}
static void run(CWnd& owner,const fs::path& root,const std::string& mode){
 const bool failure=mode.rfind("failure-",0)==0;const bool contention=mode.rfind("contention-",0)==0;const bool shutdown=mode=="shutdown";const bool invalid=mode=="invalid";
 if(!failure&&!contention&&!shutdown&&!invalid)throw std::invalid_argument("Unknown tab case");
 const int page=(shutdown||invalid)?1:std::stoi(mode.substr(mode.find('-')+1));if(page<1||page>3)throw std::invalid_argument("Unknown tab");
 const char* key=page==1?"ProgressSpeedTab":page==2?"ProgressCompletionTab":"ProgressInformationTab";
 Manager manager(root/L"catalog");auto prefs=manager.state["Settings"];for(const char* name:{"ProgressSpeedTab","ProgressCompletionTab","ProgressInformationTab","ProgressHideTabButtons"})prefs[name]=true;prefs["ClipboardMonitor"]=false;prefs["ShowTipsOnStartup"]=false;prefs["Sound"]=false;prefs["SuppressCompletionDialog"]=true;prefs["DownloadFolder"]=utf8((root/L"files").native());manager.setSettings(prefs);
 auto job=manager.add("https://tabs.test/private.bin",utf8((root/L"files").native()),"private.bin","Main queue",true);const auto jobBefore=job->snapshot();
 Progress progress(manager,job,&owner);check(progress.Create(101,&owner)!=FALSE,"Create actual progress controls with all optional tabs");progress.ShowWindow(SW_SHOWNOACTIVATE);check(progress.KillTimer(Form::pulseTimer)!=FALSE,"Disable the actual periodic progress timer before observing task readiness");
 struct Cleanup {Progress& p;Manager& m;~Cleanup(){try{CatalogCheckpointTestAccess::observe(m,{});p.finishPendingCommandForShutdown();if(p.GetSafeHwnd())p.DestroyWindow();}catch(...){}}}cleanup{progress,manager};
 if(invalid){const auto saved=readText(manager.root/L"state.json");for(int pageId:{-1,0,4})ProgressMenuTestAccess::hide(progress,pageId);check(!ProgressMenuTestAccess::pending(progress)&&readText(manager.root/L"state.json")==saved,"Main, unknown and absent pages cannot save or remove tabs");return;}
 UINT_PTR timer=0;struct TimerCleanup{UINT_PTR& id;~TimerCleanup(){if(id)KillTimer(nullptr,id);}}timerCleanup{timer};
 if(failure){CatalogCheckpointTestAccess::observe(manager,[](const char* stage){if(std::string(stage)=="temporary-flushed")throw std::runtime_error("Forced tab preference failure");});warnings=0;warningMatched=true;acknowledged=nullptr;diagnosticRoot=root;warningStarted=GetTickCount64();timer=SetTimer(nullptr,0,15,acknowledge);check(timer!=0,"Observe the owned save-error acknowledgement");}
 std::unique_ptr<Writer> writer;if(contention||shutdown)writer=std::make_unique<Writer>(manager);
 const auto began=clockMs();ProgressMenuTestAccess::clickHide(progress,page);observations["dispatchMs"]=clockMs()-began;
 if(writer){check(observations["dispatchMs"].get<double>()<250&&writer->held,"Hiding a tab returns while a catalog writer still owns the model");check(ProgressMenuTestAccess::pending(progress)&&ProgressMenuTestAccess::has(progress,page),"The visible tab is retained until its owned save succeeds");ProgressMenuTestAccess::hide(progress,page);check(ProgressMenuTestAccess::pending(progress),"Repeated hide requests preserve the accepted save");progress.SendMessage(WM_CLOSE);check(progress.GetSafeHwnd()!=nullptr,"Close cannot destroy the view while its accepted save is pending");writer->open();writer->join();}
 if(shutdown){progress.finishPendingCommandForShutdown();check(!ProgressMenuTestAccess::pending(progress)&&!yes(manager.state["Settings"],key),"Shutdown joins the accepted tab save before final catalog work");progress.DestroyWindow();manager.stop();const auto saved=Json::parse(readText(manager.root/L"state.json"));check(!yes(saved["Settings"],key),"The joined tab preference survives final save");return;}
 check(until([&]{return !ProgressMenuTestAccess::pending(progress);}),"Native task readiness settles the save with the periodic progress timer disabled");
 if(failure){check(warnings==1&&warningMatched&&ProgressMenuTestAccess::has(progress,page)&&yes(manager.state["Settings"],key),"Failed persistence retains the tab and restores its saved preference");CatalogCheckpointTestAccess::observe(manager,{});ProgressMenuTestAccess::clickHide(progress,page);check(until([&]{return !ProgressMenuTestAccess::pending(progress);}),"The same tab can be retried after the save error is acknowledged");}
 check(!ProgressMenuTestAccess::has(progress,page)&&ProgressMenuTestAccess::selected(progress)==0,"Successful persistence removes only the chosen optional tab and selects Status");
 check(!yes(manager.state["Settings"],key),"The chosen tab preference is disabled in the current model");
 check(!ProgressMenuTestAccess::cached(progress,key),"Customization starts from the newly saved tab preference");
 if(contention)check(!yes(manager.state["Settings"],"ProgressHideTabButtons",true),"Saving the tab preserves a concurrent unrelated settings change");
 const auto disk=Json::parse(readText(manager.root/L"state.json"));check(!yes(disk["Settings"],key),"The selected tab preference is persisted before controls disappear");
 const auto before=readText(manager.root/L"state.json");ProgressMenuTestAccess::hide(progress,page);check(!ProgressMenuTestAccess::pending(progress)&&before==readText(manager.root/L"state.json"),"An already hidden tab does not submit another save");check(job->snapshot()==jobBefore,"Tab preferences do not modify the download record");
 Progress next(manager,job,&owner);check(next.Create(101,&owner)!=FALSE&&!ProgressMenuTestAccess::has(next,page),"A fresh progress window honors the persisted hidden tab");next.DestroyWindow();observations["periodicProgressTimerDisabled"]=true;observations["networkDownloads"]=0;
}
class ProgressTabApplication:public CWinApp {int result=1;public:BOOL InitInstance()override{
 CWinApp::InitInstance();INITCOMMONCONTROLSEX common{sizeof(common),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&common);AfxOleInit();int argc=0;auto argv=CommandLineToArgvW(GetCommandLineW(),&argc);fs::path root;std::string error;Owner owner;
 try{if(argc!=4)throw std::invalid_argument("Pass a fresh folder, tab case and light/dark");root=fs::absolute(argv[1]);if(fs::exists(root)){root.clear();throw std::runtime_error("Fresh output required");}fs::create_directories(root);uiDark=std::wstring(argv[3])==L"dark";check(owner.Create(nullptr,L"Private progress tab fixture",WS_OVERLAPPEDWINDOW,CRect(0,0,40,40))!=FALSE,"Create the private progress owner");m_pMainWnd=&owner;run(owner,root,utf8(argv[2]));result=0;}catch(const std::exception& e){error=e.what();}
 m_pMainWnd=nullptr;if(owner.GetSafeHwnd())owner.DestroyWindow();if(argv)LocalFree(argv);if(!root.empty())atomicText(root/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",error},{"observations",observations},{"darkMode",uiDark}}.dump(2),false);return FALSE;
 }int ExitInstance()override{AfxOleTerm(FALSE);return result;}};ProgressTabApplication application;
}
