#define UDM_TOOLBAR_COMPONENT_TEST
#include "Core.hpp"
#include "Ui.hpp"
#include "UpdateUi.hpp"
#include "ShareUi.hpp"
#include "AboutUi.hpp"
#include <condition_variable>
namespace udm {
static Json checks=Json::array();static fs::path output;static std::string productFailure;
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
static std::wstring textOf(HWND window){wchar_t value[4096]{};GetWindowTextW(window,value,4096);return value;}
static std::wstring caption(HWND window){auto value=textOf(window);value.erase(std::remove(value.begin(),value.end(),L'&'),value.end());return value;}
static HWND named(const wchar_t* title){struct Query{const wchar_t* title;HWND found=nullptr;} q{title};EnumThreadWindows(GetCurrentThreadId(),[](HWND window,LPARAM data)->BOOL{auto& q=*reinterpret_cast<Query*>(data);if(textOf(window)==q.title)q.found=window;return TRUE;},reinterpret_cast<LPARAM>(&q));return q.found;}
static HWND button(HWND window,const std::wstring& label){for(auto c=GetWindow(window,GW_CHILD);c;c=GetWindow(c,GW_HWNDNEXT)){wchar_t kind[64]{};GetClassNameW(c,kind,64);if(!wcscmp(kind,L"Button")&&caption(c)==label)return c;}return nullptr;}
static bool contains(HWND window,const wchar_t* value){for(auto c=GetWindow(window,GW_CHILD);c;c=GetWindow(c,GW_HWNDNEXT))if(textOf(c).find(value)!=std::wstring::npos)return true;return false;}
struct Hold {
 std::mutex mutex;std::condition_variable wake;bool released=false;std::atomic_bool entered=false,expired=false;DWORD thread=0;
 void run(){thread=GetCurrentThreadId();entered=true;std::unique_lock lock(mutex);expired=!wake.wait_for(lock,std::chrono::seconds(8),[&]{return released;});if(expired)throw std::runtime_error("Owned product handoff deadline");}
 void open(){{std::lock_guard lock(mutex);released=true;}wake.notify_all();}~Hold(){open();}
};
static std::function<void()> tick;
static void CALLBACK timer(HWND,UINT,UINT_PTR,DWORD){if(tick)tick();}
static void run(bool dark,bool sharing,const std::string& target,const std::string& mode){
 uiDark=dark;Hold gate;std::atomic_uint launches=0;unsigned copies=0,updates=0;int stage=0;std::string failure;const auto deadline=GetTickCount64()+15000;const auto caller=GetCurrentThreadId();
 const auto address=sharing?productShareMail:target=="License"?productLicense:target=="Support"?productSupport:productHome;
 const auto label=sharing?std::wstring(L"Email..."):target=="Home"?wide(productHome):target=="Support"?wide(productSupport):wide(target);
 productLinkTestLauncher=[&](const std::string& value){if(value!=address)throw std::runtime_error("Changed product target");const auto attempt=++launches;gate.run();if(mode=="failure"||(mode=="retry"&&attempt==1))throw std::runtime_error("Owned product link failure");};
 tick=[&]{auto window=named(sharing?L"Tell a friend":L"About UDM Download Manager");if(!window)return;try{
  if(GetTickCount64()>deadline||gate.expired)throw std::runtime_error("Owned product dialog deadline");auto link=button(window,label),close=button(window,L"Close");
  if(stage==0&&link&&close){
   KillTimer(window,Form::pulseTimer);MSG pending{};while(PeekMessageW(&pending,window,WM_TIMER,WM_TIMER,PM_REMOVE)){}
   check(IsWindowEnabled(link)&&IsWindowEnabled(close),"Product dialog starts with its real link and Close controls available");
   if(sharing)SendMessageW(button(window,L"Copy link"),BM_CLICK,0,0);
   const auto begun=GetTickCount64();SendMessageW(link,BM_CLICK,0,0);check(GetTickCount64()-begun<250&&IsWindow(window),"Selecting a product link returns without waiting for Windows handoff");stage=1;return;
  }
  if(stage==1&&gate.entered){
   check(gate.thread!=caller&&launches==1&&!IsWindowEnabled(link)&&IsWindowEnabled(close),"An owned worker opens the immutable product target while Close remains usable");
   SendMessageW(window,WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(link),BN_CLICKED),reinterpret_cast<LPARAM>(link));check(launches==1,"Repeated product-link commands cannot duplicate the accepted handoff");
   if(sharing){auto copy=button(window,L"Copy link");check(copy&&IsWindowEnabled(copy),"Copy link stays usable while the email app handoff is held");SendMessageW(copy,BM_CLICK,0,0);}
   else{auto update=button(window,L"Check for Update");check(update&&!IsWindowEnabled(update),"About holds nested update invocation until the browser handoff settles");SendMessageW(window,WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(update),BN_CLICKED),reinterpret_cast<LPARAM>(update));check(updates==0,"A disabled nested update command cannot escape pending About ownership");}
   auto form=dynamic_cast<Form*>(CWnd::FromHandlePermanent(window));check(form!=nullptr,"The product dialog stays targetable for paint while Windows is held");form->Invalidate();form->UpdateWindow();
   if(mode!="retry"){const auto begun=GetTickCount64();SendMessageW(close,BM_CLICK,0,0);check(GetTickCount64()-begun<250&&IsWindow(window)&&!gate.expired,"Close returns before a held browser or email handoff completes");check(!IsWindowEnabled(close),"The closing dialog remains owned until its accepted Windows request settles");}
   stage=2;gate.open();return;
  }
  if(stage==2&&mode=="failure"&&contains(window,L"Owned product link failure")){check(close&&IsWindowEnabled(close),"A failed product handoff during Close remains visible until acknowledgement");stage=3;SendMessageW(close,BM_CLICK,0,0);return;}
  if(stage==2&&mode=="retry"&&contains(window,L"Owned product link failure")&&IsWindowEnabled(link)){check(launches==1,"A failed product handoff never retries itself");stage=3;SendMessageW(link,BM_CLICK,0,0);return;}
  if(stage==3&&mode=="retry"&&launches==2&&IsWindowEnabled(link)&&contains(window,sharing?L"Email draft opened":L"UDM is free software")){check(IsWindowEnabled(close),"A successful explicit retry restores the original dialog state");stage=4;SendMessageW(close,BM_CLICK,0,0);}
 }catch(const std::exception& e){failure=e.what();gate.open();SendMessageW(window,WM_CLOSE,0,0);}};
 auto id=SetTimer(nullptr,0,10,timer);check(id!=0,"Create owned product-dialog inspection timer");
 try{if(sharing)showShareDialog(nullptr,{},[&](HWND owner,const std::wstring& value){check(IsWindow(owner)&&GetCurrentThreadId()==caller&&value==wide(productHome),"The existing Copy action keeps its exact project link and window-thread callback");++copies;});else showAboutDialog(nullptr,Json::object(),[&](CWnd*){++updates;});}
 catch(...){KillTimer(nullptr,id);tick={};productLinkTestLauncher={};gate.open();throw;}
 KillTimer(nullptr,id);tick={};productLinkTestLauncher={};check(failure.empty()&&!gate.expired&&stage==(mode=="close"?2:mode=="failure"?3:4),"Product handoff and dialog close settle through owned messages with dialog polling removed");
 check(launches==(mode=="retry"?2u:1u)&&updates==0&&copies==(sharing?2u:0u),"The dialog joins all handoffs without duplicate links, hidden updates or extra clipboard actions");
}
class ProductLinkApplication:public CWinApp {int result=1;public:BOOL InitInstance()override{CWinApp::InitInstance();INITCOMMONCONTROLSEX controls{sizeof(controls),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&controls);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);
 try{if(!args||argc!=2)throw std::runtime_error("Pass a fresh output directory");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}fs::create_directories(output);for(bool dark:{false,true}){for(const std::string mode:{"close","failure","retry"}){for(const std::string target:{"License","Source code","Home","Support"})run(dark,false,target,mode);run(dark,true,"Email",mode);}}result=0;}catch(const std::exception& e){productFailure=e.what();}if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",productFailure},{"realBrowserOrMailLaunched",false},{"emailSent",false},{"clipboardChanged",false}}.dump(2),false);return FALSE;}
 int ExitInstance()override{AfxOleTerm(FALSE);return result;}
};ProductLinkApplication application;
}
