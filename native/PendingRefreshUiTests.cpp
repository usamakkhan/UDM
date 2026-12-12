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
static Json checks=Json::array();static std::string failure;static fs::path output;
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
static std::wstring label(HWND w){wchar_t s[2048]{};GetWindowTextW(w,s,2048);return s;}
static HWND named(HWND parent,const wchar_t* name){for(auto w=GetWindow(parent,GW_CHILD);w;w=GetWindow(w,GW_HWNDNEXT))if(label(w)==name)return w;return nullptr;}
static std::string token(){auto s=guid();for(int p:{20,16,12,8})s.insert(p,"-");return std::to_string(epoch())+"-"+s;}
static Json request(const char* v){return {{"action","add"},{"url",std::string("https://example.invalid/")+v+"/file.bin"},{"filename","file.bin"}};}
struct Case {std::string mode;HWND owner,window=nullptr,address=nullptr;std::function<void()> release;int stage=0;bool done=false;ULONGLONG began=GetTickCount64();
 void tick(){if(done)return;if(GetTickCount64()-began>15000)throw std::runtime_error("Refresh UI deadline");if(!window)EnumThreadWindows(GetCurrentThreadId(),[](HWND w,LPARAM p)->BOOL{if(label(w)==L"Refresh download address"&&IsWindowVisible(w)){reinterpret_cast<Case*>(p)->window=w;return FALSE;}return TRUE;},reinterpret_cast<LPARAM>(this));if(!window)return;
  auto save=named(window,L"Save address"),resume=named(window,L"Save and resume");
  if(stage==0){for(auto w=GetWindow(window,GW_CHILD);w;w=GetWindow(w,GW_HWNDNEXT))if(GetWindowLongPtrW(w,GWL_STYLE)&ES_MULTILINE){wchar_t cls[32]{};GetClassNameW(w,cls,32);if(std::wstring(cls)==L"Edit")address=w;}
   check(address&&label(address)==L"https://example.invalid/captured/file.bin","Actual refresh form displays the pending captured address");check(save&&resume&&!IsWindowEnabled(save)&&!IsWindowEnabled(resume),"Apply and Resume stay disabled before persistence resolves");check(!IsWindowVisible(owner)&&!IsWindowEnabled(owner),"The native modal leaves its hidden main owner hidden and disabled");stage=1;
   if(mode=="cancel"){SendMessageW(named(window,L"Cancel"),BM_CLICK,0,0);check(IsWindow(window),"Cancel does not destroy the form before pending ownership settles");done=true;release();return;}release();return;
  }
  if(stage==1&&mode=="retry"){auto retry=named(window,L"Retry save");if(!retry||!IsWindowVisible(retry)||!IsWindowEnabled(retry))return;check(label(address)==L"https://example.invalid/captured/file.bin"&&!IsWindowEnabled(save),"A failed save retains the same visible address without authorizing Apply");stage=2;SendMessageW(retry,BM_CLICK,0,0);return;}
  if(!IsWindowEnabled(save))return;check(label(address)==L"https://example.invalid/captured/file.bin","Accepted binding retains the pending address in the same native window");done=true;SendMessageW(save,BM_CLICK,0,0);
 }
};
static Case* active=nullptr;static void CALLBACK tick(HWND,UINT,UINT_PTR,DWORD){if(!active)return;try{active->tick();}catch(const std::exception& e){failure=e.what();active->done=true;active->release();if(active->window)SendMessageW(active->window,WM_CLOSE,0,0);}}
class Owner:public CFrameWnd{void PostNcDestroy()override{}};
class Application:public CWinApp{int result=1;public:BOOL InitInstance()override{CWinApp::InitInstance();INITCOMMONCONTROLSEX c{sizeof(c),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&c);AfxOleInit();int argc;auto argv=CommandLineToArgvW(GetCommandLineW(),&argc);
 try{if(argc!=2)throw std::runtime_error("Fresh directory required");output=fs::absolute(argv[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Output already exists");}fs::create_directories(output);
  for(bool dark:{false,true})for(const std::string mode:{"save","cancel","retry"}){MSG msg;while(PeekMessageW(&msg,nullptr,WM_QUIT,WM_QUIT,PM_REMOVE)){}uiDark=useDarkUi(dark,windowsHighContrast());auto folder=output/wide(std::string(dark?"dark-":"light-")+mode);Manager manager(folder/L"state");manager.state["Settings"]["PrefetchFileInfo"]=false;manager.state["Settings"]["CategoryFolders"]=false;manager.state["Settings"]["DownloadFolder"]=utf8((folder/L"files").wstring());manager.state["Settings"]["DuplicatePolicy"]="Existing";auto job=manager.receive(request("old"));job->data["Status"]="Paused";job->data["Received"]=7;manager.save();atomicText(job->target(),"partial",false);auto digest=fileHash(job->target());manager.beginAddressRefresh(job);auto id=token();prepareCapture(manager,{{"captureToken",id},{"download",request("captured")}});
   std::promise<void> entered,release;auto ready=entered.get_future();auto gate=release.get_future().share();bool released=false;const auto open=[&]{if(!released){released=true;release.set_value();}};std::future<Json> producer;struct Release{std::function<void()> f;~Release(){f();}} guard{open};
   producer=std::async(std::launch::async,[&]{BrowserAdmissionContext context(true,nullptr,nullptr,true);try{return manager.commitBrowserCapture(id,[&](const char* phase){if(std::string(phase)=="temporary-flushed"){entered.set_value();if(gate.wait_for(std::chrono::seconds(15))!=std::future_status::ready)throw std::runtime_error("UI gate timeout");if(mode=="retry")throw std::runtime_error("Owned UI save rejection");}});}catch(const std::exception& e){return Json{{"failure",e.what()}};}});
   check(ready.wait_for(std::chrono::seconds(6))==std::future_status::ready,"Native UI test holds the real admission write");auto previews=manager.tryPendingRefreshViews();check(previews&&previews->size()==1,"A real pending refresh preview is available");Owner owner;check(owner.Create(nullptr,L"Owned refresh fixture",WS_OVERLAPPEDWINDOW,CRect(0,0,100,100))!=FALSE,"Create private hidden refresh owner");m_pMainWnd=&owner;Case state{mode,owner.GetSafeHwnd(),nullptr,nullptr,open};active=&state;auto timer=SetTimer(nullptr,0,15,tick);if(!timer)throw std::runtime_error("UI timer failure");const auto accepted=refreshDownloadAddress(&owner,manager,{},false,DownloadRefreshMode::AllowResume,nullptr,previews->front());KillTimer(nullptr,timer);active=nullptr;open();producer.get();if(!failure.empty())throw std::runtime_error(failure);check(state.done&&accepted==(mode!="cancel"),"Native refresh Save, Cancel or Retry completes through the actual controls");check(str(job->data,"Url")==std::string("https://example.invalid/")+(mode=="cancel"?"old":"captured")+"/file.bin","Only explicit Save changes the original address");check(manager.jobs.size()==1&&num(job->data,"Received")==7&&fileHash(job->target())==digest,"Native workflow preserves original partial bytes and history");check(!IsWindowVisible(owner.GetSafeHwnd()),"Main owner remains hidden after the refresh dialog closes");m_pMainWnd=nullptr;owner.DestroyWindow();manager.stop();
  }result=0;
 }catch(const std::exception& e){failure=e.what();m_pMainWnd=nullptr;}if(argv)LocalFree(argv);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",failure}}.dump(2),false);return FALSE;}int ExitInstance()override{AfxOleTerm(FALSE);return result;}};Application app;
}
