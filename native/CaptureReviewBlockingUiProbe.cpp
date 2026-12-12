// Diagnostic only: operate this fixture's own windows, never installed apps.
#define UDM_TOOLBAR_COMPONENT_TEST
#include <afxwin.h>
#include <afxcmn.h>
#include <afxdlgs.h>
#include <afxole.h>
#include <atlimage.h>
#include "Ui.hpp"
#include "CaptureTransactions.hpp"
#include "BrowserAdmissionContext.hpp"
#include <future>
namespace udm {
static fs::path output;static Json checks=Json::array();static std::string failure;
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
static std::wstring label(HWND w){wchar_t s[2048]{};GetWindowTextW(w,s,2048);return s;}
static std::string token(){auto s=guid();for(int p:{20,16,12,8})s.insert(p,"-");return std::to_string(epoch())+"-"+s;}
struct Probe{HWND owner;DWORD thread;ULONGLONG began=0,visibleAt=0;std::atomic_bool released=false,visibleWhileHeld=false;bool finished=false;};
static Probe* active=nullptr;
static void CALLBACK inspect(HWND,UINT,UINT_PTR,DWORD){if(!active||active->finished)return;HWND dialog=nullptr;EnumThreadWindows(active->thread,[](HWND w,LPARAM p)->BOOL{if(label(w)==L"Review captured download"&&IsWindowVisible(w)){*reinterpret_cast<HWND*>(p)=w;return FALSE;}return TRUE;},reinterpret_cast<LPARAM>(&dialog));if(!dialog)return;active->visibleAt=GetTickCount64();active->finished=true;for(auto w=GetWindow(dialog,GW_CHILD);w;w=GetWindow(w,GW_HWNDNEXT))if(label(w)==L"Later"){SendMessageW(w,BM_CLICK,0,0);return;}SendMessageW(dialog,WM_CLOSE,0,0);}
class Owner:public CFrameWnd{void PostNcDestroy()override{}};
class Application:public CWinApp{int result=1;public:BOOL InitInstance()override{CWinApp::InitInstance();INITCOMMONCONTROLSEX c{sizeof(c),ICC_WIN95_CLASSES};InitCommonControlsEx(&c);AfxOleInit();int argc;auto argv=CommandLineToArgvW(GetCommandLineW(),&argc);Json observations=Json::array();
 try{if(argc!=2)throw std::runtime_error("Fresh output required");output=fs::absolute(argv[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Output already exists");}fs::create_directories(output);
  for(bool dark:{false,true}){
   MSG msg;while(PeekMessageW(&msg,nullptr,WM_QUIT,WM_QUIT,PM_REMOVE)){}uiDark=useDarkUi(dark,windowsHighContrast());auto folder=output/(dark?L"dark":L"light");Manager manager(folder/L"state");manager.state["Settings"]["PrefetchFileInfo"]=false;manager.state["Settings"]["CategoryFolders"]=false;manager.state["Settings"]["DownloadFolder"]=utf8((folder/L"files").wstring());auto original=manager.add("https://example.invalid/original/file.bin","","file.bin","Main queue",true);original->data["Status"]="Paused";manager.save();manager.beginAddressRefresh(original);auto id=token();prepareCapture(manager,{{"captureToken",id},{"download",{{"action","add"},{"url","https://example.invalid/captured/file.bin"},{"filename","file.bin"}}}});manager.configure(original,{{"Url","https://example.invalid/edited/file.bin"}});{BrowserAdmissionContext context;check(str(manager.commitBrowserCapture(id),"status")=="review","The probe uses a canonical retained captured-link review");}
   Owner owner;check(owner.Create(nullptr,L"Private review probe owner",WS_OVERLAPPEDWINDOW,CRect(0,0,100,100))!=FALSE,"Create a hidden owner for this fixture only");m_pMainWnd=&owner;Probe state{owner.GetSafeHwnd(),GetCurrentThreadId()};std::promise<void> held;auto locked=held.get_future();
   auto holder=std::async(std::launch::async,[&]{Lock lock(manager.mutex);held.set_value();const auto until=GetTickCount64()+500;while(GetTickCount64()<until){EnumThreadWindows(state.thread,[](HWND w,LPARAM p)->BOOL{auto& s=*reinterpret_cast<Probe*>(p);wchar_t cls[32]{};GetClassNameW(w,cls,32);if(std::wstring(cls)==L"#32770"&&IsWindowVisible(w))s.visibleWhileHeld=true;return TRUE;},reinterpret_cast<LPARAM>(&state));Sleep(2);}state.released=true;});
   check(locked.wait_for(std::chrono::seconds(3))==std::future_status::ready,"Another worker owns the real download model before review construction");active=&state;state.began=GetTickCount64();const auto timer=SetTimer(nullptr,0,10,inspect);if(!timer)throw std::runtime_error("Review probe timer failure");const auto outcome=CaptureReviewDialog(manager,id,&owner).DoModal();KillTimer(nullptr,timer);active=nullptr;holder.get();
   check(state.finished&&outcome==IDCANCEL&&state.released,"The real review form eventually appears and its own Later button closes it");check(!state.visibleWhileHeld&&state.visibleAt-state.began>=400,"Current review construction cannot show the native form while another worker holds the model");check(!IsWindowVisible(owner.GetSafeHwnd())&&!manager.browserCaptureReview(id).is_null(),"The diagnostic leaves its hidden owner and retained request intact");observations.push_back({{"theme",dark?"dark":"light"},{"controlledModelHoldMilliseconds",500},{"requestToVisibleControlMilliseconds",state.visibleAt-state.began},{"visibleBeforeModelRelease",state.visibleWhileHeld.load()},{"blockingObserved",true}});m_pMainWnd=nullptr;owner.DestroyWindow();manager.stop();
  }result=0;
 }catch(const std::exception& e){failure=e.what();active=nullptr;m_pMainWnd=nullptr;}if(argv)LocalFree(argv);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"observations",observations},{"error",failure},{"diagnosticOnly",true},{"productAcceptance",false},{"pairedIdmAcceptance",false},{"externalAppsControlled",false}}.dump(2),false);return FALSE;}int ExitInstance()override{AfxOleTerm(FALSE);return result;}};Application app;
}
