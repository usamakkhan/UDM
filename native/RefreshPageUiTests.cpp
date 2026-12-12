#define UDM_TOOLBAR_COMPONENT_TEST
#include "Core.hpp"
#include "Ui.hpp"
#include <condition_variable>
namespace udm {
struct CatalogCheckpointTestAccess {static std::function<void(const char*)>& checkpoint(Manager& m){return m.catalogCheckpoint;}};
static Json checks=Json::array();static fs::path output;static std::string pageFailure;
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
static HWND named(const wchar_t* title){struct Query{const wchar_t* title;HWND found=nullptr;} query{title};EnumThreadWindows(GetCurrentThreadId(),[](HWND window,LPARAM data)->BOOL{auto& q=*reinterpret_cast<Query*>(data);wchar_t text[128]{};GetWindowTextW(window,text,128);if(!wcscmp(text,q.title))q.found=window;return TRUE;},reinterpret_cast<LPARAM>(&query));return query.found;}
static std::wstring textOf(HWND window){wchar_t value[4096]{};GetWindowTextW(window,value,4096);return value;}
static bool contains(HWND window,const wchar_t* value){for(auto child=GetWindow(window,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT))if(textOf(child).find(value)!=std::wstring::npos)return true;return false;}
struct Handoff {
 std::mutex mutex;std::condition_variable wake;bool released=false;std::atomic_bool entered=false,expired=false;std::atomic_uint launches=0;DWORD thread=0;std::string address;
 void open(){{std::lock_guard lock(mutex);released=true;}wake.notify_all();}
 void launch(const std::string& value,bool fail){address=value;thread=GetCurrentThreadId();++launches;entered=true;std::unique_lock lock(mutex);expired=!wake.wait_for(lock,std::chrono::seconds(8),[&]{return released;});if(expired)throw std::runtime_error("Owned handoff watchdog");if(fail)throw std::runtime_error("Owned asynchronous page failure");}
 ~Handoff(){open();}
};
static std::function<void()> tick;
static void CALLBACK timer(HWND,UINT,UINT_PTR,DWORD){if(tick)tick();}
static void run(){
 for(bool dark:{false,true})for(const std::string mode:{"direct","media","failure","save-failure"}){
  uiDark=dark;Manager manager(output/wide(mode+(dark?"-dark":"-light")));auto prefs=manager.state["Settings"];prefs["PrefetchFileInfo"]=false;prefs["CategoryFolders"]=false;manager.setSettings(prefs);
  auto job=manager.add("https://example.invalid/owned-page.bin",utf8((manager.root/L"files").wstring()),"owned-page.bin","Main queue",true);job->data["DownloadPage"]="https://example.invalid/owned-page";
  if(mode=="media"){job->data["SourceUrl"]="https://example.invalid/owned-video";job->data["ProtectedSabr"]=protect(Json{{"video",{{"id","137"}}},{"audio",{{"id","140"}}}}.dump());}
  manager.save();Handoff handoff,saveHold;bool saveAppliedOnUi=false;std::atomic_bool saveFinished=false;const DWORD caller=GetCurrentThreadId();const auto deadline=GetTickCount64()+15000;int stage=0;std::string failure;
  formRefreshPageLauncher=[&](const std::string& address){handoff.launch(address,(mode=="failure"||mode=="save-failure"));};
  downloadRefreshTestObserver=[&](const char* phase){if(std::string(phase)=="saved")saveFinished=true;};
  tick=[&]{auto window=named(mode=="media"?L"Refresh media session":L"Refresh download address");if(!window)return;
   try{
    if(GetTickCount64()>deadline||handoff.expired)throw std::runtime_error("Owned recovery page deadline");
    if(stage==0&&handoff.entered){
     check(handoff.thread!=caller&&handoff.launches==1,"The actual recovery dialog hands its page to an owned background worker once");
     auto open=FindWindowExW(window,nullptr,L"Button",mode=="media"?L"Open video page":L"Open page"),cancel=FindWindowExW(window,nullptr,L"Button",L"Cancel");
     check(open&&cancel&&!IsWindowEnabled(open)&&IsWindowEnabled(cancel),"Pending browser handoff disables duplicate Open while keeping Cancel available");
     SendMessageW(window,WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(open),BN_CLICKED),reinterpret_cast<LPARAM>(open));
     check(handoff.launches==1,"A duplicate Open command cannot replace or repeat the accepted browser handoff");
     KillTimer(window,Form::pulseTimer);MSG pending{};while(PeekMessageW(&pending,window,WM_TIMER,WM_TIMER,PM_REMOVE)){}
     auto form=dynamic_cast<Form*>(CWnd::FromHandlePermanent(window));check(form!=nullptr,"The owned recovery window remains targetable during Windows handoff");form->Invalidate();form->UpdateWindow();
     if(mode=="save-failure"){
      CatalogCheckpointTestAccess::checkpoint(manager)=[&](const char* phase){if(std::string(phase)=="temporary-flushed")saveHold.launch("checkpoint",false);};
      auto first=FindWindowExW(window,nullptr,L"Edit",nullptr);auto address=FindWindowExW(window,first,L"Edit",nullptr);auto save=FindWindowExW(window,nullptr,L"Button",L"Save address");
      check(address&&save&&IsWindowEnabled(save),"An ordinary page handoff leaves explicit address Save available");SetWindowTextW(address,L"https://example.invalid/reviewed-new-address");SendMessageW(save,BM_CLICK,0,0);
     }
     const auto begun=GetTickCount64();SendMessageW(cancel,BM_CLICK,0,0);check(GetTickCount64()-begun<250&&IsWindow(window)&&!handoff.expired,"Cancel returns without joining a held Windows handoff on the window thread");
     check(!IsWindowEnabled(cancel),"A closing recovery dialog remains owned until its accepted page launch settles");
     stage=1;if(mode!="save-failure")handoff.open();return;
    }
    if(stage==1&&mode=="save-failure"&&saveHold.entered){handoff.open();stage=2;return;}
    if(stage==2&&mode=="save-failure"&&contains(window,L"Owned asynchronous page failure")){
     check(!saveFinished&&saveHold.entered&&!saveHold.expired,"Page failure remains visible while the previously accepted Save is still held");
     auto form=dynamic_cast<Form*>(CWnd::FromHandlePermanent(window));auto original=form->pulse;
     form->pulse=[&,form,original]{original();if(saveFinished&&form->taskPulseActive())saveAppliedOnUi=true;};
     stage=3;saveHold.open();return;
    }
    if(stage==3&&mode=="save-failure"&&saveAppliedOnUi){
     check(contains(window,L"Owned asynchronous page failure"),"Accepted Save acknowledgement cannot hide an unacknowledged page-handoff error");
     auto close=FindWindowExW(window,nullptr,L"Button",L"Close");check(close&&IsWindowEnabled(close),"A committed Save still allows acknowledgement of its separate page-launch failure");stage=4;SendMessageW(close,BM_CLICK,0,0);return;
    }
    if(stage==1&&mode=="failure"&&contains(window,L"Owned asynchronous page failure")){
     auto close=FindWindowExW(window,nullptr,L"Button",L"Close");check(close&&IsWindowEnabled(close),"A failed handoff during close remains visible for acknowledgement");
     check(handoff.launches==1,"Acknowledging a page failure does not relaunch the browser");stage=2;SendMessageW(close,BM_CLICK,0,0);
    }
   }catch(const std::exception& problem){failure=problem.what();handoff.open();saveHold.open();SendMessageW(window,WM_CLOSE,0,0);}
  };
  auto id=SetTimer(nullptr,0,10,timer);check(id!=0,"Create owned recovery inspection timer");bool accepted=false;
  try{accepted=refreshDownloadAddress(nullptr,manager,job,true,DownloadRefreshMode::FileInfo);}catch(...){KillTimer(nullptr,id);tick={};formRefreshPageLauncher={};downloadRefreshTestObserver={};handoff.open();saveHold.open();CatalogCheckpointTestAccess::checkpoint(manager)={};throw;}
  KillTimer(nullptr,id);tick={};formRefreshPageLauncher={};downloadRefreshTestObserver={};CatalogCheckpointTestAccess::checkpoint(manager)={};check(failure.empty()&&!handoff.expired&&stage==(mode=="save-failure"?4:mode=="failure"?2:1),"Owned completion messages settle page handoff and close with dialog polling removed");
  check(accepted==(mode=="save-failure")&&!fileInfoDialogShowing()&&!manager.fileInfoDecisionPending&&handoff.launches==1&&!manager.isActive(job),"Recovery cancellation joins accepted work without starting a transfer or abandoning a guard");
  if(mode=="save-failure")check(str(job->data,"Url")=="https://example.invalid/reviewed-new-address","A page-launch failure cannot undo the previously accepted durable address Save");
  if(mode=="media")check(handoff.address.find("#udm-stream-refresh=")!=std::string::npos&&handoff.address.find(".v137")!=std::string::npos,"The browser receives the original owned media recovery token and saved quality");
  else check(handoff.address=="https://example.invalid/owned-page","Direct recovery hands off the actual original page without changing it");
  manager.stop();
 }
}
class RefreshPageApplication:public CWinApp {int result=1;public:BOOL InitInstance()override{CWinApp::InitInstance();INITCOMMONCONTROLSEX controls{sizeof(controls),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&controls);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);
 try{if(!args||argc!=2)throw std::runtime_error("Pass a fresh output directory");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}fs::create_directories(output);run();result=0;}catch(const std::exception& problem){pageFailure=problem.what();}if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",pageFailure},{"realBrowserLaunched",false}}.dump(2),false);return FALSE;}
 int ExitInstance()override{AfxOleTerm(FALSE);return result;}
};RefreshPageApplication application;
}
