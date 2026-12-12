// Exercise the real common-control callback chain in this process's windows.
#include "Core.hpp"
#include <commctrl.h>
#include <uxtheme.h>
namespace {
using namespace udm;
struct Event {const char* name;bool visible;};
static HWND toolbar=nullptr,tooltip=nullptr;static bool dark=false,theming=false;static unsigned callbacks=0,shows=0;static std::array<Event,64> events{};static size_t count=0;
static void event(const char* name){if(count<events.size())events[count++]={name,tooltip&&IsWindowVisible(tooltip)!=FALSE};}
static LRESULT CALLBACK parentProc(HWND window,UINT message,WPARAM w,LPARAM l){
 if(message==WM_NOTIFY&&l){auto header=reinterpret_cast<NMHDR*>(l);
  if(header->hwndFrom==toolbar&&header->code==TBN_GETINFOTIPW){
   ++callbacks;event("infotip-before-theme");if(!theming){theming=true;auto tip=reinterpret_cast<HWND>(SendMessageW(toolbar,TB_GETTOOLTIPS,0,0));if(tip){SetWindowTheme(tip,dark?L"":nullptr,dark?L"":nullptr);SendMessageW(tip,TTM_SETTIPBKCOLOR,dark?RGB(43,46,51):GetSysColor(COLOR_INFOBK),0);SendMessageW(tip,TTM_SETTIPTEXTCOLOR,dark?RGB(232,234,238):GetSysColor(COLOR_INFOTEXT),0);}theming=false;}event("infotip-after-theme");
   auto info=reinterpret_cast<NMTBGETINFOTIPW*>(header);if(info->pszText&&info->cchTextMax>0)wcsncpy_s(info->pszText,info->cchTextMax,L"UDM owned native callback",_TRUNCATE);return 0;
  }
  if(header->code==TTN_SHOW){++shows;event("show-notification");}
 }
 return DefWindowProcW(window,message,w,l);
}
static LRESULT CALLBACK tooltipProc(HWND window,UINT message,WPARAM w,LPARAM l,UINT_PTR,DWORD_PTR){if(message==WM_WINDOWPOSCHANGING&&l&&(reinterpret_cast<WINDOWPOS*>(l)->flags&SWP_SHOWWINDOW))event("window-show-request");return DefSubclassProc(window,message,w,l);}
}
int wmain(int argc,wchar_t** argv){using namespace udm;fs::path output;HWND parent=nullptr;bool passed=false;std::string error;Json facts=Json::object();
 try{
  if(argc!=3)throw std::runtime_error("Pass fresh output and light|dark");output=fs::absolute(argv[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}if(std::wstring(argv[2])!=L"light"&&std::wstring(argv[2])!=L"dark")throw std::runtime_error("Invalid theme");dark=std::wstring(argv[2])==L"dark";fs::create_directories(output);
  INITCOMMONCONTROLSEX common{sizeof(common),ICC_WIN95_CLASSES};InitCommonControlsEx(&common);WNDCLASSW wc{};wc.lpfnWndProc=parentProc;wc.hInstance=GetModuleHandleW(nullptr);wc.lpszClassName=L"UDM.Owned.Tooltip.Callback.Probe";if(!RegisterClassW(&wc))throw std::runtime_error("Cannot register owned window class");parent=CreateWindowExW(WS_EX_TOOLWINDOW,wc.lpszClassName,L"UDM owned callback probe",WS_OVERLAPPEDWINDOW,0,0,500,100,nullptr,nullptr,wc.hInstance,nullptr);if(!parent)throw std::runtime_error("Cannot create owned parent");
  toolbar=CreateWindowExW(0,TOOLBARCLASSNAMEW,nullptr,WS_CHILD|WS_VISIBLE|TBSTYLE_FLAT|TBSTYLE_TOOLTIPS,0,0,400,60,parent,nullptr,wc.hInstance,nullptr);if(!toolbar)throw std::runtime_error("Cannot create owned toolbar");SendMessageW(toolbar,TB_BUTTONSTRUCTSIZE,sizeof(TBBUTTON),0);SendMessageW(toolbar,CCM_SETUNICODEFORMAT,TRUE,0);TBBUTTON button{};button.iBitmap=I_IMAGENONE;button.idCommand=77;button.fsState=TBSTATE_ENABLED;button.fsStyle=BTNS_BUTTON|BTNS_SHOWTEXT;button.iString=reinterpret_cast<INT_PTR>(L"Owned callback button");if(!SendMessageW(toolbar,TB_ADDBUTTONSW,1,reinterpret_cast<LPARAM>(&button)))throw std::runtime_error("Cannot install owned button");
  tooltip=reinterpret_cast<HWND>(SendMessageW(toolbar,TB_GETTOOLTIPS,0,0));if(!tooltip||GetWindowThreadProcessId(tooltip,nullptr)!=GetCurrentThreadId())throw std::runtime_error("Tooltip is not owned");if(!SetWindowSubclass(tooltip,tooltipProc,1,0))throw std::runtime_error("Cannot observe owned tooltip");
  const auto tools=SendMessageW(tooltip,TTM_GETTOOLCOUNT,0,0);facts["nativeToolCount"]=tools;TOOLINFOW tool{};bool found=false;facts["tools"]=Json::array();for(LRESULT i=0;i<tools;++i){TOOLINFOW candidate{};candidate.cbSize=sizeof(candidate);if(!SendMessageW(tooltip,TTM_ENUMTOOLSW,i,reinterpret_cast<LPARAM>(&candidate)))throw std::runtime_error("Cannot enumerate native toolbar tool");facts["tools"].push_back({{"toolbarOwner",candidate.hwnd==toolbar},{"id",static_cast<uint64_t>(candidate.uId)},{"flags",candidate.uFlags},{"callback",candidate.lpszText==LPSTR_TEXTCALLBACKW}});if(candidate.hwnd==toolbar&&candidate.uId==77){tool=candidate;found=true;}}if(!found)throw std::runtime_error("Cannot find the native button tool");facts["toolId"]=static_cast<uint64_t>(tool.uId);facts["callbackText"]=tool.lpszText==LPSTR_TEXTCALLBACKW;
  wchar_t text[1024]{};TOOLINFOW request=tool;request.lpszText=text;SendMessageW(tooltip,TTM_GETTEXTW,1024,reinterpret_cast<LPARAM>(&request));facts["text"]=utf8(text);facts["callbacksAfterGetText"]=callbacks;
  tool.uFlags|=TTF_TRACK|TTF_ABSOLUTE;SendMessageW(tooltip,TTM_SETTOOLINFOW,0,reinterpret_cast<LPARAM>(&tool));SendMessageW(tooltip,TTM_TRACKPOSITION,0,MAKELPARAM(24,24));SendMessageW(tooltip,TTM_TRACKACTIVATE,TRUE,reinterpret_cast<LPARAM>(&tool));facts["callbacksAfterTrack"]=callbacks;facts["visibleAfterTrack"]=IsWindowVisible(tooltip)!=FALSE;facts["background"]=static_cast<uint64_t>(SendMessageW(tooltip,TTM_GETTIPBKCOLOR,0,0));facts["foreground"]=static_cast<uint64_t>(SendMessageW(tooltip,TTM_GETTIPTEXTCOLOR,0,0));SendMessageW(tooltip,TTM_TRACKACTIVATE,FALSE,reinterpret_cast<LPARAM>(&tool));
  if(callbacks==0||std::wstring(text)!=L"UDM owned native callback")throw std::runtime_error("Native tooltip did not obtain text through TBN_GETINFOTIPW");passed=true;
 }catch(const std::exception& failed){error=failed.what();}
 if(parent)DestroyWindow(parent);facts["ownedParentDestroyed"]=!parent||!IsWindow(parent);facts["ownedTooltipDestroyed"]=!tooltip||!IsWindow(tooltip);Json rows=Json::array();for(size_t i=0;i<count;++i)rows.push_back({{"event",events[i].name},{"tooltipVisible",events[i].visible}});if(!output.empty())atomicText(output/L"results.json",Json{{"passed",passed},{"error",error},{"dark",dark},{"facts",facts},{"events",rows},{"scope","Real native TTM_GETTEXT and tracking callbacks in owned hidden-parent controls; not physical mouse/keyboard or installed acceptance"}}.dump(2),false);return passed?0:1;
}
