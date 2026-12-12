// Own-process diagnostic fixture. The generator supplies an exact, pinned App
// overlay with scoped clocks; production sources and installed apps are untouched.
#define UDM_TOOLBAR_COMPONENT_TEST
#include <afxwin.h>
#include <array>
#include <cstdint>
namespace startupProbe {
struct Sample {const char* label=nullptr;int item=-1;int64_t begin=0,end=0;};
static std::array<Sample,1024> samples;
static size_t count=0,dropped=0;
static bool enabled=false;
static int64_t tick() noexcept {const auto error=GetLastError();LARGE_INTEGER now{};QueryPerformanceCounter(&now);SetLastError(error);return now.QuadPart;}
static void record(const char* label,int item,int64_t begin,int64_t end) noexcept {if(count==samples.size()){++dropped;return;}samples[count++]={label,item,begin,end};}
struct Span {
 const char* label;int item;int64_t begin;bool active;
 Span(const char* label,int item=-1) noexcept:label(label),item(item),begin(0),active(enabled){if(active)begin=tick();}
 ~Span() noexcept {if(active)record(label,item,begin,tick());}
};
template<class F> decltype(auto) measure(const char* label,int item,F&& action){Span span(label,item);return action();}
static void point(const char* label) noexcept {if(enabled){const auto now=tick();record(label,-1,now,now);}}
}
#include "AppearanceProbeApp.cpp"
namespace udm {
class ToolbarComponentTest {};
class AppearanceProbeApplication:public CWinApp {
 int result=1;
public:BOOL InitInstance()override{
 CWinApp::InitInstance();INITCOMMONCONTROLSEX common{sizeof(common),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&common);AfxOleInit();
 int argc=0;auto argv=CommandLineToArgvW(GetCommandLineW(),&argc);fs::path output;MainWindow* frame=nullptr;std::unique_ptr<Manager> manager;std::string failure;bool dark=false,capture=false;double constructorSeconds=0;LARGE_INTEGER frequency{};QueryPerformanceFrequency(&frequency);
 try{
  if(argc!=4)throw std::runtime_error("Pass fresh output directory, light|dark and trace|control");
  output=fs::absolute(argv[1]);if(fs::exists(output))throw std::runtime_error("Fresh output required");
  const std::wstring theme=argv[2],mode=argv[3];if(theme!=L"light"&&theme!=L"dark")throw std::runtime_error("Invalid theme");if(mode!=L"trace"&&mode!=L"control")throw std::runtime_error("Invalid capture mode");dark=theme==L"dark";capture=mode==L"trace";fs::create_directories(output);
  manager=std::make_unique<Manager>(output/L"state");auto settings=manager->state["Settings"];settings["CloseToTray"]=false;settings["ShowTipsOnStartup"]=false;settings["ClipboardMonitor"]=false;settings["DarkMode"]=dark;manager->setSettings(settings);
  startupProbe::enabled=capture;const auto begin=startupProbe::tick();frame=new MainWindow(*manager);constructorSeconds=double(startupProbe::tick()-begin)/frequency.QuadPart;startupProbe::enabled=false;m_pMainWnd=frame;
  if(startupProbe::dropped)throw std::runtime_error("Diagnostic sample capacity exceeded");
  result=0;
 }catch(const std::exception& e){startupProbe::enabled=false;failure=e.what();}
 if(frame){try{closeOwnedMainWindow(frame);}catch(const std::exception& e){result=1;failure=e.what();}m_pMainWnd=nullptr;}manager.reset();if(argv)LocalFree(argv);
 Json records=Json::array();for(size_t i=0;i<startupProbe::count;++i){const auto& sample=startupProbe::samples[i];records.push_back({{"label",sample.label},{"item",sample.item},{"begin",sample.begin},{"end",sample.end},{"milliseconds",1000.0*(sample.end-sample.begin)/frequency.QuadPart}});}
 if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"error",failure},{"requestedDark",dark},{"capture",capture},{"constructorSeconds",constructorSeconds},{"frequency",frequency.QuadPart},{"dropped",startupProbe::dropped},{"records",records},{"scope","Owned hidden MainWindow with generated, source-pinned clocks; nested intervals overlap; no installed or IDM acceptance"}}.dump(2),false);return FALSE;
 }
 int ExitInstance()override{AfxOleTerm(FALSE);return result;}
};AppearanceProbeApplication application;
}
