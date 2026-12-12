// Interactive, owned-catalog comparison surface. Uses the production MainWindow
// implementation and ordinary dialogs, without Application's pipe/COM servers.
#define UDM_TOOLBAR_COMPONENT_TEST
#include "App.cpp"
namespace udm {
class UiComparisonApplication:public CWinApp {
 std::unique_ptr<Manager> manager;
public:
 BOOL InitInstance()override{
  CWinApp::InitInstance();INITCOMMONCONTROLSEX controls{sizeof(controls),ICC_WIN95_CLASSES|ICC_DATE_CLASSES|ICC_PROGRESS_CLASS};InitCommonControlsEx(&controls);AfxOleInit();
  try{
   const auto root=appDir().parent_path()/L"catalog";if(!fs::exists(root/L"state.json"))throw std::runtime_error("Prepare the owned comparison catalog before opening this window.");
   manager=std::make_unique<Manager>(root);uiDark=yes(manager->state["Settings"],"DarkMode");
   auto frame=new MainWindow(*manager);m_pMainWnd=frame;frame->stopIntegration=[]{};frame->restartIntegration=[]{};
   frame->SetWindowTextW(L"UDM 10.9 — isolated interface comparison");frame->ShowWindow(SW_SHOW);frame->UpdateWindow();frame->PostMessage(INITIAL_REFRESH);return TRUE;
  }catch(const std::exception& e){AfxMessageBox(cs(e.what()),MB_OK|MB_ICONERROR);return FALSE;}
 }
 int ExitInstance()override{manager.reset();AfxOleTerm(FALSE);return CWinApp::ExitInstance();}
};
UiComparisonApplication application;
}
