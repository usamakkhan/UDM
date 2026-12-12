#include "FileInfoDisplayTask.hpp"
#include "FileInfoLoadingView.hpp"
#include "FileInfoPrefetchTask.hpp"
#include "FileInfoDecision.hpp"
#include "MediaPublication.hpp"
#include <future>
#include <iostream>
using namespace udm;
template<class F>static bool until(F ready){const auto end=GetTickCount64()+8000;while(!ready()&&GetTickCount64()<end)Sleep(1);return ready();}
struct SignalRelease {std::promise<void>& promise;~SignalRelease(){try{promise.set_value();}catch(...) {}}};
#include "FileInfoSizeFixture.hpp"
int wmain(int argc,wchar_t** argv){
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 2;fs::create_directories(root);Json checks=Json::array();std::string error;
 const auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{
  Manager manager(root/L"catalog");manager.state["Settings"]["PrefetchFileInfo"]=true;manager.state["Settings"]["CategoryFolders"]=false;
  auto job=manager.add("http://127.0.0.1:1/held.bin",utf8((root/L"files").native()),"held.bin","Main queue",true);
  {
   std::atomic_uint reads=0,wakes=0;FileInfoDisplayTask task([&]{++wakes;},[&](const char* stage){if(std::string(stage)=="captured")++reads;});
   check(task.request(manager,job,false)&&until([&]{return task.take().snapshot!=nullptr;}),"A single request establishes the owned display and notification subscription");
   {Lock lock(manager.mutex);job->data["Size"]=98317;job->data["ResponseFileName"]="response.bin";manager.prefetchReadSignal().wakeWaiters();}
   check(until([&]{auto view=task.take().snapshot;return view&&num(view->data,"Size",-1)==98317&&str(view->data,"ResponseFileName")=="response.bin";}),"Response metadata reaches the display from a native signal without another request");
   Cancel cancel;{Lock lock(manager.mutex);job->data["ConfirmationPending"]=true;}
   {ScopedAssembledPrefetchSize assembled(manager,*job,cancel,59201);
    check(until([&]{auto view=task.take().snapshot;return view&&view->assembledOutputSize==59201;}),"The production assembled-file size announcement wakes an idle display");
   }
   check(until([&]{auto view=task.take().snapshot;return view&&view->assembledOutputSize==-1;}),"Retiring the assembled size removes it without a cadence tick");
   {Lock lock(manager.mutex);job->data["PrefetchedFinalSize"]=59201;job->data["MediaPhase"]="Waiting for confirmation";manager.prefetchReadSignal().wakeWaiters();}
   check(until([&]{auto view=task.take().snapshot;return view&&num(view->data,"PrefetchedFinalSize",-1)==59201;}),"Verified final-size metadata is delivered by the same owned subscription");
   check(until([&]{auto view=task.take();return !view.active&&!view.pending;}),"The notification burst settles without a self-request loop");
   const auto settled=reads.load();Sleep(30);check(reads==settled&&wakes>0,"An idle subscribed display does not poll or keep waking itself");
   Manager other(root/L"other-catalog");check(!task.request(other,job,false),"A live subscription cannot silently outlive or switch its Manager owner");other.stop();
   {Lock lock(manager.mutex);manager.jobs.erase(std::remove(manager.jobs.begin(),manager.jobs.end(),job),manager.jobs.end());manager.prefetchReadSignal().wakeWaiters();}
   check(until([&]{auto view=task.take().snapshot;return view&&!view->member;}),"A signalled removal produces an unavailable view instead of stale size data");task.stop();
  }
  {
   {Lock lock(manager.mutex);manager.jobs.push_back(job);}
   std::atomic_bool waiting=false;FileInfoDisplayTask task({},[&](const char* stage){if(std::string(stage)=="before-read")waiting=true;});
   std::promise<void> release,entered;auto gate=release.get_future().share();auto ready=entered.get_future();
   std::thread writer([&]{Lock lock(manager.mutex);entered.set_value();gate.wait();});struct Join{std::promise<void>& release;std::thread& thread;~Join(){try{release.set_value();}catch(...){}if(thread.joinable())thread.join();}} join{release,writer};
   check(ready.wait_for(std::chrono::seconds(3))==std::future_status::ready,"A real writer holds the model during subscribed display teardown");task.request(manager,job,false);
   check(until([&]{return waiting.load();}),"The display read is actually pending behind model ownership");
   auto stopped=std::async(std::launch::async,[&]{task.stop();});const bool cancelled=stopped.wait_for(std::chrono::seconds(1))==std::future_status::ready;release.set_value();writer.join();stopped.get();
   check(cancelled&&!task.request(manager,job,false),"Stopping joins the subscription and cancels a model-waiting read before its writer releases");
  }
  manager.stop();
  WSADATA sockets{};if(WSAStartup(MAKEWORD(2,2),&sockets))throw std::runtime_error("Cannot start owned loopback fixture.");struct Wsa{~Wsa(){WSACleanup();}} wsa;HeldSizeOrigin origin;
  Manager transfer(root/L"transfer");transfer.state["Settings"]["PrefetchFileInfo"]=true;transfer.state["Settings"]["CategoryFolders"]=false;transfer.state["Settings"]["UseBrowserProxy"]=false;transfer.state["Settings"]["Retries"]=0;
  auto download=transfer.add(origin.url(),utf8((root/L"download").native()),"signal.bin","Main queue",true);download->data["Connections"]=1;transfer.save();
  FileInfoDisplayTask display;display.request(transfer,download,false);check(until([&]{return display.take().snapshot!=nullptr;}),"The wire fixture starts with one display request and no recurring UI timer");
  FileInfoPrefetchTask admission;admission.start(transfer,download);check(until([&]{return admission.ready();})&&admission.take().admission==PrefetchAdmission::Started,"The actual transfer admits background prefetch before Start");
  check(until([&]{auto view=display.take().snapshot;return view&&num(view->data,"Size",-1)==4096&&str(view->data,"ResponseFileName")=="signal.bin";}),"Actual GET response headers reach File Info while the entire body is still withheld");
  {Lock lock(transfer.mutex);check(num(download->data,"Received")==0&&yes(download->data,"ConfirmationPending")&&!fs::exists(download->target()),"The displayed response size precedes every body byte and publication");}
  const auto firstView=captureFileInfoInitialView(transfer,*download);const auto firstSize=fileInfoLoadingView(firstView,download->id());check(firstSize.amount==bytes(4096)&&firstSize.detail=="Recorded size: 4096 bytes","The real withheld-body response has its exact recorded byte count in the initial loading view");
  check(origin.requests==1&&origin.heads==0,"The immediate display adds no metadata request or extra GET");origin.allowBody();
  check(until([&]{auto view=display.take().snapshot;return view&&num(view->data,"Received")==4096;}),"A completed prefetched body refreshes the display without a timer");
  check(until([&]{Lock lock(transfer.mutex);return download->data.contains("CompletedPrefetch");}),"The exact body is retained by the production prefetch receipt");
  const auto beforeStart=fileInfoLoadingView(captureFileInfoInitialView(transfer,*download),download->id());check(beforeStart.amount==bytes(4096),"Completed prefetch retains the same output byte count in the view captured before Start");
  FileInfoDecisionDraft draft;draft.start=true;draft.loginUnchanged=true;{Lock lock(transfer.mutex);draft.edit={{"Folder",str(download->data,"Folder")},{"FileName",str(download->data,"FileName")},{"Category",str(download->data,"Category")},{"Queue","Main queue"}};}
  applyFileInfoDecision(transfer,download,draft);
  check(until([&]{transfer.tick();Lock lock(transfer.mutex);return !transfer.isActive(download)&&str(download->data,"Status")=="Complete";}),"Start publishes the original prefetched response successfully");
  check(fs::file_size(download->target())==4096&&readText(download->target(),4097)==origin.payload&&origin.requests==1&&origin.heads==0,"The complete saved bytes equal the size shown before Start with exactly one GET overall");
  check(str(download->data,"Sha256")==fileHash(download->target())&&beforeStart.amount==bytes(fs::file_size(download->target())),"Final saved SHA-256 and length match the complete prefetched bytes and displayed pre-Start size");
  display.stop();transfer.stop();
 }catch(const std::exception& failure){error=failure.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"error",error},{"maximumNetworkPayloadBytes",4096}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
