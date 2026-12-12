// This fixture operates only its own Form and native capture owner.
#define UDM_TOOLBAR_COMPONENT_TEST
#include <afxwin.h>
#include <afxcmn.h>
#include <afxdlgs.h>
#include <afxole.h>
#include <atlimage.h>
#include "Ui.hpp"
#include <future>
namespace udm {
static fs::path output;static Json checks=Json::array();static std::string failure;
static void check(bool value,const char* name){checks.push_back({{"name",name},{"passed",value}});if(!value)throw std::runtime_error(name);}
class PreparedRouteUiApplication:public CWinApp {int result=1;public:
 BOOL InitInstance()override{
  CWinApp::InitInstance();INITCOMMONCONTROLSEX common{sizeof(common),ICC_WIN95_CLASSES};InitCommonControlsEx(&common);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);
  try{
   if(!args||argc!=2)throw std::runtime_error("Fresh output required");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}fs::create_directories(output);
   Manager manager(output/L"state");auto settings=manager.state["Settings"];settings["PrefetchFileInfo"]=false;settings["CategoryFolders"]=false;settings["DownloadFolder"]=utf8((output/L"files").wstring());manager.setSettings(settings);
   auto job=manager.add("https://example.invalid/prepared.bin","","prepared.bin","Main queue",true);job->data["Status"]="Complete";unsigned completed=0,progress=0;const auto caller=GetCurrentThreadId();
   manager.showCompletedDownload=[&](JobPtr selected){check(selected==job&&GetCurrentThreadId()==caller,"Prepared completion dispatches the original job on its window thread");++completed;};
   manager.event=[&](JobPtr selected,bool){check(selected==job&&GetCurrentThreadId()==caller,"Prepared progress dispatches the original job on its window thread");++progress;};
   Form dialog("UDM prepared route acceptance",340,70);m_pMainWnd=&dialog;bool ran=false;
   dialog.init=[&]{dialog.label("Checking prepared native routing",12,12,310);};
   dialog.pulse=[&]{if(ran)return;ran=true;try{
    for(auto presentation:{OfferPresentation::Complete,OfferPresentation::Progress}){
     BrowserPreparedRoute route;route.offer={{"id",job->id()},{"kind","existing"},{"tokens",Json::array({"owned"})}};route.job=job;route.presentation=presentation;route.context={{"token","private-context"}};
     const auto before=manager.state.value("BrowserCaptures",Json::object());std::promise<void> entered;
     auto holder=std::async(std::launch::async,[&]{Lock lock(manager.mutex);entered.set_value();Sleep(450);});entered.get_future().wait();
     const auto began=std::chrono::steady_clock::now();const bool cancelled=presentPreparedBrowserRoute(&dialog,manager,route);const auto milliseconds=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-began).count();holder.get();
     check(!cancelled&&milliseconds<250,"Prepared presentation bypasses duplicate/model/context reads during a real 450 ms catalog hold");
     check(manager.state.value("BrowserCaptures",Json::object())==before&&manager.jobs.size()==1&&!fs::exists(job->target()),"Native dispatch creates no output and acknowledges no unseen tokens");
    }
    check(completed==1&&progress==1,"Prepared completion and progress dispatch exactly once");result=0;dialog.close();
   }catch(const std::exception& error){failure=error.what();dialog.close();}};
   dialog.DoModal();m_pMainWnd=nullptr;manager.event={};manager.showCompletedDownload={};manager.stop();
  }catch(const std::exception& error){failure=error.what();}
  if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",failure},{"controlledModelHoldMilliseconds",450},{"pairedIdmAcceptance",false}}.dump(2),false);return FALSE;
 }
 int ExitInstance()override{AfxOleTerm(FALSE);return result;}
};PreparedRouteUiApplication application;
}
