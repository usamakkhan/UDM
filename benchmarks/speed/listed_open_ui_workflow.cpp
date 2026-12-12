#include <afxwin.h>
#include <shellapi.h>
#include <shlobj.h>
#include <filesystem>
#include <vector>
struct OwnedOpen {bool chooser;std::filesystem::path path;};
static std::vector<OwnedOpen> ownedOpens;
static HINSTANCE WINAPI ownedOpen(HWND,LPCWSTR,LPCWSTR path,LPCWSTR,LPCWSTR,INT){ownedOpens.push_back({false,path});return reinterpret_cast<HINSTANCE>(33);}
static HRESULT WINAPI ownedChooser(HWND,const OPENASINFO* info){ownedOpens.push_back({true,info->pcszFile});return S_OK;}
#define ShellExecuteW ownedOpen
#define SHOpenWithDialog ownedChooser
#define UDM_TOOLBAR_COMPONENT_TEST
#ifndef UDM_LISTED_OPEN_APP_SOURCE
#define UDM_LISTED_OPEN_APP_SOURCE "App.cpp"
#endif
#include UDM_LISTED_OPEN_APP_SOURCE
#undef ShellExecuteW
#undef SHOpenWithDialog
namespace udm {
static fs::path output;static Json checks=Json::array(),observations=Json::array();
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
static void pump(){MSG message{};while(PeekMessageW(&message,nullptr,0,0,PM_REMOVE))if(message.message!=WM_QUIT){TranslateMessage(&message);DispatchMessageW(&message);}}
class ToolbarComponentTest {
 static void select(MainWindow* frame,JobPtr job){frame->table.DeleteAllItems();frame->visible={job};frame->table.InsertItem(0,L"owned.bin");frame->table.SetItemState(0,LVIS_SELECTED,LVIS_SELECTED);frame->historyRefreshDeferred=true;}
 static void waitReady(MainWindow* frame){
#ifdef UDM_LISTED_OPEN_TASK_AVAILABLE
  const auto until=GetTickCount64()+2000;while(!frame->listedOpenTask.ready()&&GetTickCount64()<until)Sleep(1);check(frame->listedOpenTask.ready(),"The owned action reader publishes its snapshot before dispatch");
#endif
 }
 static void prepareRead(MainWindow* frame,Manager& manager,UINT command){
  std::promise<void> entered,release;auto held=entered.get_future(),released=release.get_future();
  std::thread holder([&]{Lock lock(manager.mutex);entered.set_value();released.wait_for(std::chrono::seconds(5));});held.wait();
  try{frame->command(command);}catch(...){release.set_value();holder.join();throw;}release.set_value();holder.join();waitReady(frame);
 }
 static void drain(MainWindow* frame){
#ifdef UDM_LISTED_OPEN_TASK_AVAILABLE
  const auto pending=[&]{return frame->listedOpenTask.valid()||frame->listedOpenResult
#ifdef UDM_LISTED_OPEN_QUEUE_AVAILABLE
   ||!frame->listedOpenQueue.empty()
#endif
   ;};
  auto until=GetTickCount64()+5000;while(pending()&&GetTickCount64()<until){pump();Sleep(1);}check(!pending(),"The owned action retires without a main timer");
#else
  pump();
#endif
 }
public:
 static void cleanup(MainWindow*& frame){if(frame){
#ifdef UDM_LISTED_OPEN_TASK_AVAILABLE
  frame->cancelListedOpen();
#endif
  frame->stopIntegration={};closeOwnedMainWindow(frame);}pump();}
 static void run(MainWindow*& frame,Manager& manager,bool dark){
  frame->modelMaintenance.stop();frame->presentationAcks.stop();frame->KillTimer(1);uiDark=dark;
  auto job=manager.add("https://example.invalid/listed-open","","owned.bin","Main queue",true);job->data["Status"]="Complete";job->data["Size"]=4;job->data["Received"]=4;
  const auto folder=output/(dark?L"dark 文件":L"light 文件");fs::create_directories(folder);writeBytes(folder/L"owned.bin",Bytes{1,2,3,4});job->data["Folder"]=utf8(folder.wstring());select(frame,job);
  for(auto command:{CMD_OPEN,CMD_OPENWITH}){
   const auto prior=ownedOpens.size();std::promise<void> entered;auto owns=entered.get_future();std::thread holder([&]{Lock lock(manager.mutex);entered.set_value();Sleep(500);});owns.wait();
   const auto began=GetTickCount64();frame->command(command);const auto elapsed=GetTickCount64()-began;
#ifdef UDM_LISTED_OPEN_TASK_AVAILABLE
   frame->command(command); // A repeated pending click cannot launch twice.
#endif
   holder.join();
#ifdef UDM_LISTED_OPEN_TASK_AVAILABLE
   check(elapsed<250,"Open/Open with command returns while catalog ownership stays held");
#else
   check(elapsed>=350,"Frozen Open/Open with blocks behind the held catalog");
#endif
   drain(frame);check(ownedOpens.size()==prior+1&&ownedOpens.back().path==folder/L"owned.bin"&&ownedOpens.back().chooser==(command==CMD_OPENWITH),"One current Unicode file reaches the intended Windows boundary");
   observations.push_back({{"dark",dark},{"command",command==CMD_OPEN?"Open":"Open with"},{"catalogHeldMs",500},{"dispatchMs",elapsed},{"realShellInvoked",false}});
  }
  {
   auto other=manager.add("https://example.invalid/other-open","","other.bin","Main queue",true);other->data["Status"]="Complete";other->data["Folder"]=utf8(folder.wstring());writeBytes(folder/L"other.bin",Bytes{5,6,7,8});
   const auto before=ownedOpens.size();std::promise<void> entered;auto held=entered.get_future();std::thread holder([&]{Lock lock(manager.mutex);entered.set_value();Sleep(500);});held.wait();
   select(frame,job);frame->command(CMD_OPEN);select(frame,other);frame->command(CMD_OPEN);select(frame,job);frame->command(CMD_OPENWITH);select(frame,other);frame->command(CMD_OPEN);holder.join();drain(frame);select(frame,job);
#ifdef UDM_LISTED_OPEN_QUEUE_AVAILABLE
   check(ownedOpens.size()==before+3,"Different pending file and action intents survive while duplicate pending clicks collapse");
   check(!ownedOpens[before].chooser&&ownedOpens[before].path==folder/L"owned.bin"&&!ownedOpens[before+1].chooser&&ownedOpens[before+1].path==folder/L"other.bin"&&ownedOpens[before+2].chooser&&ownedOpens[before+2].path==folder/L"owned.bin","Accepted Open and Open-with intents reach Windows in FIFO order");
   observations.push_back({{"dark",dark},{"queuedIntentScenario",true},{"actualHandoffs",3},{"expectedDistinctIntents",3},{"duplicateCollapsed",true},{"knownDroppedIntentDefect",false}});
#else
   check(ownedOpens.size()==before+1,"Frozen preparation drops the other file and Open-with intents while one read is pending");
   observations.push_back({{"dark",dark},{"queuedIntentScenario",true},{"actualHandoffs",1},{"expectedDistinctIntents",3},{"knownDroppedIntentDefect",true}});
#endif
  }
#ifdef UDM_LISTED_OPEN_FAST_AVAILABLE
  {
   const auto before=ownedOpens.size();frame->command(CMD_OPEN);
   check(ownedOpens.size()==before+1&&!frame->listedOpenTask.valid()&&!frame->listedOpenResult,"An uncontended Open dispatches immediately without starting a reader worker");
   {CompletionModalFence::ModalScope modal(frame->GetSafeHwnd());frame->requestListedOpen(job,CMD_OPEN);check(ownedOpens.size()==before+1&&frame->listedOpenResult&&!frame->listedOpenTask.valid(),"The synchronous snapshot does not bypass an owned modal");}
   drain(frame);check(ownedOpens.size()==before+2,"Modal release wakes the prepared fast action without a main timer");
  }
  {
   const auto before=ownedOpens.size();prepareRead(frame,manager,CMD_OPEN);std::promise<void> entered,release;auto held=entered.get_future(),released=release.get_future();
   std::thread holder([&]{Lock lock(manager.mutex);entered.set_value();released.wait_for(std::chrono::seconds(5));});held.wait();
   const auto began=GetTickCount64();frame->pollListedOpen();const auto elapsed=GetTickCount64()-began;const bool waiting=frame->listedOpenTask.valid()&&!frame->listedOpenResult;release.set_value();holder.join();
   check(waiting&&elapsed<250,"A lock acquired after the snapshot returns to an owned worker without blocking dispatch");drain(frame);check(ownedOpens.size()==before+1,"The raced read resumes through its own wake and reaches Windows once");
  }
#endif
  const auto prior=ownedOpens.size();job->data["ScanResult"]={{"Status","Running"}};frame->command(CMD_OPEN);drain(frame);check(ownedOpens.size()==prior,"An active scanner still prevents opening the file");job->data.erase("ScanResult");
#ifdef UDM_LISTED_OPEN_TASK_AVAILABLE
  frame->shellFolderClosePending=true;frame->command(CMD_OPEN);check(!frame->listedOpenTask.valid()&&!frame->listedOpenResult,"A pending folder-driven Exit rejects a new Open request");frame->shellFolderClosePending=false;
  prepareRead(frame,manager,CMD_OPEN);const auto renamed=folder/L"renamed 文件";fs::create_directories(renamed);writeBytes(renamed/L"owned.bin",Bytes{1,2,3,4});{Lock lock(manager.mutex);job->data["Folder"]=utf8(renamed.wstring());}
  drain(frame);check(ownedOpens.size()==prior+1&&ownedOpens.back().path==renamed/L"owned.bin","A changed destination causes a new read instead of opening the stale snapshot");
  prepareRead(frame,manager,CMD_OPENWITH);{Lock lock(manager.mutex);job->data["ScanResult"]={{"Status","Pending"}};}drain(frame);check(ownedOpens.size()==prior+1,"A scanner state change after snapshot admission is revalidated before opening");job->data.erase("ScanResult");
  prepareRead(frame,manager,CMD_OPEN);{Lock lock(manager.mutex);manager.jobs.erase(std::remove(manager.jobs.begin(),manager.jobs.end(),job),manager.jobs.end());}drain(frame);check(ownedOpens.size()==prior+1,"A removed download cannot be opened through its retained selection");{Lock lock(manager.mutex);manager.jobs.push_back(job);}
  std::vector<JobPtr> capacityJobs;
#ifdef UDM_LISTED_OPEN_QUEUE_AVAILABLE
  for(int n=0;n<65;++n){auto extra=manager.add("https://example.invalid/capacity/"+std::to_string(n),"","queued-"+std::to_string(n)+".bin","Main queue",true);extra->data["Status"]="Complete";capacityJobs.push_back(std::move(extra));}
#endif
  auto window=frame->GetSafeHwnd();unsigned stops=0;frame->stopIntegration=[&]{++stops;};std::promise<void> exitEntered,exitRelease;auto exitHeld=exitEntered.get_future(),exitReleased=exitRelease.get_future();std::thread exitHolder([&]{Lock lock(manager.mutex);exitEntered.set_value();exitReleased.wait_for(std::chrono::seconds(5));});
  struct JoinExitHolder{std::promise<void>& release;std::thread& holder;~JoinExitHolder(){if(holder.joinable()){try{release.set_value();}catch(...){}holder.join();}}}joinExitHolder{exitRelease,exitHolder};
  exitHeld.wait();frame->command(CMD_OPEN);check(frame->listedOpenTask.valid(),"The final open request is waiting before Exit");
#ifdef UDM_LISTED_OPEN_QUEUE_AVAILABLE
  for(int n=0;n<64;++n)frame->requestListedOpen(capacityJobs[n],CMD_OPEN);
  frame->requestListedOpen(capacityJobs[0],CMD_OPEN);frame->requestListedOpen(job,CMD_OPEN);
  bool rejected=false;try{frame->requestListedOpen(capacityJobs[64],CMD_OPEN);}catch(const std::exception&){rejected=true;}
  check(rejected&&frame->listedOpenQueue.size()==64,"Sixty-four distinct waiting intents are retained; duplicates do not consume capacity and overflow replaces none");
#endif
  const auto began=GetTickCount64();frame->command(CMD_EXIT);const auto exitMs=GetTickCount64()-began;const bool cancelled=!frame->listedOpenTask.valid()&&!frame->listedOpenResult&&!frame->listedOpenJob;exitRelease.set_value();exitHolder.join();check(cancelled&&exitMs<250,"Exit cancels an unlaunched open without waiting for the held catalog");
#ifdef UDM_LISTED_OPEN_QUEUE_AVAILABLE
  check(frame->listedOpenQueue.empty(),"Exit cancels every waiting intent before any external launch");
#endif
  auto until=GetTickCount64()+10000;while(IsWindow(window)&&GetTickCount64()<until){pump();Sleep(1);}const bool gone=!IsWindow(window);if(gone)frame=nullptr;check(gone&&stops==1&&ownedOpens.size()==prior+1,"Shutdown completes once and the cancelled file is never launched");
#endif
 }
};
class ListedOpenApplication:public CWinApp {int result=1;public:BOOL InitInstance()override{CWinApp::InitInstance();AfxOleInit();INITCOMMONCONTROLSEX controls{sizeof(controls),ICC_WIN95_CLASSES|ICC_DATE_CLASSES|ICC_PROGRESS_CLASS};InitCommonControlsEx(&controls);int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);std::string error;
 try{if(!args||argc!=2)throw std::runtime_error("Pass a fresh owned output folder");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}fs::create_directories(output);
  for(bool dark:{false,true}){Manager manager(output/(dark?L"dark-state":L"light-state"));auto prefs=manager.state["Settings"];prefs["DownloadFolder"]=utf8((output/L"files").wstring());prefs["CategoryFolders"]=false;prefs["ClipboardMonitor"]=false;prefs["Sound"]=false;prefs["CloseToTray"]=false;manager.setSettings(prefs);auto frame=new MainWindow(manager);m_pMainWnd=frame;try{ToolbarComponentTest::run(frame,manager,dark);}catch(...){ToolbarComponentTest::cleanup(frame);m_pMainWnd=nullptr;throw;}ToolbarComponentTest::cleanup(frame);m_pMainWnd=nullptr;manager.stop();}result=0;
 }catch(const std::exception& e){error=e.what();}if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"error",error},{"checks",checks},{"observations",observations},{"installed",false},{"realShellInvoked",false},{"actualIdmComparison",false}}.dump(2),false);return FALSE;}int ExitInstance()override{AfxOleTerm(FALSE);return result;}};ListedOpenApplication application;
}
