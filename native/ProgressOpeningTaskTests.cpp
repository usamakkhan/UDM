#include "ProgressOpeningTask.hpp"
#include <iostream>
using namespace udm;
template<class F>static bool until(F ready){const auto end=GetTickCount64()+6000;while(!ready()&&GetTickCount64()<end)Sleep(1);return ready();}
int wmain(int argc,wchar_t** argv){
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 2;fs::create_directories(root);Json checks=Json::array();std::string error;
 const auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{
  Manager manager(root/L"catalog");auto settings=manager.state["Settings"];settings["ProgressStartMode"]="Small size";manager.setSettings(settings);
  auto job=manager.add("https://opening.test/owned.bin",utf8((root/L"files").native()),"owned.bin","Main queue",true);job->data["LimitKbps"]=123;job->data["QueueOrigin"]=true;manager.save();
  const auto before=manager.snapshot();const auto saved=readText(manager.root/L"state.json");
  auto warm=tryProgressOpening(manager,job);check(warm&&warm->view&&warm->view->job==job&&!warm->cancelled,"An uncontended opening has an immediate immutable view");
  auto view=warm->view;check(view->target==job->target()&&view->limit==123&&view->persistentLimit&&view->queueOrigin&&str(view->preferences,"ProgressStartMode")=="Small size","One view contains the current target, persistent limiter, queue and presentation preferences");
  check(!view->menu.complete&&!view->menu.canOpen&&!view->menu.recording,"The same snapshot supplies the initial menu without UI model reads");
  job->sessionLimit=456;auto session=tryProgressOpening(manager,job);check(session&&session->view->limit==456&&!session->view->persistentLimit,"A session limiter takes precedence without changing the saved limiter");job->sessionLimit.reset();
  check(manager.snapshot()==before&&readText(manager.root/L"state.json")==saved,"Warm metadata capture neither modifies nor saves the model");
  {
   ProgressOpeningTask task;std::atomic_uint notices=0;const auto caller=GetCurrentThreadId();std::atomic_bool worker=false;
   check(task.start(manager,job,[&]{++notices;},[&](const char* stage){if(std::string(stage)=="before-read")worker=GetCurrentThreadId()!=caller;}),"Start one owned progress-opening snapshot");check(!task.start(manager,job),"An unfinished snapshot cannot be replaced");check(until([&]{return task.ready();}),"The owned snapshot settles");auto result=task.take();check(result.view&&worker&&notices==1&&!task.valid(),"The worker publishes one snapshot and one native wake before joining");
  }
  for(bool cancel:{false,true}){
   std::promise<void> entered,release;auto gate=release.get_future().share();auto ready=entered.get_future();std::thread writer([&]{Lock lock(manager.mutex);entered.set_value();gate.wait();if(!cancel){job->data["Folder"]=utf8((root/L"current-\u03a9").native());job->data["FileName"]=u8"current-\u03a9.bin";job->data["LimitKbps"]=789;manager.state["Settings"]["ProgressStartMode"]="Don't show";}});
   struct Cleanup{std::promise<void>& release;std::thread& writer;~Cleanup(){try{release.set_value();}catch(...){}if(writer.joinable())writer.join();}}cleanup{release,writer};
   check(ready.wait_for(std::chrono::seconds(3))==std::future_status::ready,"A foreign catalog writer is held before opening preparation");check(!tryProgressOpening(manager,job),"The immediate opening path reports contention without waiting");
   ProgressOpeningTask task;std::atomic_bool waiting=false;const auto began=GetTickCount64();task.start(manager,job,{},[&](const char* stage){if(std::string(stage)=="waiting-model")waiting=true;});check(GetTickCount64()-began<250&&until([&]{return waiting.load();})&&!task.ready(),"The opening caller returns while its owned reader waits on the model");
   if(cancel){task.cancel();check(until([&]{return task.ready();}),"Cancellation wakes the native catalog wait without releasing its foreign owner");auto result=task.take();check(result.cancelled&&!result.view,"A cancelled opening cannot publish stale progress metadata");}
   else{release.set_value();writer.join();check(until([&]{return task.ready();}),"The existing reader resumes when the writer releases");auto result=task.take();check(result.view&&result.view->target==job->target()&&result.view->limit==789&&str(result.view->preferences,"ProgressStartMode")=="Don't show","The released read captures the new Unicode target, limiter and latest presentation policy");}
  }
  check(view->target.filename()==L"owned.bin"&&view->limit==123&&str(view->preferences,"ProgressStartMode")=="Small size","An earlier view remains immutable after later catalog changes");
  {
   ProgressOpeningTask task;task.start(manager,job,{},[](const char* stage){if(std::string(stage)=="captured")throw std::runtime_error("Owned opening failure");});check(until([&]{return task.ready();}),"A failure after the model is released settles its result");bool failed=false;try{task.take();}catch(const std::exception& e){failed=std::string(e.what())=="Owned opening failure";}check(failed&&!task.valid(),"An owned read error is explicit and cannot invent a view");check(task.start(manager,job)&&until([&]{return task.ready();})&&task.take().view,"An acknowledged failure leaves the owner reusable");
  }
  {
   manager.fileInfoDecisionPending=true;ProgressOpeningTask task;task.start(manager,job);check(until([&]{return task.ready();})&&task.take().view&&manager.fileInfoDecisionPending,"An advisory read preserves a foreign durable-decision flag");manager.fileInfoDecisionPending=false;
  }
  {
   job->data["Status"]="Complete";job->data.erase("ScanResult");auto ready=tryProgressOpening(manager,job);check(ready&&ready->view->menu.complete&&ready->view->menu.canOpen,"Completed menu eligibility uses the same existing downloaded-file policy");
   job->data["ScanResult"]={{"Status","Pending"}};auto scan=tryProgressOpening(manager,job);check(scan&&!scan->view->menu.canOpen,"Pending scanning remains ineligible for Open in the prepared menu");
   job->data["Status"]="Paused";job->data["LiveRecording"]=true;job->data["LiveSaveReady"]=true;auto live=tryProgressOpening(manager,job);check(live&&live->view->menu.recording&&!live->view->menu.saving&&live->view->menu.recordingCanResume,"A live recording preserves its prepared menu actions");job->data["LiveStopRequested"]=true;auto sealing=tryProgressOpening(manager,job);check(sealing&&sealing->view->menu.saving,"A retained live save stays distinct from ordinary recording");
  }
  manager.jobs.clear();auto removed=tryProgressOpening(manager,job);check(removed&&!removed->view&&!removed->cancelled,"A removed job produces no progress window snapshot");ProgressOpeningTask task;task.start(manager,job);check(until([&]{return task.ready();})&&!task.take().view,"The asynchronous path also rejects a removed download");manager.stop();
 }catch(const std::exception& e){error=e.what();}
 const bool passed=error.empty();atomicText(root/L"results.json",Json{{"passed",passed},{"checks",checks},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks\n";return passed?0:1;
}
