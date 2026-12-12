// Own progress/login controls and a loopback challenge; never uses a user catalog.
#include <afxwin.h>
#include <afxcmn.h>
#include <afxdlgs.h>
#include <afxole.h>
#include <atlimage.h>
#ifdef UDM_PROGRESS_LOGIN_FROZEN_UI
#include UDM_PROGRESS_LOGIN_FROZEN_UI
#else
#include "Ui.hpp"
#endif
#include "AuthenticationFixture.hpp"
namespace udm {
struct ProgressMenuTestAccess {
 static void start(Progress& p){p.primary();}
 static bool ready(Progress& p){return p.commandTask.ready();}
 static bool pending(Progress& p){return p.commandTask.valid();}
 static const ProgressCommandResult& result(Progress& p){return *p.commandResult;}
 static void finish(Progress& p){p.finishCommand();}
 static void poll(Progress& p){p.pollRequestedLogin();}
 static bool login(Progress& p){return bool(p.pendingLogin);}
 static std::string limit(Progress& p){return text(p.limit);}
 static bool persistent(Progress& p){return p.checked(p.remember);}
};
static Json checks=Json::array(),observations=Json::object();static fs::path output;
static void check(bool value,const char* name){checks.push_back({{"name",name},{"passed",value}});if(!value)throw std::runtime_error(name);}
static double clockMs(){LARGE_INTEGER n,f;QueryPerformanceCounter(&n);QueryPerformanceFrequency(&f);return 1000.0*n.QuadPart/f.QuadPart;}
template<class F>static bool wait(F ready){const auto end=GetTickCount64()+10000;while(!ready()&&GetTickCount64()<end)Sleep(1);return ready();}
struct Writer {
 std::promise<void> entered,release;std::future<void> ready=entered.get_future();std::shared_future<void> gate=release.get_future().share();std::atomic_bool held=false;bool opened=false;std::thread thread;
 Writer(Manager& manager,const JobPtr& job,const std::string& mode):thread([this,&manager,job,mode]{Lock lock(manager.mutex);if(mode=="changed")job->data["Url"]=str(job->data,"Url")+"?changed=1";if(mode=="removed")manager.jobs.erase(std::remove(manager.jobs.begin(),manager.jobs.end(),job),manager.jobs.end());if(mode=="suppressed")manager.state["Settings"]["SuppressAuthenticationDialog"]=true;held=true;entered.set_value();gate.wait_for(std::chrono::milliseconds(650));held=false;}){if(ready.wait_for(std::chrono::seconds(3))!=std::future_status::ready)throw std::runtime_error("Private writer did not start");}
 void open(){if(!opened){opened=true;release.set_value();}}void join(){if(thread.joinable())thread.join();}~Writer(){open();join();}
};
class Owner:public CFrameWnd {void PostNcDestroy()override{}};
static unsigned prompts=0;static ULONGLONG promptBegan=0;
static void CALLBACK cancelLogin(HWND,UINT,UINT_PTR,DWORD){
 HWND found=nullptr;EnumWindows([](HWND window,LPARAM data)->BOOL{DWORD pid=0;GetWindowThreadProcessId(window,&pid);wchar_t title[80]{};GetWindowTextW(window,title,80);if(pid==GetCurrentProcessId()&&!wcscmp(title,L"Login required"))*reinterpret_cast<HWND*>(data)=window;return TRUE;},reinterpret_cast<LPARAM>(&found));
 if(found){for(auto child=GetWindow(found,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT)){wchar_t title[80]{};GetWindowTextW(child,title,80);if(!wcscmp(title,L"Cancel")){++prompts;SendMessageW(child,BM_CLICK,0,0);return;}}}
 if(promptBegan&&GetTickCount64()-promptBegan>10000){promptBegan=0;try{atomicText(output/L"login-cancel-timeout.json",Json{{"ownedDialogFound",found!=nullptr}}.dump(),false);}catch(...){}PostQuitMessage(2);}
}
static void run(CWnd& owner,const std::string& mode){
 if(mode!="held"&&mode!="session"&&mode!="warm"&&mode!="changed"&&mode!="removed"&&mode!="suppressed"&&mode!="shutdown")throw std::invalid_argument("Unknown login case");
 WSADATA ws{};if(WSAStartup(MAKEWORD(2,2),&ws))throw std::runtime_error("Cannot start private sockets");struct SocketCleanup{~SocketCleanup(){WSACleanup();}}socketCleanup;
 AuthenticationFixture origin;Manager manager(output/L"catalog");auto prefs=manager.state["Settings"];prefs["DownloadFolder"]=utf8((output/L"files").native());prefs["CategoryFolders"]=false;prefs["Connections"]=1;prefs["Retries"]=0;prefs["SuppressAuthenticationDialog"]=false;prefs["ClipboardMonitor"]=false;prefs["ShowTipsOnStartup"]=false;prefs["Sound"]=false;manager.setSettings(prefs);
 const std::string queue="Private login queue";manager.setQueue(defaultQueue(queue));auto job=manager.add(origin.url("/basic"),utf8((output/L"files").native()),"private.bin",queue,true);manager.queueRun(queue,true);
 check(wait([&]{manager.tick();Lock lock(manager.mutex);return !manager.isActive(job)&&str(job->data,"Status")!="Queued";}),"The real queue attempt settles its unauthenticated HTTP request");
 check(origin.challenges==1&&yes(job->data,"QueueOrigin")&&authenticationDialogReady(job->data),"The loopback server produces a real queued login challenge");
 job->data["LimitKbps"]=321;if(mode=="session")job->sessionLimit=123;manager.save();const auto original=job->snapshot();const int initialRequests=origin.requests.load();
 Progress progress(manager,job,&owner);check(progress.Create(101,&owner)!=FALSE,"Create actual progress controls for the challenged download");progress.ShowWindow(SW_SHOWNOACTIVATE);check(progress.KillTimer(Form::pulseTimer)!=FALSE,"Disable the actual periodic progress timer");
 struct Cleanup{Progress& p;~Cleanup(){try{p.finishPendingCommandForShutdown();}catch(...){}if(p.GetSafeHwnd())p.DestroyWindow();}}cleanup{progress};
 ProgressMenuTestAccess::start(progress);check(wait([&]{return ProgressMenuTestAccess::ready(progress);}),"The real Resume command prepares its requested login on its worker");
 const auto& prepared=ProgressMenuTestAccess::result(progress);const i64 expected=mode=="session"?123:321;
 check(prepared.followup==ProgressCommandResult::Login&&prepared.login&&prepared.login->prompt.job==job&&prepared.limit==std::make_optional(std::make_pair(expected,mode!="session")),"The same command already owns the login view and complete limiter snapshot");
 std::unique_ptr<Writer> writer;if(mode!="warm")writer=std::make_unique<Writer>(manager,job,mode);
 const auto began=clockMs();ProgressMenuTestAccess::finish(progress);observations["handoffMs"]=clockMs()-began;
 if(writer)check(observations["handoffMs"].get<double>()<250&&writer->held,"Finishing Resume returns while the foreign catalog writer still owns the model");
 check(!ProgressMenuTestAccess::pending(progress)&&ProgressMenuTestAccess::login(progress),"The command settles while retaining the same pending requested login");
 check(ProgressMenuTestAccess::limit(progress)==std::to_string(expected)&&ProgressMenuTestAccess::persistent(progress)==(mode!="session"),"Limiter controls render the command's owned persistent or session snapshot");
 if(writer){const auto began=clockMs();ProgressMenuTestAccess::poll(progress);check(clockMs()-began<250&&writer->held&&ProgressMenuTestAccess::login(progress)&&!authenticationDialogShowing(),"Busy revalidation retains the prompt without opening a dialog or blocking input");writer->open();writer->join();}
 if(mode=="shutdown"){progress.finishPendingCommandForShutdown();check(!ProgressMenuTestAccess::login(progress)&&!ProgressMenuTestAccess::pending(progress)&&origin.requests==initialRequests,"Shutdown discards the unpresented login without retrying HTTP");return;}
 const bool obsolete=mode=="changed"||mode=="removed"||mode=="suppressed";
 prompts=0;promptBegan=GetTickCount64();const auto timer=SetTimer(nullptr,0,15,cancelLogin);check(timer!=0,"Observe and cancel only this fixture's requested login");
 try{ProgressMenuTestAccess::poll(progress);}catch(...){KillTimer(nullptr,timer);throw;}KillTimer(nullptr,timer);
 check(!ProgressMenuTestAccess::login(progress)&&!authenticationDialogShowing()&&prompts==(obsolete?0u:1u),"Current login is presented once; changed, removed and suppressed views are discarded");
 check(origin.requests==initialRequests&&!manager.isActive(job),"Cancel or obsolete presentation makes no additional HTTP request");
 if(!obsolete)check(job->snapshot()==original,"Cancel preserves the complete saved challenge and download record");
 observations["initialRequests"]=initialRequests;observations["finalRequests"]=origin.requests.load();observations["prompts"]=prompts;observations["periodicProgressTimerDisabled"]=true;
}
class LoginApplication:public CWinApp {int result=1;public:BOOL InitInstance()override{
 CWinApp::InitInstance();INITCOMMONCONTROLSEX common{sizeof(common),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&common);AfxOleInit();int argc=0;auto argv=CommandLineToArgvW(GetCommandLineW(),&argc);std::string error;Owner owner;
 try{if(argc!=4)throw std::invalid_argument("Pass a fresh folder, case and light/dark");output=fs::absolute(argv[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}fs::create_directories(output);uiDark=std::wstring(argv[3])==L"dark";check(owner.Create(nullptr,L"Private progress login fixture",WS_OVERLAPPEDWINDOW,CRect(0,0,40,40))!=FALSE,"Create the private login owner");m_pMainWnd=&owner;run(owner,utf8(argv[2]));result=0;}catch(const std::exception& e){error=e.what();}
 m_pMainWnd=nullptr;if(owner.GetSafeHwnd())owner.DestroyWindow();if(argv)LocalFree(argv);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",error},{"observations",observations},{"darkMode",uiDark}}.dump(2),false);return FALSE;
 }int ExitInstance()override{AfxOleTerm(FALSE);return result;}};LoginApplication application;
}
