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
 auto& manager=owner.manager;
 Gate probe,launch;std::unique_ptr<CatalogHold> catalog;std::atomic_uint probes=0,launches=0;std::atomic_bool worker=true;unsigned receipts=0,errors=0,phase=0;auto caller=GetCurrentThreadId();std::string problem;bool verified=false;FreezeCloseProbe freeze;
 MainWindow* frame=&owner;auto rootWindow=frame->GetSafeHwnd();Form* form=nullptr;HWND window=nullptr;
 struct Cleanup{Gate& probe;Gate& launch;std::unique_ptr<CatalogHold>& catalog;Manager& manager;~Cleanup(){probe.open();launch.open();if(catalog)catalog->open();manager.fileInfoDecisionPending=false;propertiesOpenProbe={};propertiesOpenLauncher={};propertiesOpenErrorPresenter={};propertiesOpenResultObserver={};inspect={};modalInspect={};}}cleanup{probe,launch,catalog,manager};
 frame->KillTimer(1);{MSG m{};while(PeekMessageW(&m,rootWindow,WM_TIMER,WM_TIMER,PM_REMOVE)){}}frame->modelMaintenance.stop();frame->presentationAcks.stop();frame->ShowWindow(SW_SHOWNOACTIVATE);uiDark=dark;
 auto job=manager.add("https://example.invalid/properties-open","",mode+(dark?"-dark.bin":"-light.bin"),"Main queue",true);job->data["Status"]="Complete";job->data["Size"]=4;job->data["Received"]=4;job->data["Description"]="saved description";manager.save();auto expected=job->target();fs::create_directories(expected.parent_path());atomicText(expected,"done",false);
 const bool failed=mode=="failure"||mode=="modal-failure"||mode=="error-close";
 propertiesOpenProbe=[&](const fs::path& target){worker=worker&&GetCurrentThreadId()!=caller;auto attempt=++probes;if(attempt==1)probe.wait();if(failed)throw std::runtime_error("Owned Properties inspection failure");return mode!="missing"&&!(mode=="retry"&&attempt==1)&&fs::is_regular_file(target);};
 propertiesOpenLauncher=[&](const fs::path& target){worker=worker&&GetCurrentThreadId()!=caller;if(target!=expected)throw std::runtime_error("Wrong Properties file opened");++launches;if(mode=="launch-close"||mode=="launch-failure-close"){launch.wait();if(mode=="launch-failure-close")throw std::runtime_error("Owned Properties committed failure");}};
 propertiesOpenResultObserver=[&]{check(GetCurrentThreadId()==caller,"Physical results are acquired only by the Properties window thread");++receipts;};
 propertiesOpenErrorPresenter=[&](Form& owner,const ListedFileResult& result){++errors;check(&owner==form&&GetCurrentThreadId()==caller&&result.path==expected,"Properties acknowledges its exact physical or launch error on its owner thread");form->SendMessage(WM_TIMER,Form::pulseTimer,0);check(errors==1&&IsWindow(window),"A nested Properties pulse cannot replay or destroy its error presenter");if(mode=="error-close"){form->cancel();check(IsWindow(window),"Close from error acknowledgement retains the active receipt");}};
 auto end=GetTickCount64()+12000;
 inspect=[&]{try{
  if(GetTickCount64()>end)throw std::runtime_error("Properties inspection watchdog");if(phase==99)return;
  if(!window){EnumThreadWindows(caller,[](HWND candidate,LPARAM data)->BOOL{wchar_t title[100]{};GetWindowTextW(candidate,title,100);if(!wcscmp(title,L"File Properties")){*reinterpret_cast<HWND*>(data)=candidate;return FALSE;}return TRUE;},reinterpret_cast<LPARAM>(&window));if(!window)return;form=dynamic_cast<Form*>(CWnd::FromHandlePermanent(window));if(!form)throw std::runtime_error("Properties owner unavailable");}
  auto open=control(window,L"Open"),ok=control(window,L"OK");
  if(phase==0){
   form->KillTimer(Form::pulseTimer);{MSG m{};while(PeekMessageW(&m,window,WM_TIMER,WM_TIMER,PM_REMOVE)){}}
   auto dc=GetDC(window);auto units=DialogUnits::measure(dc,(HFONT)SendMessageW(open,WM_GETFONT,0,0));ReleaseDC(window,dc);for(auto entry:std::vector<std::pair<HWND,int>>{{open,172},{ok,261}}){CRect actual;GetWindowRect(entry.first,&actual);MapWindowPoints(nullptr,window,(POINT*)&actual,2);check(actual==CRect(units.rect(entry.second,227,50,14)),"Properties Open and OK retain the recorded IDM dialog-unit geometry");}
   std::vector<HWND> edits;for(auto child=GetWindow(window,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT)){wchar_t kind[32]{};GetClassNameW(child,kind,32);if(!_wcsicmp(kind,L"Edit"))edits.push_back(child);}check(edits.size()==6,"Properties retains all six editable fields before Open");SetWindowTextW(edits[2],L"unsaved description");if(mode=="freeze-close"){freeze.owner=form;check(SetWindowSubclass(edits[2],FreezeCloseProbe::observe,1,reinterpret_cast<DWORD_PTR>(&freeze))!=FALSE,"Observe Close during file-action control preparation");}
   if(mode=="catalog-close")catalog=std::make_unique<CatalogHold>(manager);
   auto began=GetTickCount64();SendMessageW(open,BM_CLICK,0,0);check(GetTickCount64()-began<250,"Properties Open returns without waiting for catalog, physical inspection or Windows launch");if(mode=="freeze-close"){check(freeze.fired&&freeze.retained&&!freeze.failed&&probes==0&&launches==0,"Close during preparation keeps the owner alive and prevents any unaccepted file inspection");phase=3;return;}check(!IsWindowEnabled(open)&&!IsWindowEnabled(ok),"Physical Open prevents duplicate launch and conflicting metadata save");SendMessageW(open,BM_CLICK,0,0);phase=1;return;
  }
  if(phase==1){if(!probe.entered)return;check(probes==1&&launches==0,"Duplicate button notifications do not replay physical inspection");
   if(mode=="move"){Lock lock(manager.mutex);job->data["FileName"]=mode+(dark?"-dark Unicode 文件.bin":"-light Unicode 文件.bin");expected=job->target();atomicText(expected,"done",false);}
   if(mode=="scan"){Lock lock(manager.mutex);job->data["ScanResult"]={{"Status","Pending"}};}
   if(mode=="removed"){Lock lock(manager.mutex);manager.jobs.erase(std::remove(manager.jobs.begin(),manager.jobs.end(),job),manager.jobs.end());}
   if(mode=="decision-close")manager.fileInfoDecisionPending=true;
   if(mode=="close"||mode=="catalog-close"||mode=="decision-close"){
    auto began=GetTickCount64();SendMessageW(window,WM_CLOSE,0,0);check(GetTickCount64()-began<250&&IsWindow(window),"Close requests cancellation without joining the outstanding inspection");probe.open();phase=3;return;
   }
   if(mode=="modal"||mode=="modal-failure"){
    phase=99;Form modal("Owned Properties modal",300,90,form);modal.init=[&]{modal.label("Owned modal fence",12,12,270);};bool released=false,observed=false;std::string modalProblem;
    modalInspect=[&]{if(!modal.GetSafeHwnd())return;try{if(GetTickCount64()>end)throw std::runtime_error("Properties modal deadline");if(!released){check(!form->IsWindowEnabled(),"An actual child modal disables the Properties owner");released=true;probe.open();return;}if(receipts){check(errors==0&&IsWindow(window)&&!IsWindowEnabled(ok),"An acquired result stays owned behind the child modal without early error or control restoration");observed=true;modal.close();}}catch(const std::exception& e){modalProblem=e.what();probe.open();modal.close();}};
    auto childTimer=SetTimer(nullptr,0,10,modalTimer);if(!childTimer)throw std::runtime_error("Owned child timer unavailable");try{modal.DoModal();}catch(...){KillTimer(nullptr,childTimer);modalInspect={};throw;}KillTimer(nullptr,childTimer);modalInspect={};check(observed&&modalProblem.empty(),"Modal release resumes the exact Properties result without periodic dialog polling");phase=2;return;
   }
   probe.open();phase=2;return;
  }
  if(phase==2){
   if(mode=="launch-close"||mode=="launch-failure-close"){if(!launch.entered)return;auto began=GetTickCount64();SendMessageW(window,WM_CLOSE,0,0);check(GetTickCount64()-began<250&&IsWindow(window),"Close keeps a committed Windows launch alive for acknowledgement");launch.open();phase=3;return;}
   if(!receipts||!IsWindowEnabled(ok))return;
   if(mode=="retry"&&probes==1){check(errors==1&&launches==0,"The first missing-file result remains retryable without changing metadata");SendMessageW(open,BM_CLICK,0,0);return;}
   bool obsolete=mode=="scan"||mode=="removed";check(launches==((failed||mode=="missing"||obsolete)?0u:1u)&&errors==((failed||mode=="missing"||mode=="retry")?1u:0u),"Physical, stale and retry outcomes launch and warn exactly once");
   if(mode=="move")check(probes==2,"A moved download is reinspected and opens only its latest Unicode destination");if(mode=="modal-failure")check(probes==2,"An uncommitted deferred error is reinspected after modal release");if(obsolete)check(!IsWindowEnabled(open),"Scanner or membership invalidation disables stale Open");verified=true;SendMessageW(window,WM_CLOSE,0,0);phase=3;
  }
 }catch(const std::exception& e){problem=e.what();probe.open();launch.open();if(catalog)catalog->open();manager.fileInfoDecisionPending=false;if(form&&IsWindow(window))form->cancel();phase=3;}};
 {MSG ownExit{};while(PeekMessageW(&ownExit,nullptr,WM_QUIT,WM_QUIT,PM_REMOVE)){}}
 auto taskTimer=SetTimer(nullptr,0,10,timer);check(taskTimer!=0,"Create bounded Properties inspection timer");try{fileProperties(frame,manager,job);}catch(...){KillTimer(nullptr,taskTimer);inspect={};throw;}KillTimer(nullptr,taskTimer);inspect={};
 check(problem.empty()&&!probe.expired&&!launch.expired,"Properties completes without a watchdog or stranded physical operation");
 if(mode=="freeze-close")check(freeze.fired&&probes==0&&launches==0&&errors==0,"A canceled preparation starts no physical work after the dialog returns");
 else if(mode=="close"||mode=="catalog-close"||mode=="decision-close")check(probes==1&&launches==0&&errors==0,"Close cancels the uncommitted handoff without launch or stale warning");
 else if(mode=="launch-close"||mode=="launch-failure-close")check(launches==1&&errors==(mode=="launch-failure-close"?1u:0u),"A committed launch or its failure is acknowledged before Properties returns");
 else if(mode=="error-close")check(errors==1&&launches==0,"Reentrant Close acknowledges one error and leaves no launch behind");else check(verified,"Properties preserves its live controls until the physical outcome has retired");
 if(mode=="catalog-close")check(catalog&&catalog->gate.entered&&!catalog->gate.expired,"Canceled Properties returns while the unrelated catalog writer is still held");if(catalog)catalog->open();if(mode=="decision-close")check(manager.fileInfoDecisionPending,"Canceling the file action does not release another File Info decision");manager.fileInfoDecisionPending=false;
 check(str(job->data,"Description")=="saved description"&&worker,"Open preserves unsaved metadata and performs all physical work off the interface thread");
 }
};
class PropertiesOpenApplication:public CWinApp{int result=1;public:BOOL InitInstance()override{
 CWinApp::InitInstance();INITCOMMONCONTROLSEX controls{sizeof(controls),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&controls);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);std::unique_ptr<Manager> manager;MainWindow* frame=nullptr;
 try{if(!args||argc!=2)throw std::runtime_error("Pass fresh output");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}fs::create_directories(output);manager=std::make_unique<Manager>(output/L"state");auto settings=manager->state["Settings"];settings["CloseToTray"]=false;settings["ConfirmExit"]=false;settings["ClipboardMonitor"]=false;settings["ShowTipsOnStartup"]=false;settings["Sound"]=false;settings["CategoryFolders"]=false;settings["DownloadFolder"]=utf8((manager->root/L"files").wstring());manager->setSettings(settings);frame=new MainWindow(*manager);m_pMainWnd=frame;
 for(bool dark:{false,true})for(const std::string mode:{"success","missing","failure","move","scan","removed","retry","modal","modal-failure","close","catalog-close","decision-close","launch-close","launch-failure-close","error-close","freeze-close"})ToolbarComponentTest::run(*frame,dark,mode);
 result=0;}catch(const std::exception& e){failure=e.what();}if(frame){closeOwnedMainWindow(frame);m_pMainWnd=nullptr;}manager.reset();if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",failure},{"realFileLaunched",false},{"persistentMainOwner",true}}.dump(2),false);return FALSE;}
 int ExitInstance()override{AfxOleTerm(FALSE);return result;}};PropertiesOpenApplication application;
}
