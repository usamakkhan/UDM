// Isolated fixture: only its own window and notification icon are manipulated.
#define UDM_TOOLBAR_COMPONENT_TEST
#include <afxwin.h>
#include <shellapi.h>
#include <vector>
static std::vector<DWORD> notifications;
static BOOL observedNotify(DWORD operation,PNOTIFYICONDATAW data){notifications.push_back(operation);return Shell_NotifyIconW(operation,data);}
#define Shell_NotifyIconW observedNotify
#include "App.cpp"
#undef Shell_NotifyIconW
namespace udm {
static Json results=Json::array();
static void expect(bool value,const char* name){results.push_back({{"name",name},{"passed",value}});if(!value)throw std::runtime_error(name);}
class ToolbarComponentTest {
public:static void run(MainWindow& frame,const std::string& initial){
 expect(notifications==(initial=="Hidden"?std::vector<DWORD>{}:std::vector<DWORD>{NIM_ADD}),"Startup makes exactly one visible registration or no hidden request");
 if(initial=="Hidden")frame.preference("TrayIcon","Color");
 auto exists=[&]{NOTIFYICONIDENTIFIER id{};id.cbSize=sizeof(id);id.hWnd=frame.m_hWnd;id.uID=1;RECT r{};return SUCCEEDED(Shell_NotifyIconGetRect(&id,&r));};
 auto recreated=RegisterWindowMessageW(L"TaskbarCreated");
 if(initial=="Hidden")expect(!exists(),"Hidden startup never registers a transient icon");
 else expect(exists(),"Visible startup installs its selected icon before returning");
 notifications.clear();
 expect(frame.updateTray()&&exists(),"Main notification icon is registered");
 expect(notifications==std::vector<DWORD>{DWORD(initial=="Hidden"?NIM_ADD:NIM_MODIFY)},"Appearance refresh uses one successful Shell operation");
 frame.ShowWindow(SW_HIDE);
 expect(Shell_NotifyIconW(NIM_DELETE,&frame.tray)!=FALSE&&!exists(),"Simulated taskbar loss removes only the fixture icon");
 frame.SendMessage(recreated);
 expect(exists()&&!frame.IsWindowVisible(),"Taskbar recreation restores main icon without revealing hidden window");
 notifications.clear();frame.updateTray();expect(notifications==std::vector<DWORD>{NIM_MODIFY},"Registered visible icon still obtains a fresh Shell acknowledgement");
 frame.SendMessage(TRAY_MESSAGE,0,NIN_KEYSELECT);
 expect(frame.IsWindowVisible()!=FALSE,"Keyboard tray activation opens the main window");
 frame.ShowWindow(SW_HIDE);frame.preference("TrayIcon","Hidden");frame.updateTray();frame.SendMessage(recreated);
 expect(!exists()&&!frame.IsWindowVisible(),"Dont-show preference survives taskbar recovery");
 // The recovery DELETE may fail because Explorer already removed the icon.
 // Turning it visible must still recover from that uncertain state.
 frame.preference("TrayIcon","Classic");frame.updateTray();auto classic=frame.tray.hIcon;Shell_NotifyIconW(NIM_DELETE,&frame.tray);frame.SendMessage(recreated);
 expect(exists()&&frame.tray.hIcon==classic,"Classic icon preference survives recovery");
 frame.SendMessage(recreated);expect(exists(),"Repeated recovery notifications retain the icon");
 notifications.clear();frame.preference("TrayIcon","Color");expect(frame.updateTray()&&exists()&&notifications==std::vector<DWORD>{NIM_MODIFY},"Classic to color modifies the existing icon once");
 frame.preference("TrayIcon","Hidden");frame.updateTray();notifications.clear();frame.updateTray();expect(notifications.empty()&&!exists(),"Repeated hidden appearance avoids redundant Shell deletes");
 frame.preference("TrayIcon","Color");frame.updateTray();
 frame.SendMessage(TRAY_MESSAGE,0,NIN_SELECT);expect(frame.IsWindowVisible()!=FALSE,"Shell selection activates the main window");
 }
};
class MainTrayTestApplication:public CWinApp {
 int code=1;
public:BOOL InitInstance()override{
 CWinApp::InitInstance();INITCOMMONCONTROLSEX common{sizeof(common),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&common);AfxOleInit();
 int argc=0;auto argv=CommandLineToArgvW(GetCommandLineW(),&argc);fs::path output;std::string failure;std::unique_ptr<Manager> manager;MainWindow* frame=nullptr;
 try{if(argc!=2)throw std::runtime_error("Pass isolated fresh output directory");output=fs::absolute(argv[1]);if(fs::exists(output))throw std::runtime_error("Fresh output required");fs::create_directories(output);
 for(const std::string style:{"Color","Classic","Hidden"}){
 manager=std::make_unique<Manager>(output/wide(style)/L"state");auto p=manager->state["Settings"];p["CloseToTray"]=false;p["ClipboardMonitor"]=false;p["ShowTipsOnStartup"]=false;p["TrayIcon"]=style;manager->setSettings(p);notifications.clear();frame=new MainWindow(*manager);m_pMainWnd=frame;ToolbarComponentTest::run(*frame,style);
 notifications.clear();closeOwnedMainWindow(frame);m_pMainWnd=nullptr;expect(notifications==std::vector<DWORD>{NIM_DELETE},"Normal exit removes the owned visible icon exactly once");manager.reset();
 }code=0;}catch(const std::exception& e){failure=e.what();}
 if(frame){closeOwnedMainWindow(frame);m_pMainWnd=nullptr;}manager.reset();if(argv)LocalFree(argv);
 if(!output.empty())atomicText(output/L"results.json",Json{{"passed",code==0},{"error",failure},{"checks",results}}.dump(2),false);return FALSE;
 }
 int ExitInstance()override{AfxOleTerm(FALSE);return code;}
};MainTrayTestApplication application;
}
