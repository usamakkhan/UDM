#include "BatchInitialTask.hpp"
#include <iostream>
using namespace udm;
template<class F>static bool until(F f){const auto end=GetTickCount64()+6000;while(!f()&&GetTickCount64()<end)Sleep(1);return f();}
int wmain(int argc,wchar_t** argv){
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 2;fs::create_directories(root);Json checks=Json::array();std::string error;const auto check=[&](bool value,const char* name){checks.push_back({{"name",name},{"passed",value}});if(!value)throw std::runtime_error(name);};
 try{
  Manager manager(root/L"catalog");manager.save();BatchInitialTask task;const auto read=[&](BatchInitialKind kind=BatchInitialKind::Initial,BatchInitialObserver observer={}){task.start(manager,{},std::move(observer),kind);if(!until([&]{return task.ready();}))throw std::runtime_error("Initial batch read deadline");return task.take();};
  const auto before=manager.snapshot();const auto disk=readText(manager.root/L"state.json");auto initial=read();check(initial.queues.roles==captureQueueChoiceView(manager.state["Queues"]).roles,"Prepared queue roles belong to the same captured catalog cohort");check(initial.error.empty()&&!initial.cancelled,"Initial batch preparation publishes an owned result");check(initial.settings==before["Settings"]&&initial.categories==manager.categories(),"Settings and categories are captured from the same catalog read");std::vector<std::string> names;for(const auto& queue:before["Queues"])names.push_back(str(queue,"Name"));check(initial.queues.names==names&&initial.queues.labels==queueDisplayLabels(before["Queues"]),"Stored queue identities and role/collision labels belong to that same cohort");check(manager.snapshot()==before&&readText(manager.root/L"state.json")==disk&&!manager.fileInfoDecisionPending,"Initial preparation changes no settings, jobs, catalog or command guard");
  manager.state["Settings"]["UserAgent"]="New owned preview agent";auto refresh=read(BatchInitialKind::Preview);check(str(refresh.settings,"UserAgent")=="New owned preview agent"&&initial.settings==before["Settings"],"Preview policy refresh observes current settings without mutating an older snapshot");check(refresh.categories.empty()&&refresh.queues.names.empty()&&refresh.queues.labels.empty(),"Preview-only preparation skips unused category and queue work");
  {
   std::promise<void> release;auto gate=release.get_future().share();std::atomic_bool held=false,waiting=false;std::thread writer([&]{Lock lock(manager.mutex);held=true;gate.wait();});struct Join{std::promise<void>& release;std::thread& worker;~Join(){try{release.set_value();}catch(...){}if(worker.joinable())worker.join();}}joined{release,writer};check(until([&]{return held.load();}),"A real writer holds Manager before the initial batch read");task.start(manager,{},[&](const char* point){if(std::string(point)=="waiting-model")waiting=true;});check(until([&]{return waiting.load();})&&!task.ready()&&held,"The initial reader returns without waiting for the catalog writer");bool duplicate=false;try{task.start(manager);}catch(...){duplicate=true;}check(duplicate,"An initial batch owner cannot start duplicate readers");task.cancelRead();check(until([&]{return task.ready();})&&task.take().cancelled&&held,"Cancellation joins acquisition before the external writer releases");release.set_value();writer.join();
  }
  manager.fileInfoDecisionPending=true;task.start(manager);Sleep(25);check(!task.ready(),"Another accepted command defers initial batch reading");task.finish();check(!task.valid()&&manager.fileInfoDecisionPending,"Cancelling the initial read never clears another command's guard");manager.fileInfoDecisionPending=false;
  for(unsigned iteration=0;iteration<20;++iteration){
   manager.fileInfoDecisionPending=true;unsigned waits=0;
   {auto observer=[&](const char* stage){if(std::string(stage)=="waiting-model"){++waits;manager.fileInfoDecisionPending=false;}};task.start(manager,{},observer);}
   check(until([&]{return task.ready();}),"A batch decision release before wait registration still settles");auto result=task.take();
   check(!result.cancelled&&result.error.empty()&&!result.settings.empty()&&waits==1,"The released batch read publishes its current options exactly once");
   manager.fileInfoDecisionPending=true;
   {auto observer=[&](const char* stage){if(std::string(stage)=="waiting-model")task.cancelRead();};task.start(manager,{},observer);}
   check(until([&]{return task.ready();})&&task.take().cancelled&&manager.fileInfoDecisionPending,"Pre-wait batch cancellation preserves foreign accepted ownership");manager.fileInfoDecisionPending=false;
  }
  {
   BatchInitialTask reusable; auto retired=std::make_unique<Manager>(root/L"retired-batch-owner");reusable.start(*retired);
   check(until([&]{return reusable.ready();}),"A separate batch manager publishes its owned read");auto value=reusable.take();check(value.error.empty()&&!value.settings.empty(),"The retired-manager probe publishes valid options");
   retired.reset();reusable.cancelRead();reusable.finish();reusable.finish();
  }
  auto failed=read(BatchInitialKind::Initial,[](const char* point){if(std::string(point)=="before-read")throw std::runtime_error("Owned initial batch failure");});check(failed.error=="Owned initial batch failure"&&!task.valid(),"Read errors are returned with their worker consumed");check(read().error.empty(),"The same owner can retry initial preparation after a read failure");std::atomic_bool notified=false;task.start(manager,[&]{notified=true;throw std::runtime_error("Owned initial notification failure");});check(until([&]{return notified.load();})&&task.ready()&&task.take().error.empty(),"Notification failure cannot undo the published cohort");task.finish();task.finish();check(!task.valid()&&!manager.fileInfoDecisionPending,"Repeated cleanup leaves no reader or accepted ownership behind");manager.stop();
 }catch(const std::exception& failure){error=failure.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
