// Included inside udm after RangeMap. Values use binary units, matching the main list.
inline std::string progressPercent(const Json& record){
 if(str(record,"Status")=="Complete")return "100.00";
 if(yes(record,"LiveRecording"))return {};
 auto total=num(record,"StreamDurationMs"),done=num(record,"StreamCompletedMs");bool media=total>0;
 if(!media){total=adaptiveSourceBytes(record);done=num(record,"Received");media=total>0;}
 if(!media){total=num(record,"AdaptiveTotalSegments");done=num(record,"AdaptiveCompletedSegments");media=total>0;}
 if(!media){total=num(record,"Size",-1);done=num(record,"Received");}
 if(total<=0)return {};
 auto percent=std::clamp(100.0*static_cast<double>(done)/static_cast<double>(total),0.0,media?99.99:100.0);
 std::ostringstream out;out<<std::fixed<<std::setprecision(2)<<percent;return out.str();
}
inline bool liveSavePending(const Json& record){return progressLiveSavePending(record);}
inline bool canStopAndSaveLive(const Json& record){
 return yes(record,"LiveRecording")&&str(record,"Status")!="Complete"&&yes(record,"LiveSaveReady")&&!liveSavePending(record);
}
inline bool progressPrimaryEnabled(const Json& record,bool active){
 const auto state=str(record,"Status");const bool live=yes(record,"LiveRecording")&&state!="Complete";
 return state!="Pausing"&&str(record,"DuplicateOf").empty()&&(!live||canStopAndSaveLive(record)||!active);
}
inline bool progressDismissStops(const std::string& state,bool active){
 return state=="Queued"||(active&&state!="Complete"&&state!="Paused"&&state!="Pausing"&&state!="Failed");
}
enum class ProgressAction { Wait, StopScanWait, Open, Pause, SaveLive, Refresh, Resume };
inline std::optional<ProgressAction> progressCompletedAction(const Json& record,bool active){
 if(str(record,"Status")!="Complete")return std::nullopt;
 const auto scan=record.find("ScanResult");
 const auto state=scan==record.end()?std::string{}:str(*scan,"Status");
 if(active&&state=="Running")return ProgressAction::StopScanWait;
 return completedFileOpenReady(record,active)?ProgressAction::Open:ProgressAction::Wait;
}
inline ProgressAction progressPrimaryAction(const Json& record,bool active){
 if(auto completed=progressCompletedAction(record,active))return *completed;
 if(str(record,"Status")=="Queued")return ProgressAction::Pause;
 if(canStopAndSaveLive(record))return ProgressAction::SaveLive;
 if(active)return ProgressAction::Pause;
 return yes(record,"SabrSessionRefreshRequired")?ProgressAction::Refresh:ProgressAction::Resume;
}
#include "ProgressMenuUi.hpp"
struct ProgressCompletionEdit {
 enum Kind {Visibility,Power} kind=Visibility;
 bool showDialog=false,force=false;
 std::vector<std::string> powerSteps;
};
struct ProgressCompletionState {Json data=Json::object();bool globallySuppressed=false;};
inline Json progressCompletionData(const Json& record){
 Json data=Json::object();for(const auto* field:{"Status","QueueOrigin","SuppressCompletionDialog","CompletionActions","CompletionAction","CompletionForce","CloseProgressOnCompletion","OpenFolderOnCompletion","CompletionActionDelay","CompletionWaitForOthers"})if(record.contains(field))data[field]=record[field];return data;
}
inline ProgressCompletionState progressCompletionState(const Manager& manager,const Job& job){
 ProgressCompletionState state;state.data=progressCompletionData(job.data);
 state.globallySuppressed=yes(manager.state["Settings"],"SuppressCompletionDialog");return state;
}
#include "ProgressCompletionOptionsUi.hpp"
struct ProgressCommandRequest {
 bool dismiss=false;
 std::optional<ProgressAction> displayedAction;
 std::optional<std::pair<i64,bool>> limitChange;
 uint64_t limitGeneration=0;
 std::optional<ProgressCompletionEdit> completionEdit;
 std::optional<ProgressMenuAction> menuAction;
 std::optional<int> hidePage;
};
inline std::pair<i64,bool> progressLimitState(const Job& job){return {job.sessionLimit.value_or(num(job.data,"LimitKbps")),!job.sessionLimit.has_value()&&num(job.data,"LimitKbps")>0};}
struct ProgressCommandResult {
 enum Followup {Updated,Close,Open,Refresh,Login,CopyAddress,Folder,OpenWith} followup=Updated;
 fs::path target;
 std::string clipboard;
 RequestedAuthenticationViewPtr login;
 std::optional<std::pair<i64,bool>> limit;
 std::optional<ProgressCompletionState> completion;
 std::optional<int> hiddenPage;
};
inline ProgressCommandResult applyProgressCommand(Manager& manager,const JobPtr& job,const ProgressCommandRequest& request){
 std::unique_lock<ModelMutex> lock(manager.mutex);ProgressCommandResult result;
 if(request.hidePage){
  const auto page=*request.hidePage;if(page<1||page>3)throw std::invalid_argument("Choose an optional progress tab.");
  auto prefs=manager.state["Settings"];prefs[page==1?"ProgressSpeedTab":page==2?"ProgressCompletionTab":"ProgressInformationTab"]=false;
  manager.setSettings(prefs);result.hiddenPage=page;return result;
 }
 if(request.completionEdit){
  if(std::find(manager.jobs.begin(),manager.jobs.end(),job)==manager.jobs.end())throw std::runtime_error("Unknown download.");
  const auto& edit=*request.completionEdit;const bool global=yes(manager.state["Settings"],"SuppressCompletionDialog");const auto& current=job->data;
  if(edit.kind==ProgressCompletionEdit::Visibility){
   if(str(current,"Status")!="Complete"&&!global&&!yes(current,"QueueOrigin")){
    const bool suppress=!edit.showDialog;
    if(suppress!=yes(current,"SuppressCompletionDialog")){
     const auto before=current;
     job->data["SuppressCompletionDialog"]=suppress;
     try{auto steps=suppress?std::vector<std::string>{}:completionSteps(before);
      if(!suppress&&std::any_of(steps.begin(),steps.end(),completionUsesPowerOptions)){
       steps.erase(std::remove_if(steps.begin(),steps.end(),completionUsesPowerOptions),steps.end());
       job->data["CompletionActions"]=steps;job->data["CompletionAction"]=steps.empty()?"None":steps.front();job->data["CompletionForce"]=false;
       if(steps.empty())job->data["CompletionActionArmed"]=false;
      }
      manager.save();
     }catch(...){job->data=before;throw;}
    }
   }
  }else if(str(current,"Status")!="Complete"&&!showDownloadCompletionDialog(current,global)){
   auto existing=completionSteps(current);std::vector<std::string> steps;
   if(std::find(existing.begin(),existing.end(),"Open downloaded file")!=existing.end())steps.push_back("Open downloaded file");
   steps.insert(steps.end(),edit.powerSteps.begin(),edit.powerSteps.end());
   manager.setCompletionPlan(job,steps,edit.force&&completionCanForce(steps),static_cast<int>(num(current,"CompletionActionDelay",30)),yes(current,"CompletionWaitForOthers",true));
  }
  result.completion=progressCompletionState(manager,*job);return result;
 }
 if(request.limitChange){
  setProgressLimit(manager,job,request.limitChange->first,request.limitChange->second);
  result.limit=progressLimitState(*job);return result;
 }
 if(std::find(manager.jobs.begin(),manager.jobs.end(),job)==manager.jobs.end()){
  if(request.dismiss)result.followup=ProgressCommandResult::Close;
  return result;
 }
 const bool active=manager.isActive(job);
 if(request.menuAction){
  const auto action=*request.menuAction;
  if(action==ProgressMenuAction::CopyAddress){result.clipboard=downloadAddress(downloadAddressInputs(*job));result.followup=ProgressCommandResult::CopyAddress;}
  else if(action==ProgressMenuAction::OpenFolder){result.target=job->target().parent_path();result.followup=ProgressCommandResult::Folder;}
  else if(action==ProgressMenuAction::OpenWith){if(!manager.isRelocating(job)&&progressCompletedAction(job->data,active)==ProgressAction::Open){result.target=job->target();result.followup=ProgressCommandResult::OpenWith;}}
  else{
   const auto& record=job->data;const bool saving=liveSavePending(record);
   const bool enabled=saving?(!active&&str(record,"Status")!="Queued"):str(record,"Status")!="Pausing";
   if(yes(record,"LiveRecording")&&str(record,"Status")!="Complete"&&enabled){
    if(action==ProgressMenuAction::PauseRecording&&active)manager.pause(job);
    else if(action==ProgressMenuAction::ResumeRecording&&!active){
     lock.unlock();manager.resumeIf(job,[&]{if(std::find(manager.jobs.begin(),manager.jobs.end(),job)==manager.jobs.end())return false;const auto& current=job->data;const bool busy=manager.isActive(job);return !busy&&yes(current,"LiveRecording")&&str(current,"Status")!="Complete"&&(liveSavePending(current)?str(current,"Status")!="Queued":str(current,"Status")!="Pausing");});lock.lock();
     if(std::find(manager.jobs.begin(),manager.jobs.end(),job)!=manager.jobs.end())result.limit=progressLimitState(*job);
    }
   }
  }
  return result;
 }
 if(request.dismiss){
  if(!manager.isRelocating(job)&&progressDismissStops(str(job->data,"Status"),active))manager.pause(job);
  result.followup=ProgressCommandResult::Close;return result;
 }
 const auto action=progressPrimaryAction(job->data,active);
 if(action!=request.displayedAction||manager.isRelocating(job)||!progressPrimaryEnabled(job->data,active))return result;
 if(action==ProgressAction::Pause||action==ProgressAction::StopScanWait)manager.pause(job);
 else if(action==ProgressAction::SaveLive){lock.unlock();requestLiveHlsFinish(manager,job,[&]{return std::find(manager.jobs.begin(),manager.jobs.end(),job)!=manager.jobs.end()&&!manager.isRelocating(job)&&progressPrimaryAction(job->data,manager.isActive(job))==request.displayedAction&&progressPrimaryEnabled(job->data,manager.isActive(job));});lock.lock();}
 else if(action==ProgressAction::Open){result.followup=ProgressCommandResult::Open;result.target=job->target();}
 else if(action==ProgressAction::Refresh)result.followup=ProgressCommandResult::Refresh;
 else if(action==ProgressAction::Resume){
  lock.unlock();manager.resumeIf(job,[&]{
   if(std::find(manager.jobs.begin(),manager.jobs.end(),job)==manager.jobs.end())return false;
   const bool currentActive=manager.isActive(job);
   if(manager.isRelocating(job)||progressPrimaryAction(job->data,currentActive)!=request.displayedAction||!progressPrimaryEnabled(job->data,currentActive))return false;
   if(!currentActive&&yes(job->data,"QueueOrigin")&&!yes(manager.state["Settings"],"SuppressAuthenticationDialog")&&authenticationDialogReady(job->data)){result.followup=ProgressCommandResult::Login;return false;}
   return true;
  });lock.lock();
  if(std::find(manager.jobs.begin(),manager.jobs.end(),job)!=manager.jobs.end())result.limit=progressLimitState(*job);
  if(result.followup==ProgressCommandResult::Login){lock.unlock();result.login=prepareRequestedAuthentication(manager,job);if(!result.login)result.followup=ProgressCommandResult::Updated;}
 }

 return result;
}
#include "ProgressGraphUi.hpp"
class Progress:public Form {
 DECLARE_MESSAGE_MAP()
 struct CaptionBinding {CWnd* control;std::string id;std::wstring english;};std::vector<CaptionBinding> captionBindings;
 CComboBox* completionPowerChoice=nullptr;UiLocale captionLocale=UiLocale::English;bool captionsReady=false;std::string primaryCaptionCommand="Pause",dismissCaptionCommand="Cancel";
 CWnd* bindProgressCaption(CWnd* control,std::string id,const char* english){captionBindings.push_back({control,std::move(id),wide(english)});return control;}
 std::string selectedPowerValue(CComboBox* control){return progressPowerCommand(control->GetCurSel());}
 void refreshProgressCaptions(){
  const auto locale=activeUiLocale();if(captionsReady&&captionLocale==locale)return;
  if(completionPowerChoice&&completionPowerChoice->GetDroppedState())return;
  for(const auto& binding:captionBindings)if(binding.control->GetSafeHwnd()){const auto localizedCaption=uiText(binding.id,binding.english.c_str(),locale);if(auto glyph=dynamic_cast<GlyphCheckBox*>(binding.control))glyph->setAccessibleCaption(localizedCaption);else binding.control->SetWindowText(localizedCaption);}
  const wchar_t* names[]={L"Download status",L"Speed Limiter",L"Options on completion",L"Information"};
  if(tabs)for(size_t i=0;i<tabPages.size();++i){TCITEMW item{};item.mask=TCIF_TEXT;item.pszText=const_cast<wchar_t*>(uiText("progress.caption.tab."+std::to_string(tabPages[i]),names[tabPages[i]],locale));tabs->SetItem((int)i,&item);}
  if(workers)for(int i=0;i<3;++i){const wchar_t* names[]={L"N.",L"Downloaded",L"Info"};LVCOLUMNW column{};column.mask=LVCF_TEXT;column.pszText=const_cast<wchar_t*>(uiText("progress.caption.worker."+std::to_string(i),names[i],locale));workers->SetColumn(i,&column);}
  if(limitHint&&(text(limitHint)=="KBytes/sec"||text(limitHint)=="KBytes/seg"))limitHint->SetWindowText(uiText("progress.caption.kbytes",L"KBytes/sec",locale));
  if(completionPowerChoice){const auto selected=completionPowerChoice->GetCurSel();std::array<DWORD_PTR,4> data{};for(int i=0;i<4;++i)data[i]=completionPowerChoice->GetItemData(i);completionPowerChoice->ResetContent();for(int i=0;i<4;++i){auto row=completionPowerChoice->AddString(cs(progressPowerCaption(i,locale)));completionPowerChoice->SetItemData(row,data[i]);}completionPowerChoice->SetCurSel(selected);}
  if(detailsButton)detailsButton->SetWindowText(expanded?uiText("progress.caption.details.hide",L"<< Hide details",locale):uiText("progress.caption.details.show",L"Show details >>",locale));
  if(graphToggle)graphToggle->SetWindowText(showRateGraph?uiText("progress.caption.graph.connections",L"Show connections",locale):uiText("progress.caption.graph.show",L"Show speed graph",locale));
  if(pauseButton)updateText(pauseButton,progressPrimaryCaption(primaryCaptionCommand,locale));if(cancelButton)updateText(cancelButton,progressPrimaryCaption(dismissCaptionCommand,locale));
  captionLocale=locale;captionsReady=true;
 }
 Manager& manager;JobPtr job;
 ProgressCloseTask completionCloseTask;
 FileInfoDecisionTask commandTask;
 ShellFolderTask folderTask;std::optional<ShellFolderResult> folderResult;
 ListedFileTask fileTask;std::optional<ListedFileResult> fileResult;
 std::shared_ptr<fs::path> fileRetryTarget=std::make_shared<fs::path>();
 bool fileOpenWith=false,fileDeferred=false;
 bool handoffDispatching=false,handoffDismissPending=false;
 bool handoffBusy()const{return folderTask.valid()||folderResult.has_value()||fileTask.valid()||fileResult.has_value()||handoffDispatching;}
#ifdef UDM_TOOLBAR_COMPONENT_TEST
 ShellFolderTask::Launcher folderLauncher;
 std::function<void(const ShellFolderResult&)> folderErrorPresenter;
 friend struct ProgressFolderTestAccess;
 ListedFileTask::Probe fileProbe;ListedFileTask::Launcher fileLauncher;
 std::function<void(const ListedFileResult&)> fileErrorPresenter;
 std::function<void(const fs::path&)> fileChooser;
 friend struct ProgressFileTestAccess;
 friend struct ProgressCloseTestAccess;
#endif
 std::shared_ptr<ProgressCommandResult> commandResult;
 RequestedAuthenticationViewPtr pendingLogin;
 bool handlingCommand=false,contextMenuOpen=false;
 bool commandChangesLimit=false,commandControlsFrozen=false;
 uint64_t limitGeneration=0,activeLimitGeneration=0;
 std::pair<i64,bool> appliedLimit{0,false};
 std::optional<std::pair<std::pair<i64,bool>,uint64_t>> queuedLimit;
 std::optional<ProgressCompletionEdit> queuedCompletion;
 ProgressCompletionState displayedCompletion;
 ProgressMenuCache menuCache;ProgressMenuState displayedMenu;Json displayedProgressPreferences;
 friend struct ProgressMenuTestAccess;
 std::vector<std::pair<HWND,BOOL>> commandEnablement;
 static constexpr UINT ProgressTrayMessage=WM_APP+144;
#ifdef UDM_TOOLBAR_COMPONENT_TEST
 friend class ProgressTrayRecoveryApplication;
#endif
 NOTIFYICONDATAW trayIcon{};bool trayVisible=false;
 void refreshTrayCaption(){
  if(!trayVisible)return;
  CString caption;GetWindowText(caption);NOTIFYICONDATAW changed=trayIcon;
  wcsncpy_s(changed.szTip,(LPCWSTR)caption,_TRUNCATE);
  if(wcscmp(changed.szTip,trayIcon.szTip)==0)return;
  changed.uFlags=NIF_TIP;
  if(Shell_NotifyIconW(NIM_MODIFY,&changed))wcsncpy_s(trayIcon.szTip,changed.szTip,_TRUNCATE);
 }
 void removeTray(){if(trayVisible){Shell_NotifyIconW(NIM_DELETE,&trayIcon);trayVisible=false;}}
 afx_msg LRESULT OnProgressTray(WPARAM,LPARAM event){if(event==WM_LBUTTONUP||event==WM_LBUTTONDBLCLK||event==NIN_SELECT||event==NIN_KEYSELECT)showNormally();return 0;}
 afx_msg void OnDestroy(){completionCloseTask.finish();fileTask.finish();fileResult.reset();folderTask.finish();folderResult.reset();commandTask.release();commandResult.reset();pendingLogin.reset();queuedLimit.reset();queuedCompletion.reset();removeTray();Form::OnDestroy();}
 LRESULT WindowProc(UINT message,WPARAM w,LPARAM l)override{
  if(message==WM_CLOSE){OnCancel();return 0;}
  static const UINT recreated=RegisterWindowMessageW(L"TaskbarCreated");
  if(recreated&&message==recreated&&trayVisible){trayVisible=false;if(!showInTray())showNormally();}
  return Form::WindowProc(message,w,l);
 }
 CWnd *addressField=nullptr,*saveTo=nullptr,*status=nullptr,*size=nullptr,*received=nullptr,*rate=nullptr,*remaining=nullptr,*resume=nullptr,*limit=nullptr,*remember=nullptr,*limitEnabled=nullptr,*information=nullptr,*pauseButton=nullptr,*detailsButton=nullptr,*cancelButton=nullptr,*pieces=nullptr,*limitRate=nullptr,*limitHint=nullptr,*limitCaption=nullptr;
 Json displayedAddressInputs=Json::object();
 static void updateText(CWnd* field,const std::string& value){
  if(text(field)!=value)field->SetWindowText(cs(value));
 }
 Json addressInputs()const{return downloadAddressInputs(*job);}
 void syncAddress(Json inputs){
  if(inputs==displayedAddressInputs)return;
  const auto value=downloadAddress(inputs);
  updateText(addressField,value);
  displayedAddressInputs=std::move(inputs);
 }
 bool expanded=true,showRateGraph=false,closeRequested=false,syncingLimit=false;
 std::optional<std::chrono::steady_clock::time_point> closeAfter;
 std::function<void(const Json&,bool)> syncCompletionControls;
 std::optional<ProgressAction> displayedPrimaryAction;
 bool displayedDismissStops=false;
 CProgressCtrl* bar=nullptr;RangeMap* rangeMap=nullptr;ProgressRateGraph* rateGraph=nullptr;CWnd* graphToggle=nullptr;
 ThemeList* workers=nullptr;ThemeTabs* tabs=nullptr;std::vector<CWnd*> pages[4];std::vector<int> tabPages;
 void update(){
  if(completionCloseTask.valid()){
   if(!completionCloseTask.ready())return;
   try{auto result=completionCloseTask.take();if(!result.cancelled)closeAfter=result.closeAfter;}
   catch(...){/* An optional rate-display deadline cannot block completion. */}
  }
  if(handoffBusy()||manager.fileInfoDecisionPending||queuedLimit||queuedCompletion||commandTask.valid()||pendingLogin||handlingCommand)return;
  refreshProgressCaptions();
  const auto now=std::chrono::steady_clock::now();
  const bool showConnections=expanded&&!showRateGraph;
  if(closeRequested&&!contextMenuOpen&&IsWindowEnabled()&&(!closeAfter||now>=*closeAfter||!IsWindowVisible()||IsIconic())){
   DestroyWindow();return;
  }
  struct TrackProgress {i64 size;bool complete;Json segments;size_t firstRow,endRow;};
  Json j=Json::object(),address,quota,progressPrefs;std::vector<Worker> rows;std::vector<TrackProgress> tracks;
  std::vector<RangeMap::Span> adaptiveCoverage;
  i64 adaptiveMapSize=0;
  std::optional<ResponseSaveProgress> responseSave;SavedDataCheckProgress savedDataCheck;
  double speed;bool active,suppressCompletion,relocating,openingPrefetch=false,addressChanged=false;ProgressRequestState requestState;
  {
   // A refresh may be skipped; waiting here would stall painting and input for
   // every progress window while another thread publishes a catalog change.
   std::unique_lock lock(manager.mutex,std::try_to_lock);
   if(!lock)return;
   auto view=progressRecordView(job->data,showConnections);j=std::move(view.data);requestState=view.request;
   if(!downloadAddressInputsUnchanged(*job,displayedAddressInputs)){address=downloadAddressInputs(*job);addressChanged=true;}
   responseSave=job->responseSaveProgress;savedDataCheck=job->savedDataCheck;
   suppressCompletion=yes(manager.state["Settings"],"SuppressCompletionDialog");progressPrefs=progressPreferenceValues(manager.state["Settings"]);
   active=manager.isActive(job);relocating=manager.isRelocating(job);speed=job->speed;
   quota=manager.quotaStatus(job);
   displayedMenu=menuCache.capture(manager,job);
   openingPrefetch=progressOpeningPrefetch(*job,now);
   if(openingPrefetch&&!job->prefetchPeakDisplayUntil&&IsWindowVisible()&&!IsIconic()&&
      rate->IsWindowVisible()&&!responseSave&&savedDataCheck.total<=0)
    job->prefetchPeakDisplayUntil=now+std::chrono::seconds(2);
   const bool directTracks=(job->video||job->audio)&&num(j,"SabrConnections")==0;
   const auto addTrack=[&](const JobPtr& track,const char* name){
    if(!track)return;
    const auto& data=track->data;
    j[name]={{"Url",str(data,"Url")},{"RangeSupported",data.value("RangeSupported",Json())}};
    if(!directTracks||!showConnections)return;
    const auto firstRow=rows.size();
    rows.insert(rows.end(),track->workers.begin(),track->workers.end());
    tracks.push_back({num(data,"Size",-1),str(data,"Status")=="Complete",data.value("Segments",Json::array()),firstRow,rows.size()});
   };
   addTrack(job->video,"Video");addTrack(job->audio,"Audio");
   if(showConnections&&!directTracks)rows=job->workers;
   if(showConnections&&!job->adaptiveRanges.empty()&&str(j,"Status")!="Complete"){
    adaptiveMapSize=adaptiveSourceBytes(j);
    if(adaptiveMapSize>0)for(const auto& range:job->adaptiveRanges){
     const auto done=std::clamp<i64>(range.received,0,range.length);
     if(done<=0)continue;
     if(!adaptiveCoverage.empty()&&adaptiveCoverage.back().second==range.start)
      adaptiveCoverage.back().second+=done;
     else adaptiveCoverage.emplace_back(range.start,range.start+done);
    }
   }
  }
  const bool savedFormResponse=requestState.saved;
  projectHttpOutput(j);
  syncCompletionControls(j,suppressCompletion);displayedProgressPreferences=std::move(progressPrefs);
  if(addressChanged)syncAddress(std::move(address));
  const auto destination=utf8((fs::path(wide(str(j,"Folder")))/wide(str(j,"FileName"))).wstring());
  updateText(saveTo,progressStatusFormat("progress.format.save-to",L"Save To: {path}",{{L"path",wide(destination)}}));
  auto total=num(j,"Size",-1),done=num(j,"Received");int progress=downloadPermille(j);auto state=str(j,"Status");bool scanning=str(j.value("ScanResult",Json::object()),"Status")=="Running";
  const bool live=yes(j,"LiveRecording")&&state!="Complete",saving=liveSavePending(j);
  const bool capturedSave=capturedResponseSavePending(j);
  std::string captureStatus;
  if(capturedSave){
   total=responseSave?responseSave->total:done;
   progress=-1;
   if(state=="Pausing")captureStatus=progressStatusText("progress.status.pausing-save","Pausing save");
   else if(active&&responseSave){
    switch(responseSave->phase){
     case ResponseSaveProgress::Phase::VerifyingResponse:captureStatus=progressStatusText("progress.status.verify-response","Verifying received response");break;
     case ResponseSaveProgress::Phase::Copying:
      captureStatus=progressStatusText("progress.status.copying","Copying to destination");
      if(total>0){
       progress=static_cast<int>(std::clamp(1000.0*static_cast<double>(responseSave->copied)/static_cast<double>(total),0.0,1000.0));
       captureStatus=progressStatusFormat("progress.format.copying",L"Copying to destination ({percent}%)",{{L"percent",std::to_wstring(progress/10)}});
      }
      break;
     case ResponseSaveProgress::Phase::VerifyingCopy:captureStatus=progressStatusText("progress.status.verify-copy","Verifying saved copy");progress=1000;break;
     case ResponseSaveProgress::Phase::Publishing:captureStatus=progressStatusText("progress.status.saving","Saving file");progress=1000;break;
    }
   }else if(active)captureStatus=progressStatusText("progress.status.preparing","Preparing to save");
   else if(state=="Failed")captureStatus=progressStatusText("progress.status.save-failed","Save failed");
   else captureStatus=yes(j,"ResponseSaveDeferred")?progressStatusText("progress.status.save-paused","Save paused"):progressStatusText("progress.status.save-ready","Ready to save");
  }
  const auto resumeCapability=progressResumeCapability(j,&requestState);
  // A saved checkpoint can be offered for resume before the server has proved range support.
  const bool resumablePartial=!live&&(state=="Paused"||state=="Failed")&&
   (done>0||num(j,"StreamCompletedMs")>0||num(j,"AdaptiveCompletedSegments")>0)&&
   (resumeCapability=="Unknown"||resumeCapability=="Yes"||resumeCapability=="Yes (saved segments)"||resumeCapability=="Yes (saved ranges)");
  const auto primaryAction=progressPrimaryAction(j,active);
  const char* action="Start";
  switch(primaryAction){
   case ProgressAction::Wait:
   case ProgressAction::Open: action="Open";break;
   case ProgressAction::StopScanWait: action="Stop wait";break;
   case ProgressAction::Pause:
    action=state=="Queued"||capturedSave||!live?"Pause":saving?"Saving...":"Recording...";
    break;
   case ProgressAction::SaveLive: action=active?"Stop and save":"Save recording";break;
   case ProgressAction::Refresh: action="Refresh...";break;
   case ProgressAction::Resume:
    if(capturedSave||(live&&saving))action="Retry save";
    else if(savedFormResponse)action="Resume";
    else if(progressNeedsFormRestart(j,&requestState))action="Restart";
    else if(yes(j,"MediaTracksReady")||savedMediaOutputSize(j)>=0)action="Retry";
    else if(resumablePartial)action="Resume";
    break;
  }
  if(state=="Pausing")action="Pausing...";
  const bool primaryEnabled=!relocating&&primaryAction!=ProgressAction::Wait&&progressPrimaryEnabled(j,active);
  displayedPrimaryAction=primaryEnabled?std::optional{primaryAction}:std::nullopt;
  primaryCaptionCommand=action;updateText(pauseButton,progressPrimaryCaption(primaryCaptionCommand));
  if((pauseButton->IsWindowEnabled()!=FALSE)!=primaryEnabled)pauseButton->EnableWindow(primaryEnabled);
  displayedDismissStops=!relocating&&progressDismissStops(state,active);
  dismissCaptionCommand=displayedDismissStops?"Cancel":"Close";updateText(cancelButton,progressPrimaryCaption(dismissCaptionCommand));
  const bool showPercent=progress>=0&&(!capturedSave||(responseSave&&responseSave->phase==ResponseSaveProgress::Phase::Copying));
  updateText(this,(showPercent?std::to_string(progress/10)+"% ":"")+str(j,"FileName"));
  refreshTrayCaption();
  const bool checkingSavedData=active&&savedDataCheck.total>0;
  auto connectionStatus=progressConnectionText(j,state);
  if(checkingSavedData&&state!="Pausing"){
   const auto percent=(int)(100.0*savedDataCheck.checked/savedDataCheck.total);
   connectionStatus=progressStatusFormat("progress.format.checking-data",L"Checking saved download data ({percent}%)",{{L"percent",std::to_wstring(percent)}});
  }
  auto detail=capturedSave&&active?std::string{}:str(j,"Error");if(detail.empty()&&progressNeedsFormRestart(j,&requestState))detail=progressStatusText("progress.status.resubmit","Restart resubmits this form.");auto message=(capturedSave?captureStatus:yes(quota,"Waiting")?progressQuotaText(quota):scanning?progressStatusText("progress.status.scanning","Scanning file"):connectionStatus)+(detail.empty()?"":" - "+detail);
  auto sizeText=progressBytes((double)total);
  if(total<0){if(auto tracks=std::max(adaptiveSourceBytes(j),reportedMediaSize(j));tracks>0)sizeText=progressStatusFormat("progress.format.tracks",L"{size} (tracks; final size pending)",{{L"size",wide(progressBytes((double)tracks))}});else if(auto estimate=mediaSizeHint(j);estimate>0)sizeText=progressStatusFormat("progress.format.estimated",L"~ {size} (estimated)",{{L"size",wide(progressBytes((double)estimate))}});}
  const auto publishingSize=state=="Merging"&&str(j,"MediaPhase")=="Publishing prepared file"?num(j,"PrefetchedFinalSize",-1):-1;
  const auto savedSize=savedMediaOutputSize(j);
  if(publishingSize>=0){sizeText=progressStatusFormat("progress.format.verified",L"{bytes} bytes (verified output)",{{L"bytes",std::to_wstring(publishingSize)}});message=progressStatusText("progress.status.publishing","Publishing prepared file");}
  else if(savedSize>=0)sizeText=progressStatusFormat("progress.format.saved",L"{bytes} bytes (saved output)",{{L"bytes",std::to_wstring(savedSize)}});
  updateText(status,message);
  const auto prefetched=num(j,"PrefetchedBytesAtStart");
  const auto prefetchText=prefetched>0?progressStatusFormat("progress.format.prefetch-size",L" ({size} before Start)",{{L"size",wide(progressBytes((double)prefetched))}}):yes(j,"ContinuedMediaPrefetch")&&done>0?progressStatusText("progress.status.prefetch-included"," (includes prefetch)"):"";
  const auto percent=progressPercent(j);
  updateText(size,sizeText);
  updateText(received,progressBytes((double)done)+(percent.empty()?"":"  ( "+percent+" % )")+progressStreamText(j)+prefetchText);
  const auto rateText=capturedSave||checkingSavedData?"--":progressStatusFormat("progress.format.rate",L"{rate}/sec",{{L"rate",wide(progressBytes(speed))}});
  const auto prefetchPeak=num(j,"PrefetchPeakRate");
  const auto peakText=prefetched>0&&prefetchPeak>0?progressStatusFormat("progress.format.prefetch-peak",L"Prefetch peak {rate}/sec",{{L"rate",wide(progressBytes((double)prefetchPeak))}}):std::string{};
  const auto showPeak=!capturedSave&&!checkingSavedData&&!peakText.empty();
  if(showPeak&&openingPrefetch&&(state=="Downloading"||state=="Merging"||state=="Complete"))
   updateText(rate,progressStatusFormat("progress.format.prefetch-opening-rate",L"{rate}/sec (before Start)",{{L"rate",wide(progressBytes((double)prefetchPeak))}}));
  else updateText(rate,showPeak?rateText+" ("+peakText+")":rateText);
  updateText(limitRate,rateText);
  const bool receiving=active&&state=="Downloading"&&!capturedSave&&!checkingSavedData&&!saving;
  rateGraph->record(now,receiving?std::optional{speed}:std::nullopt);
  updateText(remaining,capturedSave||checkingSavedData?"--":live?(saving?"--":progressStatusText("progress.status.until-stopped","Until stopped")):progressTime(downloadSecondsLeft(j,speed)));
  updateText(resume,progressResumeText(resumeCapability));
  const int position=std::max(0,progress);if(bar->GetPos()!=position)bar->SetPos(position);
  if(showConnections){
   std::vector<RangeMap::Span> coverage;
   std::vector<i64> starts;
   auto mapSize=total;
   const auto appendStarts=[&](i64 offset,i64 extent,size_t first,size_t end){
    if(!active)return;
    for(size_t i=first;i<end;++i){
     const auto& worker=rows[i];
     if(worker.state=="Receiving data"&&worker.receiveStart>=0&&worker.receiveStart<extent)
      starts.push_back(offset+worker.receiveStart);
    }
   };
   const auto duration=num(j,"StreamDurationMs");
   if(state=="Complete"&&total>0)coverage.emplace_back(0,total);
   else if(adaptiveMapSize>0){
    mapSize=adaptiveMapSize;
    coverage=std::move(adaptiveCoverage);
    if(active)for(const auto& row:rows)if(row.receiveStart>=0&&row.receiveStart<mapSize)starts.push_back(row.receiveStart);
   }
   else if(duration>0){
    mapSize=duration;
    if(j.contains("SabrRanges"))RangeMap::appendCoverage(coverage,j["SabrRanges"],duration);
    else if(const auto receivedMs=std::clamp<i64>(num(j,"StreamCompletedMs"),0,duration);receivedMs>0)coverage.emplace_back(0,receivedMs);
   }else if(!tracks.empty()){
    // The scale here is downloaded track bytes, independent of the final muxed size.
    mapSize=0;
    for(const auto& track:tracks){
     if(track.size<0||track.size>(std::numeric_limits<i64>::max)()-mapSize){mapSize=0;coverage.clear();starts.clear();break;}
     if(track.complete&&track.size>0)coverage.emplace_back(mapSize,mapSize+track.size);
     else RangeMap::appendCoverage(coverage,track.segments,track.size,mapSize);
     appendStarts(mapSize,track.size,track.firstRow,track.endRow);
     mapSize+=track.size;
    }
   }else{
    if(const auto plan=j.find("Segments");plan!=j.end())RangeMap::appendCoverage(coverage,*plan,mapSize);
    appendStarts(0,mapSize,0,rows.size());
   }
   rangeMap->update(std::move(coverage),mapSize,std::move(starts));
   struct ConnectionDetail {std::string number; i64 bytes; std::string info;};
   std::vector<ConnectionDetail> details;
   const bool complete=state=="Complete";
   const bool measured=std::any_of(rows.begin(),rows.end(),[](const Worker& worker){return worker.received>0;});
   if(!measured&&!checkingSavedData){
    if((complete||state=="Verifying")&&yes(j,"ReusedCompletedPrefetch")){
     const auto receipt=j.find("CompletedPrefetch");
     const auto reused=receipt==j.end()?done:num(*receipt,"Size",done);
     details.push_back({"",reused,progressStatusText("progress.worker-note.prefetch","Verified saved prefetch")});
    }else if((complete||publishingSize>=0)&&yes(j,"ReusedPrefetchedOutput")){
     details.push_back({"",complete?total:publishingSize,progressStatusText("progress.worker-note.output","Verified saved output")});
    }else if(complete&&prefetched>0){
     details.push_back({"",prefetched,progressStatusText("progress.worker-note.before","Received before Start")});
    }
   }
   if(details.empty())for(size_t i=0;i<rows.size();++i){
    const auto& worker=rows[i];
    if(complete&&worker.received<=0)continue;
    const bool inProgress=worker.state=="Receiving data"||worker.state=="Connecting";
    details.push_back({std::to_string(i),worker.received,inProgress?progressWorkerText(worker.state)+"...":progressWorkerText(worker.state)});
   }
   while(workers->GetItemCount()>(int)details.size())workers->DeleteItem(workers->GetItemCount()-1);
   for(int i=0;i<(int)details.size();++i){
    const auto& row=details[i];
    if(i>=workers->GetItemCount())workers->InsertItem(i,cs(row.number));
    const std::string values[]={row.number,connectionDownloadedText(row.bytes),row.info};
    for(int column=0;column<3;++column)
     if(utf8((LPCWSTR)workers->GetItemText(i,column))!=values[column])workers->SetItemText(i,column,cs(values[column]));
   }
  }
  updateText(information,progressInformationText(j,message,destination,peakText));
 }
 void page(){int index=tabs->GetCurSel(),selected=index>=0&&index<(int)tabPages.size()?tabPages[index]:0;for(int i=0;i<4;++i)for(auto w:pages[i])w->ShowWindow(i==selected?SW_SHOW:SW_HIDE);}
 void detailView(){
  for(CWnd* w:{static_cast<CWnd*>(workers),static_cast<CWnd*>(rangeMap),pieces})w->ShowWindow(expanded&&!showRateGraph?SW_SHOW:SW_HIDE);
  rateGraph->ShowWindow(expanded&&showRateGraph?SW_SHOW:SW_HIDE);
  graphToggle->ShowWindow(expanded?SW_SHOW:SW_HIDE);
  graphToggle->SetWindowText(showRateGraph?uiText("progress.caption.graph.connections",L"Show connections"):uiText("progress.caption.graph.show",L"Show speed graph"));
 }
 void details(){detailView();detailsButton->SetWindowText(expanded?uiText("progress.caption.details.hide",L"<< Hide details"):uiText("progress.caption.details.show",L"Show details >>"));resizeClient(353,expanded?250:148);}

