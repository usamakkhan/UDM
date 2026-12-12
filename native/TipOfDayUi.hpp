#pragma once
#include "TipOfDayTask.hpp"
#include "Localization.hpp"
namespace udm {
inline const std::vector<std::string>& tipOfDayTexts(){
 static const std::vector<std::string> tips={
  "Double-click a completed download to open its properties. You can change this behavior from the download context menu.",
  "Use Downloads > Speed Limiter to turn the limit off without forgetting your chosen rate.",
  "Pause All keeps progress windows open. Stop All stops transfers and closes unfinished progress windows.",
  "An expired address can be replaced through Refresh download address. Review the new link before resuming saved parts.",
  "Use Downloads > Start queue to run a named queue. Scheduler lets you configure its times and parallel downloads.",
  "Press Ctrl+F to find a download and F3 to find the next match.",
  "View > Customize URL List lets you choose the columns shown in the download list.",
  "Backup and recovery is under Tasks > Export. Pause active transfers before opening it."
 };return tips;
}
inline std::string localizedTipText(size_t index){return utf8(uiText("tip.body."+std::to_string(index),wide(tipOfDayTexts().at(index)).c_str()));}
class TipOfDayDialog:public Form {
 Manager& manager;TipOfDayTask task;size_t index=0;bool loaded=false,closing=false;
 CWnd *body=nullptr,*startup=nullptr,*next=nullptr,*done=nullptr;std::function<void(const char*)> observer;
 void enable(){startup->EnableWindow(loaded&&!task.valid());next->EnableWindow(!task.valid()&&!closing);done->EnableWindow(!task.saving()&&!closing);}
 void read(){if(task.valid())return;task.start(manager,{},taskNotifier(),observer);body->SetWindowText(uiText("tip.loading",L"Loading tip..."));next->SetWindowText(uiText("tip.next",L"&Next Tip"));enable();}
 void finishTip(){
  if(task.saving()||closing)return;
  if(task.valid()){closing=true;task.cancelRead();enable();return;}
  if(!loaded){close(IDCANCEL);return;}
  task.start(manager,TipOfDayDraft{checked(startup),(index+1)%tipOfDayTexts().size()},taskNotifier(),observer);body->SetWindowText(uiText("tip.saving",L"Saving tip preferences..."));enable();
 }
 void poll(){
  if(!task.ready())return;auto result=task.take();
  if(result.saved){close();return;}if(closing||result.cancelled){close(IDCANCEL);return;}
  if(!result.error.empty()){body->SetWindowText(cs(utf8(loaded?uiText("tip.save-error",L"Tip preferences could not be saved."):uiText("tip.read-error",L"Tip settings could not be loaded."))+"\n\n"+utf8(loaded?uiText("tip.save-retry",L"Click Close to retry saving."):uiText("tip.read-retry",L"Click Retry to load tips, or Close to leave."))));if(!loaded)next->SetWindowText(uiText("tip.retry",L"&Retry"));enable();return;}
  loaded=true;index=result.value.next%tipOfDayTexts().size();startup->SendMessage(BM_SETCHECK,result.value.startup?BST_CHECKED:BST_UNCHECKED);body->SetWindowText(cs(localizedTipText(index)));enable();
 }
public:
 TipOfDayDialog(Manager& source,CWnd* owner,std::function<void(const char*)> observe={}):Form(utf8(uiText("tip.title",L"Tip of the Day")),253,164,owner),manager(source),observer(std::move(observe)){
  dialogUnits=true;init=[this]{control(L"STATIC","",SS_ETCHEDFRAME,9,11,232,123);auto art=control(L"STATIC","",SS_ICON|SS_CENTERIMAGE,17,17,23,26);art->SendMessage(STM_SETICON,(WPARAM)AfxGetApp()->LoadIcon(1));
   label(utf8(uiText("tip.heading",L"Did you know...")),55,29,168,12);body=label(utf8(uiText("tip.loading",L"Loading tip...")),28,57,196,66);startup=check(utf8(uiText("tip.startup",L"&Show Tips on StartUp")),true,12,146,101,10);
   next=button(utf8(uiText("tip.next",L"&Next Tip")),121,143,54,[this]{if(task.valid())return;if(!loaded){read();return;}index=(index+1)%tipOfDayTexts().size();body->SetWindowText(cs(localizedTipText(index)));},14);
   done=button(utf8(uiText("tip.close",L"&Close")),183,143,54,[this]{finishTip();},14);defaultButton(done);read();
  };accept=cancel=[this]{finishTip();};pulse=[this]{poll();};
 }
 ~TipOfDayDialog(){task.finish();}
};
}
