// Uses only this process's private catalog, dialogs and 4 KiB loopback origin.
#define UDM_TOOLBAR_COMPONENT_TEST
#include <afxwin.h>
#include <afxcmn.h>
#include <afxdlgs.h>
#include <afxole.h>
#include <atlimage.h>
#include "Ui.hpp"
#include "FileInfoSizeFixture.hpp"
namespace udm {
static Json checks=Json::array(),observations=Json::object();static std::string failure;static fs::path output;
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
static std::wstring caption(HWND window){wchar_t value[1024]{};GetWindowTextW(window,value,1024);return value;}
static HWND child(HWND parent,const wchar_t* name){for(auto window=GetWindow(parent,GW_CHILD);window;window=GetWindow(window,GW_HWNDNEXT))if(caption(window)==name)return window;return nullptr;}
static bool sizeLabel(HWND parent){for(auto window=GetWindow(parent,GW_CHILD);window;window=GetWindow(window,GW_HWNDNEXT))if(caption(window).find(L"4096 bytes")!=std::wstring::npos)return true;return false;}
struct SizeSignalCase {
 Manager& manager;JobPtr job;HeldSizeOrigin& origin;HWND window=nullptr;FileInfoDisplaySnapshotPtr view;int stage=0;bool done=false;ULONGLONG started=GetTickCount64(),released=0;
 void tick(){
  if(done)return;if(GetTickCount64()-started>20000)throw std::runtime_error("File Info event-only test timed out.");if(!window||!view)return;
  if(stage==0){
   check(num(view->data,"Size",-1)<0&&origin.requests<=1,"The real File Info dialog first renders before the selected response headers arrive");
   check(IsWindowVisible(window),"File Info is visible before the held network response is released");released=GetTickCount64();origin.allowHeaders();stage=1;
  }else if(stage==1&&num(view->data,"Size",-1)==4096){
   check(sizeLabel(window),"Production controls show the response size through task notifications with the recurring timer disabled");
   check(num(view->data,"Received")==0&&!fs::exists(job->target()),"The displayed 4096-byte size precedes all body bytes and Start");
   check(origin.requests==1&&origin.heads==0,"The dialog obtains its size from the selected GET without an extra HEAD");observations["headerReleaseToRenderedSizeMs"]=GetTickCount64()-released;origin.allowBody();stage=2;
  }else if(stage==2&&num(view->data,"Received")==4096){
   const auto start=child(window,L"&Start Download");if(!start||!IsWindowEnabled(start))return;
   check(sizeLabel(window)&&origin.requests==1,"The complete prefetched body keeps the same size visible before confirmation");
   observations["shownSizeBeforeStart"]=4096;done=true;SendMessageW(start,BM_CLICK,0,0);
  }
 }
};
static SizeSignalCase* active=nullptr;
static void CALLBACK inspect(HWND,UINT,UINT_PTR,DWORD){if(!active)return;try{active->tick();}catch(const std::exception& error){failure=error.what();active->done=true;active->origin.allowHeaders();active->origin.allowBody();if(active->window)PostMessageW(active->window,WM_CLOSE,0,0);}}
class SizeSignalOwner:public CFrameWnd {void PostNcDestroy()override{}};
class SizeSignalApplication:public CWinApp {
 int result=1;
public:BOOL InitInstance()override{
 CWinApp::InitInstance();INITCOMMONCONTROLSEX controls{sizeof(controls),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&controls);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);
 try{
  if(!args||argc!=3)throw std::runtime_error("Pass a fresh output folder and light or dark.");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required.");}fs::create_directories(output);const bool dark=std::wstring(args[2])==L"dark";uiDark=useDarkUi(dark,windowsHighContrast());observations["darkMode"]=uiDark;
  WSADATA sockets{};if(WSAStartup(MAKEWORD(2,2),&sockets))throw std::runtime_error("Cannot start loopback origin.");struct Wsa{~Wsa(){WSACleanup();}}wsa;HeldSizeOrigin origin(true);
  Manager manager(output/L"catalog");auto prefs=manager.state["Settings"];prefs["PrefetchFileInfo"]=true;prefs["CategoryFolders"]=false;prefs["UseBrowserProxy"]=false;prefs["Retries"]=0;prefs["SuppressCompletionDialog"]=true;prefs["SuppressProgressDialog"]=true;prefs["Sound"]=false;prefs["ClipboardMonitor"]=false;prefs["DarkMode"]=dark;manager.setSettings(prefs);
  auto job=manager.add(origin.url(),utf8((output/L"files").native()),"signal.bin","Main queue",true);job->data["Connections"]=1;manager.save();SizeSignalOwner owner;check(owner.Create(nullptr,L"Owned File Info size test",WS_OVERLAPPEDWINDOW,CRect(0,0,80,80))!=FALSE,"Create the hidden native owner");m_pMainWnd=&owner;
  SizeSignalCase state{manager,job,origin};active=&state;fileInfoDisplayTestRendered=[&](CWnd& dialog,FileInfoDisplaySnapshotPtr view){state.window=dialog.GetSafeHwnd();state.view=std::move(view);dialog.KillTimer(Form::pulseTimer);};
  struct Reset{~Reset(){active=nullptr;fileInfoDisplayTestRendered={};}}reset;
  const auto timer=SetTimer(nullptr,0,15,inspect);check(timer!=0,"Create an observation-only timer that never requests a display read");bool accepted=false;
  try{accepted=downloadInfo(&owner,manager,job);}catch(...){KillTimer(nullptr,timer);throw;}KillTimer(nullptr,timer);check(failure.empty(),failure.empty()?"Event-only inspection completed":failure.c_str());check(state.done&&state.stage==2&&accepted,"The ordinary Start action accepts the event-updated File Info dialog");
  const auto deadline=GetTickCount64()+8000;bool complete=false;while(GetTickCount64()<deadline){manager.tick();{Lock lock(manager.mutex);complete=!manager.isActive(job)&&str(job->data,"Status")=="Complete";}if(complete)break;Sleep(1);}
  check(complete,"The accepted native transfer completes publication");check(fs::file_size(job->target())==4096&&readText(job->target(),4097)==origin.payload,"The complete saved file matches the 4096-byte size shown before Start");check(origin.requests==1&&origin.heads==0,"The full dialog-to-file workflow uses exactly one GET");observations["finalFileSize"]=fs::file_size(job->target());observations["wireRequests"]=origin.requests.load();observations["headRequests"]=origin.heads.load();manager.stop();m_pMainWnd=nullptr;owner.DestroyWindow();result=0;
 }catch(const std::exception& error){failure=error.what();m_pMainWnd=nullptr;}
 if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",failure},{"observations",observations},{"recurringDisplayTimerDisabled",true},{"maximumNetworkPayloadBytes",4096}}.dump(2),false);return FALSE;
 }
 int ExitInstance()override{AfxOleTerm(FALSE);return result;}
};SizeSignalApplication sizeSignalApplication;
}
