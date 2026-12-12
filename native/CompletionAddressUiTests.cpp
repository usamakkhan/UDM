#define UDM_TOOLBAR_COMPONENT_TEST
#include "App.cpp"
#include <future>
namespace udm {
static fs::path output;static Json checks=Json::array();static std::string failure;
static void check(bool ok,const char* label){checks.push_back({{"name",label},{"passed",ok}});if(!ok)throw std::runtime_error(label);}
static HWND named(HWND window,const wchar_t* expected){for(auto child=GetWindow(window,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT)){wchar_t text[2048]{};GetWindowTextW(child,text,2048);if(std::wstring(text)==expected)return child;}return nullptr;}
static std::wstring value(HWND window){wchar_t text[2048]{};GetWindowTextW(window,text,2048);return text;}
struct AddressUiGate {std::promise<void> release;std::shared_future<void> ready=release.get_future().share();std::atomic_bool entered=false,finished=false;void open(){try{release.set_value();}catch(...){}}};
class ToolbarComponentTest {
public:static void run(MainWindow& frame){auto& manager=frame.manager;frame.modelMaintenance.stop();frame.presentationAcks.stop();
 for(const std::string mode:{"ready","damaged","close"}){
  auto job=manager.add("https://example.invalid/source","",mode+".bin","Main queue",true);atomicText(job->target(),"test",false);job->data["Status"]="Complete";job->data["Size"]=4;job->data["Received"]=4;job->data["ProtectedAdaptiveDisplayAddress"]=mode=="damaged"?"damaged selected address":protect("https://example.invalid/selected.m3u8");
  auto gate=std::make_shared<AddressUiGate>();
  struct Gate {std::shared_ptr<AddressUiGate> gate;~Gate(){gate->open();}} cleanup{gate};
  completionAddressTestObserver=[gate](const char*){gate->entered=true;if(gate->ready.wait_for(std::chrono::seconds(8))!=std::future_status::ready)throw std::runtime_error("Owned UI metadata gate expired");gate->finished=true;};
  const auto count=frame.completions.size();frame.showCompletionDialog(job,true);check(frame.completions.size()==count+1,"Actual completion creation returns without resolving protected metadata on the UI thread");auto dialog=frame.completions.back().get();auto window=dialog->GetSafeHwnd();const auto end=GetTickCount64()+4000;while(!gate->entered&&GetTickCount64()<end)Sleep(1);
  check(gate->entered&&!gate->finished&&IsWindowVisible(window)&&IsWindowEnabled(window),"The actual completion dialog is visible and enabled while the protected address read is held");
  HWND address=nullptr;for(auto child=GetWindow(window,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT)){wchar_t type[32]{};GetClassNameW(child,type,32);if(_wcsicmp(type,L"Edit")==0){address=child;break;}}
  check(address&&value(address).empty()&&named(window,L"Address")&&named(window,L"Download complete\r\nDownloaded 4 Bytes"),"Pending source metadata leaves the source empty while complete-file details are already rendered");
  RedrawWindow(window,nullptr,nullptr,RDW_INVALIDATE|RDW_ALLCHILDREN|RDW_UPDATENOW);SendMessageW(window,WM_NULL,0,0);check(!gate->finished&&IsWindowEnabled(named(window,L"Close"))&&!IsWindowVisible(frame.GetSafeHwnd()),"Paint and dialog input remain dispatchable without bringing the hidden main list forward");
  if(mode=="close"){SendMessageW(named(window,L"Close"),BM_CLICK,0,0);check(!IsWindow(window)&&!gate->finished,"Closing the actual completion window does not wait for its blocked metadata reader");gate->open();}
  else{gate->open();const auto deadline=GetTickCount64()+5000;bool settled=false;while(!settled&&GetTickCount64()<deadline){MSG message{};while(PeekMessageW(&message,window,UiTaskSignal::message,UiTaskSignal::message,PM_REMOVE))DispatchMessageW(&message);settled=mode=="ready"?value(address)==L"https://example.invalid/selected.m3u8":named(window,L"Address (unavailable)")!=nullptr;if(!settled)Sleep(1);}
   check(settled,"The owned integer-only wake updates the same address field without a timer tick");check(IsWindow(window)&&(mode=="ready"||value(address).empty()),"Unreadable metadata neither closes completion nor substitutes the webpage address");SendMessageW(named(window,L"Close"),BM_CLICK,0,0);
  }
  completionAddressTestObserver={};
 }
 frame.completionAddresses.stop();
 }
};
class CompletionAddressApplication:public CWinApp {
 int result=1;bool started=false;std::unique_ptr<Manager> manager;MainWindow* frame=nullptr;
 void finish(){completionAddressTestObserver={};if(frame){closeOwnedMainWindow(frame);frame=nullptr;m_pMainWnd=nullptr;}manager.reset();if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",failure},{"scope","Actual native completion controls, held protected metadata read, same-window wake delivery and close without joining. No installed/browser or IDM timing claim."}}.dump(2),false);}
public:BOOL InitInstance()override{CWinApp::InitInstance();INITCOMMONCONTROLSEX common{sizeof(common),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&common);AfxOleInit();int argc=0;auto argv=CommandLineToArgvW(GetCommandLineW(),&argc);try{if(!argv||argc!=2)throw std::runtime_error("Pass fresh output");output=fs::absolute(argv[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Use fresh output");}fs::create_directories(output);manager=std::make_unique<Manager>(output/L"state");auto prefs=manager->state["Settings"];prefs["DownloadFolder"]=utf8((output/L"files").wstring());prefs["CategoryFolders"]=false;prefs["ClipboardMonitor"]=false;prefs["Sound"]=false;prefs["CloseToTray"]=false;manager->setSettings(prefs);frame=new MainWindow(*manager);m_pMainWnd=frame;frame->KillTimer(1);}catch(const std::exception& e){failure=e.what();if(argv)LocalFree(argv);finish();return FALSE;}LocalFree(argv);return TRUE;}
 BOOL OnIdle(LONG)override{if(started)return FALSE;started=true;try{ToolbarComponentTest::run(*frame);result=0;}catch(const std::exception& e){failure=e.what();}finish();PostQuitMessage(result);return FALSE;}int ExitInstance()override{AfxOleTerm(FALSE);return result;}
};CompletionAddressApplication application;
}
