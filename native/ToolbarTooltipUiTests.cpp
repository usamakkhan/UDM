#define UDM_TOOLBAR_COMPONENT_TEST

#include "App.cpp"

#include <oleacc.h>

#pragma comment(lib,"oleacc.lib")

namespace udm {

static Json checks=Json::array(),snapshots=Json::array(),tooltipDiagnostics=Json::object();

static void check(bool value,const char* name){checks.push_back({{"name",name},{"passed",value}});if(!value)throw std::runtime_error(name);}

static void pump(){MSG message{};while(PeekMessageW(&message,nullptr,0,0,PM_REMOVE)){if(message.message==WM_QUIT)continue;TranslateMessage(&message);DispatchMessageW(&message);}}

struct Showing {bool observed=false,correct=false;COLORREF background=0,foreground=0;};

static LRESULT CALLBACK observeTooltip(HWND window,UINT message,WPARAM w,LPARAM l,UINT_PTR,DWORD_PTR data){

 if(message==WM_WINDOWPOSCHANGING&&l&&(reinterpret_cast<WINDOWPOS*>(l)->flags&SWP_SHOWWINDOW)){

  auto& state=*reinterpret_cast<Showing*>(data);if(!state.observed){state.observed=true;state.background=static_cast<COLORREF>(SendMessageW(window,TTM_GETTIPBKCOLOR,0,0));state.foreground=static_cast<COLORREF>(SendMessageW(window,TTM_GETTIPTEXTCOLOR,0,0));state.correct=state.background==(uiDark?RGB(43,46,51):GetSysColor(COLOR_INFOBK))&&state.foreground==(uiDark?uiForeground():GetSysColor(COLOR_INFOTEXT));}

 }

 return DefSubclassProc(window,message,w,l);

}

static Json raster(HWND window){

 RECT rect{};GetClientRect(window,&rect);const int w=rect.right,h=rect.bottom;check(w>0&&h>0&&w<=2048&&h<=256,"Native tooltip has bounded client dimensions");

 BITMAPINFO info{};info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);info.bmiHeader.biWidth=w;info.bmiHeader.biHeight=-h;info.bmiHeader.biPlanes=1;info.bmiHeader.biBitCount=32;info.bmiHeader.biCompression=BI_RGB;void* pixels=nullptr;auto dc=CreateCompatibleDC(nullptr);auto bitmap=CreateDIBSection(dc,&info,DIB_RGB_COLORS,&pixels,nullptr,0);if(!dc||!bitmap)throw std::runtime_error("Tooltip raster target");auto old=SelectObject(dc,bitmap);

 struct Cleanup{HDC dc;HBITMAP bitmap;HGDIOBJ old;~Cleanup(){SelectObject(dc,old);DeleteObject(bitmap);DeleteDC(dc);}} cleanup{dc,bitmap,old};

 std::memset(pixels,0xA5,size_t(w)*h*4);check(::PrintWindow(window,dc,PW_CLIENTONLY)!=FALSE,"Native tooltip paints its own client into an owned target");GdiFlush();Bytes bgr(size_t(w)*h*3);auto input=static_cast<const BYTE*>(pixels);for(size_t i=0;i<size_t(w)*h;++i)std::memcpy(bgr.data()+i*3,input+i*4,3);

 return Json{{"width",w},{"height",h},{"format","BGR24"},{"pixels",b64(bgr)}};

}

struct HeldTooltipWriter {

 std::promise<void> release;std::thread thread;std::atomic_bool held=false,expired=false;bool opened=false;

 explicit HeldTooltipWriter(Manager& manager){auto gate=release.get_future().share();thread=std::thread([this,&manager,gate]{Lock lock(manager.mutex);held=true;if(gate.wait_for(std::chrono::milliseconds(2500))!=std::future_status::ready)expired=true;held=false;});const auto end=GetTickCount64()+3000;while(!held&&GetTickCount64()<end)Sleep(1);}

 void open(){if(!opened){opened=true;release.set_value();}if(thread.joinable())thread.join();}~HeldTooltipWriter(){open();}

};

class ToolbarComponentTest {

 static unsigned existingTooltipCount(MainWindow& frame){

  struct State{HWND toolbar;unsigned count=0;} state{frame.toolbar.GetSafeHwnd()};

  EnumThreadWindows(GetCurrentThreadId(),[](HWND window,LPARAM data)->BOOL{auto& state=*reinterpret_cast<State*>(data);wchar_t name[64]{};GetClassNameW(window,name,64);if(_wcsicmp(name,TOOLTIPS_CLASSW))return TRUE;auto count=SendMessageW(window,TTM_GETTOOLCOUNT,0,0);for(LRESULT i=0;i<count;++i){TOOLINFOW tool{};tool.cbSize=sizeof(tool);if(SendMessageW(window,TTM_ENUMTOOLSW,i,reinterpret_cast<LPARAM>(&tool))&&tool.hwnd==state.toolbar){++state.count;break;}}return TRUE;},reinterpret_cast<LPARAM>(&state));return state.count;

 }

