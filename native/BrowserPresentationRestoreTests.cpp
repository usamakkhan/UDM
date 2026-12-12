#include "BrowserPresentationRestoreTask.hpp"
#include "ExistingCaptureTarget.hpp"
#include "MediaAdmission.hpp"
#include <iostream>
using namespace udm;
static Json checks=Json::array();
static void check(bool value,const char* name){checks.push_back({{"name",name},{"passed",value}});if(!value)throw std::runtime_error(name);}
static bool ready(BrowserPresentationRestoreTask& task){const auto end=GetTickCount64()+5000;while(!task.ready()&&GetTickCount64()<end)Sleep(1);return task.ready();}
int wmain(int argc,wchar_t** argv){if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);std::string error;
 try{
  Manager manager(root/L"state");auto settings=manager.state["Settings"];settings["PrefetchFileInfo"]=false;settings["DownloadFolder"]=utf8((root/L"files").wstring());settings["CategoryFolders"]=false;manager.setSettings(settings);
  auto job=manager.add("https://example.invalid/owned.bin","","owned.bin","Main queue",true);job->data["Status"]="Complete";
  job->data["ProtectedRequest"]=protect(std::string(2*1024*1024,'x'));
  const Json offer={{"id",job->id()},{"kind","existing"},{"tokens",Json::array({"owned"})}};
  manager.state["BrowserCaptures"]={{"owned",{{"protocol",2},{"status","accepted"},{"id",job->id()},{"created",epoch()},{"owner","existing-reuse"},{"targetBinding",protect(mediaAdmissionDigest(existingCaptureTarget(*job)))},{"presentation",{{"id",job->id()},{"kind","existing"}}}}}};
  const auto original=job->data;const auto receipt=manager.state["BrowserCaptures"];BrowserPresentationRestoreTask task;std::atomic_bool waiting=false,offThread=false;const auto caller=GetCurrentThreadId();
  {
   Lock lock(manager.mutex);const auto began=GetTickCount64();check(task.start(manager,offer,{},[&](const char* phase){offThread=GetCurrentThreadId()!=caller;if(std::string(phase)=="waiting-model")waiting=true;}),"First restore owns one worker");
   check(GetTickCount64()-began<250,"Starting restore does not wait for the held model");check(!task.start(manager,offer),"A second start cannot replace the owned result");
   const auto end=GetTickCount64()+2000;while(!waiting&&GetTickCount64()<end)Sleep(1);check(waiting&&!task.ready(),"The worker waits behind the real held catalog");
  }
  check(ready(task),"Large protected-request validation completes");auto restored=task.take();check(restored.job==job&&restored.offer==offer&&!restored.cancelled&&offThread,"Exact original identity and tokens return from the worker");check(manager.state["BrowserCaptures"]==receipt&&job->data==original&&!fs::exists(job->target()),"Validation neither acknowledges nor changes the job or creates a file");
  {
   Lock lock(manager.mutex);waiting=false;task.start(manager,offer,{},[&](const char* phase){if(std::string(phase)=="waiting-model")waiting=true;});const auto end=GetTickCount64()+2000;while(!waiting&&GetTickCount64()<end)Sleep(1);check(waiting,"Cancellation fixture reached model wait");task.cancel();check(ready(task),"Cancellation wakes a waiting worker without releasing the catalog");auto cancelled=task.take();check(cancelled.cancelled&&!cancelled.job&&cancelled.offer==offer,"Cancelled reads retain token identity without presenting");
  }
  auto stale=offer;stale["tokens"].push_back("newer-unseen");task.start(manager,stale);check(ready(task),"Obsolete grouped token check completes");check(!task.take().job,"An obsolete group cannot claim the current presentation");
  job->data["Url"]="https://example.invalid/newer.bin";task.start(manager,offer);check(ready(task),"Changed target check completes");bool rejected=false;try{task.take();}catch(const std::exception&){rejected=true;}check(rejected,"Changed protected target is reported through the owned result");check(job->data["Url"]=="https://example.invalid/newer.bin"&&manager.state["BrowserCaptures"]==receipt,"Failure preserves newer intent and every receipt");
  job->data=original;task.start(manager,offer);check(ready(task)&&task.take().job==job,"Retry after consumed failure returns the original target");
  {Lock lock(manager.mutex);task.start(manager,offer);const auto began=GetTickCount64();task.finish();check(GetTickCount64()-began<250&&!task.valid(),"Finishing a waiting read cancels and joins without a catalog deadlock");}
  check(manager.jobs.size()==1&&!fs::exists(job->target()),"No duplicate transfer or output was created");manager.stop();
 }catch(const std::exception& failure){error=failure.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
