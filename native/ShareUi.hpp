#pragma once
#include "ProductLinkTask.hpp"
namespace udm {
using ProductLinkOpener=std::function<void(HWND,const std::string&)>;
using ProductLinkCopier=std::function<void(HWND,const std::wstring&)>;
inline void showShareDialog(CWnd* owner,ProductLinkOpener opener={},ProductLinkCopier copier=copyProductLink){
 ProductLinkTask linkTask;bool closing=false,failurePending=false;std::string launchError;
 Form dialog("Tell a friend",425,152,owner);CWnd *status=nullptr,*copy=nullptr,*email=nullptr,*close=nullptr;
 const auto controls=[&]{if(copy)copy->EnableWindow(!closing);if(email)email->EnableWindow(!closing&&!linkTask.valid());if(close){close->SetWindowText(closing?(failurePending?L"Close":L"Closing..."):L"Close");close->EnableWindow(!closing||failurePending);}if(failurePending&&status)status->SetWindowText(cs(launchError));};
 const auto finishClose=[&]{if(closing&&!linkTask.valid()&&!failurePending)dialog.close();};
 const auto requestClose=[&]{if(closing&&!failurePending)return;closing=true;failurePending=false;if(linkTask.valid())status->SetWindowText(L"Waiting for Windows to open the email draft...");controls();finishClose();};
 dialog.accept=requestClose;dialog.cancel=requestClose;
 dialog.init=[&]{
  dialog.label("Share UDM Download Manager",13,12,399);auto address=dialog.edit(productHome,13,39,399,23,true);
  status=dialog.label("Copy the project link or open a draft in your email app.",13,76,399,31);
  copy=dialog.button("Copy link",13,113,110,[&]{if(closing)return;copier(dialog.GetSafeHwnd(),wide(productHome));status->SetWindowText(L"Project link copied.");});
  email=dialog.button("Email...",133,113,110,[&]{
   if(closing||linkTask.valid())return;
   if(opener){opener(dialog.GetSafeHwnd(),productShareMail);status->SetWindowText(L"Email draft opened. Review it in your email app.");return;}
#ifdef UDM_TOOLBAR_COMPONENT_TEST
   linkTask.start(productShareMail,dialog.taskNotifier(),productLinkTestLauncher);
#else
   linkTask.start(productShareMail,dialog.taskNotifier());
#endif
   launchError.clear();status->SetWindowText(L"Opening an email draft...");controls();
  });
  close=dialog.button("Close",302,113,110,requestClose);address->SendMessage(EM_SETSEL,0,-1);controls();
 };
 dialog.pulse=[&]{if(linkTask.ready()){auto result=linkTask.take();launchError=std::move(result.error);failurePending=closing&&!launchError.empty();status->SetWindowText(cs(launchError.empty()?"Email draft opened. Review it in your email app.":launchError));controls();}finishClose();};
 try{dialog.DoModal();}catch(...){linkTask.finish();throw;}linkTask.finish();
}
}
