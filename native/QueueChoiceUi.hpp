// Included inside udm after Form, prompt and queueNames.
inline std::string queueChoiceNamePrompt(CWnd* parent){
 Form dialog(utf8(queueChoiceText("create")),380,95,parent);std::string result;
 dialog.init=[&]{
  auto name=dialog.label(utf8(queueChoiceText("name")),10,12,48);auto input=dialog.edit("",60,9,309);
  dialog.accept=[&dialog,&result,input]{result=trim(text(input));if(result.empty()||result.size()>80)throw std::runtime_error(utf8(queueChoiceText("invalid-name")));dialog.close();};
  auto ok=dialog.button(utf8(queueChoiceText("ok")),205,58,78,dialog.accept);auto cancel=dialog.button(utf8(queueChoiceText("cancel")),291,58,78,[&dialog]{dialog.close(IDCANCEL);});
  dialog.pulse=[&dialog,name,ok,cancel,locale=activeUiLocale()]()mutable{const auto next=activeUiLocale();if(locale==next)return;locale=next;dialog.SetWindowText(queueChoiceText("create",next));name->SetWindowText(queueChoiceText("name",next));ok->SetWindowText(queueChoiceText("ok",next));cancel->SetWindowText(queueChoiceText("cancel",next));};input->SetFocus();
 };return dialog.DoModal()==IDOK?result:"";
}
inline std::optional<DownloadQueueChoice> chooseDownloadQueue(CWnd* owner,Manager& manager,std::string initial,bool start=false,const std::function<bool(CWnd*)>& schedule={},const QueueChoiceView* prepared=nullptr){
 QueueChoiceTask task;DownloadQueueChoice choice{initial,start};QueueChoiceView choices;std::vector<std::string> original;bool loaded=false;CWnd* retry=nullptr;std::function<void()> begin;
 enum class Phase {Reading,Ready,Unavailable};Phase phase=Phase::Reading;
 Form dialog(utf8(queueChoiceText("title")),161,schedule?108:89,owner);dialog.dialogUnits=true;dialog.pulsePeriod=40;
 dialog.init=[&]{
  auto label=dialog.label(utf8(queueChoiceText("reading")),7,7,143);auto queue=dialog.queueCombo(choices.names,QueueLabels{},initial,7,18,126);
  auto create=dialog.button("+",138,17,16,[&,queue]{if(!loaded)return;auto name=queueChoiceNamePrompt(&dialog);if(name.empty())return;for(const auto& value:choices.names)if(lower(value)==lower(name))throw std::runtime_error(utf8(queueChoiceText("duplicate")));choices.names.push_back(name);choices.labels[name]=name;const auto labels=queueChoiceLabels(choices);queue->addQueue(name,queueDisplayLabel(labels,name));queue->selectQueue(name);});
  auto run=dialog.check(utf8(queueChoiceText("run")),start,7,34,147);auto remember=dialog.check(utf8(queueChoiceText("remember")),false,7,74,147);
  dialog.accept=[&,queue,run,remember]{if(!loaded)return;choice.name=queue->queueName();if(choice.name.empty())throw std::runtime_error(utf8(queueChoiceText("choose")));choice.start=dialog.checked(run);choice.dontAsk=dialog.checked(remember);choice.create=std::find(original.begin(),original.end(),choice.name)==original.end();dialog.close();};
  auto ok=dialog.button(utf8(queueChoiceText("ok")),55,53,50,dialog.accept);dialog.defaultButton(ok);
  dialog.cancel=[&]{task.cancelRead();dialog.close(IDCANCEL);};auto cancel=dialog.button(utf8(queueChoiceText("cancel")),111,53,43,dialog.cancel);
  CWnd* scheduleButton=nullptr;if(schedule)scheduleButton=dialog.button(utf8(queueChoiceText("schedule")),7,90,64,[&]{if(loaded&&schedule(&dialog))dialog.close(IDCANCEL);});
  const auto enable=[=](bool enabled){for(auto control:std::vector<CWnd*>{queue,create,run,remember,ok,scheduleButton})if(control)control->EnableWindow(enabled);};
  const auto phaseText=[&]{return queueChoiceText(phase==Phase::Ready?"ready":phase==Phase::Unavailable?"unavailable":"reading");};
  const auto failed=[&,label]{phase=Phase::Unavailable;label->SetWindowText(queueChoiceText("unavailable"));retry->ShowWindow(SW_SHOW);};
  begin=[&,enable,label,failed]{enable(false);retry->ShowWindow(SW_HIDE);phase=Phase::Reading;label->SetWindowText(queueChoiceText("reading"));try{
#ifdef UDM_TOOLBAR_COMPONENT_TEST
   task.start(manager,dialog.taskNotifier(),queueChoiceTestObserver);
#else
   task.start(manager,dialog.taskNotifier());
#endif
  }catch(const std::exception&){failed();}};
  retry=dialog.button(utf8(queueChoiceText("retry")),schedule?82:7,schedule?90:53,schedule?72:43,[&]{if(!loaded&&!task.valid())begin();});retry->ShowWindow(SW_HIDE);
  auto labelsLocale=std::make_shared<UiLocale>(activeUiLocale());
  const auto populate=[&,queue,label,enable,labelsLocale](const QueueChoiceView& view){choices=view;original=choices.names;QueueLabels translated;const auto locale=activeUiLocale();const auto& labels=locale==UiLocale::English?choices.labels:(translated=queueChoiceLabels(choices,locale));for(const auto& name:choices.names)queue->addQueue(name,queueDisplayLabel(labels,name));if(!queue->selectQueue(initial)&&queue->GetCount()>0)queue->SetCurSel(0);*labelsLocale=locale;loaded=true;phase=Phase::Ready;label->SetWindowText(queueChoiceText("ready",locale));enable(true);retry->ShowWindow(SW_HIDE);};
  auto refresh=[&,label,queue,run,remember,ok,cancel,scheduleButton,phaseText,labelsLocale,locale=activeUiLocale()]()mutable{
   const auto next=activeUiLocale();if(locale!=next){locale=next;dialog.SetWindowText(queueChoiceText("title",next));label->SetWindowText(phaseText());run->SetWindowText(queueChoiceText("run",next));remember->SetWindowText(queueChoiceText("remember",next));ok->SetWindowText(queueChoiceText("ok",next));cancel->SetWindowText(queueChoiceText("cancel",next));retry->SetWindowText(queueChoiceText("retry",next));if(scheduleButton)scheduleButton->SetWindowText(queueChoiceText("schedule",next));}
   if(loaded&&*labelsLocale!=next&&!queue->GetDroppedState()&&queue->relabelQueues(queueChoiceLabels(choices,next)))*labelsLocale=next;
  };
  dialog.pulse=[&,populate,failed,refresh]()mutable{refresh();if(!task.ready())return;auto result=task.take();if(result.cancelled){dialog.cancel();return;}if(!result.error.empty()){failed();return;}populate(result.view);};
  if(prepared)populate(*prepared);else begin();
 };const auto result=dialog.DoModal();task.finish();if(result!=IDOK)return std::nullopt;return choice;
}
