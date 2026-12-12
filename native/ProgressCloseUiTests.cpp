// Only private native windows and a private catalog are operated here.
#define UDM_TOOLBAR_COMPONENT_TEST
#include <afxwin.h>
#include <afxcmn.h>
#include <afxdlgs.h>
#include <afxole.h>
#include <atlimage.h>
#ifdef UDM_PROGRESS_CLOSE_FROZEN_UI
#include UDM_PROGRESS_CLOSE_FROZEN_UI
#else
#include "Ui.hpp"
#endif
namespace udm {
struct ProgressMenuTestAccess {
 static bool rateVisible(Progress& p){return p.rate&&p.rate->IsWindowVisible();}
 static auto deadline(Progress& p){return p.closeAfter;}
#ifndef UDM_PROGRESS_CLOSE_FROZEN_UI
 static bool waiting(Progress& p){return p.completionCloseTask.valid();}
#endif
};
static fs::path output;static Json checks=Json::array(),observations=Json::object();static std::string failure;
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
template<class F>static bool until(F ready){const auto end=GetTickCount64()+8000;while(!ready()&&GetTickCount64()<end){MSG message{};while(PeekMessageW(&message,nullptr,0,0,PM_REMOVE)){if(message.message!=WM_QUIT){TranslateMessage(&message);DispatchMessageW(&message);}}Sleep(1);}return ready();}
class CloseOwner:public CFrameWnd {void PostNcDestroy()override{}};
class ProgressCloseApplication:public CWinApp {
 int result=1;
public:BOOL InitInstance()override{
  CWinApp::InitInstance();INITCOMMONCONTROLSEX controls{sizeof(controls),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&controls);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);
  try{
   if(!args||argc!=4)throw std::runtime_error("Pass a fresh output folder, case and light/dark.");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required.");}fs::create_directories(output);const auto mode=utf8(args[2]);uiDark=useDarkUi(std::wstring(args[3])==L"dark",windowsHighContrast());observations["mode"]=mode;observations["darkMode"]=uiDark;
   Manager manager(output/L"catalog");auto settings=manager.state["Settings"];settings["DownloadFolder"]=utf8((output/L"files").native());settings["PrefetchFileInfo"]=false;settings["Sound"]=false;settings["ClipboardMonitor"]=false;manager.setSettings(settings);
   auto job=manager.add("https://close.test/private.bin",utf8((output/L"files").native()),"private.bin","Main queue",true);job->data["Status"]="Complete";job->data["Size"]=4096;job->data["Received"]=4096;manager.save();const auto before=manager.snapshot();const auto saved=readText(manager.root/L"state.json");
   CloseOwner owner;check(owner.Create(nullptr,L"Private completion-close owner",WS_OVERLAPPEDWINDOW,CRect(0,0,80,80))!=FALSE,"Create the private hidden owner");m_pMainWnd=&owner;Progress progress(manager,job,&owner);check(progress.Create(101,&owner)!=FALSE,"Create the actual production Progress form");progress.ShowWindow(SW_SHOWNOACTIVATE);const auto window=progress.GetSafeHwnd();progress.KillTimer(Form::pulseTimer);check(IsWindowVisible(window)&&ProgressMenuTestAccess::rateVisible(progress),"The actual progress form and rate field are visible before the completion request");
   const bool prefetch=mode!="warm"&&mode!="held";job->prefetchConfirmedAt=prefetch?std::optional(std::chrono::steady_clock::now()):std::nullopt;job->prefetchPeakDisplayUntil.reset();if(mode=="expired")job->prefetchConfirmedAt=std::chrono::steady_clock::now()-std::chrono::seconds(20);
   std::promise<void> entered,release;auto gate=release.get_future().share();auto ready=entered.get_future();std::atomic_bool held=false;std::thread writer;
   struct Cleanup{Progress& progress;std::promise<void>& release;std::thread& writer;~Cleanup(){try{release.set_value();}catch(...){}if(writer.joinable())writer.join();if(progress.GetSafeHwnd())progress.DestroyWindow();}}cleanup{progress,release,writer};
   const bool blocked=mode!="warm"&&mode!="warm-prefetch";
   const bool cancel=mode=="cancel-held"||mode=="override-held"||mode=="shutdown-held";
   if(blocked){writer=std::thread([&]{Lock lock(manager.mutex);held=true;entered.set_value();gate.wait_for(std::chrono::milliseconds(cancel?5000:650));held=false;});check(ready.wait_for(std::chrono::seconds(3))==std::future_status::ready,"A foreign catalog writer is held before actual completion-close dispatch");}
   if(mode=="hidden-held")progress.ShowWindow(SW_HIDE);
   const auto began=GetTickCount64();progress.requestCompletionClose(true);const auto elapsed=GetTickCount64()-began;observations["requestDispatchMs"]=elapsed;observations["catalogHeldAfterDispatch"]=held.load();
#ifdef UDM_PROGRESS_CLOSE_FROZEN_UI
   check((mode=="held"||mode=="held-prefetch")&&elapsed>=400,"The frozen qualified path reproduces a catalog-length wait on the interface thread");
#else
   check(elapsed<250,"Completion-close dispatch returns promptly instead of waiting for the catalog");
   if(blocked){check(held,"The interface returns before the foreign catalog writer releases");if(IsWindow(window)){RedrawWindow(window,nullptr,nullptr,RDW_INVALIDATE|RDW_UPDATENOW|RDW_ALLCHILDREN);check(held,"The UI can process a synchronous repaint while catalog ownership remains foreign");}}
   if(blocked&&mode!="hidden-held")check(IsWindow(window)&&ProgressMenuTestAccess::waiting(progress),"The existing progress owner retains the one unfinished close snapshot");
   if(mode=="duplicate-held"){const auto start=GetTickCount64();progress.requestCompletionClose(true);check(GetTickCount64()-start<250&&ProgressMenuTestAccess::waiting(progress),"A repeated completion request reuses the owned snapshot");}
   if(cancel){const auto start=GetTickCount64();if(mode=="cancel-held")SendMessageW(window,WM_CLOSE,0,0);else if(mode=="override-held")progress.requestCompletionClose(false);else{progress.finishPendingCommandForShutdown();progress.DestroyWindow();}check(GetTickCount64()-start<250&&!IsWindow(window)&&held,"Close, superseding stop and shutdown cancel/join the model waiter before its writer releases");}
#endif
   if(writer.joinable()){if(cancel||mode=="hidden-held"){try{release.set_value();}catch(...){}}else check(until([&]{return !held.load();}),"The same bounded foreign-writer interval finishes while the UI keeps dispatching");writer.join();}
   if(!cancel&&mode!="hidden-held"&&prefetch&&mode!="expired"){
    check(until([&]{return !IsWindow(window)||ProgressMenuTestAccess::deadline(progress).has_value();})&&IsWindow(window),"The close receipt preserves the real opening-rate display interval");
    const auto deadline=ProgressMenuTestAccess::deadline(progress);const auto now=std::chrono::steady_clock::now();check(deadline&&*deadline>now&&*deadline<=now+std::chrono::seconds(2),"The visible interval is bounded by the existing two-second policy");
    const auto fixed=*deadline;progress.requestCompletionClose(true);check(ProgressMenuTestAccess::deadline(progress)==fixed,"Repeated completion notification cannot extend the active display interval");
    SendMessageW(window,WM_CLOSE,0,0);check(!IsWindow(window),"Ordinary user Close can dismiss the presentation before the display interval ends");
   }else check(until([&]{return !IsWindow(window);}),"A close without a retained rate interval finishes through owned messages with the periodic timer disabled");
   check(manager.snapshot()==before&&readText(manager.root/L"state.json")==saved,"Completion presentation changes no saved download data and starts no transfer");observations["periodicProgressTimerDisabled"]=true;observations["realNetworkTransfers"]=0;manager.stop();m_pMainWnd=nullptr;owner.DestroyWindow();result=0;
  }catch(const std::exception& error){failure=error.what();m_pMainWnd=nullptr;}
  if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",failure},{"observations",observations},{"liveIdmCompared",false}}.dump(2),false);return FALSE;
 }
 int ExitInstance()override{AfxOleTerm(FALSE);return result;}
};ProgressCloseApplication application;
}
