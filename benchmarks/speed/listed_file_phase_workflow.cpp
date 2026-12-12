#include <afxwin.h>
#include <shellapi.h>
#include <shlobj.h>
#include <chrono>
#include <atomic>
#include <filesystem>
#include <vector>
using WarmClock=std::chrono::steady_clock;
static WarmClock::time_point warmStart;
static std::atomic_bool awaiting{false};static bool warmValid=true,expectedChooser=false;
static std::filesystem::path expectedPath;
static double measuredMs=0;
static WarmClock::time_point probeStart,probeEnd;
static ULONG64 probeCyclesBefore=0,probeCyclesAfter=0;
static DWORD probeThread=0;
static bool waitForMessages=false;
static std::atomic<long long> policyStarted{0},policyFinished{0},notifyStarted{0},notifyFinished{0};
static std::vector<WarmClock::time_point> wakeDispatches;
static std::atomic<unsigned> gateSleeps{0},gateRequestedMs{0};
static std::atomic<long long> gateSleepNs{0};
static void phaseGateSleep(DWORD duration){const auto began=WarmClock::now();++gateSleeps;gateRequestedMs+=duration;::Sleep(duration);gateSleepNs+=std::chrono::duration_cast<std::chrono::nanoseconds>(WarmClock::now()-began).count();}
static long long phaseStamp(){return std::chrono::duration_cast<std::chrono::nanoseconds>(WarmClock::now().time_since_epoch()).count();}
static double phaseAt(long long stamp){return stamp?double(stamp-std::chrono::duration_cast<std::chrono::nanoseconds>(warmStart.time_since_epoch()).count())/1000000.0:-1.0;}
static double sinceStart(WarmClock::time_point time){return std::chrono::duration<double,std::milli>(time-warmStart).count();}
static void warmBoundary(bool chooser,const wchar_t* path){measuredMs=std::chrono::duration<double,std::milli>(WarmClock::now()-warmStart).count();warmValid=warmValid&&awaiting&&chooser==expectedChooser&&std::filesystem::path(path)==expectedPath;awaiting=false;}
static HINSTANCE WINAPI warmOpen(HWND,LPCWSTR,LPCWSTR path,LPCWSTR,LPCWSTR,INT){warmBoundary(false,path);return reinterpret_cast<HINSTANCE>(33);}
static HRESULT WINAPI warmChooser(HWND,const OPENASINFO* info){warmBoundary(true,info->pcszFile);return S_OK;}
#define ShellExecuteW warmOpen
#define SHOpenWithDialog warmChooser
#define UDM_TOOLBAR_COMPONENT_TEST
#ifndef UDM_WARM_APP_SOURCE
#define UDM_WARM_APP_SOURCE "App.cpp"
#endif
#include "ListedFileTask.hpp"
namespace udm {
class PhaseListedFileTask:public ListedFileTask {
public:
 void start(std::filesystem::path path,bool open,Policy policy,std::function<void()> notify,Probe probe={},Launcher launcher={},std::function<void()> cancelWake={}){
  ListedFileTask::start(std::move(path),open,[policy=std::move(policy)](const auto& cancelled){policyStarted=phaseStamp();const auto result=policy(cancelled);policyFinished=phaseStamp();return result;},[notify=std::move(notify)]{notifyStarted=phaseStamp();if(notify)notify();notifyFinished=phaseStamp();},std::move(probe),std::move(launcher),std::move(cancelWake));
 }
};
}
#define ListedFileTask PhaseListedFileTask
#include UDM_WARM_APP_SOURCE
#undef ListedFileTask
#undef ShellExecuteW
#undef SHOpenWithDialog
namespace udm {
static fs::path output;static Json samples=Json::array();
static void warmPump(){MSG message{};while(PeekMessageW(&message,nullptr,0,0,PM_REMOVE))if(message.message!=WM_QUIT){if(message.message==UiTaskSignal::message)wakeDispatches.push_back(WarmClock::now());TranslateMessage(&message);DispatchMessageW(&message);}}
static void observeMessages(const std::function<bool()>& pending){
 warmPump();if(!pending())return;
 if(waitForMessages){if(MsgWaitForMultipleObjectsEx(0,nullptr,10,QS_ALLINPUT,MWMO_INPUTAVAILABLE)==WAIT_FAILED)throw std::runtime_error("Owned message wait failed.");}
 else SwitchToThread();
}
class ToolbarComponentTest {
public:
 static void cleanup(MainWindow*& frame){if(frame){
#ifdef UDM_LISTED_OPEN_TASK_AVAILABLE
  frame->cancelListedOpen();
#endif
  closeOwnedMainWindow(frame);}warmPump();}
 static void run(MainWindow* frame,Manager& manager,bool dark){
  frame->modelMaintenance.stop();frame->presentationAcks.stop();frame->KillTimer(1);uiDark=dark;wakeDispatches.reserve(32);
#ifdef UDM_LISTED_FILE_TASK_AVAILABLE
  frame->listedFileLauncher=[](const auto& path){warmBoundary(false,path.c_str());};
  frame->listedFileProbe=[](const auto& path){probeStart=WarmClock::now();probeThread=GetCurrentThreadId();if(!QueryThreadCycleTime(GetCurrentThread(),&probeCyclesBefore))throw std::runtime_error("Cannot read owned worker cycles.");const auto regular=ListedFileTask::inspect(path);QueryThreadCycleTime(GetCurrentThread(),&probeCyclesAfter);probeEnd=WarmClock::now();return regular;};
#endif
  auto job=manager.add("https://example.invalid/warm-open","","owned.bin","Main queue",true);job->data["Status"]="Complete";job->data["Size"]=4;job->data["Received"]=4;
  auto folder=output/(dark?L"dark \u6587\u4ef6":L"light \u6587\u4ef6");fs::create_directories(folder);writeBytes(folder/L"owned.bin",Bytes{1,2,3,4});job->data["Folder"]=utf8(folder.wstring());expectedPath=folder/L"owned.bin";
  for(auto command:{CMD_OPEN,CMD_OPENWITH})for(int n=0;n<505;++n){
   warmPump();frame->table.DeleteAllItems();frame->visible={job};frame->table.InsertItem(0,L"owned.bin");frame->table.SetItemState(0,LVIS_SELECTED,LVIS_SELECTED);frame->historyRefreshDeferred=false;
   expectedChooser=command==CMD_OPENWITH;wakeDispatches.clear();gateSleeps=0;gateRequestedMs=0;gateSleepNs=0;policyStarted=policyFinished=notifyStarted=notifyFinished=0;probeStart={};probeEnd={};probeThread=0;probeCyclesBefore=probeCyclesAfter=0;awaiting=true;warmStart=WarmClock::now();frame->command(command);const auto admissionMs=sinceStart(WarmClock::now());const bool readerUsed=frame->listedOpenTask.valid();
   const auto until=GetTickCount64()+3000;while(awaiting&&GetTickCount64()<until){observeMessages([]{return awaiting.load();});}
   if(awaiting||!warmValid)throw std::runtime_error("Missing or incorrect owned Windows boundary.");
#ifdef UDM_LISTED_FILE_TASK_AVAILABLE
   while((frame->listedOpenJob||frame->listedFileTask.valid()||frame->listedFileResult)&&GetTickCount64()<until){observeMessages([&]{return frame->listedOpenJob||frame->listedFileTask.valid()||frame->listedFileResult;});}
   if(frame->listedOpenJob||frame->listedFileTask.valid()||frame->listedFileResult)throw std::runtime_error("Missing owned acknowledgement.");
#endif
   const auto ackMs=std::chrono::duration<double,std::milli>(WarmClock::now()-warmStart).count();
   // Wait for the trace wrapper itself before reusing its fields. This wait is
   // outside both endpoint measurements and does not alter application policy.
   while(!notifyFinished.load()&&GetTickCount64()<until)SwitchToThread();
   if(!notifyFinished.load())throw std::runtime_error("Missing owned notification trace.");
   Json wakes=Json::array();for(const auto time:wakeDispatches)wakes.push_back(sinceStart(time));
   samples.push_back({{"command",expectedChooser?"Open with":"Open"},{"dark",dark},{"warmup",n<5},{"commandToBoundaryMs",measuredMs},{"commandToAcknowledgementMs",ackMs},{"admissionMs",admissionMs},{"readerUsed",readerUsed},{"probeStartedMs",sinceStart(probeStart)},{"probeFinishedMs",sinceStart(probeEnd)},{"probeDurationMs",std::chrono::duration<double,std::milli>(probeEnd-probeStart).count()},{"probeToBoundaryMs",measuredMs-sinceStart(probeEnd)},{"probeWorkerCycles",probeCyclesAfter-probeCyclesBefore},{"probeThread",probeThread},{"uiThread",GetCurrentThreadId()},{"policyStartedMs",phaseAt(policyStarted)},{"policyFinishedMs",phaseAt(policyFinished)},{"notifyStartedMs",phaseAt(notifyStarted)},{"notifyFinishedMs",phaseAt(notifyFinished)},{"wakeDispatchMs",wakes},{"gateSleeps",gateSleeps.load()},{"gateRequestedMs",gateRequestedMs.load()},{"gateSleepMs",double(gateSleepNs.load())/1000000.0}});
  }
 }
};
class WarmOpenApplication:public CWinApp {int result=1;public:BOOL InitInstance()override{CWinApp::InitInstance();AfxOleInit();INITCOMMONCONTROLSEX controls{sizeof(controls),ICC_WIN95_CLASSES|ICC_DATE_CLASSES|ICC_PROGRESS_CLASS};InitCommonControlsEx(&controls);int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);std::string error;
 try{if(!args||argc!=3)throw std::runtime_error("Pass a fresh owned folder and spin or wait");waitForMessages=std::wstring(args[2])==L"wait";if(!waitForMessages&&std::wstring(args[2])!=L"spin")throw std::runtime_error("Unknown owned observation mode");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}fs::create_directories(output);
  for(bool dark:{false,true}){Manager manager(output/(dark?L"dark-state":L"light-state"));auto prefs=manager.state["Settings"];prefs["DownloadFolder"]=utf8((output/L"files").wstring());prefs["CategoryFolders"]=false;prefs["ClipboardMonitor"]=false;prefs["Sound"]=false;prefs["CloseToTray"]=false;manager.setSettings(prefs);auto frame=new MainWindow(manager);m_pMainWnd=frame;try{ToolbarComponentTest::run(frame,manager,dark);}catch(...){ToolbarComponentTest::cleanup(frame);m_pMainWnd=nullptr;throw;}ToolbarComponentTest::cleanup(frame);m_pMainWnd=nullptr;manager.stop();}result=0;
 }catch(const std::exception& e){error=e.what();}if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"error",error},{"samples",samples},{"realShellInvoked",false},{"actualIdmComparison",false},{"installed",false},{"observer",waitForMessages?"message-wait":"spin-yield"}}.dump(2),false);return FALSE;}int ExitInstance()override{AfxOleTerm(FALSE);return result;}};WarmOpenApplication application;
}
