// Opens only this process's native forms and private catalog. No browser or
// installed application is controlled, and no network transfer is started.
#define UDM_TOOLBAR_COMPONENT_TEST
#include <afxwin.h>
#include <afxcmn.h>
#include <afxdlgs.h>
#include <afxole.h>
#include <atlimage.h>
#ifdef UDM_DROPDOWN_FROZEN_UI
#include UDM_DROPDOWN_FROZEN_UI
#else
#include "Ui.hpp"
#endif
namespace udm {
static fs::path output;static Json checks=Json::array(),observations=Json::array();static std::string failure;
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
static std::wstring caption(HWND window){wchar_t value[4096]{};GetWindowTextW(window,value,4096);return value;}
static HWND named(HWND parent,const wchar_t* name){for(auto child=GetWindow(parent,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT))if(caption(child)==name)return child;return nullptr;}
static HWND findDialog(const wchar_t* name){struct Query{const wchar_t* name;HWND found=nullptr;}query{name};EnumThreadWindows(GetCurrentThreadId(),[](HWND window,LPARAM context)->BOOL{auto& q=*reinterpret_cast<Query*>(context);if(caption(window)==q.name&&IsWindowVisible(window)){q.found=window;return FALSE;}return TRUE;},reinterpret_cast<LPARAM>(&query));return query.found;}
struct DropdownCase {
 bool address;bool done=false;HWND window=nullptr;UINT fontDpi=0;ULONGLONG began=GetTickCount64();
 void inspectCombo(HWND combo,int expectedDu,const char* label,int expectedCount){
  auto form=dynamic_cast<Form*>(CWnd::FromHandlePermanent(window));check(form!=nullptr,"Inspect the ordinary native Form");
  const int count=static_cast<int>(SendMessageW(combo,CB_GETCOUNT,0,0));check(count==expectedCount,"The compact popup retains every expected history/category item");
  const auto draft=caption(combo);const int selected=static_cast<int>(SendMessageW(combo,CB_GETCURSEL,0,0));
  SetFocus(combo);SendMessageW(combo,CB_SHOWDROPDOWN,TRUE,0);
  check(SendMessageW(combo,CB_GETDROPPEDSTATE,0,0)!=FALSE,"The actual native dropdown opens");
  RECT dropped{};check(SendMessageW(combo,CB_GETDROPPEDCONTROLRECT,0,reinterpret_cast<LPARAM>(&dropped))!=FALSE,"Windows reports the expanded control rectangle");
  COMBOBOXINFO info{sizeof(info)};check(GetComboBoxInfo(combo,&info)!=FALSE&&IsWindowVisible(info.hwndList),"The native popup list is visible");
  RECT list{},closed{};GetWindowRect(info.hwndList,&list);GetWindowRect(combo,&closed);const int expected=form->rect(0,0,1,expectedDu).Height();const int row=static_cast<int>(SendMessageW(combo,CB_GETITEMHEIGHT,0,0));
  const int actual=dropped.bottom-dropped.top;
  observations.push_back({{"name",label},{"configuredDialogUnits",expectedDu},{"expectedPixels",expected},{"expandedPixels",actual},{"listPixels",list.bottom-list.top},{"closedPixels",closed.bottom-closed.top},{"rowPixels",row},{"count",count},{"dpi",GetDpiForWindow(window)},{"fontDpi",fontDpi}});
  // Windows rounds CBS_* lists to complete native rows; the popup must stay
  // within one row plus borders of its reference-defined maximum extent.
  const int populatedExtent=std::min<int>(expected,count*row+closed.bottom-closed.top+4);
#ifndef UDM_DROPDOWN_FROZEN_UI
  check(actual>0&&actual<=expected+row+4&&actual>=populatedExtent-row-4,"Expanded geometry respects its reference cap and native row/count rounding");
#else
  (void)populatedExtent;
  check(SendMessageW(combo,CB_GETMINVISIBLE,0,0)==30,"The frozen qualified control retains the themed Windows default of 30 visible rows");
#endif
  check(list.bottom-list.top>row,"The popup exposes multiple complete selectable rows");
#ifndef UDM_DROPDOWN_FROZEN_UI
  check(list.bottom-list.top<count*row,"The compact list scrolls instead of covering the screen with all history entries");
#endif
  SendMessageW(combo,CB_SHOWDROPDOWN,FALSE,0);check(caption(combo)==draft,"Opening and closing the list preserves the current draft");
  SendMessageW(combo,CB_SETCURSEL,count-1,0);check(SendMessageW(combo,CB_GETCURSEL,0,0)==count-1,"The final retained entry remains selectable beyond the visible viewport");
  SendMessageW(combo,CB_SETCURSEL,selected,0);if(selected==CB_ERR)SetWindowTextW(combo,draft.c_str());
  check(caption(combo)==draft,"Restoring the selection retains the exact initial draft");
 }
 void tick(){
  if(done)return;if(GetTickCount64()-began>20000)throw std::runtime_error("Native dropdown observation timed out.");if(!window)window=findDialog(address?L"Enter new address to download":L"Download File Info");if(!window)return;
  std::vector<HWND> combos;for(auto child=GetWindow(window,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT)){wchar_t kind[32]{};GetClassNameW(child,kind,32);if(!_wcsicmp(kind,L"COMBOBOX"))combos.push_back(child);}
  fontDpi=GetDpiForWindow(window);
  if(address){if(combos.size()!=1||SendMessageW(combos[0],CB_GETCOUNT,0,0)!=25)return;
#ifdef UDM_DROPDOWN_FROZEN_UI
   inspectCombo(combos[0],230,"Add URL",25);
#else
   inspectCombo(combos[0],153,"Add URL",25);
#endif
   check(caption(combos[0])==L"https://typed.test/preserve?value=1","History population and dropdown inspection preserve the typed URL");
  }else{if(combos.size()!=2||SendMessageW(combos[1],CB_GETCOUNT,0,0)!=21||!IsWindowEnabled(named(window,L"&Start Download")))return;
#ifdef UDM_DROPDOWN_FROZEN_UI
   inspectCombo(combos[0],230,"Category",32);inspectCombo(combos[1],230,"Save As",21);
#else
   inspectCombo(combos[0],64,"Category",32);inspectCombo(combos[1],86,"Save As",21);
#endif
  }
#ifndef UDM_DROPDOWN_FROZEN_UI
  // Exercise the production WM_DPICHANGED handler on these owned forms. This
  // is controlled message coverage, not a physical multi-monitor comparison.
  for(UINT dpi:{96u,144u,192u}){RECT suggested{};GetWindowRect(window,&suggested);SendMessageW(window,WM_DPICHANGED,MAKEWPARAM(dpi,dpi),reinterpret_cast<LPARAM>(&suggested));fontDpi=dpi;check(IsWindowVisible(window),"The owned form remains visible after a scaling-change message");if(address)inspectCombo(combos[0],153,"Add URL",25);else{inspectCombo(combos[0],64,"Category",32);inspectCombo(combos[1],86,"Save As",21);}}
#endif
  done=true;const auto cancel=named(window,L"&Cancel");check(cancel&&IsWindowEnabled(cancel),"Ordinary Cancel remains available after list interaction");SendMessageW(window,WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(cancel),BN_CLICKED),reinterpret_cast<LPARAM>(cancel));
 }
};
static DropdownCase* active=nullptr;
static void CALLBACK observe(HWND,UINT,UINT_PTR,DWORD){if(!active)return;try{active->tick();}catch(const std::exception& error){failure=error.what();active->done=true;if(active->window)PostMessageW(active->window,WM_CLOSE,0,0);}}
class DropdownOwner:public CFrameWnd {void PostNcDestroy()override{}};
class DropdownApplication:public CWinApp {
 int result=1;
public:BOOL InitInstance()override{
  CWinApp::InitInstance();INITCOMMONCONTROLSEX controls{sizeof(controls),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&controls);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);
  try{
   if(!args||argc!=3)throw std::runtime_error("Pass a fresh output directory and light/dark.");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required.");}fs::create_directories(output);uiDark=useDarkUi(std::wstring(args[2])==L"dark",windowsHighContrast());
   Manager manager(output/L"catalog");auto settings=manager.state["Settings"];settings["DownloadFolder"]=utf8((output/L"files").native());settings["CategoryFolders"]=false;settings["PrefetchFileInfo"]=false;settings["ClipboardMonitor"]=false;settings["Sound"]=false;
   settings["SaveFolderHistory"]=Json::array();settings["CustomCategories"]=Json::array();settings["IdmCategoryDefaults"]=false;settings["HiddenBuiltinCategories"]=Json::array();for(int n=0;n<25;++n){settings["SaveFolderHistory"].push_back(utf8((output/(L"folder-"+std::to_wstring(n))).native()));settings["CustomCategories"].push_back("Dropdown category "+std::to_string(n));}manager.setSettings(settings);
   for(int n=0;n<30;++n)manager.jobs.push_back(std::make_shared<Job>(Json{{"Id",guid()},{"Url","https://history.test/"+std::to_string(n)},{"FileName","history.bin"},{"Folder",utf8((output/L"files").native())},{"Status","Paused"},{"Queue","Main queue"}}));manager.save();
   DropdownOwner owner;check(owner.Create(nullptr,L"Private dropdown owner",WS_OVERLAPPEDWINDOW,CRect(0,0,80,80))!=FALSE,"Create the hidden private owner");m_pMainWnd=&owner;
   struct Reset{~Reset(){active=nullptr;}}reset;
   for(bool address:{true,false}){DropdownCase state{address};active=&state;const auto timer=SetTimer(nullptr,0,15,observe);check(timer!=0,"Observe the actual owned native dialog");try{if(address)addAddress(&owner,manager,"https://typed.test/preserve?value=1");else{auto job=manager.jobs.back();job->data["Size"]=777;job->data["BrowserReportedDirectSize"]=777;job->data["RequiresRequestCapture"]=true;check(!downloadInfo(&owner,manager,job),"File Info closes through Cancel");}}catch(...){KillTimer(nullptr,timer);throw;}KillTimer(nullptr,timer);check(failure.empty(),failure.empty()?"The dropdown case finished":failure.c_str());check(state.done,"All intended lists were inspected before closing");active=nullptr;}
   check(manager.jobs.size()==30&&!manager.fileInfoDecisionPending,"List interaction and cancellation preserve the entire private catalog");manager.stop();m_pMainWnd=nullptr;owner.DestroyWindow();result=0;
  }catch(const std::exception& error){failure=error.what();m_pMainWnd=nullptr;}
  if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",failure},{"observations",observations},{"liveIdmCompared",false},{"realNetworkTransfers",0}}.dump(2),false);return FALSE;
 }
 int ExitInstance()override{AfxOleTerm(FALSE);return result;}
};DropdownApplication application;
}
