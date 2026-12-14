// Operates only controls created by this fixture.
#define UDM_TOOLBAR_COMPONENT_TEST
#define UDM_CAPTURE_PRESENTATION_COMPONENT_TEST
#include <afxwin.h>
#include <afxcmn.h>
#include <afxdlgs.h>
#include <afxole.h>
#include <atlimage.h>
#include "Ui.hpp"
namespace udm {
class SelectorOwner:public CFrameWnd{void PostNcDestroy()override{}};
class SelectorTests:public CWinApp{int result=1;public:BOOL InitInstance()override{CWinApp::InitInstance();AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);fs::path root;Json checks=Json::array();std::string error;auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};try{if(argc!=2)throw std::runtime_error("Pass fresh output");root=fs::absolute(args[1]);if(fs::exists(root))throw std::runtime_error("Fresh output required");fs::create_directories(root);
 for(bool dark:{false,true}){uiDark=dark;SelectorOwner owner;check(owner.Create(nullptr,L"Owned selector fixture",WS_OVERLAPPEDWINDOW,CRect(20,20,420,320))!=FALSE,"Create private selector owner");m_pMainWnd=&owner;QueueCombo queue;check(queue.Create(WS_CHILD|WS_VISIBLE|CBS_DROPDOWNLIST,CRect(10,10,350,200),&owner,101)!=FALSE,"Create fixed native queue control");queue.addQueue("main","Main download queue");queue.addQueue("custom & Ω","custom & Ω");queue.selectQueue("custom & Ω");const auto hwnd=queue.m_hWnd;const auto style=queue.GetStyle();const auto locale=queue.GetLocale();
 for(int i=0;i<20;++i){QueueLabels labels={{"main",i%2?"Main download queue":"Cola principal de descargas"},{"custom & Ω","custom & Ω"}};check(queue.relabelQueues(labels),"Closed fixed selector accepts display labels");check(queue.queueName()=="custom & Ω"&&queue.GetCurSel()==1&&queue.GetCount()==2,"Relabel retains canonical selection and row count");check(queue.m_hWnd==hwnd&&queue.GetStyle()==style&&queue.GetLocale()==locale,"Relabel preserves native handle style and comparison locale");CString shown;queue.GetLBText(0,shown);check(utf8(std::wstring(shown.GetString()))==labels.at("main"),"Native row displays the current translated label");}
 queue.SetCurSel(CB_ERR);check(queue.relabelQueues({{"main","Cola"},{"custom & Ω","custom & Ω"}})&&queue.GetCurSel()==CB_ERR,"Relabel preserves no selection");
 QueueCombo editable;check(editable.Create(WS_CHILD|CBS_DROPDOWN,CRect(10,50,350,240),&owner,102)!=FALSE,"Create private editable queue control");editable.addQueue("main","Main download queue");editable.SetWindowText(L"Unaccepted & draft Ω");check(!editable.relabelQueues({{"main","Cola"}})&&text(&editable)=="Unaccepted & draft Ω","Editable selectors refuse relabel without losing draft text");
 CComboBox category;check(category.Create(WS_CHILD|CBS_DROPDOWNLIST,CRect(10,90,350,280),&owner,103)!=FALSE,"Create native category control");std::vector<std::string> keys={"Music","Other","User & Ω"};for(auto language:{UiLocale::English,UiLocale::Spanish,UiLocale::English}){auto labels=fileInfoCategoryLabels(keys,{},language);populateDownloadCategories(category,keys,2,&labels,language);check(category.GetCurSel()==2&&category.GetCount()==3,"Localized category population retains selected canonical index");CString shown;category.GetLBText(2,shown);check(utf8(std::wstring(shown.GetString()))=="User & Ω","Custom category remains literal in native list");}
 category.DestroyWindow();editable.DestroyWindow();queue.DestroyWindow();owner.DestroyWindow();m_pMainWnd=nullptr;}
 result=0;}catch(const std::exception& e){error=e.what();m_pMainWnd=nullptr;}if(args)LocalFree(args);uiDark=false;if(!root.empty())atomicText(root/L"results.json",Json{{"passed",result==0},{"checks",checks},{"error",error},{"scope","Owned fixed/editable queue controls and category lists, both theme modes. Not installed browser or complete File Info open-popup acceptance."}}.dump(2),false);return FALSE;}int ExitInstance()override{AfxOleTerm(FALSE);return result;}} app;
}
