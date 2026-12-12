// Drives only this executable's hidden owner, private catalog and Add URL form.
#define UDM_TOOLBAR_COMPONENT_TEST
#include <afxwin.h>
#include <afxcmn.h>
#include <afxdlgs.h>
#include <afxole.h>
#include <atlimage.h>
#ifdef UDM_ADD_ADDRESS_FROZEN_UI
#include UDM_ADD_ADDRESS_FROZEN_UI
#else
#include "Ui.hpp"
#endif
#include <future>
namespace udm {
struct CatalogCheckpointTestAccess {static void observe(Manager& manager,std::function<void(const char*)> callback){Lock lock(manager.mutex);manager.catalogCheckpoint=std::move(callback);}};
static fs::path output;static Json checks=Json::array(),observations=Json::object();static std::string failure;
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
static std::wstring caption(HWND window){wchar_t value[2048]{};GetWindowTextW(window,value,2048);return value;}
static HWND named(HWND parent,const wchar_t* name){for(auto window=GetWindow(parent,GW_CHILD);window;window=GetWindow(window,GW_HWNDNEXT))if(caption(window)==name)return window;return nullptr;}
static HWND ownedWindow(const wchar_t* title,bool prefix=false,HWND owner=nullptr){struct Query{const wchar_t* title;bool prefix;HWND owner,result=nullptr;}query{title,prefix,owner};EnumThreadWindows(GetCurrentThreadId(),[](HWND window,LPARAM context)->BOOL{auto& q=*reinterpret_cast<Query*>(context);const auto value=caption(window);if((q.prefix?value.rfind(q.title,0)==0:value==q.title)&&(!q.owner||GetWindow(window,GW_OWNER)==q.owner)){q.result=window;return FALSE;}return TRUE;},reinterpret_cast<LPARAM>(&query));return query.result;}
struct AddAddressCase {
 Manager& manager;std::string mode;std::function<void()> release;std::atomic_bool& held;HWND window=nullptr,combo=nullptr,user=nullptr,password=nullptr;int stage=0;bool done=false,errorSeen=false;
 ULONGLONG began=GetTickCount64();
 void controls(){
  combo=FindWindowExW(window,nullptr,L"COMBOBOX",nullptr);std::vector<HWND> edits;
  for(auto child=GetWindow(window,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT)){wchar_t kind[32]{};GetClassNameW(child,kind,32);if(!_wcsicmp(kind,L"EDIT"))edits.push_back(child);}
  check(combo&&edits.size()==2,"The ordinary address combo and both authorization edits are constructed");user=edits[0];password=edits[1];
 }
 void draft(){
  SetWindowTextW(combo,L"https://draft.test/typed?value=1");const auto auth=named(window,L"Use &authorization");check(auth!=nullptr,"The authorization option remains in the ordinary Add URL layout");SendMessageW(auth,BM_CLICK,0,0);
  check(IsWindowEnabled(user)&&IsWindowEnabled(password),"Checking authorization enables both login edits");SetWindowTextW(user,L"owned-user");SetWindowTextW(password,L"owned-password");
 }
 void cancel(){done=true;const auto control=named(window,L"&Cancel");check(control!=nullptr,"The ordinary Cancel button is available");SendMessageW(control,BM_CLICK,0,0);}
 void tick(){
  if(done)return;if(GetTickCount64()-began>15000)throw std::runtime_error("Add URL UI check timed out.");
  if(!window)window=ownedWindow(L"Enter new address to download",true);if(!window||!IsWindowVisible(window))return;
  if(mode=="held-history"){
   controls();
#ifdef UDM_ADD_ADDRESS_FROZEN_UI
   check(!held,"The frozen Add URL waits for catalog release before constructing its controls");
#else
   check(held,"The current Add URL constructs its input while the catalog writer is still held");
#endif
   observations["firstControlObservationMs"]=GetTickCount64()-began;cancel();return;
  }
  if(mode=="foreign-decision"){
   controls();check(manager.fileInfoDecisionPending,"An unrelated download decision remains owned while Add URL is usable");SetWindowTextW(combo,L"https://draft.test/foreign");check(caption(combo)==L"https://draft.test/foreign","Typing does not wait for or clear a foreign download decision");cancel();return;
  }
  if(stage==0){
   controls();
   if(mode=="history-selection"){
    if(SendMessageW(combo,CB_GETCOUNT,0,0)!=3)return;
    SendMessageW(combo,CB_SETCURSEL,0,0);check(caption(combo)==L"https://history.test/newest","Selecting the newest recent address updates the editable field");cancel();return;
   }
   draft();
   if(mode=="history-edit"){
    COMBOBOXINFO info{sizeof(info)};check(GetComboBoxInfo(combo,&info)!=FALSE,"The address edit exposes its ordinary native editing surface");SetFocus(info.hwndItem);SendMessageW(combo,CB_SETEDITSEL,0,MAKELPARAM(7,12));stage=1;release();return;
   }
   const auto ok=named(window,L"O&K");check(ok&&IsWindowEnabled(ok),"OK is enabled before accepting the prepared address");stage=1;SendMessageW(ok,BM_CLICK,0,0);return;
  }
  if(mode=="history-edit"){
   if(SendMessageW(combo,CB_GETCOUNT,0,0)!=3)return;
   check(caption(combo)==L"https://draft.test/typed?value=1"&&caption(user)==L"owned-user"&&caption(password)==L"owned-password","Late history preserves the complete typed address and login draft");
   const DWORD selected=static_cast<DWORD>(SendMessageW(combo,CB_GETEDITSEL,0,0));COMBOBOXINFO info{sizeof(info)};GetComboBoxInfo(combo,&info);
   check(LOWORD(selected)==7&&HIWORD(selected)==12&&GetFocus()==info.hwndItem,"Late history preserves the edit selection and keyboard focus");cancel();return;
  }
  if(mode=="submit-held"&&stage==1){
   if(!held)return;observations["acceptedDecisionOwned"]=manager.fileInfoDecisionPending.load();check(manager.fileInfoDecisionPending&&IsWindowVisible(window),"The accepted command is owned while its modal form keeps dispatching");
   check(!IsWindowEnabled(combo)&&!IsWindowEnabled(user)&&!IsWindowEnabled(password)&&!IsWindowEnabled(named(window,L"O&K"))&&!IsWindowEnabled(named(window,L"&Cancel")),"Accepted admission prevents edits, repeated OK and abandoned acknowledgement");
   SendMessageW(window,WM_CLOSE,0,0);check(IsWindow(window),"Closing cannot discard a committed command before acknowledgement");
   RedrawWindow(window,nullptr,nullptr,RDW_INVALIDATE|RDW_UPDATENOW|RDW_ALLCHILDREN);check(held,"Painting returns while the accepted worker remains held");
   SetWindowTextW(combo,L"https://must-not-be-used.test/changed");SetWindowTextW(user,L"changed-user");stage=2;release();return;
  }
  if(mode=="submit-error"){
   if(auto box=ownedWindow(L"UDM",false,window)){
    const auto ok=named(box,L"OK");if(!ok||!IsWindowVisible(box)||!IsWindowEnabled(ok))return;
    if(!errorSeen){check(stage==1,"One admission failure produces one owned error message");errorSeen=true;stage=2;check(ok!=nullptr,"The owned admission error can be acknowledged");}
    // The dark Form uses its own button ID; the native light message box uses
    // IDOK. Dispatch the observed button's command after it is fully visible.
    SendMessageW(box,WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(ok),BN_CLICKED),reinterpret_cast<LPARAM>(ok));return;
   }
   if(stage==2&&IsWindowEnabled(named(window,L"O&K"))){
    check(!manager.fileInfoDecisionPending&&caption(combo)==L"https://draft.test/typed?value=1"&&caption(user)==L"owned-user"&&caption(password)==L"owned-password","An admission failure releases the guard and retains the complete draft");
    check(manager.jobs.size()==3&&Json::parse(readText(manager.root/L"state.json"))["Downloads"].size()==3,"A real failed catalog save leaves no extra in-memory or saved download");
    check(IsWindowEnabled(user)&&IsWindowEnabled(password)&&IsWindowEnabled(named(window,L"&Cancel")),"The previous enabled controls are restored after failure");stage=3;SendMessageW(named(window,L"O&K"),BM_CLICK,0,0);return;
   }
  }
 }
};
static AddAddressCase* active=nullptr;
static void CALLBACK inspect(HWND,UINT,UINT_PTR,DWORD){if(!active)return;try{active->tick();}catch(const std::exception& error){failure=error.what();active->done=true;active->release();try{atomicText(output/L"fixture-failure.json",Json{{"error",failure},{"stage",active->stage},{"mode",active->mode}}.dump(2),false);}catch(...){}if(active->window){if(auto box=ownedWindow(L"UDM",false,active->window))PostMessageW(box,WM_CLOSE,0,0);PostMessageW(active->window,WM_CLOSE,0,0);}}}
class AddressOwner:public CFrameWnd {void PostNcDestroy()override{}};
class AddAddressApplication:public CWinApp {
 int result=1;
public:BOOL InitInstance()override{
 CWinApp::InitInstance();INITCOMMONCONTROLSEX controls{sizeof(controls),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&controls);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);
 try{
  if(!args||argc!=4)throw std::runtime_error("Pass a fresh output folder, case and light/dark.");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required.");}fs::create_directories(output);const std::string mode=utf8(args[2]);const bool dark=std::wstring(args[3])==L"dark";uiDark=useDarkUi(dark,windowsHighContrast());observations["mode"]=mode;observations["darkMode"]=uiDark;
  Manager manager(output/L"catalog");auto settings=manager.state["Settings"];settings["DownloadFolder"]=utf8((output/L"files").native());settings["CategoryFolders"]=false;settings["PrefetchFileInfo"]=false;settings["ClipboardMonitor"]=false;settings["Sound"]=false;manager.setSettings(settings);
  for(const auto* url:{"https://history.test/oldest","https://history.test/middle","https://history.test/newest"})manager.jobs.push_back(std::make_shared<Job>(Json{{"Id",guid()},{"Url",url},{"FileName","history.bin"},{"Folder",utf8((output/L"files").native())},{"Status","Paused"},{"Queue","Main queue"}}));manager.save();
  std::promise<void> release,entered;auto gate=release.get_future().share(),ready=entered.get_future().share();std::atomic_bool held=false,injected=false;std::atomic_uint offers=0;JobPtr presented;std::thread writer;
  const auto unblock=[&]{try{release.set_value();}catch(...) {}};
  struct Cleanup{Manager& manager;std::function<void()> release;std::thread& writer;~Cleanup(){release();if(writer.joinable())writer.join();manager.fileInfoDecisionPending=false;CatalogCheckpointTestAccess::observe(manager,{});
#ifndef UDM_ADD_ADDRESS_FROZEN_UI
   addAddressHistoryTestObserver={};addAddressAdmissionTestObserver={};addAddressTestPresent={};
#endif
  }}cleanup{manager,unblock,writer};
  if(mode=="held-history"){writer=std::thread([&]{Lock lock(manager.mutex);held=true;entered.set_value();gate.wait_for(std::chrono::seconds(3));held=false;});check(ready.wait_for(std::chrono::seconds(3))==std::future_status::ready,"A real catalog writer is held before Add URL opens");}
  if(mode=="foreign-decision")manager.fileInfoDecisionPending=true;
#ifndef UDM_ADD_ADDRESS_FROZEN_UI
  if(mode=="history-edit")addAddressHistoryTestObserver=[&](const char* stage){if(std::string(stage)=="before-read"){held=true;entered.set_value();gate.wait();held=false;}};
  addAddressAdmissionTestObserver=[&](const char*){++offers;if(mode=="submit-held"){held=true;gate.wait();held=false;}};
  if(mode=="submit-error")CatalogCheckpointTestAccess::observe(manager,[&](const char* stage){if(std::string(stage)=="snapshot-prepared"&&!injected.exchange(true))throw std::runtime_error("Owned Add URL save failure");});
  addAddressTestPresent=[&](CWnd*,Manager&,JobPtr job){check(!presented,"A successful accepted command presents File Info once");presented=std::move(job);};
#else
  check(mode=="held-history","The frozen comparison is limited to the unchanged Add URL opening path");
#endif
  AddressOwner owner;check(owner.Create(nullptr,L"Private Add URL test owner",WS_OVERLAPPEDWINDOW,CRect(0,0,80,80))!=FALSE,"Create the hidden private native owner");m_pMainWnd=&owner;AddAddressCase state{manager,mode,unblock,held};active=&state;
  struct Active{~Active(){active=nullptr;}}reset;
  const auto timer=SetTimer(nullptr,0,15,inspect);check(timer!=0,"An observation-only UI timer runs while the ordinary dialog is open");
  try{addAddress(&owner,manager,"https://initial.test/file.bin");}catch(...){KillTimer(nullptr,timer);throw;}KillTimer(nullptr,timer);check(failure.empty(),failure.empty()?"The UI case finished without errors":failure.c_str());
  if(mode=="held-history"){
#ifndef UDM_ADD_ADDRESS_FROZEN_UI
   check(held,"Cancel joins its advisory reader while the foreign catalog writer is still held");
#endif
   unblock();writer.join();
  }
  if(mode=="submit-held"||mode=="submit-error"){
   check(presented&&offers==(mode=="submit-error"?2u:1u)&&manager.jobs.size()==4,"Only one acknowledged new download is added and presented");
   check(str(presented->data,"Url")=="https://draft.test/typed?value=1"&&basicLogin(readHeaders(presented->data))==std::make_pair(std::string("owned-user"),std::string("owned-password")),"The worker uses the accepted address and credentials rather than later control contents");
   check(!manager.fileInfoDecisionPending&&!manager.isActive(presented)&&str(presented->data,"Status")=="Paused","Acknowledgement releases the decision guard before File Info without starting a transfer");
   if(mode=="submit-error")check(state.errorSeen&&injected&&Json::parse(readText(manager.root/L"state.json"))["Downloads"].size()==4,"The real failed save is acknowledged and retry durably records exactly one new download");
  }else check(state.done&&manager.jobs.size()==3,"Cancelling Add URL preserves every existing history record without adding a download");
  if(mode=="foreign-decision")check(manager.fileInfoDecisionPending,"Cancelling the address dialog leaves another command's decision flag unchanged");
  manager.fileInfoDecisionPending=false;manager.stop();m_pMainWnd=nullptr;owner.DestroyWindow();result=0;
 }catch(const std::exception& error){failure=error.what();m_pMainWnd=nullptr;}
 if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",failure},{"observations",observations},{"realNetworkTransfers",0}}.dump(2),false);return FALSE;
 }
 int ExitInstance()override{AfxOleTerm(FALSE);return result;}
};AddAddressApplication application;
}