 void removeSavedPage(int selected){
  auto found=std::find(tabPages.begin(),tabPages.end(),selected);if(found==tabPages.end()||selected==0)return;
  displayedProgressPreferences[selected==1?"ProgressSpeedTab":selected==2?"ProgressCompletionTab":"ProgressInformationTab"]=false;
  const auto index=(int)std::distance(tabPages.begin(),found);
  tabs->DeleteItem(index);tabPages.erase(found);tabs->SetCurSel(0);page();tabs->SetFocus();
 }
 void hidePage(int selected){
  if(selected<1||selected>3||std::find(tabPages.begin(),tabPages.end(),selected)==tabPages.end()||menuOwnWorkPending()||manager.fileInfoDecisionPending)return;
  ProgressCommandRequest request;request.hidePage=selected;startCommand(std::move(request));
 }
 void enableLimitFields(bool enabled){
  for(auto field:{limit,limitCaption,limitHint})field->EnableWindow(enabled);
 }
 void syncLimitControls(i64 kb,bool persistent){
  appliedLimit={kb,persistent};
  syncingLimit=true;limitEnabled->SendMessage(BM_SETCHECK,kb>0?BST_CHECKED:BST_UNCHECKED);remember->SendMessage(BM_SETCHECK,persistent?BST_CHECKED:BST_UNCHECKED);
  limit->SetWindowText(cs(std::to_string(kb>0?kb:1000)));enableLimitFields(kb>0);limitHint->SetWindowText(uiText("progress.caption.kbytes",L"KBytes/sec"));syncingLimit=false;
 }
 void applyLimit(){
  if(handoffBusy()||syncingLimit||queuedCompletion||(commandTask.valid()&&!commandChangesLimit)||pendingLogin||handlingCommand)return;
  ++limitGeneration;
  const bool enabled=checked(limitEnabled);enableLimitFields(enabled);i64 kb=0;
  if(enabled){const auto value=trim(text(limit));if(!std::regex_match(value,std::regex("[0-9]{1,7}"))||std::stoll(value)<1||std::stoll(value)>1000000){limitHint->SetWindowText(L"1..1000000");return;}kb=std::stoll(value);}
  queuedLimit=std::pair{std::pair{kb,checked(remember)},limitGeneration};
  limitHint->SetWindowText(uiText("progress.caption.kbytes",L"KBytes/sec"));freezeCommandControls(true);launchQueuedLimit();
 }
 afx_msg void OnContextMenu(CWnd*,CPoint point){try{actions(point);}catch(const std::exception& e){error(this,e);}}
 void completionAction(){
  if(handoffBusy()||commandTask.valid()||queuedLimit||queuedCompletion||pendingLogin||handlingCommand||manager.fileInfoDecisionPending)return;
  progressCompletionOptions(this,manager,job,displayedCompletion.data);
 }
 void dismiss(){
  if(handoffBusy()){handoffDismissPending=true;fileTask.cancel();wakeHandoffOwner();return;}
  if(pendingLogin&&!handlingCommand){pendingLogin.reset();restoreCommandControls();DestroyWindow();return;}
  if(handoffBusy()||commandTask.valid()||queuedLimit||queuedCompletion||pendingLogin||handlingCommand)return;
  // A displayed Close is presentation-only, even if the job changed since its
  // last refresh. It must never turn into a request to stop the new transfer.
  if(!displayedDismissStops){DestroyWindow();return;}
  startCommand({true,{}});
 }
 void primary(){
  if(handoffBusy()||commandTask.valid()||queuedLimit||queuedCompletion||pendingLogin||handlingCommand||!displayedPrimaryAction)return;
  startCommand({false,displayedPrimaryAction});
 }
 void freezeCommandControls(bool editingLimit){
  if(commandControlsFrozen)return;
  commandEnablement.clear();
  struct Enumeration{Progress* self;bool editingLimit;}enumeration{this,editingLimit};
  EnumChildWindows(GetSafeHwnd(),[](HWND child,LPARAM data)->BOOL{
   auto& enumeration=*reinterpret_cast<Enumeration*>(data);auto self=enumeration.self;wchar_t kind[40]{};GetClassNameW(child,kind,40);
   if(child!=self->detailsButton->GetSafeHwnd()&&child!=self->graphToggle->GetSafeHwnd()&&
      (!enumeration.editingLimit||(child!=self->limit->GetSafeHwnd()&&child!=self->limitEnabled->GetSafeHwnd()&&child!=self->remember->GetSafeHwnd()))&&
      (!_wcsicmp(kind,L"BUTTON")||!_wcsicmp(kind,L"EDIT")||!_wcsicmp(kind,L"COMBOBOX")))
    self->commandEnablement.push_back({child,::IsWindowEnabled(child)});
   return TRUE;
  },reinterpret_cast<LPARAM>(&enumeration));
  for(const auto& item:commandEnablement)::EnableWindow(item.first,FALSE);
  commandControlsFrozen=true;
 }
 void restoreCommandControls(){
  for(const auto& item:commandEnablement)if(IsWindow(item.first))::EnableWindow(item.first,item.second);
  commandEnablement.clear();commandControlsFrozen=false;
 }
 void launchQueuedLimit(){
  if(handoffBusy()||!queuedLimit||commandTask.valid()||pendingLogin||handlingCommand||manager.fileInfoDecisionPending)return;
  const auto next=*queuedLimit;ProgressCommandRequest request;request.limitChange=next.first;request.limitGeneration=next.second;
  try{startCommand(request);queuedLimit.reset();}
  catch(...){queuedLimit.reset();restoreCommandControls();if(limitGeneration==next.second)syncLimitControls(appliedLimit.first,appliedLimit.second);throw;}
 }
 void queueCompletionEdit(ProgressCompletionEdit edit){
  if(handoffBusy()||commandTask.valid()||queuedLimit||queuedCompletion||pendingLogin||handlingCommand)return;
  queuedCompletion=std::move(edit);freezeCommandControls(false);launchQueuedCompletion();
 }
 void launchQueuedCompletion(){
  if(handoffBusy()||!queuedCompletion||commandTask.valid()||pendingLogin||handlingCommand||manager.fileInfoDecisionPending)return;
  ProgressCommandRequest request;request.completionEdit=*queuedCompletion;
  try{startCommand(std::move(request));queuedCompletion.reset();}
  catch(...){queuedCompletion.reset();restoreCommandControls();syncCompletionControls(displayedCompletion.data,displayedCompletion.globallySuppressed);throw;}
 }
 void startCommand(ProgressCommandRequest request){
  auto result=std::make_shared<ProgressCommandResult>();
  const bool alreadyFrozen=commandControlsFrozen;freezeCommandControls(request.limitChange.has_value());
  try{commandTask.startAction(manager,[source=&manager,target=job,request,result]{
   try{*result=applyProgressCommand(*source,target,request);}
   catch(...){const auto failure=std::current_exception();try{Lock lock(source->mutex);if(request.limitChange)result->limit=progressLimitState(*target);if(request.completionEdit)result->completion=progressCompletionState(*source,*target);}catch(...){}std::rethrow_exception(failure);}
   return FileInfoDecisionResult{};
  },taskNotifier());}catch(...){if(!alreadyFrozen)restoreCommandControls();throw;}
  commandResult=std::move(result);commandChangesLimit=request.limitChange.has_value();activeLimitGeneration=request.limitGeneration;
 }
 void finishCommand(){
  if(handlingCommand||!commandTask.valid()||!commandTask.ready())return;
  handlingCommand=true;std::optional<ProgressCommandResult> result;
  const bool changedLimit=commandChangesLimit;const auto generation=activeLimitGeneration;const auto ownedResult=commandResult;bool failed=false;
  try{commandTask.get();result=*commandResult;}
  catch(const std::exception& failure){failed=true;if(changedLimit&&ownedResult->limit)appliedLimit=*ownedResult->limit;error(this,failure);}
  catch(...){failed=true;if(changedLimit&&ownedResult->limit)appliedLimit=*ownedResult->limit;error(this,std::runtime_error("The download action could not finish. You can try again."));}
  commandTask.release();commandResult.reset();
  // Restoring controls sends synchronous window messages. Reserve the file/folder
  // followup before those messages can reenter main Exit and destroy this frame.
  const bool preparingHandoff=result&&(result->followup==ProgressCommandResult::Folder||result->followup==ProgressCommandResult::Open||result->followup==ProgressCommandResult::OpenWith);
  if(preparingHandoff)handoffDispatching=true;
  struct HandoffPreparation {Progress* owner;bool reserved;~HandoffPreparation(){if(reserved){owner->handoffDispatching=false;owner->wakeHandoffOwner();}}}preparation{this,preparingHandoff};
  if(!queuedLimit&&!queuedCompletion)restoreCommandControls();
  if(changedLimit){
   if(result&&result->limit)appliedLimit=*result->limit;
   if(failed&&!queuedLimit&&generation==limitGeneration)syncLimitControls(appliedLimit.first,appliedLimit.second);
  }
  try{
   if(ownedResult->completion)syncCompletionControls(ownedResult->completion->data,ownedResult->completion->globallySuppressed);
   if(result){
    if(result->hiddenPage)removeSavedPage(*result->hiddenPage);
    if(result->followup==ProgressCommandResult::Close){handlingCommand=false;DestroyWindow();return;}
    if(result->limit&&!changedLimit)syncLimitControls(result->limit->first,result->limit->second);
    if(result->followup==ProgressCommandResult::CopyAddress){
     const auto value=wide(result->clipboard);
     if(OpenClipboard()){EmptyClipboard();auto memory=GlobalAlloc(GMEM_MOVEABLE,(value.size()+1)*sizeof(wchar_t));if(memory){auto target=GlobalLock(memory);if(target){memcpy(target,value.c_str(),(value.size()+1)*sizeof(wchar_t));GlobalUnlock(memory);if(!SetClipboardData(CF_UNICODETEXT,memory))GlobalFree(memory);}else GlobalFree(memory);}CloseClipboard();}
    }
    else if(result->followup==ProgressCommandResult::Folder){
     freezeCommandControls(false);
     if(closeRequested||handoffDismissPending){restoreCommandControls();taskNotifier()();}
     else{
#ifdef UDM_TOOLBAR_COMPONENT_TEST
     try{folderTask.start(result->target,taskNotifier(),folderLauncher);}catch(...){restoreCommandControls();throw;}
#else
     try{folderTask.start(result->target,taskNotifier());}catch(...){restoreCommandControls();throw;}
#endif
     }
    }
    else if(result->followup==ProgressCommandResult::OpenWith||result->followup==ProgressCommandResult::Open){fileOpenWith=result->followup==ProgressCommandResult::OpenWith;fileDeferred=false;startFileHandoff(result->target);}
    else if(result->followup==ProgressCommandResult::Refresh)refreshDownloadAddress(this,manager,job);
    // Resume already supplied result.limit above. Retain the prepared login
    // without reacquiring the catalog on this UI thread; its own admission
    // below still revalidates the challenge before presenting any controls.
    else if(result->followup==ProgressCommandResult::Login){pendingLogin=result->login;if(pendingLogin)freezeCommandControls(false);}
   }
  }catch(const std::exception& failure){error(this,failure);}
  handlingCommand=false;
  if(auto frame=AfxGetMainWnd();frame&&frame->GetSafeHwnd())frame->PostMessage(WM_TIMER,1,0);
 }
 void wakeHandoffOwner()noexcept{
  try{if(GetSafeHwnd())taskNotifier()();}catch(...){}
  if(auto frame=AfxGetMainWnd();frame&&frame->GetSafeHwnd())frame->PostMessage(WM_TIMER,1,0);
 }
 void startFileHandoff(const fs::path& path){
  freezeCommandControls(false);
  if(closeRequested||handoffDismissPending){restoreCommandControls();wakeHandoffOwner();return;}
  *fileRetryTarget=path;
  try{
#ifdef UDM_TOOLBAR_COMPONENT_TEST
   startDownloadedFileTask(fileTask,manager,job,path,!fileOpenWith,taskNotifier(),fileProbe,fileLauncher,fileRetryTarget);
#else
   startDownloadedFileTask(fileTask,manager,job,path,!fileOpenWith,taskNotifier(),{},{},fileRetryTarget);
#endif
  }catch(...){restoreCommandControls();throw;}
 }
 void finishFileHandoff(){
  if(handlingCommand||handoffDispatching)return;
  if(fileTask.ready())fileResult=fileTask.take();
  if(!fileResult)return;
  if(!IsWindowEnabled()||contextMenuOpen||authenticationDialogShowing()){fileDeferred=true;return;}
  handoffDispatching=true;
  struct Dispatch{Progress& owner;~Dispatch(){owner.handoffDispatching=false;owner.wakeHandoffOwner();}}dispatch{*this};
  auto result=std::move(*fileResult);fileResult.reset();
  if(!result.launchCommitted&&(result.cancelled||result.obsolete||closeRequested||handoffDismissPending)){restoreCommandControls();return;}
  if(!result.launchCommitted&&(result.retry||fileDeferred)){
   fileDeferred=false;startFileHandoff(result.retry?*fileRetryTarget:result.path);return;
  }
  if(fileOpenWith&&!result.launchCommitted){
   std::unique_lock lock(manager.mutex,std::try_to_lock);
   if(!lock.owns_lock()||manager.fileInfoDecisionPending){if(lock.owns_lock())lock.unlock();startFileHandoff(result.path);return;}
   if(std::find(manager.jobs.begin(),manager.jobs.end(),job)==manager.jobs.end()||!completedFileOpenReady(job->data,manager.isActive(job)||manager.isRelocating(job))){lock.unlock();restoreCommandControls();return;}
   const auto path=job->target();lock.unlock();
   if(path!=result.path){startFileHandoff(path);return;}
  }
  // Keep controls frozen through the owned error/chooser callback. Restoring
  // them can synchronously reenter Exit; the outer dispatch lease still owns
  // that final restoration after the accepted UI handoff returns.
  struct Controls {Progress& owner;~Controls(){owner.restoreCommandControls();}}controls{*this};
  if(!result.launchCommitted&&(closeRequested||handoffDismissPending))return;
  const auto present=[&](const ListedFileResult& value){
#ifdef UDM_TOOLBAR_COMPONENT_TEST
   if(fileErrorPresenter){fileErrorPresenter(value);return;}
#endif
   if(!value.error.empty())error(this,std::runtime_error(value.error));
   else themedMessage(this,cs("The\r\n"+utf8(value.path.wstring())+" file has been moved."),L"Opening downloaded file",MB_OK|MB_ICONWARNING);
  };
  if(!result.error.empty()||!result.regular){present(result);return;}
  if(fileOpenWith)try{
#ifdef UDM_TOOLBAR_COMPONENT_TEST
   if(fileChooser)fileChooser(result.path);else
#endif
   openInspectedFileWith(this,result.path);
  }catch(const std::exception& failure){result.error=failure.what();present(result);}
 }
 void finishFolder(){
  if(handlingCommand||handoffDispatching)return;
  if(folderTask.ready())folderResult=folderTask.take();
  // Retain the receipt while an owned modal or menu is active. The worker
  // captures only a path and a lifetime-safe wake signal, never this window.
  if(!folderResult||!IsWindowEnabled()||contextMenuOpen||authenticationDialogShowing())return;
  handoffDispatching=true;
  struct Dispatch {bool& flag;~Dispatch(){flag=false;}}dispatch{handoffDispatching};
  auto result=std::move(*folderResult);folderResult.reset();restoreCommandControls();
  if(!result.error.empty())try{
#ifdef UDM_TOOLBAR_COMPONENT_TEST
   if(folderErrorPresenter)folderErrorPresenter(result);else
#endif
   error(this,std::runtime_error(result.error));
  }catch(...){if(GetSafeHwnd())taskNotifier()();throw;}
  if(GetSafeHwnd())taskNotifier()();
  if(auto frame=AfxGetMainWnd();frame&&frame->GetSafeHwnd())frame->PostMessage(WM_TIMER,1,0);
 }
 void pollRequestedLogin(){
  if(handoffBusy()||!pendingLogin||commandTask.valid()||handlingCommand||authenticationDialogShowing()||contextMenuOpen)return;
  const auto current=tryRequestedAuthenticationCurrent(manager,*pendingLogin);if(current==AutomaticPromptReadiness::Busy)return;
  const auto view=std::move(pendingLogin);restoreCommandControls();if(current==AutomaticPromptReadiness::Obsolete)return;
  handlingCommand=true;struct HandlingGuard{bool& value;~HandlingGuard(){value=false;}} handling{handlingCommand};
  CaptureDialogOwner owner(this,true);requestDownloadLogin(owner.get(this),manager,view->prompt.job,&view->prompt);
 }
 void startMenuCommand(ProgressMenuAction action){
  if(handoffBusy()||commandTask.valid()||queuedLimit||queuedCompletion||pendingLogin||handlingCommand)return;
  ProgressCommandRequest request;request.menuAction=action;startCommand(std::move(request));
 }
 bool menuOwnWorkPending()const{return handoffBusy()||commandTask.valid()||queuedLimit||queuedCompletion||pendingLogin||handlingCommand;}
 void dispatchMenuChoice(UINT choice,const ProgressMenuState& shown){
  const bool ownPending=menuOwnWorkPending();
  if(!progressMenuChoiceAllowed(choice,ownPending||manager.fileInfoDecisionPending,ownPending))return;
  if(choice==1)refreshDownloadAddress(this,manager,job);
  else if(choice==2)fileProperties(this,manager,job);
  else if(choice==3)startMenuCommand(ProgressMenuAction::CopyAddress);
  else if(choice==4)startMenuCommand(ProgressMenuAction::OpenFolder);
  else if(choice==5)startMenuCommand(ProgressMenuAction::OpenWith);
  else if(choice==6)DestroyWindow();
  else if(choice==7){auto prefs=displayedProgressPreferences;const auto before=prefs;progressPreferences(this,prefs,&manager);for(const auto* key:progressPreferenceKeys())if(prefs.at(key)!=before.at(key))displayedProgressPreferences[key]=prefs.at(key);}
  else if(choice==8){Form details("Download information",620,340,this);details.init=[&]{details.edit(text(information),12,12,596,273,true,true);details.button("Close",513,302,95,[&]{details.close();});};details.DoModal();}
  else if(choice==9)completionAction();
  else if(choice==10)startMenuCommand(shown.recordingActive?ProgressMenuAction::PauseRecording:ProgressMenuAction::ResumeRecording);
 }
 void actions(CPoint point){
  const bool ownPending=menuOwnWorkPending();if(ownPending||contextMenuOpen)return;
  const auto shown=displayedMenu;CMenu menu;menu.CreatePopupMenu();populateProgressMenu(menu,shown,ownPending||manager.fileInfoDecisionPending,ownPending);
  if(point.x==-1&&point.y==-1){CRect bounds;GetClientRect(&bounds);point=bounds.CenterPoint();ClientToScreen(&point);}
  UINT choice=0;
  {struct PopupLifetime {bool& open;explicit PopupLifetime(bool& value):open(value){open=true;}~PopupLifetime(){open=false;}}lifetime(contextMenuOpen);
   choice=menu.TrackPopupMenu(TPM_RETURNCMD|TPM_LEFTALIGN,point.x,point.y,this);}
  dispatchMenuChoice(choice,shown);
 }
 afx_msg void OnTimer(UINT_PTR id){if(GetSafeHwnd())Form::OnTimer(id);}
 BOOL OnNotify(WPARAM w,LPARAM l,LRESULT* result)override{auto hdr=(NMHDR*)l;if(hdr->hwndFrom==tabs->m_hWnd&&hdr->code==TCN_SELCHANGE){page();*result=0;return TRUE;}return Form::OnNotify(w,l,result);}
public:
 bool handoffPending()const{return handoffBusy();}
 void wakeHandoff(){if(GetSafeHwnd()&&(folderTask.ready()||folderResult||fileTask.ready()||fileResult||handoffDismissPending))taskNotifier()();}
 ~Progress()override{removeTray();}
 // App shutdown drains accepted backend work before Manager::stop takes its
 // final snapshot. UI followups (Open/Login/Refresh) are superseded by exit.
 void finishPendingCommandForShutdown(){
  completionCloseTask.finish();
  pendingLogin.reset();
  auto file=fileTask.finish();if(fileResult)file=std::move(*fileResult);fileResult.reset();
  if(file.launchCommitted&&!file.error.empty())throw std::runtime_error(file.error);
  auto folder=folderTask.finish();if(folderResult)folder=std::move(*folderResult);folderResult.reset();handoffDismissPending=false;
  if(!folder.error.empty())throw std::runtime_error(folder.error);
  if(!commandTask.valid())return;
  std::exception_ptr failure;const bool changedLimit=commandChangesLimit;const auto generation=activeLimitGeneration;
  commandTask.release();
  // A nested error modal may already have consumed the future. Joining is
  // still required, but that acknowledged exception must not be read twice.
  if(commandTask.ready())try{commandTask.get();}catch(...){failure=std::current_exception();}
  if(changedLimit&&commandResult&&commandResult->limit)appliedLimit=*commandResult->limit;
  const auto completion=commandResult?commandResult->completion:std::nullopt;
  commandResult.reset();if(!queuedLimit&&!queuedCompletion)restoreCommandControls();
  if(completion)syncCompletionControls(completion->data,completion->globallySuppressed);
  if(failure&&changedLimit&&!queuedLimit&&generation==limitGeneration)syncLimitControls(appliedLimit.first,appliedLimit.second);
  if(failure)std::rethrow_exception(failure);
 }
 void flushQueuedLimitsForShutdown(){
  while(queuedLimit||queuedCompletion){launchQueuedLimit();launchQueuedCompletion();if(!commandTask.valid())throw std::runtime_error("Another download decision is still saving. Try closing again shortly.");finishPendingCommandForShutdown();}
 }
 void showNormally(){removeTray();ShowWindow(IsIconic()?SW_RESTORE:SW_SHOW);BringWindowToTop();SetForegroundWindow();}
 bool showInTray(){
  if(trayVisible){ShowWindow(SW_HIDE);return true;}
  trayIcon={};trayIcon.cbSize=sizeof(trayIcon);trayIcon.hWnd=GetSafeHwnd();trayIcon.uID=1;trayIcon.uFlags=NIF_MESSAGE|NIF_ICON|NIF_TIP;trayIcon.uCallbackMessage=ProgressTrayMessage;trayIcon.hIcon=AfxGetApp()->LoadIcon(1);
  CString caption;GetWindowText(caption);wcsncpy_s(trayIcon.szTip,(LPCWSTR)caption,_TRUNCATE);
  if(!Shell_NotifyIconW(NIM_ADD,&trayIcon))return false;
  trayVisible=true;ShowWindow(SW_HIDE);return true;
 }
 void requestCompletionClose(bool preserveOpeningRate=false){
  if(completionCloseTask.valid()){if(preserveOpeningRate)return;completionCloseTask.finish();}
  closeRequested=true;closeAfter.reset();fileTask.cancel();
  if(handoffBusy()||commandTask.valid()||queuedLimit||queuedCompletion||pendingLogin||handlingCommand)return;
  if(preserveOpeningRate&&IsWindowVisible()&&!IsIconic()&&rate->IsWindowVisible()){
   std::unique_lock lock(manager.mutex,std::try_to_lock);
   if(lock.owns_lock())closeAfter=captureProgressClose(*job,std::chrono::steady_clock::now()).closeAfter;
   else{
    // Do not hold up the following completion dialog behind catalog I/O.
    // An owned native wake resumes this same close request after the snapshot.
    try{completionCloseTask.start(manager,job,taskNotifier());return;}
    catch(...){/* Closing without the optional display interval is safe. */}
   }
  }
  if(!closeAfter&&IsWindowEnabled()&&!contextMenuOpen)DestroyWindow();
 }
 std::string downloadId()const{return job->id();}
 Progress(Manager& m,JobPtr j,CWnd* owner,std::shared_ptr<const ProgressOpeningView> prepared={}):Form("Download progress",353,250,owner),manager(m),job(j){
 if(prepared&&prepared->job!=job)throw std::invalid_argument("Progress settings belong to another download.");
 dialogUnits=true;modeless=true;cancel=[this]{dismiss();};init=[this,prepared=std::move(prepared)]()mutable{
  ModifyStyle(0,WS_MINIMIZEBOX);Json prefs;fs::path initialTarget;i64 actualLimit;bool persistentLimit;
  if(prepared){prefs=prepared->preferences;initialTarget=prepared->target;actualLimit=prepared->limit;persistentLimit=prepared->persistentLimit;menuCache=prepared->menuCache;displayedMenu=prepared->menu;}
  else{Lock lock(manager.mutex);prefs=manager.state["Settings"];initialTarget=job->target();const auto savedLimit=num(job->data,"LimitKbps");actualLimit=job->sessionLimit.value_or(savedLimit);persistentLimit=!job->sessionLimit.has_value()&&savedLimit>0;displayedMenu=menuCache.capture(manager,job);}
  displayedProgressPreferences=progressPreferenceValues(prefs);appliedLimit={actualLimit,persistentLimit};
  prepared.reset();
  // The prepared cache avoids decoding the same menu inputs again on first paint.
  expanded=str(prefs,"ProgressStartMode","Normal size")!="Small size";
  tabs=make<ThemeTabs>(WS_TABSTOP,0,0,353,106);tabs->InsertItem(0,L"Download status");tabPages.push_back(0);if(yes(prefs,"ProgressSpeedTab",true)){tabs->InsertItem((int)tabPages.size(),L"Speed Limiter");tabPages.push_back(1);}if(yes(prefs,"ProgressCompletionTab",true)){tabs->InsertItem((int)tabPages.size(),L"Options on completion");tabPages.push_back(2);}if(yes(prefs,"ProgressInformationTab",false)){tabs->InsertItem((int)tabPages.size(),L"Information");tabPages.push_back(3);}
  const int ox=4,oy=20;
  addressField=control(L"STATIC","",SS_LEFTNOWORDWRAP|SS_NOPREFIX,ox+7,oy+4,329,9);pages[0].push_back(addressField);
  const char* captions[]={"Status","File size","Downloaded","Transfer rate","Time left","Resume capability"};const int y[]={15,28,38,48,58,68},left[]={53,75,75,75,75,127},width[]={281,261,261,261,261,111};CWnd** values[]={&status,&size,&received,&rate,&remaining,&resume};
  for(int i=0;i<6;++i){pages[0].push_back(bindProgressCaption(label(captions[i],ox+7,oy+y[i],i==0?40:i==2?60:i==5?108:63),"progress.caption.field."+std::to_string(i),captions[i]));*values[i]=control(L"STATIC","",SS_ENDELLIPSIS|SS_NOPREFIX,ox+left[i],oy+y[i],width[i],9);pages[0].push_back(*values[i]);}
  bar=make<CProgressCtrl>(PBS_SMOOTH,7,111,338,10);bar->SetRange32(0,1000);if(uiDark){SetWindowTheme(bar->GetSafeHwnd(),L"",L"");bar->SetBkColor(RGB(48,51,56));bar->SetBarColor(RGB(35,139,63));}
  detailsButton=button("<< Hide details",15,126,93,[this]{expanded=!expanded;details();if(expanded)update();},15);pauseButton=button(progressPrimaryCaption("Pause"),203,126,56,[this]{primary();},15);cancelButton=button(progressPrimaryCaption("Cancel"),277,126,50,cancel,15);
  pieces=bindProgressCaption(control(L"STATIC","Start positions and download progress by connections",SS_ENDELLIPSIS,7,144,242,9),"progress.caption.pieces","Start positions and download progress by connections");
  graphToggle=button("Show speed graph",253,142,92,[this]{showRateGraph=!showRateGraph;detailView();update();},13);
  rateGraph=make<ProgressRateGraph>(0,7,158,338,89);
  rangeMap=make<RangeMap>(0,7,158,338,10);workers=make<ThemeList>(WS_TABSTOP|WS_BORDER|LVS_SHOWSELALWAYS|LVS_REPORT|LVS_SINGLESEL|LVS_NOSORTHEADER,7,173,338,74);workers->SetExtendedStyle(LVS_EX_FULLROWSELECT|LVS_EX_DOUBLEBUFFER);workers->theme();workers->InsertColumn(0,L"N.",LVCFMT_LEFT,pixelsX(20));workers->InsertColumn(1,L"Downloaded",LVCFMT_LEFT,pixelsX(68));workers->InsertColumn(2,L"Info",LVCFMT_LEFT,pixelsX(230));
  auto limitRateTitle=bindProgressCaption(label("Transfer rate",ox+7,oy+7,63),"progress.caption.field.3","Transfer rate");limitRate=label("",ox+75,oy+7,202);
  limitEnabled=bindProgressCaption(check("Use Speed Limiter",actualLimit>0,ox+7,oy+20,154),"progress.caption.limiter.use","Use Speed Limiter");
  limitCaption=bindProgressCaption(label("Maximum download speed:",ox+7,oy+32,170),"progress.caption.limiter.maximum","Maximum download speed:");
  limit=control(L"EDIT",std::to_string(actualLimit>0?actualLimit:1000),WS_TABSTOP|WS_BORDER|ES_NUMBER|ES_RIGHT|ES_AUTOHSCROLL,ox+7,oy+43,51,14);
  limit->SendMessage(EM_SETLIMITTEXT,7);limitHint=label("KBytes/sec",ox+64,oy+45,65);
  remember=bindProgressCaption(check("Remember Speed Limiter settings for this file\r\non download stop/resume",persistentLimit,ox+7,oy+59,226,18),"progress.caption.limiter.remember","Remember Speed Limiter settings for this file\r\non download stop/resume");enableLimitFields(actualLimit>0);bind(limitEnabled,[this]{applyLimit();});bind(remember,[this]{applyLimit();});bindChange(limit,[this]{applyLimit();});pages[1]={limitRateTitle,limitRate,limitEnabled,limitCaption,limit,limitHint,remember};
  saveTo=control(L"STATIC",progressStatusFormat("progress.format.save-to",L"Save To: {path}",{{L"path",initialTarget.wstring()}}),SS_ENDELLIPSIS|SS_NOPREFIX,ox+7,oy+3,316,9);
  auto show=bindProgressCaption(check("Show download complete dialog",false,ox+7,oy+15,169),"progress.caption.completion.show","Show download complete dialog");
  bind(show,[this,show]{
   ProgressCompletionEdit edit;edit.showDialog=checked(show);queueCompletionEdit(std::move(edit));
  });
  auto separator=control(L"STATIC","",SS_ETCHEDHORZ,ox+7,oy+27,316,1);auto powerTitle=bindProgressCaption(label("Power options",ox+7,oy+30,316),"progress.caption.power.title","Power options");
  auto disconnect=bindProgressCaption(glyphCheck("Hang up modem when done",false,ox+7,oy+40,9),"progress.caption.power.disconnect","Hang up modem when done");
  auto exit=bindProgressCaption(glyphCheck("Exit UDM when done",false,ox+7,oy+51,9),"progress.caption.power.exit","Exit UDM when done");
  auto power=bindProgressCaption(glyphCheck("Turn off computer when done",false,ox+7,oy+62,9),"progress.caption.power.action","Turn off computer when done");
  auto powerChoice=combo({"Shut down","Restart","Sleep","Hibernate"},"Shut down",ox+163,oy+64,79);completionPowerChoice=powerChoice;
  auto force=bindProgressCaption(glyphCheck("Force processes to terminate",false,ox+20,oy+72,9),"progress.caption.power.force","Force processes to terminate");
  auto disconnectLabel=bindProgressCaption(control(L"STATIC","Hang up modem when done",SS_NOTIFY,ox+18,oy+41,225,9),"progress.caption.power.disconnect","Hang up modem when done");
  auto exitLabel=bindProgressCaption(control(L"STATIC","Exit UDM when done",SS_NOTIFY,ox+18,oy+52,225,9),"progress.caption.power.exit","Exit UDM when done");
  auto powerLabel=bindProgressCaption(control(L"STATIC","Turn off computer when done",SS_NOTIFY,ox+18,oy+63,141,9),"progress.caption.power.action","Turn off computer when done");
  auto forceLabel=bindProgressCaption(control(L"STATIC","Force processes to terminate",SS_NOTIFY,ox+31,oy+73,127,9),"progress.caption.power.force","Force processes to terminate");
  syncCompletionControls=[this,show,disconnect,exit,power,powerChoice,force,disconnectLabel,exitLabel,powerLabel,forceLabel](const Json& current,bool global){
   displayedCompletion={progressCompletionData(current),global};
   const bool editable=str(current,"Status")!="Complete";
   const bool showing=showDownloadCompletionDialog(current,global);
   const bool powerEnabled=editable&&!showing;
   const auto steps=showing?std::vector<std::string>{}:completionSteps(current);
   auto has=[&](const std::string& action){return std::find(steps.begin(),steps.end(),action)!=steps.end();};
   auto enable=[](CWnd* control,bool on){if((control->IsWindowEnabled()!=FALSE)!=on)control->EnableWindow(on);};
   auto check=[](CWnd* control,bool on){const int state=on?BST_CHECKED:BST_UNCHECKED;if(control->SendMessage(BM_GETCHECK)!=state)control->SendMessage(BM_SETCHECK,state);};
   check(show,showing);enable(show,editable&&!global&&!yes(current,"QueueOrigin"));
   for(auto control:{disconnect,exit,power,disconnectLabel,exitLabel,powerLabel})enable(control,powerEnabled);
   check(disconnect,has("Disconnect dial-up / VPN"));check(exit,has("Exit UDM"));
   auto selected=std::find_if(steps.begin(),steps.end(),completionPower);const bool hasPower=selected!=steps.end();
   check(power,hasPower);enable(powerChoice,powerEnabled&&hasPower);
   if(hasPower){int index=0;while(index<4&&*selected!=progressPowerCommand(index))++index;if(index==4)throw std::runtime_error("Unsupported completion action.");if(powerChoice->GetCurSel()!=index)powerChoice->SetCurSel(index);}
   const bool canForce=hasPower&&completionCanForce(steps);
   check(force,canForce&&yes(current,"CompletionForce"));enable(force,powerEnabled&&canForce);enable(forceLabel,powerEnabled&&canForce);
  };
  auto savePower=[this,disconnect,exit,power,powerChoice,force]{
   if(handoffBusy()||commandTask.valid()||queuedLimit||queuedCompletion||pendingLogin||handlingCommand)return;
   ProgressCompletionEdit edit;edit.kind=ProgressCompletionEdit::Power;
   if(checked(disconnect))edit.powerSteps.push_back("Disconnect dial-up / VPN");
   if(checked(exit))edit.powerSteps.push_back("Exit UDM");
   if(checked(power))edit.powerSteps.push_back(selectedPowerValue(powerChoice));
   edit.force=checked(force)&&completionCanForce(edit.powerSteps);queueCompletionEdit(std::move(edit));
  };
  for(auto control:{disconnect,exit,power})bind(control,savePower);bindChange(powerChoice,savePower);
  bind(force,[this,force,powerChoice,savePower]{
   if(!force->IsWindowEnabled())return;
   if(checked(force)){
    const auto choice=selectedPowerValue(powerChoice);
    const bool confirmed=MessageBox(uiText("progress.caption.force-warning",L"Force termination can discard unsaved work in other applications. Enable it for this download?"),uiText("progress.caption.power.force",L"Force processes to terminate"),MB_YESNO|MB_ICONWARNING|MB_DEFBUTTON2)==IDYES;
    if(!force->IsWindowEnabled()||selectedPowerValue(powerChoice)!=choice)return;
    force->SendMessage(BM_SETCHECK,confirmed?BST_CHECKED:BST_UNCHECKED);
    if(!confirmed)return;
   }
   savePower();
  });
  for(auto pair:std::vector<std::pair<CWnd*,CWnd*>>{{disconnectLabel,disconnect},{exitLabel,exit},{powerLabel,power},{forceLabel,force}})bind(pair.first,[pair]{if(pair.second->IsWindowEnabled())pair.second->SendMessage(BM_CLICK);});
  pages[2]={saveTo,show,separator,powerTitle,disconnect,exit,power,powerChoice,force,disconnectLabel,exitLabel,powerLabel,forceLabel};
  information=edit("",ox+7,oy+4,316,58,true,true);pages[3]={information};
  if(yes(prefs,"ProgressHideTabButtons",true))for(int pageId=1;pageId<=3;++pageId)pages[pageId].push_back(bindProgressCaption(button("Hide tab",ox+252,oy+64,65,[this,pageId]{hidePage(pageId);}),"progress.caption.hide-tab","Hide tab"));
  accept=[this]{primary();};pulse=[this]{finishFolder();finishFileHandoff();if(!GetSafeHwnd())return;if(handoffDismissPending&&!handoffBusy()){handoffDismissPending=false;dismiss();if(!GetSafeHwnd())return;}finishCommand();if(!GetSafeHwnd())return;try{pollRequestedLogin();}catch(const std::exception& failure){error(this,failure);}if(!GetSafeHwnd())return;try{launchQueuedLimit();launchQueuedCompletion();}catch(const std::exception& failure){error(this,failure);}try{update();}catch(const std::exception& failure){status->SetWindowText(cs(failure.what()));}};pulsePeriod=500;refreshProgressCaptions();page();details();update();
 };}

};
BEGIN_MESSAGE_MAP(Progress,Form)
 ON_WM_TIMER()
 ON_WM_DESTROY()
 ON_MESSAGE(WM_APP+144,OnProgressTray)
 ON_WM_CONTEXTMENU()
END_MESSAGE_MAP()
