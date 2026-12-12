// Included inside MainWindow. Native tooltip creation is driven by real use,
// never by an appearance rebuild. These handles are borrowed, not destroyed here.
#define UDM_LAZY_TOOLBAR_TOOLTIP_AVAILABLE
 static constexpr const wchar_t* toolbarTooltipOwnerProperty=L"UDM.ToolbarTooltip.Owner";
 HWND toolbarTooltipWindow=nullptr;bool toolbarTooltipAppliedDark=false,toolbarTooltipTheming=false;
#ifdef UDM_TOOLBAR_COMPONENT_TEST
 size_t toolbarTooltipRequests=0,toolbarTooltipThemes=0;
#endif
 bool isToolbarTooltip(HWND window)const{
  if(!window||!::IsWindow(window)||GetWindowThreadProcessId(window,nullptr)!=GetCurrentThreadId())return false;
  wchar_t name[64]{};return GetClassNameW(window,name,64)&&!_wcsicmp(name,TOOLTIPS_CLASSW);
 }
 bool ownsToolbarTooltip(HWND window)const{return toolbar.GetSafeHwnd()&&isToolbarTooltip(window)&&GetPropW(window,toolbarTooltipOwnerProperty)==reinterpret_cast<HANDLE>(toolbar.GetSafeHwnd());}
 void styleToolbarTooltip(HWND window){
  if(toolbarTooltipTheming||!isToolbarTooltip(window))return;
  struct Restore{bool& flag;~Restore(){flag=false;}} restore{toolbarTooltipTheming};toolbarTooltipTheming=true;
  themeTooltip(window);
#ifdef UDM_TOOLBAR_COMPONENT_TEST
  ++toolbarTooltipThemes;
#endif
  toolbarTooltipWindow=nullptr;
  if(isToolbarTooltip(window)&&SetPropW(window,toolbarTooltipOwnerProperty,reinterpret_cast<HANDLE>(toolbar.GetSafeHwnd()))){toolbarTooltipWindow=window;toolbarTooltipAppliedDark=uiDark;}
 }
 void prepareToolbarTooltip(){
  if(toolbarTooltipTheming||!toolbar.GetSafeHwnd())return;
#ifdef UDM_TOOLBAR_COMPONENT_TEST
  ++toolbarTooltipRequests;
#endif
  // Query on each genuine request: TB_SETTOOLTIPS may replace a still-live old
  // window. A cached HWND alone cannot identify the current native tooltip.
  auto window=reinterpret_cast<HWND>(toolbar.SendMessage(TB_GETTOOLTIPS));
  if(!isToolbarTooltip(window)){toolbarTooltipWindow=nullptr;return;}
  if(window==toolbarTooltipWindow&&ownsToolbarTooltip(window)&&toolbarTooltipAppliedDark==uiDark)return;
  styleToolbarTooltip(window);
 }
 void refreshToolbarTooltipIfCreated(){
  if(toolbarTooltipTheming)return;
  // Window properties disappear at destruction, so an unrelated reused HWND
  // cannot inherit our ownership merely by having the same numeric handle.
  if(!ownsToolbarTooltip(toolbarTooltipWindow)){toolbarTooltipWindow=nullptr;return;}
  styleToolbarTooltip(toolbarTooltipWindow);
 }
