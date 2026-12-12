#define UDM_TOOLBAR_COMPONENT_TEST
#include "Core.hpp"
#include "Ui.hpp"
#include "UpdateUi.hpp"
#include <condition_variable>
namespace udm {
static Json checks=Json::array();static fs::path output;static std::string updateFailure;
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
static std::wstring textOf(HWND value){wchar_t text[4096]{};GetWindowTextW(value,text,4096);return text;}
static HWND named(const wchar_t* title){struct Query{const wchar_t* title;HWND found=nullptr;} q{title};EnumThreadWindows(GetCurrentThreadId(),[](HWND w,LPARAM data)->BOOL{auto& q=*reinterpret_cast<Query*>(data);if(textOf(w)==q.title)q.found=w;return TRUE;},reinterpret_cast<LPARAM>(&q));return q.found;}
static HWND button(HWND window,const wchar_t* title){return FindWindowExW(window,nullptr,L"Button",title);}
static bool contains(HWND window,const wchar_t* value){for(auto c=GetWindow(window,GW_CHILD);c;c=GetWindow(c,GW_HWNDNEXT))if(textOf(c).find(value)!=std::wstring::npos)return true;return false;}
static void removePolling(HWND window){KillTimer(window,Form::pulseTimer);MSG pending{};while(PeekMessageW(&pending,window,WM_TIMER,WM_TIMER,PM_REMOVE)){};}
struct Hold {
 std::mutex mutex;std::condition_variable wake;bool released=false;std::atomic_bool entered=false,expired=false;DWORD thread=0;const Cancel* cancel=nullptr;
 void run(const Cancel* token=nullptr){thread=GetCurrentThreadId();cancel=token;entered=true;std::unique_lock lock(mutex);expired=!wake.wait_for(lock,std::chrono::seconds(8),[&]{return released;});if(expired)throw std::runtime_error("Owned update gate deadline");}
 void open(){{std::lock_guard lock(mutex);released=true;}wake.notify_all();}~Hold(){open();}
};
static std::function<void()> tick;
static void CALLBACK timer(HWND,UINT,UINT_PTR,DWORD){if(tick)tick();}
static constexpr const char* page="https://github.com/usamakkhan/UDM/releases/tag/v99.0";
static void manual(bool dark,const std::string& mode){
 uiDark=dark;Hold fetch,shell;std::atomic_uint loads=0,launches=0;int stage=0;std::string failure;const DWORD caller=GetCurrentThreadId();const auto deadline=GetTickCount64()+15000;
 const bool fetchMode=mode.rfind("fetch-",0)==0;
 ReleaseLoader loader=[&](const Cancel& cancel){const auto attempt=++loads;if(fetchMode&&attempt==1)fetch.run(&cancel);if(mode=="fetch-retry"&&attempt==1)throw std::runtime_error("Owned update fetch failure");return PublishedRelease{"v99.0",page,true};};
 formRefreshPageLauncher=[&](const std::string& address){if(address!=page)throw std::runtime_error("Changed release page");const auto attempt=++launches;shell.run();if(mode=="page-failure"||(mode=="page-retry"&&attempt==1))throw std::runtime_error("Owned update browser failure");};
 tick=[&]{auto window=named(L"Check for updates");if(!window)return;try{
  if(GetTickCount64()>deadline||fetch.expired||shell.expired)throw std::runtime_error("Owned update UI deadline");auto retry=button(window,L"Check again"),open=button(window,L"Open release page"),close=button(window,L"Close");
  if(stage==0&&fetchMode&&fetch.entered){
   check(retry&&open&&close&&!IsWindowEnabled(retry)&&!IsWindowEnabled(open)&&IsWindowEnabled(close),"A pending update fetch leaves Close available and blocks duplicate actions");check(fetch.thread!=caller,"The release loader executes outside the update window thread");removePolling(window);
   if(mode=="fetch-close"){auto begun=GetTickCount64();SendMessageW(close,BM_CLICK,0,0);check(GetTickCount64()-begun<250&&IsWindow(window)&&!fetch.expired,"Close returns while the noncooperating test fetch remains owned");check(fetch.cancel&&fetch.cancel->cancelled(),"Close publishes cancellation to the actual owned update request");}stage=1;fetch.open();return;
  }
  if(stage==1&&mode=="fetch-retry"&&contains(window,L"Owned update fetch failure")){check(IsWindowEnabled(retry)&&!IsWindowEnabled(open),"Fetch failure is visible with explicit Retry and no stale release link");stage=2;SendMessageW(retry,BM_CLICK,0,0);return;}
  if(((stage==1&&mode=="fetch-ready")||(stage==2&&mode=="fetch-retry"))&&open&&IsWindowEnabled(open)){check(contains(window,L"v99.0")&&loads==(mode=="fetch-retry"?2u:1u),"Completion messages publish the current release with polling removed and retry exactly once");stage=3;SendMessageW(close,BM_CLICK,0,0);return;}
  if(stage==0&&!fetchMode&&open&&IsWindowEnabled(open)){check(loads==1&&contains(window,L"v99.0"),"The update page becomes available only after its actual metadata result");removePolling(window);stage=1;SendMessageW(open,BM_CLICK,0,0);return;}
  if(stage==1&&!fetchMode&&shell.entered){
   check(shell.thread!=caller&&launches==1&&!IsWindowEnabled(open)&&!IsWindowEnabled(retry)&&IsWindowEnabled(close),"Browser handoff is owned off-thread and prevents duplicate Open or Check again");SendMessageW(window,WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(open),BN_CLICKED),reinterpret_cast<LPARAM>(open));check(launches==1,"A duplicate Open command cannot repeat an accepted release-page handoff");
   if(mode!="page-retry"){const auto begun=GetTickCount64();SendMessageW(close,BM_CLICK,0,0);check(GetTickCount64()-begun<250&&IsWindow(window)&&!shell.expired,"Closing the update window never joins a held browser handoff on its event thread");}
   stage=2;shell.open();return;
  }
  if(stage==2&&mode=="page-failure"&&contains(window,L"Owned update browser failure")){check(close&&IsWindowEnabled(close),"A browser failure during Close remains visible until acknowledgement");stage=3;SendMessageW(close,BM_CLICK,0,0);return;}
  if(stage==2&&mode=="page-retry"&&contains(window,L"Owned update browser failure")&&IsWindowEnabled(open)){check(launches==1,"A failed release-page handoff does not retry itself");stage=3;SendMessageW(open,BM_CLICK,0,0);return;}
  if(stage==3&&mode=="page-retry"&&launches==2&&IsWindowEnabled(open)&&contains(window,L"v99.0")){check(loads==1,"Explicit page retry reuses reviewed metadata without a second release fetch");stage=4;SendMessageW(close,BM_CLICK,0,0);}
 }catch(const std::exception& e){failure=e.what();fetch.open();shell.open();SendMessageW(window,WM_CLOSE,0,0);}};
 auto id=SetTimer(nullptr,0,10,timer);check(id!=0,"Create owned update-window inspection timer");
 try{showUpdateDialog(nullptr,Json{{"UserAgent","Owned update fixture"}},loader);}catch(...){KillTimer(nullptr,id);tick={};formRefreshPageLauncher={};fetch.open();shell.open();throw;}
 KillTimer(nullptr,id);tick={};formRefreshPageLauncher={};
 const auto expected=mode=="fetch-close"?1:mode=="fetch-ready"||mode=="fetch-retry"?3:mode=="page-close"?2:mode=="page-failure"?3:4;
 check(failure.empty()&&!fetch.expired&&!shell.expired&&stage==expected,"The update window completes and joins every owned request with its polling timer removed");check(loads==(mode=="fetch-retry"?2u:1u)&&launches==(fetchMode?0u:mode=="page-retry"?2u:1u),"No duplicate fetch or browser launch escapes the update workflow");
}
static void available(bool dark,const std::string& mode){
 uiDark=dark;Hold shell;std::atomic_uint launches=0;int saves=0,downloads=0,stage=0;Json saved;std::string failure;const auto deadline=GetTickCount64()+15000;const DWORD caller=GetCurrentThreadId();
 UpdateManifest manifest;manifest.version="99.0";manifest.setupSize=12345;manifest.notes=page;
 formRefreshPageLauncher=[&](const std::string& address){if(address!=page)throw std::runtime_error("Changed signed release notes");++launches;shell.run();if(mode=="notes-failure")throw std::runtime_error("Owned release notes failure");};
 tick=[&]{auto window=named(L"Update available");if(!window)return;try{
  if(GetTickCount64()>deadline||shell.expired)throw std::runtime_error("Owned available-update deadline");auto notes=button(window,L"Release notes"),install=button(window,L"Download and install"),skip=button(window,L"Skip this version"),later=button(window,L"Later");
  if(stage==0&&notes&&install&&skip&&later){removePolling(window);auto startup=button(window,L"Check for updates at startup");check(startup&&IsWindowEnabled(install)&&IsWindowEnabled(skip)&&IsWindowEnabled(later),"A verified available update retains its explicit user actions");SendMessageW(startup,BM_CLICK,0,0);stage=1;
   if(mode=="install")SendMessageW(install,BM_CLICK,0,0);else if(mode=="skip")SendMessageW(skip,BM_CLICK,0,0);else if(mode=="later")SendMessageW(later,BM_CLICK,0,0);else SendMessageW(notes,BM_CLICK,0,0);return;
  }
  if(stage==1&&shell.entered){
   check(shell.thread!=caller&&launches==1&&!IsWindowEnabled(notes)&&!IsWindowEnabled(install)&&!IsWindowEnabled(skip)&&IsWindowEnabled(later),"Opening signed release notes leaves Later available and holds install/skip until handoff acknowledgement");
   SendMessageW(window,WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(install),BN_CLICKED),reinterpret_cast<LPARAM>(install));SendMessageW(window,WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(skip),BN_CLICKED),reinterpret_cast<LPARAM>(skip));check(saves==0&&downloads==0,"Disabled install and skip commands cannot accept actions during the page handoff");
   const auto begun=GetTickCount64();SendMessageW(later,BM_CLICK,0,0);check(GetTickCount64()-begun<250&&IsWindow(window)&&saves==0&&!shell.expired,"Later remains responsive and does not persist before accepted notes work settles");stage=2;shell.open();return;
  }
  if(stage==2&&mode=="notes-failure"&&contains(window,L"Owned release notes failure")){auto close=button(window,L"Close");check(close&&IsWindowEnabled(close)&&saves==0,"Release-notes failure must be acknowledged before Later persists its choice");stage=3;SendMessageW(close,BM_CLICK,0,0);}
 }catch(const std::exception& e){failure=e.what();shell.open();SendMessageW(window,WM_CLOSE,0,0);}};
 auto id=SetTimer(nullptr,0,10,timer);check(id!=0,"Create owned available-update inspection timer");
 try{showUpdateAvailableDialog(nullptr,manifest,Json{{"CheckForUpdates",true}},[&](const Json& next){++saves;saved=next;},[&]{++downloads;});}catch(...){KillTimer(nullptr,id);tick={};formRefreshPageLauncher={};shell.open();throw;}
 KillTimer(nullptr,id);tick={};formRefreshPageLauncher={};const bool notes=mode.rfind("notes-",0)==0;
 check(failure.empty()&&!shell.expired&&stage==(mode=="notes-failure"?3:notes?2:1),"Available-update actions settle through owned messages without polling or abandoned browser work");
 check(saves==1&&!yes(saved,"CheckForUpdates",true)&&downloads==(mode=="install"?1:0),"The startup preference persists once and only explicit Download invokes the mocked installer path");check((mode=="skip")==(str(saved,"SkippedUpdateVersion")==manifest.version)&&launches==(notes?1u:0u),"Only Skip records the current version and notes launch exactly once when requested");
}
class UpdateOwnedApplication:public CWinApp {int result=1;public:BOOL InitInstance()override{CWinApp::InitInstance();INITCOMMONCONTROLSEX controls{sizeof(controls),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&controls);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);
 try{if(!args||argc!=2)throw std::runtime_error("Pass a fresh output folder");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}fs::create_directories(output);for(bool dark:{false,true}){for(const std::string mode:{"fetch-close","fetch-ready","fetch-retry","page-close","page-failure","page-retry"})manual(dark,mode);for(const std::string mode:{"notes-close","notes-failure","install","skip","later"})available(dark,mode);}result=0;}catch(const std::exception& e){updateFailure=e.what();}if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",updateFailure},{"realBrowserLaunched",false},{"installerStarted",false}}.dump(2),false);return FALSE;}
 int ExitInstance()override{AfxOleTerm(FALSE);return result;}
};UpdateOwnedApplication application;
}
