// Full production Add URL -> File Info -> saved-file flow, using a private
// catalog and a 4 KiB loopback response. No presentation or transfer mocks.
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
static std::wstring caption(HWND window){wchar_t value[2048]{};GetWindowTextW(window,value,2048);return value;}
static HWND named(HWND parent,const wchar_t* name){for(auto window=GetWindow(parent,GW_CHILD);window;window=GetWindow(window,GW_HWNDNEXT))if(caption(window)==name)return window;return nullptr;}
static HWND dialog(const wchar_t* name,bool prefix=false){struct Query{const wchar_t* name;bool prefix;HWND found=nullptr;}query{name,prefix};EnumThreadWindows(GetCurrentThreadId(),[](HWND window,LPARAM context)->BOOL{auto& q=*reinterpret_cast<Query*>(context);const auto value=caption(window);if((q.prefix?value.rfind(q.name,0)==0:value==q.name)&&IsWindowVisible(window)){q.found=window;return FALSE;}return TRUE;},reinterpret_cast<LPARAM>(&query));return query.found;}
static bool exactByteLabel(HWND parent){for(auto window=GetWindow(parent,GW_CHILD);window;window=GetWindow(window,GW_HWNDNEXT))if(caption(window).find(L"4096 bytes")!=std::wstring::npos)return true;return false;}
struct AddressDownloadCase {
 Manager& manager;HeldSizeOrigin& origin;HWND owner=nullptr,info=nullptr;FileInfoDisplaySnapshotPtr view;JobPtr job;int stage=0;bool started=false;ULONGLONG began=GetTickCount64();
 void tick(){
  if(started)return;if(GetTickCount64()-began>20000)throw std::runtime_error("Add URL complete-download check timed out.");
  if(stage==0){
   auto addressDialog=dialog(L"Enter new address to download",true);if(!addressDialog)return;
   auto address=FindWindowExW(addressDialog,nullptr,L"COMBOBOX",nullptr),ok=named(addressDialog,L"O&K");if(!address||!ok||!IsWindowEnabled(ok))return;
   check(caption(address)==wide(origin.url()),"The actual Add URL field contains the selected local file address");
   check(manager.jobs.empty()&&origin.requests==0,"Opening Add URL does not create a download or spend its response");stage=1;observations["addressAcceptedMs"]=GetTickCount64()-began;
   SendMessageW(addressDialog,WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(ok),BN_CLICKED),reinterpret_cast<LPARAM>(ok));return;
  }
  if(stage==1){
   if(!info||!IsWindowVisible(info)||!view)return;
   check(dialog(L"Enter new address to download",true)==nullptr,"Accepted Add URL closes before the real File Info dialog is presented");
   check(!IsWindowVisible(owner),"The manual handoff leaves its hidden main owner hidden");
   check(!manager.fileInfoDecisionPending&&view->member&&str(view->data,"Url")==origin.url(),"The acknowledged job reaches actual File Info after the accepted-command guard releases");
   job=view->job;check(job!=nullptr,"File Info identifies the actual accepted download");observations["fileInfoObservedMs"]=GetTickCount64()-began;origin.allowHeaders();stage=2;return;
  }
  if(stage==2&&num(view->data,"Size",-1)==4096){
   check(exactByteLabel(info)&&num(view->data,"Received")==0,"The real File Info controls show 4096 bytes before any body bytes arrive");
   check(origin.requests==1&&origin.heads==0,"Manual Add URL size discovery reuses its selected GET without a metadata HEAD");
   check(!fs::exists(job->target()),"The destination is not published before Start");observations["shownSizeBeforeBody"]=4096;origin.allowBody();stage=3;return;
  }
  if(stage==3&&num(view->data,"Received")==4096){
   {std::unique_lock lock(manager.mutex,std::try_to_lock);if(!lock.owns_lock())return;
    const auto found=job->data.find("CompletedPrefetch");if(found==job->data.end()||num(*found,"Version")!=1||num(*found,"Size",-1)!=4096)return;
    check(manager.isActive(job)&&yes(job->data,"ConfirmationPending")&&num(job->data,"Received")==4096,"All 4096 bytes are retained by the real completed-prefetch receipt before Start");
   }
   auto start=named(info,L"&Start Download");if(!start||!IsWindowEnabled(start))return;
   check(exactByteLabel(info)&&origin.requests==1&&!fs::exists(job->target()),"The same size remains visible after complete prefetch and before publication");
   observations["shownSizeBeforeStart"]=4096;observations["receivedBytesBeforeStart"]=4096;started=true;
   SendMessageW(info,WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(start),BN_CLICKED),reinterpret_cast<LPARAM>(start));
  }
 }
};
static AddressDownloadCase* active=nullptr;
static void CALLBACK inspect(HWND,UINT,UINT_PTR,DWORD){if(!active)return;try{active->tick();}catch(const std::exception& error){failure=error.what();active->started=true;active->origin.allowHeaders();active->origin.allowBody();if(auto window=dialog(L"UDM"))PostMessageW(window,WM_CLOSE,0,0);if(active->info)PostMessageW(active->info,WM_CLOSE,0,0);if(auto window=dialog(L"Enter new address to download",true))PostMessageW(window,WM_CLOSE,0,0);}}
class DownloadOwner:public CFrameWnd {void PostNcDestroy()override{}};
class AddAddressDownloadApplication:public CWinApp {
 int result=1;
public:BOOL InitInstance()override{
 CWinApp::InitInstance();INITCOMMONCONTROLSEX controls{sizeof(controls),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&controls);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);
 try{
  if(!args||argc!=3)throw std::runtime_error("Pass a fresh output folder and light/dark.");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required.");}fs::create_directories(output);const bool dark=std::wstring(args[2])==L"dark";uiDark=useDarkUi(dark,windowsHighContrast());observations["darkMode"]=uiDark;
  WSADATA sockets{};if(WSAStartup(MAKEWORD(2,2),&sockets))throw std::runtime_error("Cannot start local download origin.");struct Wsa{~Wsa(){WSACleanup();}}wsa;HeldSizeOrigin origin(true);
  Manager manager(output/L"catalog");auto settings=manager.state["Settings"];settings["DownloadFolder"]=utf8((output/L"files").native());settings["CategoryFolders"]=false;settings["PrefetchFileInfo"]=true;settings["UseBrowserProxy"]=false;settings["Retries"]=0;settings["SuppressCompletionDialog"]=true;settings["SuppressProgressDialog"]=true;settings["ClipboardMonitor"]=false;settings["Sound"]=false;manager.setSettings(settings);
  DownloadOwner owner;check(owner.Create(nullptr,L"Private Add URL full-download owner",WS_OVERLAPPEDWINDOW,CRect(0,0,80,80))!=FALSE,"Create the hidden private main owner");m_pMainWnd=&owner;
  AddressDownloadCase state{manager,origin,owner.GetSafeHwnd()};active=&state;fileInfoDisplayTestRendered=[&](CWnd& window,FileInfoDisplaySnapshotPtr view){state.info=window.GetSafeHwnd();state.view=std::move(view);};
  struct Reset{~Reset(){active=nullptr;fileInfoDisplayTestRendered={};}}reset;
  check(!addAddressTestPresent,"The Add URL to File Info presentation path is not mocked");
  const auto timer=SetTimer(nullptr,0,15,inspect);check(timer!=0,"Create a UI observation timer without replacing production handlers");
  try{addAddress(&owner,manager,origin.url());}catch(...){origin.allowHeaders();origin.allowBody();KillTimer(nullptr,timer);throw;}KillTimer(nullptr,timer);
  check(failure.empty(),failure.empty()?"The complete Add URL and File Info sequence finished":failure.c_str());check(state.started&&state.stage==3&&state.job,"Start was accepted through the real File Info button");check(!IsWindow(state.info),"The accepted File Info dialog closes through its ordinary decision path");
  const auto deadline=GetTickCount64()+8000;bool complete=false;while(GetTickCount64()<deadline){manager.tick();{Lock lock(manager.mutex);complete=!manager.isActive(state.job)&&str(state.job->data,"Status")=="Complete";}if(complete)break;Sleep(1);}
  check(complete,"The accepted download completes and retires its active transfer");
  check(fs::file_size(state.job->target())==4096&&readText(state.job->target(),4097)==origin.payload,"The saved file contains every expected byte and matches the pre-Start size exactly");
  check(origin.requests==1&&origin.heads==0&&manager.jobs.size()==1,"The whole manual workflow adds one download and uses one GET with no HEAD");
  manager.stop();const auto saved=Json::parse(readText(manager.root/L"state.json"));check(saved["Downloads"].size()==1&&str(saved["Downloads"][0],"Status")=="Complete"&&num(saved["Downloads"][0],"Received")==4096,"The final complete download is saved in the actual private catalog");
  observations["finalFileSize"]=fs::file_size(state.job->target());observations["wireRequests"]=origin.requests.load();observations["headRequests"]=origin.heads.load();m_pMainWnd=nullptr;owner.DestroyWindow();result=0;
 }catch(const std::exception& error){failure=error.what();m_pMainWnd=nullptr;}
 if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",failure},{"observations",observations},{"networkPayloadBytes",4096},{"presentationMocked",false},{"transferMocked",false}}.dump(2),false);return FALSE;
 }
 int ExitInstance()override{AfxOleTerm(FALSE);return result;}
};AddAddressDownloadApplication application;
}
