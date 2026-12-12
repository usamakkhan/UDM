#define UDM_TOOLBAR_COMPONENT_TEST
#include "App.cpp"
namespace udm {
static fs::path output;static Json checks=Json::array(),observations=Json::array();
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
static void pump(){MSG message{};while(PeekMessageW(&message,nullptr,0,0,PM_REMOVE))if(message.message!=WM_QUIT){TranslateMessage(&message);DispatchMessageW(&message);}}
class ToolbarComponentTest {
public:
 static void cleanup(MainWindow*& frame){if(frame){frame->shellFolderReadTask.finish();frame->shellFolderTask.finish();frame->shellFolders.clear();frame->shellFolderErrors.clear();frame->shellFolderClosePending=false;frame->shellFolderLauncher={};frame->shellFolderErrorPresenter={};frame->stopIntegration={};closeOwnedMainWindow(frame);}pump();}
 static void run(MainWindow*& frame,Manager& manager,bool dark){
  frame->modelMaintenance.stop();frame->presentationAcks.stop();frame->KillTimer(1);uiDark=dark;auto window=frame->GetSafeHwnd();
  auto job=manager.add("https://example.invalid/live-folder","","owned.bin","Main queue",true);
  auto removed=manager.add("https://example.invalid/removed-folder","","removed.bin","Main queue",true);
  const auto current=output/(dark?L"dark current 文件":L"light current 文件"),held=output/L"held";
  {
   std::mutex launchMutex;std::vector<fs::path> launches;const auto readLaunches=[&]{std::lock_guard lock(launchMutex);return launches;};unsigned errors=0;frame->shellFolderLauncher=[&](const fs::path& path){std::lock_guard lock(launchMutex);launches.push_back(path);};frame->shellFolderErrorPresenter=[&](const ShellFolderResult&){++errors;};
   struct Clear{std::function<void()> action;~Clear(){action();}} clear{[&]{frame->shellFolderReadTask.finish();frame->shellFolderTask.finish();frame->shellFolders.clear();frame->shellFolderErrors.clear();frame->shellFolderLauncher={};frame->shellFolderErrorPresenter={};}};
   {Lock lock(manager.mutex);job->data["Folder"]=utf8((output/L"old prepared folder").wstring());}
   frame->requestDownloadFolder(job);auto end=GetTickCount64()+3000;while(!frame->shellFolderReadTask.ready()&&GetTickCount64()<end)Sleep(1);check(frame->shellFolderReadTask.ready(),"The listed folder snapshot is ready before a new modal delays launch");
   std::promise<void> releaseModel;auto modelGate=releaseModel.get_future().share();std::atomic_bool modelHeld=false;std::thread writer;
   struct WriterRelease{std::promise<void>& release;std::thread& writer;bool done=false;void now(){if(!done){done=true;release.set_value();}if(writer.joinable())writer.join();}~WriterRelease(){now();}} modelRelease{releaseModel,writer};
   {CompletionModalFence::ModalScope modal(window);frame->pollShellFolders();check(readLaunches().empty(),"A ready listed folder remains queued behind a modal");writer=std::thread([&]{Lock lock(manager.mutex);job->data["Folder"]=utf8(current.wstring());modelHeld=true;modelGate.wait();});end=GetTickCount64()+3000;while(!modelHeld&&GetTickCount64()<end)Sleep(1);check(modelHeld,"A later writer owns the relocated folder before modal release");}
   end=GetTickCount64()+3000;while(!frame->shellFolderReadTask.valid()&&GetTickCount64()<end){pump();Sleep(1);}
   check(readLaunches().empty()&&frame->shellFolderReadTask.valid()&&!frame->shellFolderReadTask.ready(),"Final revalidation retains an owned reader when a later writer holds the catalog");modelRelease.now();
   end=GetTickCount64()+3000;while(readLaunches().empty()&&GetTickCount64()<end){pump();Sleep(1);}check(readLaunches().size()==1&&readLaunches().front()==current,"Writer release launches the current Unicode folder without a main-window timer tick");
   end=GetTickCount64()+3000;while(frame->shellFolderTask.valid()&&GetTickCount64()<end){pump();Sleep(1);}
   auto stale=manager.add("https://example.invalid/prepared-removed","","stale.bin","Main queue",true);frame->requestDownloadFolder(stale);end=GetTickCount64()+3000;while(!frame->shellFolderReadTask.ready()&&GetTickCount64()<end)Sleep(1);check(frame->shellFolderReadTask.ready(),"The next selected folder is prepared before its record is removed");
   {CompletionModalFence::ModalScope modal(window);frame->pollShellFolders();{Lock lock(manager.mutex);manager.jobs.erase(std::remove(manager.jobs.begin(),manager.jobs.end(),stale),manager.jobs.end());}frame->requestDownloadFolder(job);}
   end=GetTickCount64()+3000;while((errors!=1||readLaunches().size()!=2||frame->shellFolderTask.valid())&&GetTickCount64()<end){pump();Sleep(1);}
   check(errors==1&&readLaunches().size()==2&&readLaunches().back()==current&&frame->shellFolders.empty(),"A removed prepared record reports one error and its valid follower launches without timer retries");
   frame->shellFolderLauncher={};frame->shellFolderErrorPresenter={};
  }
  auto entered=std::make_shared<std::promise<void>>();std::promise<void> release;auto enteredFuture=entered->get_future(),gate=release.get_future();auto sharedGate=gate.share();auto launched=std::make_shared<std::vector<fs::path>>();
  struct Release{std::promise<void>& promise;bool done=false;void now(){if(!done){done=true;promise.set_value();}}~Release(){now();}}releaseGuard{release};
  frame->shellFolderLauncher=[launched,held,entered,sharedGate](const fs::path& path){launched->push_back(path);if(path==held){entered->set_value();if(sharedGate.wait_for(std::chrono::seconds(5))!=std::future_status::ready)throw std::runtime_error("Owned shell watchdog");}};
  frame->requestShellFolder(held);check(enteredFuture.wait_for(std::chrono::seconds(2))==std::future_status::ready,"The first owned handoff remains held");
  frame->requestDownloadFolder(job);frame->requestDownloadFolder(removed);
  {Lock lock(manager.mutex);job->data["Folder"]=utf8(current.wstring());manager.jobs.erase(std::remove(manager.jobs.begin(),manager.jobs.end(),removed),manager.jobs.end());}
  unsigned failures=0;frame->shellFolderErrorPresenter=[&](const ShellFolderResult& result){check(result.path.empty()&&result.error=="This download is no longer in the list.","Removed queued downloads return their validation failure without a stale path");++failures;};
  releaseGuard.now();auto until=GetTickCount64()+4000;
  while((frame->shellFolderTask.valid()||!frame->shellFolders.empty()||!frame->shellFolderErrors.empty())&&GetTickCount64()<until){pump();Sleep(1);}
  check(*launched==std::vector<fs::path>{held,current}&&failures==1,"Queued relocation resolves the live destination and removed work never reaches the launcher");
  frame->shellFolderLauncher=[](const fs::path&){throw std::runtime_error("No removed target may launch");};
  frame->requestDownloadFolder(removed);until=GetTickCount64()+2000;while(!frame->shellFolderReadTask.ready()&&GetTickCount64()<until)Sleep(1);
  {CompletionModalFence::ModalScope modal(window);frame->pollShellFolders();check(failures==1&&frame->shellFolderErrors.size()==1,"A removed-target read retires while its error remains behind a new modal");}
  until=GetTickCount64()+2000;while(!frame->shellFolderErrors.empty()&&GetTickCount64()<until){pump();Sleep(1);}check(failures==2&&frame->shellFolderErrors.empty(),"Modal release presents the queued validation error once");
  auto accepted=std::make_shared<std::atomic_uint>(0);frame->shellFolderLauncher=[accepted,current](const fs::path& path){if(path!=current)throw std::runtime_error("Wrong saturated destination");++*accepted;};
  {CompletionModalFence::ModalScope modal(window);for(int n=0;n<64;++n)frame->requestDownloadFolder(job);bool rejected=false;try{frame->requestDownloadFolder(job);}catch(const std::exception&){rejected=true;}check(rejected&&frame->shellFolders.size()==64,"The sixty-fifth queued listed request is rejected without replacing accepted work");}
  until=GetTickCount64()+6000;while((frame->shellFolderTask.valid()||!frame->shellFolders.empty())&&GetTickCount64()<until){pump();Sleep(1);}check(*accepted==64&&!frame->shellFolderReadTask.valid()&&!frame->shellFolderTask.valid()&&frame->shellFolders.empty(),"All sixty-four accepted listed requests drain once in order");
  unsigned stops=0;frame->stopIntegration=[&]{++stops;};auto exitLaunches=std::make_shared<std::atomic_uint>(0);frame->shellFolderLauncher=[exitLaunches,current](const fs::path& path){if(path!=current)throw std::runtime_error("Wrong exit destination");++*exitLaunches;};
  std::unique_lock hold(manager.mutex);frame->requestDownloadFolder(job);check(frame->shellFolderReadTask.valid()&&!frame->shellFolderReadTask.ready(),"The final listed request waits on the held model before Exit");
  const auto began=GetTickCount64();frame->command(CMD_EXIT);const auto elapsed=GetTickCount64()-began;
  const bool pending=IsWindow(window)&&frame->shellFolderClosePending&&frame->shellFolderExplicitExit&&!frame->quitting&&stops==0;hold.unlock();
  check(pending&&elapsed<250,"Explicit Exit returns without abandoning the waiting listed reader or stopping integration early");
  until=GetTickCount64()+10000;while(IsWindow(window)&&GetTickCount64()<until){pump();Sleep(1);}const bool gone=!IsWindow(window);if(gone)frame=nullptr;
  check(gone&&*exitLaunches==1&&stops==1,"Reader acknowledgement and one shell launch precede actual shutdown exactly once");
  observations.push_back({{"dark",dark},{"exitDispatchMs",elapsed},{"queuedRequestsDrained",accepted->load()},{"removedTargetErrors",failures},{"actualExplorerTiming",false}});
 }
};
class ListedFolderApplication:public CWinApp {
 int result=1;
public:BOOL InitInstance()override{
 CWinApp::InitInstance();AfxOleInit();INITCOMMONCONTROLSEX controls{sizeof(controls),ICC_WIN95_CLASSES|ICC_DATE_CLASSES|ICC_PROGRESS_CLASS};InitCommonControlsEx(&controls);int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);std::string error;
 try{if(!args||argc!=2)throw std::runtime_error("Pass a fresh owned output folder");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}fs::create_directories(output);
  for(bool dark:{false,true}){Manager manager(output/(dark?L"dark-state":L"light-state"));auto prefs=manager.state["Settings"];prefs["DownloadFolder"]=utf8((output/L"files").wstring());prefs["CategoryFolders"]=false;prefs["Sound"]=false;prefs["ClipboardMonitor"]=false;prefs["CloseToTray"]=false;manager.setSettings(prefs);auto frame=new MainWindow(manager);m_pMainWnd=frame;try{ToolbarComponentTest::run(frame,manager,dark);}catch(...){ToolbarComponentTest::cleanup(frame);m_pMainWnd=nullptr;throw;}ToolbarComponentTest::cleanup(frame);m_pMainWnd=nullptr;manager.stop();}result=0;
 }catch(const std::exception& e){error=e.what();}if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"error",error},{"checks",checks},{"observations",observations},{"installed",false},{"actualIdmComparison",false}}.dump(2),false);return FALSE;
 }int ExitInstance()override{AfxOleTerm(FALSE);return result;}
};ListedFolderApplication application;
}
