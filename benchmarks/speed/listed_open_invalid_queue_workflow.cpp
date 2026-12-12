#include <afxwin.h>
#include <shellapi.h>
#include <shlobj.h>
#include <filesystem>
#include <vector>
struct QueuedOpen {bool chooser;std::filesystem::path path;};
static std::vector<QueuedOpen> queuedOpens;
static HINSTANCE WINAPI queuedOpen(HWND,LPCWSTR,LPCWSTR path,LPCWSTR,LPCWSTR,INT){queuedOpens.push_back({false,path});return reinterpret_cast<HINSTANCE>(33);}
static HRESULT WINAPI queuedChooser(HWND,const OPENASINFO* info){queuedOpens.push_back({true,info->pcszFile});return S_OK;}
#define ShellExecuteW queuedOpen
#define SHOpenWithDialog queuedChooser
#define UDM_TOOLBAR_COMPONENT_TEST
#include "App.cpp"
#undef ShellExecuteW
#undef SHOpenWithDialog
namespace udm {
static fs::path output;static Json checks=Json::array(),cases=Json::array();
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
static void pump(){MSG message{};while(PeekMessageW(&message,nullptr,0,0,PM_REMOVE))if(message.message!=WM_QUIT){TranslateMessage(&message);DispatchMessageW(&message);}}
class ToolbarComponentTest {
 static void select(MainWindow* frame,JobPtr job){frame->table.DeleteAllItems();frame->visible={job};frame->table.InsertItem(0,L"owned.bin");frame->table.SetItemState(0,LVIS_SELECTED,LVIS_SELECTED);frame->historyRefreshDeferred=true;}
public:
 static void cleanup(MainWindow*& frame){if(frame){frame->cancelListedOpen();closeOwnedMainWindow(frame);}pump();}
 static void run(MainWindow* frame,Manager& manager,bool dark){
  frame->modelMaintenance.stop();frame->presentationAcks.stop();frame->KillTimer(1);uiDark=dark;
  for(const auto* mode:{"scanner","removed","paused","relocated"}){
   auto folder=output/(dark?L"dark 文件":L"light 文件")/wide(mode);fs::create_directories(folder);
   std::vector<JobPtr> jobs;for(const auto* name:{"A.bin","B.bin","C.bin"}){auto job=manager.add("https://example.invalid/invalid-queue/"+std::string(mode)+"/"+name,"",name,"Main queue",true);job->data["Status"]="Complete";job->data["Size"]=4;job->data["Received"]=4;job->data["Folder"]=utf8(folder.wstring());writeBytes(folder/wide(name),Bytes{1,2,3,4});jobs.push_back(std::move(job));}
   auto relocated=folder/L"moved 文件";fs::create_directories(relocated);writeBytes(relocated/L"B.bin",Bytes{5,6,7,8});
   std::promise<void> entered,release;auto held=entered.get_future(),released=release.get_future();
   std::thread holder([&]{Lock lock(manager.mutex);entered.set_value();released.wait_for(std::chrono::seconds(5));
    if(std::string(mode)=="scanner")jobs[1]->data["ScanResult"]={{"Status","Running"}};
    else if(std::string(mode)=="removed")manager.jobs.erase(std::remove(manager.jobs.begin(),manager.jobs.end(),jobs[1]),manager.jobs.end());
    else if(std::string(mode)=="paused")jobs[1]->data["Status"]="Paused";
    else jobs[1]->data["Folder"]=utf8(relocated.wstring());
   });
   struct Join{std::promise<void>& release;std::thread& holder;~Join(){if(holder.joinable()){try{release.set_value();}catch(...){}holder.join();}}}join{release,holder};held.wait();
   const auto before=queuedOpens.size(),began=GetTickCount64();select(frame,jobs[0]);frame->command(CMD_OPEN);select(frame,jobs[1]);frame->command(CMD_OPEN);select(frame,jobs[2]);frame->command(CMD_OPENWITH);const auto admission=GetTickCount64()-began;
   const bool owned=frame->listedOpenTask.valid()&&frame->listedOpenQueue.size()==2;release.set_value();holder.join();check(owned&&admission<250,"Three distinct actions are admitted before the catalog releases");
   auto until=GetTickCount64()+5000;while((frame->listedOpenTask.valid()||frame->listedOpenResult||!frame->listedOpenQueue.empty())&&GetTickCount64()<until){pump();Sleep(1);}
   check(!frame->listedOpenTask.valid()&&!frame->listedOpenResult&&frame->listedOpenQueue.empty(),"A changed queued action retires and the queue drains without a main timer");
   const bool moved=std::string(mode)=="relocated";check(queuedOpens.size()==before+(moved?3:2),"Only current eligible actions reach Windows");
   check(!queuedOpens[before].chooser&&queuedOpens[before].path==folder/L"A.bin"&&queuedOpens.back().chooser&&queuedOpens.back().path==folder/L"C.bin","The valid action after the changed entry retains its FIFO position and action kind");
   if(moved)check(!queuedOpens[before+1].chooser&&queuedOpens[before+1].path==relocated/L"B.bin","A queued relocation uses the live Unicode destination");
   else check(std::none_of(queuedOpens.begin()+before,queuedOpens.end(),[&](const QueuedOpen& action){return action.path.filename()==L"B.bin";}),"An ineligible or removed middle action never reaches the launcher");
   cases.push_back({{"dark",dark},{"mode",mode},{"passed",true},{"acceptedIntents",3},{"actualHandoffs",moved?3:2},{"admissionMs",admission},{"mainTimerDisabled",true}});
  }
 }
};
class InvalidQueueApplication:public CWinApp {int result=1;public:BOOL InitInstance()override{CWinApp::InitInstance();AfxOleInit();INITCOMMONCONTROLSEX controls{sizeof(controls),ICC_WIN95_CLASSES|ICC_DATE_CLASSES|ICC_PROGRESS_CLASS};InitCommonControlsEx(&controls);int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);std::string error;
 try{if(!args||argc!=2)throw std::runtime_error("Pass a fresh owned folder");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}fs::create_directories(output);
  for(bool dark:{false,true}){Manager manager(output/(dark?L"dark-state":L"light-state"));auto prefs=manager.state["Settings"];prefs["DownloadFolder"]=utf8((output/L"files").wstring());prefs["CategoryFolders"]=false;prefs["ClipboardMonitor"]=false;prefs["Sound"]=false;prefs["CloseToTray"]=false;manager.setSettings(prefs);auto frame=new MainWindow(manager);m_pMainWnd=frame;try{ToolbarComponentTest::run(frame,manager,dark);}catch(...){ToolbarComponentTest::cleanup(frame);m_pMainWnd=nullptr;throw;}ToolbarComponentTest::cleanup(frame);m_pMainWnd=nullptr;manager.stop();}result=0;
 }catch(const std::exception& e){error=e.what();}if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"error",error},{"checks",checks},{"cases",cases},{"realShellInvoked",false},{"installed",false},{"actualIdmComparison",false}}.dump(2),false);return FALSE;}int ExitInstance()override{AfxOleTerm(FALSE);return result;}};InvalidQueueApplication application;
}
