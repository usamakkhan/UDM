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
static void warmBoundary(bool chooser,const wchar_t* path){measuredMs=std::chrono::duration<double,std::milli>(WarmClock::now()-warmStart).count();warmValid=warmValid&&awaiting&&chooser==expectedChooser&&std::filesystem::path(path)==expectedPath;awaiting=false;}
static HINSTANCE WINAPI warmOpen(HWND,LPCWSTR,LPCWSTR path,LPCWSTR,LPCWSTR,INT){warmBoundary(false,path);return reinterpret_cast<HINSTANCE>(33);}
static HRESULT WINAPI warmChooser(HWND,const OPENASINFO* info){warmBoundary(true,info->pcszFile);return S_OK;}
#define ShellExecuteW warmOpen
#define SHOpenWithDialog warmChooser
#define UDM_TOOLBAR_COMPONENT_TEST
#ifndef UDM_WARM_APP_SOURCE
#define UDM_WARM_APP_SOURCE "App.cpp"
#endif
#include UDM_WARM_APP_SOURCE
#undef ShellExecuteW
#undef SHOpenWithDialog
namespace udm {
static fs::path output;static Json samples=Json::array();
static void warmPump(){MSG message{};while(PeekMessageW(&message,nullptr,0,0,PM_REMOVE))if(message.message!=WM_QUIT){TranslateMessage(&message);DispatchMessageW(&message);}}
class ToolbarComponentTest {
public:
 static void cleanup(MainWindow*& frame){if(frame){
#ifdef UDM_LISTED_OPEN_TASK_AVAILABLE
  frame->cancelListedOpen();
#endif
  closeOwnedMainWindow(frame);}warmPump();}
 static void run(MainWindow* frame,Manager& manager,bool dark){
  frame->modelMaintenance.stop();frame->presentationAcks.stop();frame->KillTimer(1);uiDark=dark;
#ifdef UDM_LISTED_FILE_TASK_AVAILABLE
  frame->listedFileLauncher=[](const auto& path){warmBoundary(false,path.c_str());};
#endif
  auto job=manager.add("https://example.invalid/warm-open","","owned.bin","Main queue",true);job->data["Status"]="Complete";job->data["Size"]=4;job->data["Received"]=4;
  auto folder=output/(dark?L"dark æ–‡ä»¶":L"light æ–‡ä»¶");fs::create_directories(folder);writeBytes(folder/L"owned.bin",Bytes{1,2,3,4});job->data["Folder"]=utf8(folder.wstring());expectedPath=folder/L"owned.bin";
  for(auto command:{CMD_OPEN,CMD_OPENWITH})for(int n=0;n<55;++n){
   warmPump();frame->table.DeleteAllItems();frame->visible={job};frame->table.InsertItem(0,L"owned.bin");frame->table.SetItemState(0,LVIS_SELECTED,LVIS_SELECTED);frame->historyRefreshDeferred=false;
   expectedChooser=command==CMD_OPENWITH;awaiting=true;warmStart=WarmClock::now();frame->command(command);
   const auto until=GetTickCount64()+3000;while(awaiting&&GetTickCount64()<until){warmPump();SwitchToThread();}
   if(awaiting||!warmValid)throw std::runtime_error("Missing or incorrect owned Windows boundary.");
#ifdef UDM_LISTED_FILE_TASK_AVAILABLE
   while((frame->listedOpenJob||frame->listedFileTask.valid()||frame->listedFileResult)&&GetTickCount64()<until){warmPump();SwitchToThread();}
   if(frame->listedOpenJob||frame->listedFileTask.valid()||frame->listedFileResult)throw std::runtime_error("Missing owned acknowledgement.");
#endif
   const auto ackMs=std::chrono::duration<double,std::milli>(WarmClock::now()-warmStart).count();
   samples.push_back({{"command",expectedChooser?"Open with":"Open"},{"dark",dark},{"warmup",n<5},{"commandToBoundaryMs",measuredMs},{"commandToAcknowledgementMs",ackMs}});
  }
 }
};
class WarmOpenApplication:public CWinApp {int result=1;public:BOOL InitInstance()override{CWinApp::InitInstance();AfxOleInit();INITCOMMONCONTROLSEX controls{sizeof(controls),ICC_WIN95_CLASSES|ICC_DATE_CLASSES|ICC_PROGRESS_CLASS};InitCommonControlsEx(&controls);int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);std::string error;
 try{if(!args||argc!=2)throw std::runtime_error("Pass a fresh owned folder");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}fs::create_directories(output);
  for(bool dark:{false,true}){Manager manager(output/(dark?L"dark-state":L"light-state"));auto prefs=manager.state["Settings"];prefs["DownloadFolder"]=utf8((output/L"files").wstring());prefs["CategoryFolders"]=false;prefs["ClipboardMonitor"]=false;prefs["Sound"]=false;prefs["CloseToTray"]=false;manager.setSettings(prefs);auto frame=new MainWindow(manager);m_pMainWnd=frame;try{ToolbarComponentTest::run(frame,manager,dark);}catch(...){ToolbarComponentTest::cleanup(frame);m_pMainWnd=nullptr;throw;}ToolbarComponentTest::cleanup(frame);m_pMainWnd=nullptr;manager.stop();}result=0;
 }catch(const std::exception& e){error=e.what();}if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"error",error},{"samples",samples},{"realShellInvoked",false},{"actualIdmComparison",false},{"installed",false}}.dump(2),false);return FALSE;}int ExitInstance()override{AfxOleTerm(FALSE);return result;}};WarmOpenApplication application;
}
