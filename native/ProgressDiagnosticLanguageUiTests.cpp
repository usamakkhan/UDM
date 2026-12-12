#define UDM_TOOLBAR_COMPONENT_TEST
#include <afxwin.h>
#include <afxcmn.h>
#include <afxdlgs.h>
#include <afxole.h>
#include <atlimage.h>
#include "Ui.hpp"
namespace udm {
static fs::path output;static Json checks=Json::array();static std::string failure;
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
static std::string value(CWnd* control){CString text;control->GetWindowText(text);return utf8(text.GetString());}
static void render(HWND w,const fs::path& path){ShowWindow(w,SW_SHOWNOACTIVATE);RedrawWindow(w,nullptr,nullptr,RDW_INVALIDATE|RDW_ALLCHILDREN|RDW_UPDATENOW);RECT r{};GetWindowRect(w,&r);CImage image;image.Create(r.right-r.left,r.bottom-r.top,32);auto dc=image.GetDC();SendMessageW(w,WM_PRINT,(WPARAM)dc,PRF_NONCLIENT|PRF_CLIENT|PRF_ERASEBKGND|PRF_CHILDREN);image.ReleaseDC();if(FAILED(image.Save(path.c_str())))throw std::runtime_error("Cannot render owned values");}
struct ProgressFileTestAccess {
 static void fit(CWnd* control){CString text;control->GetWindowText(text);CClientDC dc(control);auto previous=dc.SelectObject(control->GetFont());const auto size=dc.GetTextExtent(text);dc.SelectObject(previous);CRect box;control->GetClientRect(&box);check(size.cx<=box.Width()&&size.cy<=box.Height(),"Capability and time values fit their native single-line fields");}
 static void run(Progress& p,Manager& manager,JobPtr job){const auto original=job->data;const auto disk=readText(manager.root/L"state.json");const auto stamp=fs::last_write_time(manager.root/L"state.json");const auto window=p.GetSafeHwnd();
 for(int dpi:{96,144,192}){CRect suggested;p.GetWindowRect(&suggested);p.SendMessage(WM_DPICHANGED,MAKEWPARAM(dpi,dpi),(LPARAM)&suggested);CRect geometry;p.GetWindowRect(&geometry);
  for(const auto locale:{UiLocale::English,UiLocale::Spanish}){const bool es=locale==UiLocale::Spanish;setActiveUiLocale(locale);
   for(const std::string state:{"Finished","Attention","Custom {status} Ω"}){job->data=original;job->data["MediaPhase"]="Receiving streams";job->data["ScanResult"]={{"Status",state},{"Message","Finished {path} %n Ω"},{"ExitCode",0}};const auto before=job->data;const bool gate=scannerAllowsCompletion(before);p.update();const auto summary=value(p.information);const auto displayed=state=="Finished"&&es?"Finalizado":state=="Attention"&&es?"Requiere atención":state;
    check(summary.find(es?"Recibiendo pistas":"Receiving streams")!=std::string::npos,"Actual Information control displays the localized media phase");
    check(summary.find(displayed+": Finished {path} %n Ω")!=std::string::npos,"Actual Information control translates scanner status and retains literal engine diagnostics");
    check(job->data==before&&scannerAllowsCompletion(job->data)==gate&&gate==(state=="Finished"),"Rendering neither mutates scanner evidence nor changes completion eligibility");
   }
   job->data.erase("ScanResult");job->data["MediaPhase"]="Server busy; retrying in 2 sec";p.update();const auto summary=value(p.information);check(summary.find(es?"No analizado por UDM":"Not scanned by UDM")!=std::string::npos&&summary.find("Server busy; retrying in 2 sec")!=std::string::npos,"Actual Information control translates absent scan and preserves parameterized media diagnostics");
   CRect current;p.GetWindowRect(&current);check(window==p.GetSafeHwnd()&&current.Size()==geometry.Size(),"Diagnostic localization retains the same native controls and geometry");
  }
 }job->data=original;setActiveUiLocale(UiLocale::English);p.update();check(job->data==original&&readText(manager.root/L"state.json")==disk&&fs::last_write_time(manager.root/L"state.json")==stamp,"Diagnostic language round trip preserves catalog bytes and timestamp");
 }

};
class DiagnosticApplication:public CWinApp{int result=1;public:BOOL InitInstance()override{CWinApp::InitInstance();INITCOMMONCONTROLSEX common{sizeof(common),ICC_WIN95_CLASSES|ICC_DATE_CLASSES|ICC_PROGRESS_CLASS};InitCommonControlsEx(&common);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);
 try{if(!args||argc!=2)throw std::runtime_error("Pass fresh output");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Use fresh output");}fs::create_directories(output);CFrameWnd owner;check(owner.Create(nullptr,L"Owned progress value fixture",WS_OVERLAPPEDWINDOW,CRect(0,0,40,40))!=FALSE,"Create isolated owner for progress values");m_pMainWnd=&owner;Manager manager(output/L"state");auto prefs=manager.state["Settings"];prefs["DownloadFolder"]=utf8((output/L"files").wstring());prefs["CategoryFolders"]=false;prefs["ProgressInformationTab"]=true;manager.setSettings(prefs);auto job=manager.add("https://example.invalid/fixture.bin","","fixture & {capability} Ω.bin","Main queue",true);job->data.update(Json{{"Status","Paused"},{"Size",-1},{"Received",256}});manager.save();Progress p(manager,job,&owner);check(p.Create(101,&owner)!=FALSE,"Create actual native progress values and Information controls");ProgressFileTestAccess::run(p,manager,job);p.DestroyWindow();manager.stop();m_pMainWnd=nullptr;result=0;
 }catch(const std::exception& e){failure=e.what();m_pMainWnd=nullptr;}if(args)LocalFree(args);setActiveUiLocale(UiLocale::English);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",failure},{"scope","Owned progress values at synthetic DPI, literal diagnostics and unchanged catalog. No installed workflow, real quota timing, scanner-adapter or IDM speed claim."}}.dump(2),false);return FALSE;}int ExitInstance()override{AfxOleTerm(FALSE);return result;}
};DiagnosticApplication diagnosticApplication;
}
