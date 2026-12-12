#include "PrefetchedZipReadTask.hpp"
#include "FileInfoPrefetchTask.hpp"
#include "AuthenticationFixture.hpp"
#include <iostream>
#include <fstream>
namespace udm {struct CatalogCheckpointTestAccess {static void observe(Manager& manager,std::function<void(const char*)> action){Lock lock(manager.mutex);manager.catalogCheckpoint=std::move(action);}};}
using namespace udm;
template<class F>static bool until(F f){const auto end=GetTickCount64()+4000;while(!f()&&GetTickCount64()<end)Sleep(1);return f();}
int wmain(int argc,wchar_t** argv){
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 2;fs::create_directories(root);Json checks=Json::array();std::string error;
 const auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{
  Manager manager(root/L"catalog");manager.state["Settings"]["PrefetchFileInfo"]=false;auto job=manager.add("http://127.0.0.1:1/archive.zip",utf8((root/L"files").native()),"archive.zip","Main queue",true);const auto url=str(job->data,"Url"),headers=str(job->data,"ProtectedHeaders");
  struct ClearReservation{Manager& manager;JobPtr job;~ClearReservation(){Lock lock(manager.mutex);job->data.erase("OriginalResponse");}} clear{manager,job};
  const auto folder=manager.root/L"parts"/wide(job->id());fs::create_directories(folder);const auto path=folder/(wide(job->id())+L".data");{std::ofstream file(path,std::ios::binary);file<<"owned ZIP bytes";}const auto size=static_cast<i64>(fs::file_size(path));
  job->data["ConfirmationPending"]=true;job->data["Size"]=size;job->data["Received"]=size;job->data["CompletedPrefetch"]={{"Version",1},{"Url",url},{"Headers",headers},{"Size",size}};job->data["OriginalResponse"]={{"State","Reserved"}};const auto original=job->data;
  {
   const auto before=manager.snapshot();auto notices=std::make_shared<std::atomic_int>(0);PrefetchedZipReadTask task(manager,job,url,headers,{},[notices]{++*notices;});std::optional<fs::path> ready;check(until([&]{ready=task.poll();return ready.has_value();}),"A complete prefetched receipt settles on the owned reader");check(*notices==1,"A terminal prefetched file result wakes its owner exactly once");check(ready==path&&task.poll()==ready,"The exact existing file is returned and terminal polling is stable");check(manager.snapshot()==before,"ZIP readiness inspection never changes the model or starts another request");
  }
  {
   job->data.erase("CompletedPrefetch");std::atomic_int waits=0;PrefetchedZipReadTask task(manager,job,url,headers,[&](const char* stage){if(std::string(stage)=="waiting-receipt")++waits;});check(until([&]{return waits.load()!=0;})&&!task.poll(),"An unfinished prefetch remains pending rather than starting a replacement request");Sleep(35);check(waits==1&&!task.poll(),"An unchanged missing receipt is not repeatedly polled");{Lock lock(manager.mutex);job->data=original;manager.save();}std::optional<fs::path> ready;check(until([&]{ready=task.poll();return ready.has_value();})&&ready==path,"The same reader observes the catalog notification for a later complete receipt");
  }
  for(const std::string change:{"url","headers","proxy","removed","inactive","confirmation","capture-required","file-size","receipt-size","parts-location"}){
   job->data=original;job->data["OriginalResponse"]={{"State","Reserved"}};std::atomic_bool changed=false;
   PrefetchedZipReadTask task(manager,job,url,headers,[&](const char* stage){if(std::string(stage)!="before-file-check"||changed.exchange(true))return;Lock lock(manager.mutex);
    if(change=="url")job->data["Url"]="http://127.0.0.1:1/new.zip";if(change=="headers")job->data["ProtectedHeaders"]="changed";if(change=="proxy")job->data["ProtectedBrowserProxy"]="changed";if(change=="removed")manager.jobs.clear();if(change=="inactive")job->data.erase("OriginalResponse");if(change=="confirmation")job->data["ConfirmationPending"]=false;if(change=="capture-required")job->data["RequiresRequestCapture"]=true;if(change=="file-size"){std::ofstream file(path,std::ios::binary|std::ios::app);file<<"x";}if(change=="receipt-size")job->data["CompletedPrefetch"]["Size"]=size+1;if(change=="parts-location")job->data["PartsFolder"]=utf8((root/L"different-parts").native());
   });std::optional<fs::path> ready;check(until([&]{ready=task.poll();return ready.has_value();})&&ready->empty(),"A changed request, ownership, receipt or file is rejected after disk inspection");task.stop();if(manager.jobs.empty())manager.jobs.push_back(job);if(change=="file-size")fs::resize_file(path,size);
  }
  job->data=original;job->data["OriginalResponse"]={{"State","Reserved"}};
  {
   std::promise<void> entered,release;auto ready=entered.get_future();auto gate=release.get_future().share();std::atomic_bool held=false,waiting=false;
   std::thread writer([&]{Lock lock(manager.mutex);held=true;entered.set_value();gate.wait();held=false;});struct Release{std::promise<void>& promise;std::thread& writer;~Release(){try{promise.set_value();}catch(...){}if(writer.joinable())writer.join();}} cleanup{release,writer};
   check(ready.wait_for(std::chrono::seconds(3))==std::future_status::ready,"A real writer owns Manager before ZIP readiness begins");PrefetchedZipReadTask task(manager,job,url,headers,[&](const char* stage){if(std::string(stage)=="waiting-model")waiting=true;});check(until([&]{return waiting.load();})&&held&&!task.poll(),"Starting and polling ZIP readiness return while its reader waits for Manager");
   auto stopped=std::async(std::launch::async,[&]{task.stop();});check(stopped.wait_for(std::chrono::seconds(2))==std::future_status::ready&&held,"Cancellation joins the lock-waiting reader without needing the writer to release");release.set_value();writer.join();stopped.get();check(task.poll().has_value()&&task.poll()->empty(),"Cancelled readiness cannot publish a file after Manager becomes available");
  }
  {
   job->data.erase("CompletedPrefetch");std::atomic_bool waiting=false;PrefetchedZipReadTask task(manager,job,url,headers,[&](const char* stage){if(std::string(stage)=="waiting-receipt")waiting=true;});check(until([&]{return waiting.load();}),"Receipt-wait cancellation begins from an observed pending state");task.stop();check(task.poll().has_value()&&task.poll()->empty(),"Stopping receipt polling joins the reader and settles without a file");
  }
  for(const bool afterFile:{false,true})for(const bool cancel:{false,true}){
   job->data=original;manager.fileInfoDecisionPending=!afterFile;std::atomic_bool waiting=false;
   struct Decision{Manager& manager;~Decision(){manager.fileInfoDecisionPending=false;}} decision{manager};
   PrefetchedZipReadTask task(manager,job,url,headers,[&](const char* stage){if(afterFile&&std::string(stage)=="before-file-check")manager.fileInfoDecisionPending=true;if(std::string(stage)=="waiting-model")waiting=true;});
   check(until([&]{return waiting.load();})&&!task.poll(),"Initial and post-disk ZIP readiness wait behind a foreign decision without publishing a file");
   if(cancel)task.cancel();else manager.fileInfoDecisionPending=false;
   std::optional<fs::path> ready;check(until([&]{ready=task.poll();return ready.has_value();}),"Decision release or cancellation wakes the same existing-file reader");
   check((cancel?ready->empty():*ready==path)&&manager.fileInfoDecisionPending.load()==cancel,"Cancelled readiness publishes no file and preserves the foreign decision");
  }
  for(int attempt=0;attempt<30;++attempt){
   job->data=original;manager.fileInfoDecisionPending=true;std::atomic_bool waiting=false;std::promise<void> release;auto gate=release.get_future().share();
   struct Decision{Manager& manager;std::promise<void>& release;~Decision(){manager.fileInfoDecisionPending=false;try{release.set_value();}catch(...){}}} decision{manager,release};
   PrefetchedZipReadTask task(manager,job,url,headers,[&](const char* stage){if(std::string(stage)=="waiting-model"){waiting=true;gate.wait();}});const bool reached=until([&]{return waiting.load();});task.cancel();release.set_value();std::optional<fs::path> ready;
   check(reached&&until([&]{ready=task.poll();return ready.has_value();})&&ready->empty()&&manager.fileInfoDecisionPending,"Cancellation immediately before a readiness decision wait cannot strand the worker or clear the foreign guard");
  }
  {
   job->data=original;job->data.erase("CompletedPrefetch");std::atomic_bool supplied=false;
   PrefetchedZipReadTask task(manager,job,url,headers,[&](const char* stage){if(std::string(stage)=="waiting-receipt"&&!supplied.exchange(true)){Lock lock(manager.mutex);job->data=original;manager.save();}});
   std::optional<fs::path> ready;check(until([&]{ready=task.poll();return ready.has_value();})&&ready==path,"A real catalog notification between inspection and waiting cannot be lost");
  }
  {
   job->data=original;job->data.erase("CompletedPrefetch");std::atomic_int waits=0;
   const auto observe=[&](const char* stage){if(std::string(stage)=="waiting-receipt")++waits;};
   PrefetchedZipReadTask first(manager,job,url,headers,observe),second(manager,job,url,headers,observe);
   check(until([&]{return waits.load()>=2;}),"Two receipt readers reach their independent waits");Sleep(35);check(waits==2&&!first.poll()&&!second.poll(),"Read-only model unlocks do not make receipt readers wake each other in a loop");
   {Lock lock(manager.mutex);job->data.erase("OriginalResponse");manager.save();}
   std::optional<fs::path> a,b;check(until([&]{a=first.poll();b=second.poll();return a&&b;})&&a->empty()&&b->empty(),"A saved ownership change wakes all waiting readers and rejects the inactive receipt");
  }
  {
   job->data=original;job->data.erase("CompletedPrefetch");std::atomic_int waits=0;
   struct Clear{Manager& manager;~Clear(){CatalogCheckpointTestAccess::observe(manager,{});}} clear{manager};
   PrefetchedZipReadTask task(manager,job,url,headers,[&](const char* stage){if(std::string(stage)=="waiting-receipt")++waits;});check(until([&]{return waits.load()!=0;}),"A receipt reader is waiting before a forced catalog-write failure");bool failed=false;
   {Lock lock(manager.mutex);const auto before=job->data;job->data=original;CatalogCheckpointTestAccess::observe(manager,[](const char* stage){if(std::string(stage)=="temporary-flushed")throw std::runtime_error("Owned receipt publication failure");});try{manager.save();}catch(...){failed=true;job->data=before;}}
   check(failed&&until([&]{return waits.load()>=2;})&&!task.poll(),"A failed save notification cannot expose a receipt rolled back under the model lock");
   CatalogCheckpointTestAccess::observe(manager,{});{Lock lock(manager.mutex);job->data=original;manager.save();}std::optional<fs::path> ready;
   check(until([&]{ready=task.poll();return ready.has_value();})&&ready==path,"A later successful receipt publication wakes the same retained reader");
  }
  for(int attempt=0;attempt<30;++attempt){
   job->data=original;job->data.erase("CompletedPrefetch");std::atomic_bool waiting=false;std::promise<void> release;auto gate=release.get_future().share();
   struct Release{std::promise<void>& release;~Release(){try{release.set_value();}catch(...){}}} unblock{release};
   PrefetchedZipReadTask task(manager,job,url,headers,[&](const char* stage){if(std::string(stage)=="waiting-receipt"){waiting=true;gate.wait();}});
   const bool reached=until([&]{return waiting.load();});task.cancel();release.set_value();std::optional<fs::path> ready;check(reached&&until([&]{ready=task.poll();return ready.has_value();})&&ready->empty(),"Cancellation immediately before the receipt wait cannot lose its notification");
  }
  {
   WSADATA sockets{};check(WSAStartup(MAKEWORD(2,2),&sockets)==0,"Initialize the owned HTTP receipt-publication origin");struct Wsa{~Wsa(){WSACleanup();}} wsa;
   std::promise<void> release;auto gate=release.get_future().share();std::atomic_bool held=false;AuthenticationFixture origin([&]{held=true;gate.wait();});origin.payload=std::string(22,'\0');origin.payload[0]='P';origin.payload[1]='K';origin.payload[2]=5;origin.payload[3]=6;
   struct Release{std::promise<void>& release;~Release(){try{release.set_value();}catch(...){}}} unblock{release};
   auto live=manager.add(origin.url("/basic"),utf8((root/L"files").native()),"live.zip","Main queue",true,{{"Authorization","Basic dTpwOjI="}});manager.state["Settings"]["PrefetchFileInfo"]=true;
   const auto liveUrl=str(live->data,"Url"),liveHeaders=str(live->data,"ProtectedHeaders");const auto liveTarget=live->target();FileInfoPrefetchTask admission;admission.start(manager,live);check(until([&]{return admission.ready();})&&admission.take().admission==PrefetchAdmission::Started&&until([&]{return held.load();}),"A real HTTP prefetch is held before its response completes");
   std::atomic_bool waiting=false;PrefetchedZipReadTask reader(manager,live,liveUrl,liveHeaders,[&](const char* stage){if(std::string(stage)=="waiting-receipt")waiting=true;});
   check(until([&]{return waiting.load();})&&!reader.poll(),"A held real transfer has no usable completed receipt");release.set_value();std::optional<fs::path> ready;
   check(until([&]{ready=reader.poll();return ready.has_value();})&&!ready->empty(),"The real transfer's durable completed receipt wakes the existing reader");
   std::ifstream input(*ready,std::ios::binary);const std::string bytes((std::istreambuf_iterator<char>(input)),{});
   check(bytes==origin.payload&&origin.requests>0&&!fs::exists(liveTarget),"The readiness result contains every exact archive byte without publishing the destination");input.close();reader.stop();manager.endPrefetch(live,false);check(!manager.isActive(live)&&!yes(live->data,"ConfirmationPending"),"The real transfer and reader are joined before releasing their owner");manager.state["Settings"]["PrefetchFileInfo"]=false;
  }
  job->data=original;job->data.erase("OriginalResponse");manager.stop();
 }catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
