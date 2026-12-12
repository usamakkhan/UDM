// Uses only this executable's owned progress windows and synthetic records.
#define UDM_TOOLBAR_COMPONENT_TEST
#include "App.cpp"
namespace udm {
static Json checks=Json::array();static fs::path output;static std::string failure;
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
static std::string value(CWnd* control){CString text;control->GetWindowText(text);return utf8(text.GetString());}
static void render(HWND window,const fs::path& path){ShowWindow(window,SW_SHOWNOACTIVATE);RedrawWindow(window,nullptr,nullptr,RDW_INVALIDATE|RDW_ALLCHILDREN|RDW_UPDATENOW);RECT r{};GetWindowRect(window,&r);CImage image;image.Create(r.right-r.left,r.bottom-r.top,32);auto dc=image.GetDC();SendMessageW(window,WM_PRINT,(WPARAM)dc,PRF_NONCLIENT|PRF_CLIENT|PRF_ERASEBKGND|PRF_CHILDREN);image.ReleaseDC();if(FAILED(image.Save(path.c_str())))throw std::runtime_error("Cannot render owned progress fixture");}
struct ProgressFileTestAccess {
 static void run(Progress& progress,Manager& manager,JobPtr job){const auto window=progress.GetSafeHwnd();CRect original;progress.GetWindowRect(&original);const auto originalData=job->data;const auto catalog=readText(manager.root/L"state.json");const auto stamp=fs::last_write_time(manager.root/L"state.json");
  check((progress.status->GetStyle()&SS_NOPREFIX)!=0&&(progress.saveTo->GetStyle()&SS_NOPREFIX)!=0,"Status and destination values use literal-ampersand native rendering");
  for(const auto locale:{UiLocale::English,UiLocale::Spanish}){const bool es=locale==UiLocale::Spanish;setActiveUiLocale(locale);job->data=originalData;progress.update();
   check(value(progress.status)==(es?"En pausa":"Paused")+std::string(" - Server & {percent} Ω %n"),"Progress translates only the fallback state and preserves literal server details");
   check(value(progress.saveTo)==(es?"Guardar en: ":"Save To: ")+utf8(job->target().wstring()),"Save destination formatting retains the exact Unicode path and placeholder-like filename");
   check(value(&progress).find(str(job->data,"FileName"))!=std::string::npos,"Progress title retains the original filename instead of translating model text");
   job->data["ConnectionStatus"]="Paused {size} Ω";progress.update();check(value(progress.status)=="Paused {size} Ω - Server & {percent} Ω %n","An explicit connection override remains literal in both languages");job->data.erase("ConnectionStatus");
   job->data["SourceUrl"]="https://example.invalid/video";job->data["Size"]=-1;job->data["ReportedMediaSize"]=2048;job->data["ContinuedMediaPrefetch"]=true;progress.update();
   check(value(progress.size)==(es?"2.000 KB (pistas; tamaño final pendiente)":"2.000 KB (tracks; final size pending)"),"Actual progress size keeps track totals distinct from final file size in both languages");
   check(value(progress.received)==(es?"256 Bytes (incluye descarga anticipada)":"256 Bytes (includes prefetch)"),"Downloaded-byte caption keeps exact bytes and its localized prefetch provenance");
   job->data["PrefetchedBytesAtStart"]=256;job->data["PrefetchPeakRate"]=2097152;job->speed=1024;progress.update();
   check(value(progress.rate)==(es?"1.000 KB/seg (Pico anticipado 2.000 MB/seg)":"1.000 KB/sec (Prefetch peak 2.000 MB/sec)"),"Measured current and prefetch rates retain exact numbers with explicit localized notes");
   check(value(progress.received)==(es?"256 Bytes (256 Bytes antes de iniciar)":"256 Bytes (256 Bytes before Start)"),"Before-Start credits are formatted without inventing transferred bytes");
   render(window,output/(es?L"spanish-tracks.png":L"english-tracks.png"));
   job->data=originalData;job->data["ScanResult"]={{"Status","Running"}};progress.update();check(value(progress.status)==(es?"Analizando archivo":"Scanning file")+std::string(" - Server & {percent} Ω %n"),"Scanning uses an owned translated phase while keeping the server detail literal");
   job->data=originalData;job->data.update(Json{{"Status","Merging"},{"MediaPhase","Publishing prepared file"},{"PrefetchedFinalSize",54321}});progress.update();
   check(value(progress.status)==(es?"Publicando archivo preparado":"Publishing prepared file")&&value(progress.size)==(es?"54321 bytes (salida verificada)":"54321 bytes (verified output)"),"Actual publication phase displays the exact verified output byte value");
   CRect current;progress.GetWindowRect(&current);check(progress.GetSafeHwnd()==window&&current.Size()==original.Size(),"Language and provenance refresh reuse the same progress window and geometry");
  }
  job->data=originalData;setActiveUiLocale(UiLocale::English);progress.update();check(job->data==originalData&&readText(manager.root/L"state.json")==catalog&&fs::last_write_time(manager.root/L"state.json")==stamp,"Progress presentation and language round trip leave catalog bytes and timestamp unchanged");
 }
};
class ProgressStatusLanguageApplication:public CWinApp {int result=1;public:BOOL InitInstance()override{CWinApp::InitInstance();INITCOMMONCONTROLSEX common{sizeof(common),ICC_WIN95_CLASSES|ICC_DATE_CLASSES|ICC_PROGRESS_CLASS};InitCommonControlsEx(&common);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);
 try{if(!args||argc!=2)throw std::runtime_error("Pass fresh output");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Use fresh output");}fs::create_directories(output);CFrameWnd owner;check(owner.Create(nullptr,L"Owned progress language fixture",WS_OVERLAPPEDWINDOW,CRect(0,0,40,40))!=FALSE,"Create isolated owner for real progress controls");m_pMainWnd=&owner;Manager manager(output/L"state");auto prefs=manager.state["Settings"];prefs["DownloadFolder"]=utf8((output/L"files").wstring());prefs["CategoryFolders"]=false;prefs["PrefetchFileInfo"]=false;manager.setSettings(prefs);auto job=manager.add("https://example.invalid/fixture.bin","","Complete & {percent} Ω.bin","Main queue",true);job->data.update(Json{{"Status","Paused"},{"Size",1024},{"Received",256},{"Error","Server & {percent} Ω %n"}});manager.save();Progress progress(manager,job,&owner);check(progress.Create(101,&owner)!=FALSE,"Create actual native progress dialog");ProgressFileTestAccess::run(progress,manager,job);progress.DestroyWindow();manager.stop();m_pMainWnd=nullptr;result=0;
 }catch(const std::exception& e){failure=e.what();m_pMainWnd=nullptr;}if(args)LocalFree(args);setActiveUiLocale(UiLocale::English);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",failure},{"scope","Actual owned progress controls, English/Spanish literal values, exact provenance and same-window geometry. No installed workflow or IDM speed claim."}}.dump(2),false);return FALSE;}int ExitInstance()override{AfxOleTerm(FALSE);return result;}
};ProgressStatusLanguageApplication application;
}
