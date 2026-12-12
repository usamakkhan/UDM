#include "ProgressCloseTask.hpp"
#include <iostream>
using namespace udm;
template<class F>static bool until(F ready){const auto end=GetTickCount64()+6000;while(!ready()&&GetTickCount64()<end)Sleep(1);return ready();}
int wmain(int argc,wchar_t** argv){
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 2;fs::create_directories(root);Json checks=Json::array();std::string error;
 const auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{
  Manager manager(root/L"catalog");auto job=std::make_shared<Job>(Json{{"Id",guid()},{"Url","https://close.test/private.bin"},{"FileName","private.bin"},{"Folder",utf8((root/L"files").native())},{"Status","Complete"}});manager.jobs.push_back(job);manager.save();const auto saved=readText(manager.root/L"state.json");const auto before=manager.snapshot();
  const auto now=std::chrono::steady_clock::now();
  check(!captureProgressClose(*job,now).closeAfter,"A regular completed download needs no opening-rate display interval");
  job->prefetchConfirmedAt=now-std::chrono::seconds(1);auto initial=captureProgressClose(*job,now);
  check(initial.closeAfter==now+std::chrono::seconds(2)&&job->prefetchPeakDisplayUntil==initial.closeAfter,"A recent confirmed prefetch receives exactly the existing two-second display interval");
  check(captureProgressClose(*job,now+std::chrono::seconds(1)).closeAfter==initial.closeAfter,"Repeated close preparation cannot extend an existing interval");
  check(!captureProgressClose(*job,now+std::chrono::seconds(2)).closeAfter,"An elapsed interval does not become a new two-second delay");
  job->prefetchPeakDisplayUntil.reset();job->prefetchConfirmedAt=now-std::chrono::seconds(10);check(!captureProgressClose(*job,now).closeAfter,"The existing ten-second recent-prefetch boundary stays exclusive");
  job->prefetchConfirmedAt.reset();
  {
   ProgressCloseTask task;std::atomic_uint notices=0;check(task.start(manager,job,[&]{++notices;}),"Start one owned optional progress-close snapshot");check(!task.start(manager,job),"An unconsumed close request cannot be overwritten");check(until([&]{return task.ready();}),"The owned snapshot completes");auto result=task.take();check(!result.cancelled&&!result.closeAfter&&!task.valid(),"An ordinary close returns no invented prefetch deadline and consumes its receipt");check(notices==1,"One completed snapshot issues one owned UI wake");
  }
  for(bool cancel:{false,true}){
   std::promise<void> entered,release;auto gate=release.get_future().share();auto ready=entered.get_future();std::thread writer([&]{Lock lock(manager.mutex);entered.set_value();gate.wait();});
   struct Release{std::promise<void>& release;std::thread& writer;~Release(){try{release.set_value();}catch(...){}if(writer.joinable())writer.join();}}cleanup{release,writer};
   check(ready.wait_for(std::chrono::seconds(3))==std::future_status::ready,"A real foreign writer owns the catalog before the request");ProgressCloseTask task;std::atomic_bool waiting=false;const auto began=GetTickCount64();task.start(manager,job,{},[&](const char* stage){if(std::string(stage)=="waiting-model")waiting=true;});
   check(GetTickCount64()-began<250&&until([&]{return waiting.load();})&&!task.ready(),"The requester returns while its worker waits for catalog ownership");
   if(cancel){task.cancel();check(until([&]{return task.ready();}),"Cancellation wakes the native model wait before the writer releases");auto result=task.take();check(result.cancelled&&!result.closeAfter,"Cancelled work cannot invent a closing deadline");}
   else{release.set_value();writer.join();check(until([&]{return task.ready();}),"Releasing the model wakes the existing request without a polling timeout");auto result=task.take();check(!result.cancelled&&!result.closeAfter,"The released writer yields one ordinary-close result");}
  }
  {
   job->prefetchPeakDisplayUntil.reset();job->prefetchConfirmedAt=std::chrono::steady_clock::now();manager.fileInfoDecisionPending=true;ProgressCloseTask task;const auto began=std::chrono::steady_clock::now();task.start(manager,job);check(until([&]{return task.ready();}),"A foreign durable-decision flag does not block this transient display-only snapshot");auto result=task.take();const auto ended=std::chrono::steady_clock::now();check(result.closeAfter&&*result.closeAfter>=began+std::chrono::seconds(2)&&*result.closeAfter<=ended+std::chrono::seconds(2),"The asynchronous path preserves the same interval at its actual model snapshot");check(manager.fileInfoDecisionPending,"The optional display read does not acquire or release another decision");manager.fileInfoDecisionPending=false;
  }
  {
   ProgressCloseTask task;task.start(manager,job,{},[](const char*){throw std::runtime_error("Owned close snapshot failure");});check(until([&]{return task.ready();}),"An advisory failure settles its future");bool failed=false;try{task.take();}catch(const std::exception& e){failed=std::string(e.what())=="Owned close snapshot failure";}check(failed&&!task.valid(),"A failed optional snapshot is acknowledged without a stale result");check(task.start(manager,job)&&until([&]{return task.ready();}),"The owner can read again after an acknowledged failure");task.take();
  }
  check(manager.snapshot()==before&&readText(manager.root/L"state.json")==saved,"Display deadlines change neither the persistent model nor its saved catalog");manager.stop();
 }catch(const std::exception& e){error=e.what();}
 const bool passed=error.empty();atomicText(root/L"results.json",Json{{"passed",passed},{"checks",checks},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks\n";return passed?0:1;
}
