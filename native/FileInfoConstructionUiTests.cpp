// Exercises only this process's private File Info form and catalog. No HTTP
// request is allowed or needed for initial metadata/read/cancel behavior.
#define UDM_TOOLBAR_COMPONENT_TEST
#define UDM_CAPTURE_PRESENTATION_COMPONENT_TEST
#include <afxwin.h>
#include <afxcmn.h>
#include <afxdlgs.h>
#include <afxole.h>
#include <atlimage.h>
#include "Ui.hpp"
#include "FileInfoSizeFixture.hpp"
#include <future>
namespace udm {
static Json checks=Json::array(),observations=Json::object();static std::string failure;static fs::path output;
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
static std::wstring caption(HWND window){wchar_t value[2048]{};GetWindowTextW(window,value,2048);return value;}
static HWND named(HWND parent,const wchar_t* name){for(auto window=GetWindow(parent,GW_CHILD);window;window=GetWindow(window,GW_HWNDNEXT))if(caption(window)==name)return window;return nullptr;}
static bool hasText(HWND parent,const wchar_t* value){for(auto window=GetWindow(parent,GW_CHILD);window;window=GetWindow(window,GW_HWNDNEXT))if(caption(window).find(value)!=std::wstring::npos)return true;return false;}
static HWND infoDialog(){HWND found=nullptr;EnumThreadWindows(GetCurrentThreadId(),[](HWND window,LPARAM context)->BOOL{if(caption(window)==L"Download File Info"&&IsWindowVisible(window)){*reinterpret_cast<HWND*>(context)=window;return FALSE;}return TRUE;},reinterpret_cast<LPARAM>(&found));return found;}
struct ConstructionCase {
 Manager& manager;std::string mode;std::function<void()> release;std::atomic_bool& held;std::atomic_uint& reads;unsigned& builds;HWND window=nullptr;bool done=false;int stage=0;ULONGLONG began=GetTickCount64();
 void cancel(){const auto control=named(window,L"&Cancel");if(!control||!IsWindowEnabled(control))return;done=true;check(true,"Cancel is available in the current File Info state");SendMessageW(window,WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(control),BN_CLICKED),reinterpret_cast<LPARAM>(control));}
 void tick(){
  if(done)return;if(GetTickCount64()-began>15000)throw std::runtime_error("File Info construction check timed out.");if(!window)window=infoDialog();if(!window)return;
  if(mode=="warm"||mode=="media-warm"){
   if(!builds||!hasText(window,L"777 bytes"))return;
   check(builds==1&&reads==1,"The initial metadata result creates one full control cohort");
   unsigned typed=0;for(const auto& row:formInitializationTiming)if(str(row,"stage")=="typed-control-total")++typed;
   check(typed==2,"A ready initial result avoids constructing and destroying the two loading combos");observations["typedComboCreations"]=typed;
   if(mode=="media-warm"){auto form=dynamic_cast<Form*>(CWnd::FromHandlePermanent(window));RECT client{},button{};GetClientRect(window,&client);GetWindowRect(named(window,L"&Cancel"),&button);MapWindowPoints(nullptr,window,reinterpret_cast<POINT*>(&button),2);check(form&&client.bottom==form->rect(0,0,380,140).Height()&&button.bottom<=client.bottom,"Ready media metadata selects the shorter final form without clipping its footer buttons");observations["mediaClientHeight"]=client.bottom;}
   cancel();return;
  }
  if(mode=="retry"){
   if(stage==0){
    const auto retry=named(window,L"&Retry");if(!retry||!IsWindowVisible(retry)||!IsWindowEnabled(retry)||!hasText(window,L"Owned initial metadata failure"))return;
    check(reads==1&&builds==0,"An early preparation failure stays in the retryable loading form");check(!IsWindowEnabled(named(window,L"&Start Download")),"A failed initial preparation cannot accept incomplete download controls");stage=1;
    SendMessageW(window,WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(retry),BN_CLICKED),reinterpret_cast<LPARAM>(retry));return;
   }
   if(!builds||!hasText(window,L"777 bytes"))return;
   check(reads==2&&builds==1,"Retry uses a fresh owned read and builds the full form once");cancel();return;
  }
  if(stage==0){
   if(!held)return;
   check(builds==0&&hasText(window,L"Checking current download details"),"A genuinely pending read retains the visible loading form");
   check(!IsWindowEnabled(named(window,L"&Start Download")),"Start stays disabled while the initial read is pending");
   if(mode=="waiting-ready"||mode=="media-waiting-ready"){stage=1;release();return;}
   const auto control=named(window,L"&Cancel");check(control&&IsWindowEnabled(control),"A pending read can be cancelled without waiting on the UI thread");stage=1;
   SendMessageW(window,WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(control),BN_CLICKED),reinterpret_cast<LPARAM>(control));return;
  }
  if(mode=="waiting-ready"||mode=="media-waiting-ready"){
   if(!builds||!hasText(window,L"777 bytes"))return;
   check(reads==1&&builds==1,"The same pending reader transitions from loading to one complete form after release");
   if(mode=="media-waiting-ready"){auto form=dynamic_cast<Form*>(CWnd::FromHandlePermanent(window));RECT client{};GetClientRect(window,&client);check(form&&client.bottom==form->rect(0,0,380,140).Height(),"Delayed media metadata resizes the existing loading form to the same final media height");observations["mediaClientHeight"]=client.bottom;}
   cancel();return;
  }
  check(held&&manager.fileInfoDecisionPending&&IsWindow(window),"Cancellation retains its accepted command until the held reader acknowledges");
  check(!IsWindowEnabled(named(window,L"&Cancel")),"Repeated Cancel cannot abandon an in-flight cancellation");RedrawWindow(window,nullptr,nullptr,RDW_INVALIDATE|RDW_UPDATENOW);check(held,"The loading form repaints while cancellation joins its held reader");done=true;release();
 }
};
static ConstructionCase* active=nullptr;
static void CALLBACK inspect(HWND,UINT,UINT_PTR,DWORD){if(!active)return;try{active->tick();}catch(const std::exception& error){failure=error.what();active->done=true;active->release();if(active->window)PostMessageW(active->window,WM_CLOSE,0,0);}}
class ConstructionOwner:public CFrameWnd {void PostNcDestroy()override{}};
class ConstructionApplication:public CWinApp {
 int result=1;
public:BOOL InitInstance()override{
 CWinApp::InitInstance();INITCOMMONCONTROLSEX controls{sizeof(controls),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&controls);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);
 try{
  if(!args||argc!=4)throw std::runtime_error("Pass a fresh output folder, case and light/dark.");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required.");}fs::create_directories(output);const auto mode=utf8(args[2]);const bool dark=std::wstring(args[3])==L"dark";uiDark=useDarkUi(dark,windowsHighContrast());observations["mode"]=mode;observations["darkMode"]=uiDark;
  WSADATA sockets{};if(WSAStartup(MAKEWORD(2,2),&sockets))throw std::runtime_error("Cannot start the zero-request sentinel.");struct Wsa{~Wsa(){WSACleanup();}}wsa;HeldSizeOrigin origin;
  Manager manager(output/L"catalog");auto settings=manager.state["Settings"];settings["DownloadFolder"]=utf8((output/L"files").native());settings["CategoryFolders"]=false;settings["PrefetchFileInfo"]=false;settings["ClipboardMonitor"]=false;settings["Sound"]=false;manager.setSettings(settings);
  auto job=manager.add(origin.url(),utf8((output/L"files").native()),"fixture.bin","Main queue",true);job->data["Size"]=777;job->data["BrowserReportedDirectSize"]=777;job->data["BrowserReportedFileName"]="fixture.bin";job->data["RequiresRequestCapture"]=true;manager.save();
  if(mode.rfind("media-",0)==0){job->data.erase("RequiresRequestCapture");job->data["SourceUrl"]=origin.url();job->data["RequiresMediaCapture"]=true;job->data["FileName"]="media.mp4";job->data["Size"]=-1;job->data["ReportedMediaSize"]=777;job->video=std::make_shared<Job>(Json{{"Id",guid()},{"Url",origin.url()},{"Size",777},{"FileName","video.mp4"},{"Folder",utf8((output/L"files").native())},{"Status","Paused"}});manager.save();observations["mediaLayoutProjectionFixture"]=true;}
  std::promise<void> release;auto gate=release.get_future().share();std::atomic_bool held=false;std::atomic_uint reads=0;unsigned builds=0;const auto unblock=[&]{try{release.set_value();}catch(...) {}};
  struct Cleanup{std::function<void()> release;~Cleanup(){release();active=nullptr;fileInfoInitialTestObserver={};capturePresentationTrace={};}}cleanup{unblock};
  fileInfoInitialTestObserver=[&](const char* point){if(std::string(point)=="before-read"){++reads;if(mode=="retry"&&reads==1)throw std::runtime_error("Owned initial metadata failure");if(mode=="waiting-ready"||mode=="waiting-cancel"||mode=="media-waiting-ready"){held=true;gate.wait();held=false;}}};
  capturePresentationTrace=[&](const char* point){if(std::string(point)=="file-info-controls-start")++builds;};
  ConstructionOwner owner;check(owner.Create(nullptr,L"Private File Info construction owner",WS_OVERLAPPEDWINDOW,CRect(0,0,80,80))!=FALSE,"Create the private hidden dialog owner");m_pMainWnd=&owner;
  ConstructionCase state{manager,mode,unblock,held,reads,builds};active=&state;const auto timer=SetTimer(nullptr,0,15,inspect);check(timer!=0,"An observation-only timer inspects actual File Info controls");
  bool accepted=false;try{accepted=downloadInfo(&owner,manager,job);}catch(...){unblock();KillTimer(nullptr,timer);throw;}KillTimer(nullptr,timer);
  check(failure.empty(),failure.empty()?"The construction case finished":failure.c_str());check(state.done&&!accepted,"The ordinary Cancel path closes File Info without starting a transfer");check(!manager.fileInfoDecisionPending&&!manager.isActive(job)&&manager.jobs.size()==1,"Teardown joins the reader and decision without removing the existing download");
  check(origin.requests==0,"The actual sentinel origin receives no request while checking or cancelling initial metadata");observations["wireRequests"]=origin.requests.load();observations["fullControlBuilds"]=builds;observations["metadataReads"]=reads.load();observations["controlStages"]=formInitializationTiming;manager.stop();m_pMainWnd=nullptr;owner.DestroyWindow();result=0;
 }catch(const std::exception& error){failure=error.what();m_pMainWnd=nullptr;}
 if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",failure},{"observations",observations},{"realNetworkDownloads",0}}.dump(2),false);return FALSE;
 }
 int ExitInstance()override{AfxOleTerm(FALSE);return result;}
};ConstructionApplication application;
}
