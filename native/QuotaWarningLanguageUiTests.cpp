#define UDM_TOOLBAR_COMPONENT_TEST
#ifdef UDM_QUOTA_LANGUAGE_BASELINE
#include UDM_QUOTA_LANGUAGE_BASELINE
#else
#include "App.cpp"
#endif
#include <future>
namespace udm {
static fs::path output;static Json checks=Json::array();static std::string failure;
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
static std::wstring text(HWND window){const int size=GetWindowTextLengthW(window);std::wstring value(size+1,L'\0');GetWindowTextW(window,value.data(),size+1);value.resize(size);return value;}
struct QuotaLanguageGate {
 std::promise<void> release;std::thread worker;std::atomic_bool held=false,expired=false;bool opened=false;
 explicit QuotaLanguageGate(Manager& m){auto ready=release.get_future().share();worker=std::thread([this,&m,ready]{Lock lock(m.mutex);held=true;expired=ready.wait_for(std::chrono::seconds(5))!=std::future_status::ready;});auto end=GetTickCount64()+3000;while(!held&&GetTickCount64()<end)Sleep(1);if(!held){open();throw std::runtime_error("Owned quota model gate expired");}}
 void open(){if(!opened){opened=true;release.set_value();}if(worker.joinable())worker.join();}~QuotaLanguageGate(){open();}
};
class ToolbarComponentTest {
public:static void run(MainWindow& frame){auto& m=frame.manager;frame.modelMaintenance.stop();frame.presentationAcks.stop();int sample=0;
 for(bool dark:{false,true})for(auto initial:{UiLocale::English,UiLocale::Spanish})for(int closeMode:{0,1,2}){
  uiDark=dark;setActiveUiLocale(initial);auto job=m.add("https://example.invalid/quota.bin","","quota.bin","Main queue",true);job->data["Received"]=0;job->data["Size"]=1024;job->data["OriginalResponse"]={{"FlowControlled",true},{"State","Receiving"},{"GrantedBytes",0}};
  m.state["Settings"]["QuotaMb"]=1;m.state["Settings"]["QuotaHours"]=1;m.state["Settings"]["WarnQuota"]=true;m.state["QuotaBytes"]=1048576;m.state["QuotaStart"]=date(epoch()-(++sample)*1000);m.save();const auto before=m.state;const auto disk=readText(m.root/L"state.json");const auto stamp=fs::last_write_time(m.root/L"state.json");
  check(yes(m.quotaStatus(),"Waiting"),"Synthetic exhausted captured-response quota enters the real waiting classifier");frame.showQuotaWarning();auto* form=frame.quotaWarning.get();check(form&&form->GetSafeHwnd(),"Create the actual quota warning from its owned one-per-period notice");auto window=form->GetSafeHwnd();form->KillTimer(Form::pulseTimer);
  const auto title=initial==UiLocale::Spanish?L"¡Límite de descarga alcanzado!":L"Download limits exceeded!";check(text(window)==title,"Quota warning opens directly in the selected language");HWND message=nullptr,ok=nullptr;
  for(auto c=GetWindow(window,GW_CHILD);c;c=GetWindow(c,GW_HWNDNEXT)){wchar_t kind[32]{};GetClassNameW(c,kind,32);if(!_wcsicmp(kind,L"Static"))message=c;if(text(c)==L"OK")ok=c;}
  check(message&&ok&&text(message).find(initial==UiLocale::Spanish?L"Se alcanzó":L"The download limit")==0,"Initial quota text is present before a subsequent model read");
  for(int dpi:{96,144,192}){CRect suggested;form->GetWindowRect(&suggested);SendMessageW(window,WM_DPICHANGED,MAKEWPARAM(dpi,dpi),(LPARAM)&suggested);CRect geometry;form->GetWindowRect(&geometry);
   for(auto locale:{UiLocale::Spanish,UiLocale::English}){SetFocus(ok);const auto source=m.quotaStatus();{QuotaLanguageGate gate(m);setActiveUiLocale(locale);form->SendMessage(WM_TIMER,Form::pulseTimer);check(!gate.expired,"Quota language refresh does not wait for the catalog lock");check(text(window)==(locale==UiLocale::Spanish?L"¡Límite de descarga alcanzado!":L"Download limits exceeded!"),"The existing quota title follows language changes while the model is busy");gate.open();}
    const auto displayed=text(message);check(displayed.find(locale==UiLocale::Spanish?L"Se alcanzó el límite de descarga de 1.00 MB cada 1 hora(s).":L"The download limit of 1.00 MB every 1 hour(s) has been reached.")==0,"Quota warning translates its owned heading with exact configured limit and period");check(displayed.find(locale==UiLocale::Spanish?L"Reanudación automática":L"Resuming automatically")!=std::wstring::npos,"Quota warning translates the actual shared resumption status");
    CRect after;form->GetWindowRect(&after);check(GetFocus()==ok&&geometry==after&&IsWindow(message)&&IsWindow(ok),"Changing quota text preserves native controls, focus and window geometry");CRect available;GetClientRect(message,&available);CClientDC dc(CWnd::FromHandle(message));auto old=dc.SelectObject(CFont::FromHandle((HFONT)SendMessageW(message,WM_GETFONT,0,0)));CRect needed(0,0,available.Width(),0);DrawTextW(dc.m_hDC,displayed.c_str(),(int)displayed.size(),&needed,DT_CALCRECT|DT_WORDBREAK|DT_NOPREFIX);dc.SelectObject(old);check(needed.Height()<=available.Height()&&needed.Width()<=available.Width(),"Complete translated warning fits its existing native message rectangle");check(m.state==before&&readText(m.root/L"state.json")==disk&&fs::last_write_time(m.root/L"state.json")==stamp,"Quota presentation changes no enforcement state or saved catalog bytes");
   }
  }
  frame.showQuotaWarning();check(frame.quotaWarning.get()==form,"Repeated warning presentation retains the one existing dialog");
  if(closeMode==0)m.state["Settings"]["WarnQuota"]=false;else if(closeMode==1)m.state["Settings"]["QuotaMb"]=0;else m.state["QuotaStart"]=date(epoch()-7200000);
  form->SendMessage(WM_TIMER,Form::pulseTimer);check(!IsWindow(window),"Warning still closes for disabled notices, disabled quota or expired period");job->data.erase("OriginalResponse");
 }
 setActiveUiLocale(UiLocale::English);uiDark=false;
 }};
class QuotaLanguageApplication:public CWinApp {
 int result=1;bool started=false;std::unique_ptr<Manager> manager;MainWindow* frame=nullptr;
 void finish(){if(frame){closeOwnedMainWindow(frame);frame=nullptr;m_pMainWnd=nullptr;}manager.reset();setActiveUiLocale(UiLocale::English);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",failure},{"scope","Owned quota warning, synthetic captured-response state, both themes, locale round trips, model contention and simulated DPI. No user transfer, installed browser or IDM timing."}}.dump(2),false);}
public:BOOL InitInstance()override{CWinApp::InitInstance();INITCOMMONCONTROLSEX common{sizeof(common),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&common);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);try{if(!args||argc!=2)throw std::runtime_error("Pass fresh output");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Use fresh output");}fs::create_directories(output);manager=std::make_unique<Manager>(output/L"state");auto prefs=manager->state["Settings"];prefs["DownloadFolder"]=utf8((output/L"files").wstring());prefs["CategoryFolders"]=false;prefs["ClipboardMonitor"]=false;prefs["Sound"]=false;prefs["CloseToTray"]=false;manager->setSettings(prefs);frame=new MainWindow(*manager);m_pMainWnd=frame;frame->KillTimer(1);}catch(const std::exception& e){failure=e.what();if(args)LocalFree(args);finish();return FALSE;}LocalFree(args);return TRUE;}
 BOOL OnIdle(LONG)override{if(started)return FALSE;started=true;try{ToolbarComponentTest::run(*frame);result=0;}catch(const std::exception& e){failure=e.what();}finish();PostQuitMessage(result);return FALSE;}int ExitInstance()override{AfxOleTerm(FALSE);return result;}
};QuotaLanguageApplication quotaLanguageApplication;
}
