#define UDM_TOOLBAR_COMPONENT_TEST
#include "App.cpp"
#include "CategoryImages.hpp"
namespace udm {
static Json checks=Json::array(),rasters=Json::array();static std::string failure;static double constructorSeconds=0,rebuildSeconds=0;
static void check(bool value,const char* name){checks.push_back({{"name",name},{"passed",value}});if(!value)throw std::runtime_error(name);}
class ToolbarComponentTest {
public:
 static void run(MainWindow& frame){
  frame.KillTimer(1);const int size=frame.px(16);check(frame.images.GetImageCount()==20,"Initial main window has twelve category images and eight queue indicators");check(frame.tree.GetImageList(TVSIL_NORMAL)->GetSafeHandle()==frame.images.GetSafeHandle()&&frame.table.GetImageList(LVSIL_SMALL)->GetSafeHandle()==frame.images.GetSafeHandle(),"Tree and table use the same installed native image list");
  unsigned expected=0;for(const auto& source:categoryImages::sources){auto found=frame.iconIndex.find(source.key);check(found!=frame.iconIndex.end()&&found->second==int(expected++),"Category image ordering and lookup keys retain their native indices");}
  for(int i=0;i<8;++i)check(frame.queueImages[i]==12+i,"Queue indicator indices stay separate from category artwork");
  BITMAPINFO info{};info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);info.bmiHeader.biWidth=size;info.bmiHeader.biHeight=-size;info.bmiHeader.biPlanes=1;info.bmiHeader.biBitCount=32;info.bmiHeader.biCompression=BI_RGB;void* data=nullptr;HDC dc=CreateCompatibleDC(nullptr);HBITMAP bitmap=CreateDIBSection(dc,&info,DIB_RGB_COLORS,&data,nullptr,0);if(!dc||!bitmap)throw std::runtime_error("Native image-list raster target");auto old=SelectObject(dc,bitmap);CDC wrapper;wrapper.Attach(dc);
  struct Cleanup{CDC& wrapper;HDC dc;HBITMAP bitmap;HGDIOBJ old;~Cleanup(){wrapper.Detach();SelectObject(dc,old);DeleteObject(bitmap);DeleteDC(dc);}}cleanup{wrapper,dc,bitmap,old};
  for(int i=0;i<20;++i){RECT rect{0,0,size,size};HBRUSH brush=CreateSolidBrush(RGB(255,0,255));FillRect(dc,&rect,brush);DeleteObject(brush);check(frame.images.Draw(&wrapper,i,CPoint(0,0),ILD_NORMAL)!=FALSE,"Every installed category or queue image renders through the native image list");GdiFlush();rasters.push_back(b64(Bytes(static_cast<BYTE*>(data),static_cast<BYTE*>(data)+size_t(size)*size*4)));}
  const auto began=std::chrono::steady_clock::now();frame.rebuildListImages();rebuildSeconds=std::chrono::duration<double>(std::chrono::steady_clock::now()-began).count();check(frame.images.GetImageCount()==20&&frame.tree.GetImageList(TVSIL_NORMAL)->GetSafeHandle()==frame.images.GetSafeHandle()&&frame.table.GetImageList(LVSIL_SMALL)->GetSafeHandle()==frame.images.GetSafeHandle(),"A live rebuild replaces both native control handles with the complete image list");
  const auto count=frame.images.GetImageCount();frame.SendMessage(WM_SYSCOLORCHANGE);check(frame.images.GetImageCount()==count,"A system-color update retains installed category artwork");
 }
};
class CategoryImageApplication:public CWinApp {
 int result=1;
public:BOOL InitInstance()override{CWinApp::InitInstance();INITCOMMONCONTROLSEX common{sizeof(common),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&common);AfxOleInit();int argc=0;auto argv=CommandLineToArgvW(GetCommandLineW(),&argc);fs::path output;MainWindow* frame=nullptr;std::unique_ptr<Manager> manager;bool dark=false;
 try{if(argc!=3)throw std::runtime_error("Pass fresh output and light or dark");output=fs::absolute(argv[1]);if(fs::exists(output))throw std::runtime_error("Use fresh UI output");fs::create_directories(output);dark=std::wstring(argv[2])==L"dark";manager=std::make_unique<Manager>(output/L"state");auto settings=manager->state["Settings"];settings["CloseToTray"]=false;settings["ShowTipsOnStartup"]=false;settings["ClipboardMonitor"]=false;settings["DarkMode"]=dark;manager->setSettings(settings);const auto began=std::chrono::steady_clock::now();frame=new MainWindow(*manager);constructorSeconds=std::chrono::duration<double>(std::chrono::steady_clock::now()-began).count();m_pMainWnd=frame;ToolbarComponentTest::run(*frame);result=0;}catch(const std::exception& e){failure=e.what();}
 if(frame){try{closeOwnedMainWindow(frame);}catch(const std::exception& e){result=1;failure=e.what();}m_pMainWnd=nullptr;}manager.reset();if(argv)LocalFree(argv);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"rasters",rasters},{"constructorSeconds",constructorSeconds},{"rebuildSeconds",rebuildSeconds},{"dark",dark},{"error",failure},{"scope","Own hidden native MainWindow; no installed or paired IDM acceptance"}}.dump(2),false);return FALSE;}
 int ExitInstance()override{AfxOleTerm(FALSE);return result;}
};CategoryImageApplication application;
}
