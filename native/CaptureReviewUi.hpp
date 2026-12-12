#pragma once
// UI renders immutable results. Reads and accepted decisions belong to the task.
class CaptureReviewDialog:public Form {
 CaptureReviewTask task;CaptureReviewView displayed;
 bool closing=false,choosing=false,readFailed=false,closeError=false,handled=false;
 CWnd *reason=nullptr,*explanation=nullptr,*original=nullptr,*current=nullptr,*fresh=nullptr,*status=nullptr,*useExisting=nullptr,*newFile=nullptr,*discard=nullptr,*later=nullptr,*retry=nullptr;
 void controls(){
  const bool ready=displayed&&!displayed->is_null()&&!task.valid()&&!closing&&!handled;
  if(useExisting)useExisting->EnableWindow(ready&&yes(*displayed,"canRefresh"));if(newFile)newFile->EnableWindow(ready);if(discard)discard->EnableWindow(ready);
  if(later){later->SetWindowText(closing?L"Finishing...":handled||closeError?L"Close":L"Later");later->EnableWindow(!closing);}
  if(retry){retry->ShowWindow(readFailed&&!closing&&!handled?SW_SHOW:SW_HIDE);retry->EnableWindow(!task.valid()&&!closing);}
 }
 void send(CaptureReviewCommand command){
  if(!task.start(std::move(command),taskNotifier()
#ifdef UDM_TOOLBAR_COMPONENT_TEST
    ,captureReviewTestObserver
#endif
  ))throw std::runtime_error("This captured download already has an operation in progress.");controls();
 }
 void read(){if(task.valid()||closing)return;readFailed=closeError=false;displayed.reset();status->SetWindowText(L"Reading saved download...");send({});}
 void render(CaptureReviewView view){
  displayed=std::move(view);handled=displayed&&displayed->is_null();readFailed=!displayed;
  if(!displayed){controls();return;}if(handled){status->SetWindowText(L"This captured link has already been handled.");controls();return;}const auto& value=*displayed;
  explanation->SetWindowText(yes(value,"media")?L"UDM kept the captured video session for your decision. The original download and its saved parts are unchanged.":L"The browser response was canceled. UDM saved the link for your decision; the original download and its saved parts are unchanged.");
  reason->SetWindowText(yes(value,"linkChoice")?L"Is this the replacement link for the unfinished download?":L"The download selected for this replacement link changed before it could be accepted.");
  original->SetWindowText(cs(str(value,"originalName")+"\r\n"+str(value,"previousUrl")));
  current->SetWindowText(cs(yes(value,"targetPresent")?str(value,"targetName")+" - "+str(value,"targetStatus")+"\r\n"+str(value,"targetUrl"):"The original download was removed from the list."));fresh->SetWindowText(cs(str(value,"newUrl")));
  status->SetWindowText(cs(yes(value,"canRefresh")?"Review replacement opens recovery before any saved parts are reused.":"The original download cannot use this link now. Choose a new file, or leave this link for later."));controls();
 }
 void choose(const std::string& action){
  if(task.valid()||closing||handled||!displayed||displayed->is_null()||(action=="refresh"&&!yes(*displayed,"canRefresh")))return;
  CaptureReviewCommand command;command.action=CaptureReviewAction::Choose;command.choice=action;command.shown=displayed;choosing=true;closeError=readFailed=false;status->SetWindowText(L"Saving your choice...");send(std::move(command));
 }
 void requestClose(){
  if(closing)return;closeError=false;closing=true;task.cancelRead();if(status)status->SetWindowText(choosing?L"Finishing your choice...":L"Closing review...");controls();if(GetSafeHwnd()&&!task.valid())close(IDCANCEL);
 }
 void poll(){
  if(!task.ready())return;auto result=task.take();const bool wasChoice=choosing;choosing=false;
  if(result.resolved){close();return;}
  if(closing){if(wasChoice&&!result.error.empty()&&!result.handled){closing=false;closeError=true;render(std::move(result.view));readFailed=true;status->SetWindowText(cs(result.error+" The capture was kept. Retry or Close."));controls();return;}close(IDCANCEL);return;}
  if(result.cancelled){controls();return;}render(std::move(result.view));
  if(!result.error.empty()){readFailed=!result.handled;status->SetWindowText(cs(result.error+(result.handled?" Review download history before sending another copy.":" Retry details or choose again after reviewing the current information.")));}
  else if(result.changed&&!result.handled)status->SetWindowText(L"The original download changed again. Review these details, then choose again.");controls();
 }
public:
 void requestExit(){if(!closeError)requestClose();}
 CaptureReviewDialog(Manager& manager,const std::string& token,CWnd* owner):Form("Review captured download",654,383,owner),task(manager,token){
  accept=[this]{requestClose();};
  init=[this]{
   reason=label("",14,12,626,24);explanation=label("Reading the saved capture. The original download and its parts are preserved.",14,42,626,34);
   label("Originally selected",14,87,132);original=edit("",150,83,490,45,true,true);label("Current download",14,141,132);current=edit("",150,137,490,45,true,true);label("Captured address",14,195,132);fresh=edit("",150,191,490,45,true,true);status=label("Reading saved download...",14,251,626,43);
   useExisting=button("Review replacement...",14,308,181,[this]{choose("refresh");});newFile=button("Download new file...",205,308,175,[this]{choose("new");});discard=button("Discard captured link",390,308,162,[this]{choose("discard");});later=button("Later",562,308,78,[this]{requestClose();});retry=button("Retry details",14,349,132,[this]{read();});
   label("Later keeps the capture for recovery in UDM.",157,349,483,23);cancel=[this]{requestClose();};controls();if(!closing)send({});
  };
  pulse=[this]{poll();};afterInit=[this,owner]{if(closing&&!task.valid()){close(IDCANCEL);return;}showBrowserOwnedDialog(*this,owner);};
 }
};
