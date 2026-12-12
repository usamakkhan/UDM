// Diagnostic fixture: only controls and windows created by this executable.
#define UDM_TOOLBAR_COMPONENT_TEST
#include <afxwin.h>
#include <afxcmn.h>
#include <afxdlgs.h>
#include <afxole.h>
#include <atlimage.h>
#include "Ui.hpp"
#include <future>
namespace udm {
static fs::path output;static Json checks=Json::array();static std::string failure;static double blockedMs=0;
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
class ExistingProbeApplication:public CWinApp {
 int result=1;
public:
 BOOL InitInstance()override{
  CWinApp::InitInstance();INITCOMMONCONTROLSEX common{sizeof(common),ICC_WIN95_CLASSES};InitCommonControlsEx(&common);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);
  try{
   if(!args||argc!=2)throw std::runtime_error("Fresh output required");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}fs::create_directories(output);
   Manager manager(output/L"catalog");auto settings=manager.state["Settings"];settings["DownloadFolder"]=utf8((output/L"files").wstring());settings["CategoryFolders"]=false;settings["PrefetchFileInfo"]=false;manager.setSettings(settings);
   auto job=manager.add("https://example.invalid/existing.bin","","existing.bin","Main queue",true);job->data["Status"]="Complete";job->data["Size"]=4;job->data["Received"]=4;
   const auto token=guid();const Json offer={{"id",job->id()},{"kind","existing"},{"tokens",Json::array({token})}};
   manager.state["BrowserCaptures"]={{token,{{"created",epoch()},{"protocol",2},{"status","accepted"},{"id",job->id()},{"presentation",{{"id",job->id()},{"kind","existing"}}}}}};manager.save();
   unsigned completed=0,acknowledged=0;manager.showCompletedDownload=[&](const JobPtr& shown){check(shown==job,"The existing route preserves the original completed job identity");++completed;};
   Form dialog("UDM owned existing-handoff diagnostic",360,80);bool ran=false;dialog.init=[&]{dialog.label("Checking an owned existing-download presentation...",8,10,342,32);};
   dialog.pulse=[&]{if(ran)return;ran=true;
    try{
     std::promise<void> entered;auto ready=entered.get_future();std::thread holder([&]{Lock lock(manager.mutex);entered.set_value();Sleep(450);});struct Join{std::thread& value;~Join(){if(value.joinable())value.join();}} join{holder};
     check(ready.wait_for(std::chrono::seconds(3))==std::future_status::ready,"The controlled model hold is active before the UI presentation call");
     const auto start=std::chrono::steady_clock::now();const bool shown=presentBrowserCapture(&dialog,manager,offer,{},[&](const Json& exact){check(exact==offer,"Acknowledgement is bound to only the displayed existing receipt tokens");++acknowledged;});blockedMs=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count();
     check(shown&&completed==1&&acknowledged==1,"The existing browser route selects completion once without creating another job");
     check(blockedMs>=300,"The current UI route synchronously waits behind the controlled model hold");
     check(manager.jobs.size()==1&&manager.jobs.front()==job&&!fs::exists(job->target()),"The diagnostic creates no transfer body or replacement file");
     result=0;dialog.close();
    }catch(const std::exception& e){failure=e.what();dialog.close(IDCANCEL);}
   };
   dialog.DoModal();manager.showCompletedDownload={};manager.stop();
  }catch(const std::exception& e){failure=e.what();}
  if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"diagnosticReproduced",result==0},{"productAcceptancePassed",false},{"controlledHoldMilliseconds",450},{"uiCallMilliseconds",blockedMs},{"checks",checks},{"error",failure}}.dump(2),false);return FALSE;
 }
 int ExitInstance()override{AfxOleTerm(FALSE);return result;}
};ExistingProbeApplication existingProbeApplication;
}