 static std::wstring directTip(MainWindow& frame,int command=CMD_ADD,int count=128){wchar_t buffer[128]{};NMTBGETINFOTIPW info{};info.hdr.hwndFrom=frame.toolbar.GetSafeHwnd();info.hdr.code=TBN_GETINFOTIPW;info.iItem=command;info.pszText=buffer;info.cchTextMax=count;LRESULT result=0;check(frame.toolbarNotification(&info.hdr,&result)!=FALSE,"Owned native information-tip notification is handled");return buffer;}

 static HWND currentTooltip(MainWindow& frame){return reinterpret_cast<HWND>(frame.toolbar.SendMessage(TB_GETTOOLTIPS));}

 static Json capture(MainWindow& frame,const char* label){

  const auto began=std::chrono::steady_clock::now();auto tooltip=currentTooltip(frame);check(tooltip&&GetWindowThreadProcessId(tooltip,nullptr)==GetCurrentThreadId(),"Native toolbar tooltip belongs to the fixture UI thread");

  TOOLINFOW tool{};bool found=false;const auto count=SendMessageW(tooltip,TTM_GETTOOLCOUNT,0,0);for(LRESULT i=0;i<count;++i){TOOLINFOW candidate{};candidate.cbSize=sizeof(candidate);if(SendMessageW(tooltip,TTM_ENUMTOOLSW,i,reinterpret_cast<LPARAM>(&candidate))&&candidate.hwnd==frame.toolbar.GetSafeHwnd()&&candidate.uId==CMD_ADD){tool=candidate;found=true;break;}}

  check(found&&tool.lpszText==LPSTR_TEXTCALLBACKW,"The actual Add URL tool requests its text through the native callback");

  Showing showing;check(SetWindowSubclass(tooltip,observeTooltip,98,reinterpret_cast<DWORD_PTR>(&showing))!=FALSE,"Owned first-display observer is attached");

  struct Restore{HWND window;TOOLINFOW tool;~Restore(){SendMessageW(window,TTM_TRACKACTIVATE,FALSE,reinterpret_cast<LPARAM>(&tool));SendMessageW(window,TTM_SETTOOLINFOW,0,reinterpret_cast<LPARAM>(&tool));RemoveWindowSubclass(window,observeTooltip,98);}} restore{tooltip,tool};


  tool.uFlags|=TTF_TRACK|TTF_ABSOLUTE;SendMessageW(tooltip,TTM_SETTOOLINFOW,0,reinterpret_cast<LPARAM>(&tool));SendMessageW(tooltip,TTM_TRACKPOSITION,0,MAKELPARAM(24,24));SendMessageW(tooltip,TTM_TRACKACTIVATE,TRUE,reinterpret_cast<LPARAM>(&tool));check(showing.observed&&showing.correct,"Tooltip colors are applied before the first native show request");check(IsWindowVisible(tooltip)!=FALSE,"The actual native tracking tooltip becomes visible without activating the main frame");UpdateWindow(tooltip);
  // No text request primes styling before the first native display.
  wchar_t text[1024]{};auto request=tool;request.lpszText=text;SendMessageW(tooltip,TTM_GETTEXTW,1024,reinterpret_cast<LPARAM>(&request));check(std::wstring(text)==frame.localizedToolbarTip(0),"Native text retrieval uses the current localized Add URL caption");

  auto image=raster(tooltip);Json snapshot{{"label",label},{"resolvedDark",uiDark},{"text",utf8(text)},{"background",showing.background},{"foreground",showing.foreground},{"dpi",GetDpiForWindow(tooltip)},{"raster",std::move(image)}};tooltipDiagnostics[std::string(label)+"UseMs"]=1000.0*std::chrono::duration<double>(std::chrono::steady_clock::now()-began).count();snapshots.push_back(snapshot);return snapshot;

 }

