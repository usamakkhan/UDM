#define UDM_TOOLBAR_COMPONENT_TEST
#ifndef UDM_MENU_APP_SOURCE
#define UDM_MENU_APP_SOURCE "App.cpp"
#endif
#include UDM_MENU_APP_SOURCE
namespace udm {
static fs::path output;static Json checks=Json::array(),cases=Json::array();
static void check(bool value,const char* label){checks.push_back({{"name",label},{"passed",value}});if(!value)throw std::runtime_error(label);}
static void pump(){MSG message{};while(PeekMessageW(&message,nullptr,0,0,PM_REMOVE))if(message.message!=WM_QUIT){TranslateMessage(&message);DispatchMessageW(&message);}}
class ToolbarComponentTest {
public:
 static void cleanup(MainWindow*& frame){if(frame){frame->cancelDownloadMenu();frame->downloadMenuTask.finish();closeOwnedMainWindow(frame);}pump();}
 static void run(MainWindow& frame,Manager& manager,bool dark){
  frame.modelMaintenance.stop();frame.presentationAcks.stop();frame.authenticationTask->finish();frame.KillTimer(1);uiDark=dark;frame.ShowWindow(SW_SHOWNOACTIVATE);pump();
  auto job=manager.add("https://example.invalid/menu-wake","","owned.bin","Main queue",true);frame.refresh();frame.table.DeleteAllItems();frame.visible={job};frame.table.InsertItem(0,L"owned.bin");frame.table.SetItemState(0,LVIS_SELECTED,LVIS_SELECTED);frame.historyRefreshDeferred=true;pump();
  unsigned shown=0;bool openChecked=false,withoutLock=false;
  frame.downloadMenuPresenter=[&](CMenu& menu,CPoint){++shown;for(int i=0;i<menu.GetMenuItemCount();++i)if(auto child=menu.GetSubMenu(i)){const auto state=child->GetMenuState(CMD_DOUBLE_OPEN,MF_BYCOMMAND);if(state!=UINT(-1))openChecked=(state&MF_CHECKED)!=0;}std::thread reader([&]{std::unique_lock lock(manager.mutex,std::try_to_lock);withoutLock=lock.owns_lock();});reader.join();};
  for(bool decision:{false,true}){
   frame.cancelDownloadMenu();frame.downloadMenuTask.finish();pump();
   DownloadMenuView view;{Lock lock(manager.mutex);manager.state["Settings"]["CompletedDoubleClick"]="Properties";view=frame.captureDownloadMenu({job});}
   const auto before=shown;frame.preparedDownloadMenu=std::move(view);frame.downloadMenuRequest=MainWindow::DownloadMenuRequest{++frame.downloadMenuGeneration,CPoint(20,20),{job},false};
   std::promise<void> entered,release;auto held=entered.get_future();auto released=release.get_future().share();std::thread writer;
   struct Release{Manager& manager;std::promise<void>& release;std::thread& writer;~Release(){try{release.set_value();}catch(...){}if(writer.joinable())writer.join();manager.fileInfoDecisionPending=false;}}cleanup{manager,release,writer};
   if(decision)manager.fileInfoDecisionPending=true;
   else{writer=std::thread([&]{Lock lock(manager.mutex);entered.set_value();released.wait();manager.state["Settings"]["CompletedDoubleClick"]="Open";});check(held.wait_for(std::chrono::seconds(3))==std::future_status::ready,"The writer owns the catalog after the snapshot is prepared");}
   const auto began=GetTickCount64();frame.pollDownloadMenu();const auto admission=GetTickCount64()-began;const bool owned=frame.downloadMenuTask.valid();
#ifdef UDM_MENU_FROZEN_CONTROL
   check(!owned&&frame.preparedDownloadMenu.has_value(),"The frozen route leaves a prepared snapshot without a release owner");
#else
   check(owned&&!frame.preparedDownloadMenu,"Busy final validation returns to an owned reader");
#endif
   check(admission<250&&shown==before,"Final validation returns without blocking or displaying an unvalidated popup");
   if(decision){{Lock lock(manager.mutex);manager.state["Settings"]["CompletedDoubleClick"]="Open";}manager.fileInfoDecisionPending=false;}
   else{release.set_value();writer.join();}
   const auto until=GetTickCount64()+250;while(shown==before&&GetTickCount64()<until){pump();Sleep(1);}const bool woke=shown==before+1;
   check(woke==owned,"Only the owned route resumes through its notification with the main timer disabled");
   if(!woke){frame.pollDownloadMenu();const auto retryUntil=GetTickCount64()+3000;while(shown==before&&GetTickCount64()<retryUntil){pump();Sleep(1);}}
   check(shown==before+1&&openChecked&&withoutLock,"Exactly one popup uses the current policy and renders outside Manager");
   cases.push_back({{"dark",dark},{"decisionPending",decision},{"ownedRetry",owned},{"popupBeforeManualPoll",woke},{"manualFallbackRequired",!woke},{"mainTimerDisabled",true},{"admissionMs",admission}});
  }
 }
};
class MenuWakeApplication:public CWinApp {int result=1;public:BOOL InitInstance()override{CWinApp::InitInstance();AfxOleInit();INITCOMMONCONTROLSEX controls{sizeof(controls),ICC_WIN95_CLASSES|ICC_DATE_CLASSES|ICC_PROGRESS_CLASS};InitCommonControlsEx(&controls);int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);std::string failure;
 try{if(!args||argc!=2)throw std::runtime_error("Pass a fresh owned output folder");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}fs::create_directories(output);
  for(bool dark:{false,true}){Manager manager(output/(dark?L"dark-state":L"light-state"));auto prefs=manager.state["Settings"];prefs["DownloadFolder"]=utf8((output/L"files").wstring());prefs["ClipboardMonitor"]=false;prefs["Sound"]=false;prefs["CloseToTray"]=false;manager.setSettings(prefs);auto frame=new MainWindow(manager);m_pMainWnd=frame;try{ToolbarComponentTest::run(*frame,manager,dark);}catch(...){ToolbarComponentTest::cleanup(frame);m_pMainWnd=nullptr;throw;}ToolbarComponentTest::cleanup(frame);m_pMainWnd=nullptr;manager.stop();}result=0;
 }catch(const std::exception& error){failure=error.what();}if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"cases",cases},{"error",failure},{"installed",false},{"actualIdmComparison",false},{"realPopupInvoked",false}}.dump(2),false);return FALSE;}int ExitInstance()override{AfxOleTerm(FALSE);return result;}};MenuWakeApplication application;
}
