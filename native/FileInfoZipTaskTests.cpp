#include "FileInfoZipTask.hpp"
#include "FileInfoPrefetchTask.hpp"
#include "AuthenticationFixture.hpp"
#include <iostream>
using namespace udm;
template<class F>static bool until(F f){const auto end=GetTickCount64()+6000;while(!f()&&GetTickCount64()<end)Sleep(1);return f();}
int wmain(int argc,wchar_t** argv){
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 2;fs::create_directories(root);Json checks=Json::array();std::string error;
 const auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{
  WSADATA sockets{};if(WSAStartup(MAKEWORD(2,2),&sockets))throw std::runtime_error("Cannot initialize ZIP fixture.");struct Wsa{~Wsa(){WSACleanup();}} wsa;
  AuthenticationFixture origin;origin.payload=std::string(22,'\0');origin.payload[0]='P';origin.payload[1]='K';origin.payload[2]=5;origin.payload[3]=6;
  Manager manager(root/L"catalog");manager.state["Settings"]["PrefetchFileInfo"]=false;auto job=manager.add(origin.url("/basic"),utf8((root/L"files").native()),"archive.zip","Main queue",true,{{"Authorization","Basic dTpwOjI="}});const auto original=job->data;
  {const auto selected=fileInfoSelection(*job);job->data["ProtectedResolvedUrl"]="";check(fileInfoSelectionUnchanged(*job,selected)&&fileInfoSelection(*job)==selected,"An empty no-redirect response address is equivalent to absence in request identity");job->data["ProtectedResolvedUrl"]=protect("https://example.test/changed.zip");check(!fileInfoSelectionUnchanged(*job,selected),"A nonempty resolved address remains part of guarded request identity");job->data=original;}
  const auto request=[&]{FileInfoZipRequest r;r.job=job;r.expectedUrl=origin.url("/basic");return r;};
  {
   const auto before=manager.snapshot();auto notices=std::make_shared<std::atomic_int>(0);FileInfoZipTask task(manager,request());task.start([notices]{++*notices;});check(until([&]{return task.ready();}),"ZIP preparation settles on its owned worker");auto result=task.take();check(result.remote&&!result.reader&&!result.cancelled&&result.message.empty()&&*notices>=1,"A remote ZIP probe is returned after preparation notification");
   check(until([&]{return result.remote->snapshot().status!="Checking"&&*notices>=2;}),"Actual authenticated ZIP completion delivers its own wake-up");const auto listing=result.remote->snapshot();check(listing.status=="Ready"&&listing.listing&&listing.listing->size==22&&listing.listing->entries.empty()&&origin.accepted>0,"The actual HTTP response parses as a complete empty ZIP");check(manager.snapshot()==before&&!manager.isActive(job)&&!result.outcome.resumePrefetch,"Ordinary ZIP preparation does not admit or change the download");result.remote->stop();
  }
  {
   job->data["ProtectedHeaders"]=protect(legacyDictionary(Json(Headers{{"Authorization","Basic invalid"}})).dump());const auto before=manager.snapshot();auto r=request();r.draftLogin=true;r.loginEnabled=true;r.user="u";r.password="p:2";FileInfoZipTask task(manager,r);task.start();check(until([&]{return task.ready();}),"Edited credentials prepare asynchronously");auto result=task.take();check(result.remote&&until([&]{return result.remote->snapshot().status!="Checking";})&&result.remote->snapshot().status=="Ready","Private edited credentials authenticate the real ZIP request");check(manager.snapshot()==before,"Edited ZIP credentials never modify the saved request");result.remote->stop();job->data=original;
  }
  {
   job->data["OriginalResponse"]={{"State","Reserved"}};job->data["ConfirmationPending"]=true;const auto before=manager.snapshot();const auto requests=origin.requests.load();FileInfoZipTask task(manager,request());task.start();check(until([&]{return task.ready();}),"Active reserved-response preparation settles without stopping its prefetch");auto result=task.take();check(result.prefetched&&result.reader&&!result.remote&&!result.outcome.resumePrefetch,"An active confirmation returns the existing-file readiness reader instead of a remote probe");result.reader->stop();check(manager.snapshot()==before&&origin.requests==requests,"Selecting the existing prefetch cannot issue another network request or change its reservation");job->data=original;
  }
  for(const std::string change:{"url","headers","proxy","resolved","capture-required","removed"}){
   const auto requests=origin.requests.load();FileInfoZipTask task(manager,request());task.start({},[&](const char* stage){if(std::string(stage)!="before-launch")return;Lock lock(manager.mutex);if(change=="url")job->data["Url"]="http://127.0.0.1:1/new.zip";if(change=="headers")job->data["ProtectedHeaders"]="changed";if(change=="proxy")job->data["ProtectedBrowserProxy"]="changed";if(change=="resolved")job->data["ProtectedResolvedUrl"]=protect("https://example.test/changed.zip");if(change=="capture-required")job->data["RequiresRequestCapture"]=true;if(change=="removed")manager.jobs.clear();});check(until([&]{return task.ready();}),"A changed ZIP selection settles without launching");auto result=task.take();check(!result.remote&&!result.message.empty()&&origin.requests==requests,"Final membership, request, routing and capture checks prevent a stale remote probe");if(manager.jobs.empty())manager.jobs.push_back(job);job->data=original;
  }
  {
   job->data["ConfirmationPending"]=true;FileInfoZipTask task(manager,request());task.start({},[&](const char* stage){if(std::string(stage)=="before-stop"){Lock lock(manager.mutex);job->data["Url"]="http://127.0.0.1:1/replaced.zip";}});check(until([&]{return task.ready();}),"A selected-stop race settles");auto result=task.take();check(!result.remote&&!result.message.empty()&&yes(job->data,"ConfirmationPending"),"Manager rejects a changed selection before stopping or saving its confirmation");job->data=original;
  }
  {
   job->data["ConfirmationPending"]=true;const auto requests=origin.requests.load();FileInfoZipTask task(manager,request());task.start({},[&](const char* stage){if(std::string(stage)=="stopped-prefetch")task.cancel();});check(until([&]{return task.ready();}),"Cancellation after a real durable prefetch stop settles");auto result=task.take();check(result.cancelled&&!result.remote&&result.outcome.resumePrefetch&&!yes(job->data,"ConfirmationPending")&&str(job->data,"Status")=="Paused","A completed stop preserves restoration intent while cancellation prevents remote launch");
   manager.state["Settings"]["PrefetchFileInfo"]=true;manager.fileInfoDecisionPending=true;std::atomic_bool waiting=false;FileInfoPrefetchTask restore;restore.start(manager,job,{},[&](const char* stage){if(std::string(stage)=="waiting-decision")waiting=true;},result.outcome.selection);check(until([&]{return waiting.load();})&&!restore.ready(),"A selected restoration waits on its owned reader behind an accepted decision");{Lock lock(manager.mutex);job->data["ProtectedBrowserProxy"]="changed";}manager.fileInfoDecisionPending=false;check(until([&]{return restore.ready();})&&restore.take().admission==PrefetchAdmission::Unavailable&&!manager.isActive(job)&&origin.requests==requests,"The resumed restoration retains its selected-request guard and refuses newer routing without extra traffic");manager.state["Settings"]["PrefetchFileInfo"]=false;job->data=original;
  }
  {
   job->data["ConfirmationPending"]=true;FileInfoZipTask task(manager,request());task.start();check(until([&]{return task.ready();}),"The positive stop-and-preview path prepares asynchronously");auto result=task.take();check(result.remote&&!result.cancelled&&result.message.empty()&&result.outcome.resumePrefetch&&!yes(job->data,"ConfirmationPending"),"A real durable stop leads to a remote preview and preserves restoration intent");check(until([&]{return result.remote->snapshot().status!="Checking";})&&result.remote->snapshot().status=="Ready"&&result.remote->snapshot().listing->size==22,"The complete ZIP parses after stopping confirmation");result.remote->stop();
   manager.state["Settings"]["PrefetchFileInfo"]=true;FileInfoPrefetchTask restore;restore.start(manager,job,{}, {},result.outcome.selection);check(until([&]{return restore.ready();})&&restore.take().admission==PrefetchAdmission::Started,"An unchanged selected request restores its real HTTP prefetch");
   check(until([&]{Lock lock(manager.mutex);return manager.isActive(job)&&job->data.contains("CompletedPrefetch")&&num(job->data,"Received")==22;}),"The restored prefetch downloads all exact ZIP bytes before confirmation");manager.endPrefetch(job,false,&result.outcome.selection);check(!manager.isActive(job)&&!yes(job->data,"ConfirmationPending")&&!fs::exists(job->target()),"A selected stop joins a real active prefetch without publishing the file");manager.state["Settings"]["PrefetchFileInfo"]=false;job->data=original;
  }
  {
   std::promise<void> entered,release;auto ready=entered.get_future();auto gate=release.get_future().share();std::atomic_bool held=false,waiting=false;std::thread writer([&]{Lock lock(manager.mutex);held=true;entered.set_value();gate.wait();held=false;});struct Release{std::promise<void>& release;std::thread& writer;~Release(){try{release.set_value();}catch(...){}if(writer.joinable())writer.join();}} cleanup{release,writer};
   check(ready.wait_for(std::chrono::seconds(3))==std::future_status::ready,"A real writer owns Manager before ZIP preparation");FileInfoZipTask task(manager,request());task.start({},[&](const char* stage){if(std::string(stage)=="waiting-model")waiting=true;});check(until([&]{return waiting.load();})&&held,"ZIP preparation waits off the requesting thread");task.cancel();check(until([&]{return task.ready();})&&held,"Cancellation settles before the model writer must release");auto result=task.take();check(result.cancelled&&!result.remote&&!result.outcome.resumePrefetch,"A cancelled initial read neither stops nor restarts a prefetch");release.set_value();writer.join();
  }
  for(const std::string phase:{"initial","launch","stopped"})for(const bool cancel:{false,true}){
   job->data=original;if(phase=="stopped")job->data["ConfirmationPending"]=true;const auto requests=origin.requests.load();manager.fileInfoDecisionPending=phase=="initial";std::atomic_bool waiting=false;
   struct Decision{Manager& manager;~Decision(){manager.fileInfoDecisionPending=false;}} decision{manager};FileInfoZipTask task(manager,request());
   task.start({},[&](const char* stage){if((phase=="launch"&&std::string(stage)=="before-launch")||(phase=="stopped"&&std::string(stage)=="stopped-prefetch"))manager.fileInfoDecisionPending=true;if(std::string(stage)=="waiting-model")waiting=true;});
   check(until([&]{return waiting.load();})&&!task.ready()&&origin.requests==requests,"Initial, post-stop and final-launch ZIP preparation defer without issuing a request while a foreign decision is held");
   if(cancel)task.cancel();else manager.fileInfoDecisionPending=false;
   check(until([&]{return task.ready();}),"Decision release or Cancel wakes the existing ZIP preparation");auto result=task.take();
   check(result.cancelled==cancel&&result.message.empty()&&static_cast<bool>(result.remote)==!cancel&&manager.fileInfoDecisionPending.load()==cancel,"A cancelled ZIP preparation launches no remote probe and preserves the foreign decision");
   check(result.outcome.resumePrefetch==(phase=="stopped")&&!yes(job->data,"ConfirmationPending"),"The accepted stop retains its restoration intent through a later advisory wait");
   if(cancel)check(origin.requests==requests,"Cancelled ZIP acquisition sends no extra HTTP request");
   else{check(until([&]{return result.remote->snapshot().status!="Checking";})&&result.remote->snapshot().status=="Ready"&&result.remote->snapshot().listing->size==22,"A released ZIP preparation parses the complete authenticated archive");result.remote->stop();}
  }
  for(int attempt=0;attempt<30;++attempt){
   job->data=original;manager.fileInfoDecisionPending=true;std::atomic_bool waiting=false;std::promise<void> release;auto gate=release.get_future().share();
   struct Decision{Manager& manager;std::promise<void>& release;~Decision(){manager.fileInfoDecisionPending=false;try{release.set_value();}catch(...){}}} decision{manager,release};FileInfoZipTask task(manager,request());
   task.start({},[&](const char* stage){if(std::string(stage)=="waiting-model"){waiting=true;gate.wait();}});const bool reached=until([&]{return waiting.load();});task.cancel();release.set_value();check(reached&&until([&]{return task.ready();})&&task.take().cancelled&&manager.fileInfoDecisionPending,"Cancellation immediately before a ZIP decision wait cannot strand its worker or release another decision");
  }
  job->data=original;manager.stop();
 }catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
