#pragma once
#include "Updates.hpp"
#include "UpdateManifest.hpp"
#include "PublishedReleaseTask.hpp"
namespace udm {
// Only the explicit Download action hands a verified setup to UDM's transfer.
inline void showUpdateAvailableDialog(CWnd* owner,const UpdateManifest& manifest,const Json& settings,std::function<void(const Json&)> saveSettings,std::function<void()> download){
 ShellAddressTask pageTask;bool closing=false,pageFailurePending=false;
 Form dialog("Update available",330,122,owner);dialog.dialogUnits=true;
 CWnd *startup=nullptr,*notes=nullptr,*status=nullptr,*install=nullptr,*skip=nullptr,*later=nullptr;
 const auto persist=[&](const std::string& version){auto next=settings;if(startup)next["CheckForUpdates"]=dialog.checked(startup);if(!version.empty())next["SkippedUpdateVersion"]=version;saveSettings(next);};
 const auto controls=[&]{const bool idle=!closing&&!pageTask.valid();if(notes)notes->EnableWindow(idle);if(install)install->EnableWindow(idle);if(skip)skip->EnableWindow(idle);if(later){later->SetWindowText(closing?(pageFailurePending?L"Close":L"Closing..."):L"Later");later->EnableWindow(!closing||pageFailurePending);}};
 const auto finishClose=[&]{if(closing&&!pageTask.valid()&&!pageFailurePending){try{persist("");dialog.close();}catch(...){closing=false;controls();throw;}}};
 const auto requestClose=[&]{if(closing&&!pageFailurePending)return;closing=true;pageFailurePending=false;if(pageTask.valid())status->SetWindowText(L"Waiting for the browser handoff...");controls();finishClose();};
 dialog.cancel=requestClose;
 dialog.init=[&]{
  dialog.label("UDM "+manifest.version+" is available. Installed version: "+std::string(currentProductVersion)+".",10,8,310,10);
  dialog.label("The setup ("+bytes((double)manifest.setupSize)+(manifest.published.empty()?"":", published "+manifest.published)+") is downloaded by UDM, checked against the signed manifest and its publisher signature, and then started. UDM closes while it installs.",10,22,310,30);
  status=dialog.label("",115,55,205,18);
  if(!manifest.notes.empty())notes=dialog.link("Release notes",10,58,100,[&]{if(closing||pageTask.valid())return;startRefreshPageHandoff(dialog,pageTask,manifest.notes);status->SetWindowText(L"Opening release notes...");controls();});
  startup=dialog.check("Check for updates at startup",yes(settings,"CheckForUpdates",true),10,76,160,10);
  install=dialog.button("Download and install",10,98,96,[&]{if(closing||pageTask.valid())return;persist("");dialog.close();download();});dialog.defaultButton(install);
  skip=dialog.button("Skip this version",112,98,86,[&]{if(closing||pageTask.valid())return;persist(manifest.version);dialog.close();});
  later=dialog.button("Later",204,98,56,requestClose);controls();
 };
 dialog.pulse=[&]{if(pageTask.ready()){auto result=pageTask.take();if(!result.error.empty()){status->SetWindowText(cs(result.error));pageFailurePending=closing;}else status->SetWindowText(L"");controls();}finishClose();};
 try{dialog.DoModal();}catch(...){pageTask.finish();throw;}pageTask.finish();
}
inline void showUpdateDialog(CWnd* owner,const Json& settings,ReleaseLoader loader={}){
 if(!loader)loader=[settings](const Cancel& cancel){return fetchPublishedRelease(settings,cancel);};
 PublishedReleaseTask checkTask;ShellAddressTask pageTask;bool closing=false,pageFailurePending=false;
 Form dialog("Check for updates",430,170,owner);CWnd *status=nullptr,*retry=nullptr,*open=nullptr,*close=nullptr;std::string page,releaseStatus;
 const auto controls=[&]{const bool idle=!closing&&!checkTask.valid()&&!pageTask.valid();if(retry)retry->EnableWindow(idle);if(open)open->EnableWindow(idle&&!page.empty());if(close){close->SetWindowText(closing?(pageFailurePending?L"Close":L"Closing..."):L"Close");close->EnableWindow(!closing||pageFailurePending);}};
 const auto finishClose=[&]{if(closing&&!checkTask.valid()&&!pageTask.valid()&&!pageFailurePending)dialog.close();};
 const auto requestClose=[&]{if(closing&&!pageFailurePending)return;closing=true;pageFailurePending=false;checkTask.cancel();status->SetWindowText(pageTask.valid()?L"Waiting for the browser handoff...":L"Canceling the update check...");controls();finishClose();};
 const auto start=[&]{if(closing||checkTask.valid()||pageTask.valid())return;page.clear();releaseStatus.clear();status->SetWindowText(L"Checking published UDM releases...");checkTask.start(loader,dialog.taskNotifier());controls();};
 dialog.cancel=requestClose;
 dialog.init=[&]{
  dialog.label(std::string("Installed version: ")+currentProductVersion,13,12,404);status=dialog.label("",13,42,404,63);
  retry=dialog.button("Check again",13,125,106,start);
  open=dialog.button("Open release page",129,125,163,[&]{if(closing||checkTask.valid()||pageTask.valid()||page.empty())return;startRefreshPageHandoff(dialog,pageTask,page);status->SetWindowText(L"Opening release page...");controls();});
  close=dialog.button("Close",302,125,115,requestClose);start();
 };
 dialog.pulse=[&]{
  if(checkTask.ready()){
   auto result=checkTask.take();
   if(!closing){
    if(result.cancelled||!result.error.empty()){status->SetWindowText(cs("Could not check for updates.\r\n"+(result.error.empty()?std::string("The update check was canceled or timed out."):result.error)));page.clear();}
    else{page=std::move(result.release.page);releaseStatus=result.release.newer?"UDM "+result.release.version+" is available. Open its release page to review and download it.":"No newer stable release was found. Latest published version: "+result.release.version+".";status->SetWindowText(cs(releaseStatus));}
   }
  }
  if(pageTask.ready()){auto result=pageTask.take();if(!result.error.empty()){status->SetWindowText(cs(result.error));pageFailurePending=closing;}else if(!closing)status->SetWindowText(cs(releaseStatus));}
  controls();finishClose();
 };
 try{dialog.DoModal();}catch(...){checkTask.finish();pageTask.finish();throw;}checkTask.finish();pageTask.finish();
}
}