 static void accessibility(MainWindow& frame){CComPtr<IAccessible> object;auto result=AccessibleObjectFromWindow(frame.toolbar.GetSafeHwnd(),OBJID_CLIENT,IID_IAccessible,reinterpret_cast<void**>(&object));check(SUCCEEDED(result)&&object,"Native toolbar exposes its accessibility object");VARIANT child{};child.vt=VT_I4;child.lVal=1;CComBSTR text;check(SUCCEEDED(object->get_accName(child,&text))&&text&&std::wstring(text)==frame.localizedToolbarLabel(0),"Accessible first-button name follows the acknowledged language");}

public:static void run(MainWindow& frame,Manager& manager){

  frame.KillTimer(1);check(!frame.IsWindowVisible(),"The fixture main list stays hidden");

#ifdef UDM_LAZY_TOOLBAR_TOOLTIP_AVAILABLE

  check(frame.toolbarTooltipRequests==0&&frame.toolbarTooltipThemes==0&&!frame.toolbarTooltipWindow,"Cold main-window construction makes no toolbar tooltip request");

  check(existingTooltipCount(frame)==0,"Enumeration of already-existing native windows finds no toolbar tooltip after startup");

  const auto layout=toolbarLayout(frame.renderedAppearance);frame.preference("ToolbarLayout",Json::array());frame.applyAppearance();frame.preference("ToolbarLayout",layout);frame.preference("HideToolbar",true);frame.applyAppearance();frame.preference("HideToolbar",false);frame.applyAppearance();

  check(frame.toolbarTooltipRequests==0&&!frame.toolbarTooltipWindow,"Empty, hidden and restored toolbar appearances do not create an unused tooltip");

#endif

  const auto first=capture(frame,"first");accessibility(frame);const auto repeated=capture(frame,"repeat");check(first["raster"]==repeated["raster"]&&first["text"]==repeated["text"],"Repeated native tooltip use preserves exact client pixels and text");

#ifdef UDM_LAZY_TOOLBAR_TOOLTIP_AVAILABLE

  check(existingTooltipCount(frame)==1,"First genuine native use creates exactly one toolbar tooltip window");

  check(frame.toolbarTooltipRequests>0&&frame.toolbarTooltipThemes==1&&frame.ownsToolbarTooltip(frame.toolbarTooltipWindow),"Repeated information requests obtain the current native handle and style it once");

  auto requests=frame.toolbarTooltipRequests;frame.rebuildToolbar();check(frame.toolbarTooltipRequests==requests,"A warm toolbar rebuild refreshes an existing tooltip without querying or creating one");

#endif

  auto settings=frame.preferences();frame.preference("DarkMode",!yes(settings,"DarkMode"));frame.applyAppearance();capture(frame,"theme-toggle");frame.SendMessage(WM_SYSCOLORCHANGE);capture(frame,"system-color");

  const auto language=str(frame.preferences(),"UiLanguage","en")=="es"?"en":"es";frame.preference("UiLanguage",language);frame.applyAppearance();capture(frame,"language-toggle");accessibility(frame);

  for(const auto& variant:std::vector<std::pair<const char*,const char*>>{{"Small","Icons only"},{"Medium","Text only"},{"Large","Icons and text"}}){frame.preference("ToolbarSize",variant.first);frame.preference("ToolbarStyle",variant.second);frame.applyAppearance();capture(frame,variant.second);}

#ifdef UDM_LAZY_TOOLBAR_TOOLTIP_AVAILABLE

  check(directTip(frame,999999).empty(),"Unknown commands cannot expose an unrelated tooltip caption");check(directTip(frame,CMD_ADD,0).empty(),"A zero-capacity tooltip buffer is left untouched");

  auto expected=std::wstring(frame.localizedToolbarTip(0));check(directTip(frame,CMD_ADD,2)==expected.substr(0,1),"A short native tooltip buffer is bounded and terminated");

  {HeldTooltipWriter writer(manager);check(writer.held,"The tooltip contention writer owns Manager");frame.startAppearanceCommand({AppearanceChange::ToggleCategories});check(frame.appearanceCommandTask.valid(),"An accepted appearance change is pending during the tooltip callback");const auto began=std::chrono::steady_clock::now();check(directTip(frame)==frame.localizedToolbarTip(0),"Pending appearance saves retain the acknowledged read-only tooltip caption");tooltipDiagnostics["pendingTooltipMs"]=1000.0*std::chrono::duration<double>(std::chrono::steady_clock::now()-began).count();check(writer.held&&!writer.expired,"Tooltip text and style return before the catalog writer releases");writer.open();const auto end=GetTickCount64()+10000;while(frame.appearanceCommandTask.valid()&&GetTickCount64()<end){frame.pollAppearanceCommand();pump();Sleep(1);}check(!frame.appearanceCommandTask.valid(),"The accepted appearance save is acknowledged after tooltip use");}

  const auto before=frame.toolbarTooltipRequests;frame.toolbarTooltipTheming=true;check(directTip(frame)==frame.localizedToolbarTip(0),"A reentrant theme callback still supplies its text");frame.toolbarTooltipTheming=false;check(frame.toolbarTooltipRequests==before,"Reentrant theming cannot recursively query or create native tooltips");

  auto old=currentTooltip(frame);auto replacement=CreateWindowExW(WS_EX_TOOLWINDOW,TOOLTIPS_CLASSW,nullptr,WS_POPUP|TTS_ALWAYSTIP|TTS_NOPREFIX,0,0,1,1,frame.GetSafeHwnd(),nullptr,GetModuleHandleW(nullptr),nullptr);check(replacement!=nullptr,"Owned replacement tooltip fixture is created");

  struct RestoreReplacement{HWND toolbar,old,replacement;~RestoreReplacement(){SendMessageW(toolbar,TB_SETTOOLTIPS,reinterpret_cast<WPARAM>(IsWindow(old)?old:nullptr),0);if(IsWindow(replacement))DestroyWindow(replacement);}} restore{frame.toolbar.GetSafeHwnd(),old,replacement};

  frame.toolbar.SendMessage(TB_SETTOOLTIPS,reinterpret_cast<WPARAM>(replacement));frame.prepareToolbarTooltip();check(IsWindow(old)&&frame.toolbarTooltipWindow==replacement&&frame.ownsToolbarTooltip(replacement),"A replacement native tooltip is detected even while the older HWND is still alive");

  frame.toolbar.SendMessage(TB_SETTOOLTIPS,reinterpret_cast<WPARAM>(old));DestroyWindow(replacement);requests=frame.toolbarTooltipRequests;frame.refreshToolbarTooltipIfCreated();check(!frame.toolbarTooltipWindow&&frame.toolbarTooltipRequests==requests,"A destroyed cached tooltip is discarded without forcing native creation");frame.prepareToolbarTooltip();check(frame.toolbarTooltipWindow==old,"A later real request reacquires the surviving current tooltip");

  auto unrelated=CreateWindowExW(0,L"STATIC",L"Owned unrelated control",WS_CHILD,0,0,1,1,frame.GetSafeHwnd(),nullptr,GetModuleHandleW(nullptr),nullptr);check(unrelated!=nullptr,"Unrelated-window lifetime control is created");SetPropW(unrelated,frame.toolbarTooltipOwnerProperty,reinterpret_cast<HANDLE>(frame.toolbar.GetSafeHwnd()));frame.toolbarTooltipWindow=unrelated;auto themes=frame.toolbarTooltipThemes;frame.refreshToolbarTooltipIfCreated();check(!frame.toolbarTooltipWindow&&frame.toolbarTooltipThemes==themes,"An unrelated reused or substituted HWND cannot inherit tooltip styling");RemovePropW(unrelated,frame.toolbarTooltipOwnerProperty);DestroyWindow(unrelated);frame.prepareToolbarTooltip();check(frame.toolbarTooltipWindow==old,"The native tooltip remains recoverable after a stale cached handle");

#endif

  check(!frame.IsWindowVisible(),"All native tooltip work leaves the main list hidden");tooltipDiagnostics["actualHighContrast"]=windowsHighContrast();

 }

};

