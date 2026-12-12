// Included inside MainWindow. Cache-first menus and a window-free model reader.
 struct TrayMenuState {
  CMenu menu;HMENU start=nullptr,stop=nullptr;std::vector<std::string> names;
  std::shared_ptr<const TrayMenuView> cached,fresh;QueueLabels labels;
  uint64_t generation=0;bool started=false,loaded=false,dropBasket=false;
 };
 std::shared_ptr<const TrayMenuView> trayCachedView;uint64_t trayTreeEpoch=0,trayCacheEpoch=0,trayTaskEpoch=0;UiLocale trayCacheLocale=UiLocale::English,trayTaskLocale=UiLocale::English;
 TrayMenuTask trayMenuTask;TrayMenuState* activeTray=nullptr;uint64_t trayGeneration=0,trayTaskGeneration=0;bool trayClosePending=false;
 std::shared_ptr<bool> trayLifetime=std::make_shared<bool>(true);
#ifdef UDM_TOOLBAR_COMPONENT_TEST
 std::function<void(const char*)> trayReadObserver;
#endif
 static const std::vector<UINT>& trayRootCommands(){static const std::vector<UINT> ids={CMD_ADD,CMD_RESUME,CMD_STOPALL,CMD_STOP_CLOSE_ALL,CMD_SCHEDULER,CMD_LIMIT,CMD_OPTIONS,CMD_BASKET,CMD_EXIT};return ids;}
 void updateTrayAdvice(TrayMenuState& state){
  for(const auto child:{state.start,state.stop})if(child&&state.loaded)for(size_t i=0;i<state.names.size()&&i<1000;++i){bool enabled=false;if(state.loaded&&state.fresh){const auto found=state.fresh->advice.find(state.names[i]);enabled=found!=state.fresh->advice.end()&&(child==state.start?found->second.canStart:found->second.canStop);}::EnableMenuItem(child,(child==state.start?32000:33000)+(UINT)i,MF_BYCOMMAND|(enabled?MF_ENABLED:MF_GRAYED));}
  for(const auto child:{state.start,state.stop})if(child&&state.names.size()>1000)::EnableMenuItem(child,child==state.start?CMD_STARTQUEUEMENU:CMD_STOPQUEUEMENU,MF_BYCOMMAND|(state.loaded?MF_ENABLED:MF_GRAYED));
  state.menu.CheckMenuItem(CMD_BASKET,MF_BYCOMMAND|(state.dropBasket?MF_CHECKED:MF_UNCHECKED));
  for(const auto id:trayRootCommands()){const bool enabled=id==CMD_EXIT||(state.loaded&&(id==CMD_BASKET||advisoryCommandEnabled(id).value_or(false)));state.menu.EnableMenuItem(id,MF_BYCOMMAND|(enabled?MF_ENABLED:MF_GRAYED));}
 }
 void buildTrayMenu(TrayMenuState& state){
  state.generation=++trayGeneration;if(trayCachedView&&trayCacheEpoch==trayTreeEpoch&&trayCacheLocale==activeUiLocale()){state.cached=trayCachedView;for(size_t i=0;i<state.cached->queues.size()&&i<1001;++i)state.names.push_back(state.cached->queues[i].name);}else{state.names.assign(treeSnapshot.queueNames.begin(),treeSnapshot.queueNames.begin()+std::min<size_t>(1001,treeSnapshot.queueNames.size()));for(size_t i=0;i<state.names.size()&&i<1000;++i){const auto found=treeItems.find("queue:"+state.names[i]);state.labels[state.names[i]]=found==treeItems.end()?queueDisplayLabel(treeSnapshot.queueLabels,state.names[i]):utf8(std::wstring(tree.GetItemText(found->second)));}}state.dropBasket=yes(renderedAppearance,"DropBasket");state.menu.CreatePopupMenu();
  auto add=[&](UINT id,const wchar_t* caption){state.menu.AppendMenuW(MF_STRING,id,uiLiteral("tray.",caption));};
  add(CMD_ADD,L"Add URL");add(CMD_RESUME,L"Resume selected");add(CMD_STOPALL,L"Pause all downloads");add(CMD_STOP_CLOSE_ALL,L"Stop all downloads");
  std::vector<QueueCommandState> cached;for(const auto& name:state.names)cached.push_back({name,false,false});CMenu start,stop;start.CreatePopupMenu();stop.CreatePopupMenu();const auto& labels=state.cached?state.cached->labels:state.labels;fillQueueCommands(start,true,cached,labels);fillQueueCommands(stop,false,cached,labels);
  if(state.names.empty()){start.AppendMenuW(MF_STRING|MF_GRAYED,0,uiText("tray.empty",L"No queues"));stop.AppendMenuW(MF_STRING|MF_GRAYED,0,uiText("tray.empty",L"No queues"));}
  state.start=start.Detach();state.stop=stop.Detach();state.menu.AppendMenuW(MF_POPUP,(UINT_PTR)state.start,uiLiteral("tray.",L"Start queue"));state.menu.AppendMenuW(MF_POPUP,(UINT_PTR)state.stop,uiLiteral("tray.",L"Stop queue"));
  add(CMD_SCHEDULER,L"Scheduler");add(CMD_LIMIT,L"Speed limiter...");add(CMD_OPTIONS,L"Options");add(CMD_BASKET,L"Drop basket");state.menu.AppendMenuW(MF_SEPARATOR);add(CMD_EXIT,L"Exit UDM");updateTrayAdvice(state);
 }
 void pollTrayMenu(){
  if(trayMenuTask.ready()){auto result=trayMenuTask.take();std::shared_ptr<const TrayMenuView> captured;if(result.error.empty()&&!result.cancelled){captured=std::make_shared<const TrayMenuView>(std::move(result.view));if(trayTaskEpoch==trayTreeEpoch&&trayTaskLocale==activeUiLocale()){trayCachedView=captured;trayCacheEpoch=trayTaskEpoch;trayCacheLocale=trayTaskLocale;}}if(activeTray&&activeTray->generation==trayTaskGeneration){if(!result.error.empty()){showStatus(result.error);}else if(captured){activeTray->loaded=true;activeTray->dropBasket=captured->dropBasket;activeTray->fresh=captured;updateTrayAdvice(*activeTray);}}}
  if(activeTray&&!activeTray->started&&!trayMenuTask.valid()){
   trayTaskGeneration=activeTray->generation;trayTaskEpoch=trayTreeEpoch;trayTaskLocale=activeUiLocale();
#ifdef UDM_TOOLBAR_COMPONENT_TEST
   trayMenuTask.start(manager,trayTaskLocale,maintenanceSignal->notifier(),trayReadObserver);
#else
   trayMenuTask.start(manager,trayTaskLocale,maintenanceSignal->notifier());
#endif
   activeTray->started=true;
  }
 }
 bool updateTrayQueuePopup(CMenu* popup){if(!activeTray||!popup||(popup->GetSafeHmenu()!=activeTray->start&&popup->GetSafeHmenu()!=activeTray->stop))return false;pollTrayMenu();return true;}
 void presentTrayMenu(CPoint point,std::function<UINT(HMENU,CPoint)> tracker={}){
  if(activeTray||quitting||!IsWindowEnabled()||closePolicyTask.valid()||exitLayoutTask.valid()||appearanceCommandTask.valid()||globalLimitCommandTask.valid()||optionsUiActive||optionsRefreshPending)return;
  TrayMenuState state;const auto lifetime=trayLifetime;buildTrayMenu(state);activeTray=&state;trayMenuTask.cancelRead();UINT chosen=0;
  try{pollTrayMenu();if(tracker)chosen=tracker(state.menu.GetSafeHmenu(),point);else{SetForegroundWindow();chosen=state.menu.TrackPopupMenu(TPM_RETURNCMD|TPM_NONOTIFY|TPM_RIGHTBUTTON,point.x,point.y,this);}}
  catch(...){if(!*lifetime)return;{activeTray=nullptr;trayMenuTask.cancelRead();menuTheme.releasePopup(state.start);menuTheme.releasePopup(state.stop);menuTheme.releasePopup(state.menu.GetSafeHmenu());try{maintenanceSignal->notifier()();}catch(...){}}throw;}
  if(!*lifetime)return;activeTray=nullptr;trayMenuTask.cancelRead();menuTheme.releasePopup(state.start);menuTheme.releasePopup(state.stop);menuTheme.releasePopup(state.menu.GetSafeHmenu());try{maintenanceSignal->notifier()();}catch(...){}
  if(trayClosePending){trayClosePending=false;OnClose();return;}if(chosen)command(chosen);
 }
