#define UDM_TOOLBAR_COMPONENT_TEST
#include <afxwin.h>
#include <afxcmn.h>
#include <afxdlgs.h>
#include <afxole.h>
#include <atlimage.h>
#ifdef UDM_FORM_TEXT_BASELINE
#include UDM_FORM_TEXT_BASELINE
#else
#include "Ui.hpp"
#endif
#include <iostream>
namespace udm {
static fs::path output;static Json checks=Json::array(),observations=Json::array();static std::string failure;
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
static std::wstring contents(HWND window){const int n=GetWindowTextLengthW(window);std::wstring value(n+1,L'\0');GetWindowTextW(window,value.data(),n+1);value.resize(n);return value;}
class ObservedTextForm:public Form {
public:unsigned changesSeen=0,updatesSeen=0;using Form::Form;
 BOOL OnCommand(WPARAM w,LPARAM l)override{if(HIWORD(w)==EN_CHANGE)++changesSeen;if(HIWORD(w)==EN_UPDATE)++updatesSeen;return Form::OnCommand(w,l);}
};
static void run(CWnd* parent){
 const std::vector<std::string> values={"","literal & {value} %s Ω 雪 😀",std::string(16383,'a'),std::string(32767,'b'),std::string(32768,'c'),std::string(65590,'d'),std::string(262144,'e'),std::string(2*1024*1024,'f')};
 for(const bool dark:{false,true})for(const bool multiline:{false,true})for(const bool readonly:{false,true})for(size_t sample=0;sample<values.size();++sample){
  uiDark=dark;ObservedTextForm form("Owned initial text fixture",350,125,parent);form.dialogUnits=true;CWnd* field=nullptr;std::string creationError;unsigned callbacks=0;
  const auto value=values[sample]+(sample>1?" Ω 雪 😀 & {literal} %s":"");const auto expected=wide(value);
  form.init=[&]{try{field=form.edit(value,7,7,336,multiline?70:20,readonly,multiline,false);form.changes[field->GetDlgCtrlID()]=[&](UINT){++callbacks;};form.button("Close",280,101,63,[&]{form.close();});}catch(const std::exception& e){creationError=e.what();}};
  check(form.Create(101,parent)!=FALSE,"Create an owned text-entry form without launching the normal app");
  struct Close{ObservedTextForm& form;~Close(){if(form.GetSafeHwnd())form.DestroyWindow();}} close{form};
  check(creationError.empty()&&field&&IsWindow(field->GetSafeHwnd()),"Initial text of every supported size constructs a usable native edit control");
  check(contents(field->GetSafeHwnd())==expected,"Initial text remains complete literal UTF-16, including Unicode and format-like characters");
  const auto style=field->GetStyle();check(bool(style&ES_READONLY)==readonly&&bool(style&ES_MULTILINE)==multiline&&(style&WS_TABSTOP),"Long text preserves readonly, multiline and keyboard styles");
  check(field->SendMessage(EM_GETLIMITTEXT)==(multiline?1024*1024:32768),"Programmatic initial text does not alter the existing user typing limit");
  check(callbacks==0,"Installing the caller's change callback after creation does not invent a dirty edit");
  observations.push_back({{"sample",sample},{"dark",dark},{"multiline",multiline},{"readonly",readonly},{"utf16Length",expected.size()},{"initialChanges",form.changesSeen},{"initialUpdates",form.updatesSeen}});
  const auto id=field->GetDlgCtrlID();const auto window=field->GetSafeHwnd();form.SendMessage(WM_COMMAND,MAKEWPARAM(id,EN_CHANGE),(LPARAM)window);check(callbacks==1,"The unchanged native control ID still dispatches its registered edit notification once");
  const auto original=field->GetSafeHwnd();for(int dpi:{96,144,192}){CRect r;form.GetWindowRect(&r);form.SendMessage(WM_DPICHANGED,MAKEWPARAM(dpi,dpi),(LPARAM)&r);check(field->GetSafeHwnd()==original&&contents(original)==expected,"DPI changes preserve the original field and complete initial text");}
 }
 // A long UTF-8 value whose UTF-16 text is short must retain the short path.
 for(const bool dark:{false,true}){uiDark=dark;std::string unicode;for(int i=0;i<12000;++i)unicode+="雪";ObservedTextForm form("Owned Unicode input",350,80,parent);form.dialogUnits=true;CWnd* field=nullptr;form.init=[&]{field=form.edit(unicode,7,7,336);};check(form.Create(101,parent)!=FALSE,"Create an input whose byte length differs from its Windows text length");check(field&&contents(field->GetSafeHwnd())==wide(unicode),"UTF-8 byte length is not confused with the native UTF-16 text length");observations.push_back({{"sample","unicode-short"},{"dark",dark},{"utf16Length",wide(unicode).size()},{"initialChanges",form.changesSeen},{"initialUpdates",form.updatesSeen}});form.DestroyWindow();}
 // Other control classes continue to receive their original creation text.
 Form form("Owned non-edit captions",350,80,parent);form.dialogUnits=true;CWnd* label=nullptr;CWnd* group=nullptr;form.init=[&]{label=form.label("Literal & {caption} Ω",7,7,336);group=form.control(L"BUTTON","Owned group",BS_GROUPBOX,7,28,336,40);};check(form.Create(101,parent)!=FALSE,"Create unchanged non-edit control classes");check(contents(label->GetSafeHwnd())==L"Literal & {caption} Ω"&&contents(group->GetSafeHwnd())==L"Owned group","Non-edit captions retain their original literal text");form.DestroyWindow();uiDark=false;
 for(const bool readonly:{false,true}){Form extra("Owned opaque multiline data",350,110,parent);extra.dialogUnits=true;CWnd* field=nullptr;std::string value="First Ω & {placeholder}\r\n"+std::string(65590,'z')+"\r\nLast 雪 😀";extra.init=[&]{field=extra.edit(value,7,7,336,85,readonly,true);};check(extra.Create(101,parent)!=FALSE,"Create a long multiline field with real Windows line breaks");check(field&&contents(field->GetSafeHwnd())==wide(value),"Long multiline initial data preserves CRLF, Unicode, ampersands and braces");check(field->SendMessage(EM_GETLIMITTEXT)==1024*1024,"Multiline data loading retains its interactive typing policy");extra.DestroyWindow();}
}
class InitialTextApplication:public CWinApp {
 int result=1;
public:BOOL InitInstance()override{CWinApp::InitInstance();INITCOMMONCONTROLSEX common{sizeof(common),ICC_WIN95_CLASSES|ICC_DATE_CLASSES};InitCommonControlsEx(&common);AfxOleInit();int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);try{if(!args||argc!=2)throw std::runtime_error("Pass fresh output");output=fs::absolute(args[1]);if(fs::exists(output)){output.clear();throw std::runtime_error("Use fresh output");}fs::create_directories(output);CFrameWnd parent;check(parent.Create(nullptr,L"Owned form-text owner",WS_OVERLAPPEDWINDOW,CRect(0,0,40,40))!=FALSE,"Create an isolated parent for native controls");m_pMainWnd=&parent;run(&parent);m_pMainWnd=nullptr;result=0;}catch(const std::exception& e){failure=e.what();m_pMainWnd=nullptr;}if(args)LocalFree(args);if(!output.empty())atomicText(output/L"results.json",Json{{"passed",result==0},{"checks",checks},{"observations",observations},{"error",failure},{"scope","Owned generic Form edits in both themes and three simulated DPIs; exact initial text through 2 MiB, unchanged typing limits, notification IDs and short-path behavior. No real authentication, installed app, browser or IDM timing."}}.dump(2),false);return FALSE;}int ExitInstance()override{AfxOleTerm(FALSE);return result;}
};InitialTextApplication initialTextApplication;
}