class ToolbarTooltipApplication:public CWinApp {

 int result=1;

public:BOOL InitInstance()override{CWinApp::InitInstance();INITCOMMONCONTROLSEX common{sizeof(common),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&common);AfxOleInit();int argc=0;auto argv=CommandLineToArgvW(GetCommandLineW(),&argc);fs::path output;MainWindow* frame=nullptr;std::unique_ptr<Manager> manager;std::string error;double construction=0;

 try{if(argc!=4)throw std::runtime_error("Pass fresh output, light|dark and en|es");output=fs::absolute(argv[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Fresh output required");}if(std::wstring(argv[2])!=L"light"&&std::wstring(argv[2])!=L"dark")throw std::runtime_error("Invalid theme");if(std::wstring(argv[3])!=L"en"&&std::wstring(argv[3])!=L"es")throw std::runtime_error("Invalid language");fs::create_directories(output);manager=std::make_unique<Manager>(output/L"state");auto settings=manager->state["Settings"];settings["CloseToTray"]=false;settings["ClipboardMonitor"]=false;settings["ShowTipsOnStartup"]=false;settings["DarkMode"]=std::wstring(argv[2])==L"dark";settings["UiLanguage"]=utf8(argv[3]);manager->setSettings(settings);const auto began=std::chrono::steady_clock::now();frame=new MainWindow(*manager);construction=std::chrono::duration<double>(std::chrono::steady_clock::now()-began).count();m_pMainWnd=frame;ToolbarComponentTest::run(*frame,*manager);result=0;}catch(const std::exception& failed){error=failed.what();}

 if(frame){try{closeOwnedMainWindow(frame);}catch(const std::exception& failed){result=1;error=failed.what();}m_pMainWnd=nullptr;}manager.reset();if(argv)LocalFree(argv);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"snapshots",snapshots},{"tooltipDiagnostics",tooltipDiagnostics},{"constructorSeconds",construction},{"error",error},{"scope","Owned native tooltip callbacks/tracking/rendering, private catalogs; physical mouse, screen-reader navigation, OS high-contrast switching and installed IDM acceptance remain separate"}}.dump(2),false);return FALSE;}

 int ExitInstance()override{AfxOleTerm(FALSE);return result;}

};ToolbarTooltipApplication application;

}

