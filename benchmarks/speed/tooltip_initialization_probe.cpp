// Isolate the native calls made by ThemeControls.hpp::themeTooltip. All windows,
// handles and changes belong to this fresh process; no installed app is touched.
#include "Core.hpp"
#include <commctrl.h>
#include <uxtheme.h>
namespace {
using namespace udm;
struct Sample {const char* label;int64_t begin,end;};
static std::array<Sample,16> samples{};static size_t used=0;
static int64_t tick(){const auto error=GetLastError();LARGE_INTEGER value{};QueryPerformanceCounter(&value);SetLastError(error);return value.QuadPart;}
template<class F> auto measure(const char* label,F action){const auto begin=tick();auto value=action();samples[used++]={label,begin,tick()};return value;}
static unsigned tooltips(){unsigned count=0;EnumThreadWindows(GetCurrentThreadId(),[](HWND window,LPARAM data)->BOOL{wchar_t name[64]{};GetClassNameW(window,name,64);if(!_wcsicmp(name,TOOLTIPS_CLASSW))++*reinterpret_cast<unsigned*>(data);return TRUE;},reinterpret_cast<LPARAM>(&count));return count;}
}
int wmain(int argc,wchar_t** argv){using namespace udm;fs::path output;HWND parent=nullptr,toolbar=nullptr,tooltip=nullptr;HFONT font=nullptr;bool passed=false,dark=false;std::string error;Json facts=Json::object();LARGE_INTEGER frequency{};QueryPerformanceFrequency(&frequency);
 try{
  if(argc!=3)throw std::runtime_error("Pass fresh output directory and light|dark");output=fs::absolute(argv[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}if(std::wstring(argv[2])!=L"light"&&std::wstring(argv[2])!=L"dark")throw std::runtime_error("Invalid theme");dark=std::wstring(argv[2])==L"dark";fs::create_directories(output);
  INITCOMMONCONTROLSEX common{sizeof(common),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};if(!InitCommonControlsEx(&common))throw std::runtime_error("Common controls initialization failed");facts["initialTooltips"]=tooltips();
  parent=CreateWindowExW(WS_EX_TOOLWINDOW,L"STATIC",L"UDM owned tooltip probe",WS_OVERLAPPEDWINDOW,0,0,800,600,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);if(!parent)throw std::runtime_error("Cannot create owned hidden frame");
  toolbar=measure("toolbar-create",[&]{return CreateWindowExW(0,TOOLBARCLASSNAMEW,nullptr,WS_CHILD|WS_VISIBLE|WS_TABSTOP|TBSTYLE_FLAT|TBSTYLE_TOOLTIPS|CCS_ADJUSTABLE|CCS_NORESIZE|CCS_NOPARENTALIGN|CCS_NODIVIDER,0,0,1,1,parent,nullptr,GetModuleHandleW(nullptr),nullptr);});if(!toolbar)throw std::runtime_error("Cannot create owned toolbar");
  SendMessageW(toolbar,TB_BUTTONSTRUCTSIZE,sizeof(TBBUTTON),0);SendMessageW(toolbar,CCM_SETUNICODEFORMAT,TRUE,0);SendMessageW(toolbar,TB_SETEXTENDEDSTYLE,0,TBSTYLE_EX_DRAWDDARROWS|TBSTYLE_EX_MIXEDBUTTONS);
  font=CreateFontW(-MulDiv(11,GetDpiForWindow(parent),96),0,0,0,400,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,DEFAULT_QUALITY,DEFAULT_PITCH,L"Tahoma");if(!font)throw std::runtime_error("Cannot create owned font");measure("toolbar-font-bind",[&]{return SendMessageW(toolbar,WM_SETFONT,reinterpret_cast<WPARAM>(font),TRUE);});
  facts["beforeGetterTooltips"]=tooltips();tooltip=reinterpret_cast<HWND>(measure("tooltip-get-first",[&]{return SendMessageW(toolbar,TB_GETTOOLTIPS,0,0);}));if(!tooltip||!IsWindow(tooltip)||GetWindowThreadProcessId(tooltip,nullptr)!=GetCurrentThreadId())throw std::runtime_error("Tooltip does not belong to this UI thread");facts["afterGetterTooltips"]=tooltips();
  const auto again=reinterpret_cast<HWND>(measure("tooltip-get-repeat",[&]{return SendMessageW(toolbar,TB_GETTOOLTIPS,0,0);}));if(again!=tooltip)throw std::runtime_error("Repeated getter changed the tooltip handle");
  const auto first=measure("tooltip-theme-first",[&]{return SetWindowTheme(tooltip,dark?L"":nullptr,dark?L"":nullptr);});if(FAILED(first))throw std::runtime_error("First tooltip theme failed");
  measure("tooltip-background",[&]{return SendMessageW(tooltip,TTM_SETTIPBKCOLOR,dark?RGB(43,46,51):GetSysColor(COLOR_INFOBK),0);});measure("tooltip-text",[&]{return SendMessageW(tooltip,TTM_SETTIPTEXTCOLOR,dark?RGB(232,234,238):GetSysColor(COLOR_INFOTEXT),0);});
  const auto repeated=measure("tooltip-theme-repeat",[&]{return SetWindowTheme(tooltip,dark?L"":nullptr,dark?L"":nullptr);});if(FAILED(repeated))throw std::runtime_error("Repeated tooltip theme failed");
  facts["ownedTooltipVerified"]=true;passed=true;
 }catch(const std::exception& failed){error=failed.what();}
 if(parent)DestroyWindow(parent);if(font)DeleteObject(font);facts["tooltipsAfterOwnedCleanup"]=tooltips();facts["parentDestroyed"]=!parent||!IsWindow(parent);facts["toolbarDestroyed"]=!toolbar||!IsWindow(toolbar);facts["tooltipDestroyed"]=!tooltip||!IsWindow(tooltip);if(passed&&(!facts["parentDestroyed"].get<bool>()||!facts["toolbarDestroyed"].get<bool>()||!facts["tooltipDestroyed"].get<bool>()||facts["initialTooltips"]!=facts["tooltipsAfterOwnedCleanup"])){passed=false;error="Owned tooltip cleanup did not complete";}
 Json records=Json::array();for(size_t i=0;i<used;++i)records.push_back({{"label",samples[i].label},{"begin",samples[i].begin},{"end",samples[i].end},{"milliseconds",1000.0*(samples[i].end-samples[i].begin)/frequency.QuadPart}});if(!output.empty())atomicText(output/L"results.json",Json{{"passed",passed},{"error",error},{"dark",dark},{"frequency",frequency.QuadPart},{"facts",facts},{"records",records},{"scope","Isolated native toolbar/tooltip calls with owned hidden windows, not full app or installed IDM timing"}}.dump(2),false);return passed?0:1;
}
