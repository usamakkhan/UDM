// Included inside MainWindow. Translate explicit UI text, never model values.
 const wchar_t* localizedToolbarLabel(int index)const{return uiText("toolbar.caption."+std::to_string(index),toolbarLabel(index));}
 const wchar_t* localizedToolbarTip(int index)const{return uiText("toolbar.tip."+std::to_string(index),toolbarLabel(index));}
 void refreshNavigationLanguage(){
  if(!tree.GetSafeHwnd())return;const auto labels=localizedNavigationQueues(treeSnapshot);
  for(const auto& entry:treeKeys){const auto& key=entry.second;std::optional<std::string> caption;
   if(key=="all")caption=utf8(uiText("nav.all",L"All Downloads"));
   else if(key=="unfinished")caption=utf8(uiText("nav.unfinished",L"Unfinished"));
   else if(key=="finished")caption=utf8(uiText("nav.finished",L"Finished"));
   else if(key=="grabber")caption=utf8(uiText("nav.grabber",L"Grabber projects"));
   else if(key=="root:queues")caption=utf8(uiText("nav.queues",L"Queues"));
   else if(key.rfind("queue:",0)==0)caption=queueDisplayLabel(labels,key.substr(6));
   else for(const auto* prefix:{"category:","unfinished:","finished:"})if(key.rfind(prefix,0)==0){caption=localizedNavigationCategory(treeSnapshot,key.substr(strlen(prefix)));break;}
   if(caption&&!tree.SetItemText(entry.first,cs(*caption)))throw std::runtime_error("Cannot update navigation text.");
  }
 }
 void refreshShellLanguage(){
  // Repaint the already displayed immutable row generation; no Manager read,
  // layout rebuild or sort is needed for an acknowledged UI language change.
  if(table.GetSafeHwnd())for(size_t i=0;i<visible.size()&&i<rowSnapshots.size()&&i<rowText.size()&&i<rowQuota.size();++i)if(rowSnapshots[i]){
   const auto& data=rowSnapshots[i]->data;auto value=rowQuota[i]?localizedDownloadQuotaText():localizedDownloadStatusText(data,str(data,"Status"),downloadPermille(data));
   if(rowText[i][3]!=value){table.SetItemText((int)i,3,cs(value));rowText[i][3]=std::move(value);}
  }
  // Text-only native updates retain image lists, skin, button geometry/state,
  // column layout, navigation handles, expansion, scroll and selection.
  if(toolbar.GetSafeHwnd())for(int i=0;i<toolbar.GetButtonCount();++i){TBBUTTON button{};if(!toolbar.GetButton(i,&button)||button.fsStyle&BTNS_SEP)continue;const auto index=toolbarIndex(button.idCommand);if(index<0||index>=ToolbarCommandCount)continue;TBBUTTONINFOW info{sizeof(info)};info.dwMask=TBIF_TEXT;info.pszText=const_cast<wchar_t*>(localizedToolbarLabel(index));if(!toolbar.SendMessage(TB_SETBUTTONINFOW,button.idCommand,(LPARAM)&info))throw std::runtime_error("Cannot update toolbar text.");}
  if(table.GetSafeHwnd())for(int i=0;i<columnCount;++i){LVCOLUMNW column{};column.mask=LVCF_TEXT;column.pszText=const_cast<wchar_t*>(columnName(i));if(!table.SendMessage(LVM_SETCOLUMNW,i,(LPARAM)&column))throw std::runtime_error("Cannot update column text.");}
  for(const auto& value:std::vector<std::pair<CWnd*,const wchar_t*>>{{&categoryHeading,uiText("shell.categories",L"Categories")},{&categoryClose,uiText("shell.close-categories",L"Close categories")},{&searchLabel,uiText("shell.find-label",L"Find:")},{&searchFind,uiText("shell.find",L"Find")},{&searchSettings,uiText("shell.settings",L"Settings...")},{&searchClose,uiText("shell.close-search",L"Close search")}})if(value.first->GetSafeHwnd())value.first->SetWindowText(value.second);
  if(search.GetSafeHwnd())search.SendMessage(EM_SETCUEBANNER,TRUE,(LPARAM)uiText("shell.search-cue",L"Find using the fields and options selected in Find file"));refreshNavigationLanguage();
 }
