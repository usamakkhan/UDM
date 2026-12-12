#define UDM_TOOLBAR_COMPONENT_TEST
#include "App.cpp"
#include <condition_variable>
namespace udm {
static Json checks=Json::array();static fs::path output;static std::string failure;
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
static HWND control(HWND parent,const wchar_t* label){for(auto child=GetWindow(parent,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT)){wchar_t text[256]{};GetWindowTextW(child,text,256);if(!wcscmp(text,label))return child;}throw std::runtime_error("Missing owned Properties control");}
struct Gate{std::mutex mutex;std::condition_variable wake;bool released=false;std::atomic_bool entered=false,expired=false;void wait(){entered=true;std::unique_lock lock(mutex);expired=!wake.wait_for(lock,std::chrono::seconds(8),[&]{return released;});if(expired)throw std::runtime_error("Owned Properties deadline");}void open(){{std::lock_guard lock(mutex);released=true;}wake.notify_all();}};
struct CatalogHold{Gate gate;std::thread worker;explicit CatalogHold(Manager& manager){worker=std::thread([&]{Lock lock(manager.mutex);gate.wait();});auto end=GetTickCount64()+3000;while(!gate.entered&&GetTickCount64()<end)Sleep(1);if(!gate.entered){open();throw std::runtime_error("Catalog fixture deadline");}}void open(){gate.open();if(worker.joinable())worker.join();}~CatalogHold(){open();}};
struct FreezeCloseProbe{Form* owner=nullptr;bool fired=false,retained=false,failed=false;static LRESULT CALLBACK observe(HWND window,UINT message,WPARAM w,LPARAM l,UINT_PTR id,DWORD_PTR data){auto& state=*reinterpret_cast<FreezeCloseProbe*>(data);if(message==WM_ENABLE&&!w&&!state.fired){state.fired=true;try{state.owner->cancel();state.retained=IsWindow(state.owner->GetSafeHwnd())!=FALSE;}catch(...){state.failed=true;}}if(message==WM_NCDESTROY)RemoveWindowSubclass(window,observe,id);return DefSubclassProc(window,message,w,l);}};
static std::function<void()> inspect,modalInspect;
static void CALLBACK timer(HWND,UINT,UINT_PTR,DWORD){if(inspect)inspect();}
static void CALLBACK modalTimer(HWND,UINT,UINT_PTR,DWORD){if(modalInspect)modalInspect();}
class ToolbarComponentTest{
public:static void run(MainWindow& owner,bool dark,const std::string& mode){
 auto& manager=owner.manager;Gate browser;std::unique_ptr<CatalogHold> catalog;std::atomic_uint calls=0;std::atomic_bool worker=true;unsigned observed=0,receipts=0,errors=0,phase=0;auto caller=GetCurrentThreadId();std::string problem;bool verified=false,observerClosed=false;FreezeCloseProbe freeze;Form* form=nullptr;HWND window=nullptr;
 struct Cleanup{Gate& browser;std::unique_ptr<CatalogHold>& catalog;Manager& manager;~Cleanup(){browser.open();if(catalog)catalog->open();manager.fileInfoDecisionPending=false;propertiesPageErrorPresenter={};propertiesPageResultObserver={};formRefreshPageLauncher={};formRefreshPageObserver={};inspect={};modalInspect={};}}cleanup{browser,catalog,manager};
 owner.KillTimer(1);{MSG m{};while(PeekMessageW(&m,owner.GetSafeHwnd(),WM_TIMER,WM_TIMER,PM_REMOVE)){}}owner.modelMaintenance.stop();owner.presentationAcks.stop();owner.ShowWindow(SW_SHOWNOACTIVATE);uiDark=dark;
 const auto page="https://example.invalid/original-page?case="+mode+(dark?"-dark":"-light");auto job=manager.add("https://example.invalid/download","",mode+(dark?"-dark.bin":"-light.bin"),"Main queue",true);job->data["Status"]="Complete";job->data["Size"]=4;job->data["Received"]=4;job->data["Description"]="saved description";job->data["DownloadPage"]=page;manager.save();
 bool failed=mode=="failure"||mode=="modal-failure"||mode=="close-failure"||mode=="error-close";
 formRefreshPageObserver=[&](const std::string& address){++observed;check(GetCurrentThreadId()==caller&&address==page,"The immutable source address is prepared on its Properties owner thread");if(mode=="observer-close"){form->cancel();observerClosed=IsWindow(window)!=FALSE;}};
 formRefreshPageLauncher=[&](const std::string& address){worker=worker&&GetCurrentThreadId()!=caller;auto attempt=++calls;if(address!=page)throw std::runtime_error("Wrong Properties page opened");if(attempt==1)browser.wait();if(failed||(mode=="retry"&&attempt==1))throw std::runtime_error("Owned Properties browser failure");};
 propertiesPageResultObserver=[&]{check(GetCurrentThreadId()==caller,"The settled browser handoff returns to its exact Properties window thread");++receipts;};
 propertiesPageErrorPresenter=[&](Form& target,const ShellAddressResult& result){++errors;check(&target==form&&GetCurrentThreadId()==caller&&result.address==page&&result.error=="Owned Properties browser failure","Properties owns the exact late browser error and source address");form->SendMessage(WM_TIMER,Form::pulseTimer,0);check(errors==1&&IsWindow(window),"A nested Properties pulse cannot repeat or destroy its browser error presenter");if(mode=="error-close"){form->cancel();check(IsWindow(window),"Reentrant Close waits for browser error acknowledgement");}};
 auto end=GetTickCount64()+12000;
 inspect=[&]{try{
  if(GetTickCount64()>end)throw std::runtime_error("Properties browser watchdog");if(phase==99)return;
  if(!window){EnumThreadWindows(caller,[](HWND candidate,LPARAM data)->BOOL{wchar_t title[100]{};GetWindowTextW(candidate,title,100);if(!wcscmp(title,L"File Properties")){*reinterpret_cast<HWND*>(data)=candidate;return FALSE;}return TRUE;},reinterpret_cast<LPARAM>(&window));if(!window)return;form=dynamic_cast<Form*>(CWnd::FromHandlePermanent(window));if(!form)throw std::runtime_error("Properties owner unavailable");}
  auto link=control(window,wide(page).c_str()),ok=control(window,L"OK"),open=control(window,L"Open");auto click=[&]{SendMessageW(window,WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(link),STN_CLICKED),reinterpret_cast<LPARAM>(link));};
  if(phase==0){
   form->KillTimer(Form::pulseTimer);{MSG m{};while(PeekMessageW(&m,window,WM_TIMER,WM_TIMER,PM_REMOVE)){}}
   std::vector<HWND> edits;for(auto child=GetWindow(window,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT)){wchar_t kind[32]{};GetClassNameW(child,kind,32);if(!_wcsicmp(kind,L"Edit"))edits.push_back(child);}check(edits.size()==6,"Source-page handoff retains all six Properties fields");SetWindowTextW(edits[2],L"unsaved description");
   if(mode=="freeze-close"){freeze.owner=form;check(SetWindowSubclass(edits[2],FreezeCloseProbe::observe,1,reinterpret_cast<DWORD_PTR>(&freeze))!=FALSE,"Observe Close during source-page control preparation");}
   if(mode=="catalog-close")catalog=std::make_unique<CatalogHold>(manager);
   auto began=GetTickCount64();click();check(GetTickCount64()-began<250,"The source-page command returns without waiting for Windows or catalog ownership");
   if(mode=="freeze-close"||mode=="observer-close"){check(calls==0&&((mode=="freeze-close"&&freeze.fired&&freeze.retained&&!freeze.failed)||(mode=="observer-close"&&observerClosed)),"Close before acceptance retains the owner and prevents any browser worker from starting");phase=3;return;}
   check(!IsWindowEnabled(link)&&!IsWindowEnabled(ok)&&!IsWindowEnabled(open),"Pending browser handoff prevents duplicate launch and conflicting file or metadata actions");click();phase=1;return;
  }
  if(phase==1){if(!browser.entered)return;check(calls==1&&observed==1&&receipts==0,"Repeated notifications do not replay or retire the accepted browser handoff");
   if(mode=="decision-close")manager.fileInfoDecisionPending=true;
   if(mode=="close"||mode=="close-failure"||mode=="catalog-close"||mode=="decision-close"){auto began=GetTickCount64();SendMessageW(window,WM_CLOSE,0,0);check(GetTickCount64()-began<250&&IsWindow(window),"Close remains responsive while retaining an accepted browser handoff");browser.open();phase=3;return;}
   if(mode=="modal"||mode=="modal-failure"){
    phase=99;Form modal("Owned Properties page modal",300,90,form);modal.init=[&]{modal.label("Owned modal fence",12,12,270);};bool released=false,seen=false;std::string modalProblem;
    modalInspect=[&]{if(!modal.GetSafeHwnd())return;try{if(GetTickCount64()>end)throw std::runtime_error("Page modal watchdog");if(!released){check(!form->IsWindowEnabled(),"An actual child modal fences browser-result presentation");released=true;browser.open();return;}if(receipts){check(errors==0&&!IsWindowEnabled(ok)&&IsWindow(window),"The settled browser outcome remains owned behind its modal");seen=true;modal.close();}}catch(const std::exception& e){modalProblem=e.what();browser.open();modal.close();}};
    auto childTimer=SetTimer(nullptr,0,10,modalTimer);if(!childTimer)throw std::runtime_error("Child inspection timer unavailable");try{modal.DoModal();}catch(...){KillTimer(nullptr,childTimer);modalInspect={};throw;}KillTimer(nullptr,childTimer);modalInspect={};check(seen&&modalProblem.empty(),"Modal release resumes the retained browser result with periodic dialog timers removed");phase=2;return;
   }
   browser.open();phase=2;return;
  }
  if(phase==2){if(!receipts||!IsWindowEnabled(ok))return;
   if(mode=="retry"&&calls==1){check(errors==1&&IsWindowEnabled(link),"A failed browser launch remains explicitly retryable");click();return;}
   check(calls==(mode=="retry"?2u:1u)&&observed==calls&&receipts==calls&&errors==((failed||mode=="retry")?1u:0u),"Each accepted browser launch and its error receipt retire exactly once");verified=true;SendMessageW(window,WM_CLOSE,0,0);phase=3;
  }
 }catch(const std::exception& e){problem=e.what();browser.open();if(catalog)catalog->open();manager.fileInfoDecisionPending=false;if(form&&IsWindow(window))form->cancel();phase=3;}};
 {MSG ownExit{};while(PeekMessageW(&ownExit,nullptr,WM_QUIT,WM_QUIT,PM_REMOVE)){}}
 auto taskTimer=SetTimer(nullptr,0,10,timer);check(taskTimer!=0,"Create bounded source-page inspection timer");try{fileProperties(&owner,manager,job);}catch(...){KillTimer(nullptr,taskTimer);inspect={};throw;}KillTimer(nullptr,taskTimer);inspect={};check(problem.empty()&&!browser.expired,"Properties returns without a watchdog or abandoned browser handoff");
 if(mode=="freeze-close"||mode=="observer-close")check(calls==0&&receipts==0&&errors==0,"Pre-acceptance Close launches no browser and leaves no result behind");
 else if(mode=="close"||mode=="close-failure"||mode=="catalog-close"||mode=="decision-close"||mode=="error-close")check(calls==1&&receipts==1&&errors==((mode=="close-failure"||mode=="error-close")?1u:0u),"Accepted browser success or failure is acknowledged before Close returns");else check(verified,"The source-page result retires before controls become actionable again");
 if(mode=="catalog-close")check(catalog&&catalog->gate.entered&&!catalog->gate.expired,"The browser handoff and Close settle while an unrelated catalog writer is held");if(catalog)catalog->open();if(mode=="decision-close")check(manager.fileInfoDecisionPending,"The browser handoff does not release another File Info decision");manager.fileInfoDecisionPending=false;
 check(str(job->data,"Description")=="saved description"&&str(job->data,"DownloadPage")==page&&worker,"Browser launch preserves unsaved metadata and keeps Windows work off the interface thread");
 }
};
class PropertiesPageApplication:public CWinApp{int result=1;public:BOOL InitInstance()override{
 CWinApp::InitInstance();INITCOMMONCONTROLSEX controls{sizeof(controls),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&controls);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);std::unique_ptr<Manager> manager;MainWindow* frame=nullptr;
 try{if(!args||argc!=2)throw std::runtime_error("Pass fresh output");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}fs::create_directories(output);manager=std::make_unique<Manager>(output/L"state");auto settings=manager->state["Settings"];settings["CloseToTray"]=false;settings["ConfirmExit"]=false;settings["ClipboardMonitor"]=false;settings["ShowTipsOnStartup"]=false;settings["Sound"]=false;settings["CategoryFolders"]=false;settings["DownloadFolder"]=utf8((manager->root/L"files").wstring());manager->setSettings(settings);frame=new MainWindow(*manager);m_pMainWnd=frame;
 for(bool dark:{false,true})for(const std::string mode:{"success","failure","retry","modal","modal-failure","close","close-failure","catalog-close","decision-close","error-close","freeze-close","observer-close"})ToolbarComponentTest::run(*frame,dark,mode);
 result=0;}catch(const std::exception& e){failure=e.what();}if(frame){closeOwnedMainWindow(frame);m_pMainWnd=nullptr;}manager.reset();if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",failure},{"realBrowserLaunched",false},{"persistentMainOwner",true}}.dump(2),false);return FALSE;}
 int ExitInstance()override{AfxOleTerm(FALSE);return result;}};PropertiesPageApplication application;
}
