// Included inside MainWindow. Publication never changes the displayed command cohort.
 ToolbarCatalogTask toolbarCatalogTask;ToolbarCatalogResult toolbarCatalog;bool toolbarCatalogClosePending=false,toolbarCatalogLoaded=false;
#ifdef UDM_TOOLBAR_COMPONENT_TEST
 std::function<void(const char*)> toolbarCatalogObserver;
#endif
 void requestToolbarCatalog(const Json& settings){
  if(toolbarCatalogTask.valid()||quitting||toolbarCatalogClosePending)return;const auto toolbarCatalogRequestedSkin=fs::path(wide(str(settings,"ToolbarSkin")));
try{
#ifdef UDM_TOOLBAR_COMPONENT_TEST
  toolbarCatalogTask.start({appDir()/L"Toolbar",manager.root/L"Toolbar"},toolbarCatalogRequestedSkin,toolbarSkinName,maintenanceSignal->notifier(),toolbarCatalogObserver);
#else
  toolbarCatalogTask.start({appDir()/L"Toolbar",manager.root/L"Toolbar"},toolbarCatalogRequestedSkin,toolbarSkinName,maintenanceSignal->notifier());
#endif
  }catch(const std::exception& error){toolbarCatalog.error=error.what();}catch(...){toolbarCatalog.error="Toolbar skins could not be read.";}
 }
 void pollToolbarCatalog(){
  if(toolbarCatalogTask.ready()){auto result=toolbarCatalogTask.take();
   if(!result.cancelled){if(result.error.empty()){toolbarCatalog=std::move(result);toolbarCatalogLoaded=true;}else toolbarCatalog.error=std::move(result.error);}
  }
  if(toolbarCatalogClosePending&&!toolbarCatalogTask.valid())PostMessage(WM_CLOSE);
 }
