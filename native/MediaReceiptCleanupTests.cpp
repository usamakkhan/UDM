#include "Core.hpp"
#include "BrowserAdmissionContext.hpp"
#include "FileInfoInitialView.hpp"
#include "MediaAdmission.hpp"
#include <future>
#include <iostream>
using namespace udm;
namespace udm {struct CatalogCheckpointTestAccess {static void observe(Manager& manager,std::function<void(const char*)> callback){Lock lock(manager.mutex);manager.catalogCheckpoint=std::move(callback);}};}
static Json checks=Json::array();
static void check(bool ok,const std::string& name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
static std::string mediaToken(i64 when=0){auto id=guid();for(int i:{20,16,12,8})id.insert(i,"-");return std::to_string(when?when:epoch())+"-"+id;}
static Json mediaRequest(const std::string& token){
 return {{"action","adaptive"},{"mediaToken",token},{"url","https://media.example.test/watch"},{"filename","receipt fixture"},{"plan",{{"type","hls"},{"height",360},{"audioExpected",false},{"container","mp4"},{"tracks",Json::array({{{"kind","video"},{"segments",Json::array({{{"url","https://cdn.example.test/segment.ts"}}})}}})}}},{"originCookies",{{"https://cdn.example.test","session=synthetic"}}}};
}
static void mediaSettings(Manager& m,const fs::path& root){auto prefs=m.state["Settings"];prefs["DownloadFolder"]=utf8((root/L"files").wstring());prefs["CategoryFolders"]=false;prefs["SkipBrowserFileInfo"]=false;prefs["PrefetchFileInfo"]=false;m.setSettings(prefs);}

int wmain(int argc,wchar_t** argv){
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);std::string error;
 try{
  for(int count:{2,2048}){
   const auto folder=root/wide(std::to_string(count));std::string acceptedId,acceptedToken;
   {Manager manager(folder/L"state");mediaSettings(manager,folder);Json old=Json::object();for(int i=0;i<count;++i)old[mediaToken(epoch()-172800000)]={{"created",epoch()-172800000},{"status","released"},{"protocol",3}};manager.state["BrowserCaptures"]=old;manager.save();
    bool early=false;PreparedFileInfoSink sink=[&](auto){early=true;};BrowserAdmissionContext context(true,&sink);auto request=mediaRequest(mediaToken());acceptedToken=str(request,"mediaToken");auto job=manager.receiveBrowserMedia(request);acceptedId=job->id();
    check(early&&job,"Receipt cleanup retains early immutable File Info delivery");
    check(manager.state["BrowserCaptures"].size()==1&&manager.state["BrowserCaptures"].contains(acceptedToken),"Accepted live history removes expired receipts, including a previously full journal");
    check(str(mediaAdmissionStatus(manager,acceptedToken),"id")==acceptedId&&manager.receiveBrowserMedia(request)==job,"Cleaned live history supports exact same-token replay");manager.stop();}
   {Manager reopened(folder/L"state");check(reopened.state["BrowserCaptures"].size()==1&&str(mediaAdmissionStatus(reopened,acceptedToken),"id")==acceptedId,"Restart retains the same cleaned receipt history");reopened.stop();}
  }
  for(const std::string mode:{"rollback","containing","updated"}){
   const auto folder=root/wide(mode);Manager manager(folder/L"state");mediaSettings(manager,folder);const auto oldToken=mediaToken(epoch()-172800000);const Json old={{"created",epoch()-172800000},{"status","released"},{"protocol",3}};manager.state["BrowserCaptures"]={{oldToken,old}};manager.save();auto before=manager.snapshot();auto request=mediaRequest(mediaToken());auto token=str(request,"mediaToken");
   std::promise<void> entered,release;auto ready=entered.get_future();auto gate=release.get_future().share();bool early=false;std::string failure;
   auto future=std::async(std::launch::async,[&]{PreparedFileInfoSink sink=[&](auto){early=true;};BrowserAdmissionContext context(true,&sink);return manager.receiveBrowserMedia(request,[&](const char* phase){if(std::string(phase)=="temporary-flushed"){entered.set_value();if(gate.wait_for(std::chrono::seconds(10))!=std::future_status::ready)throw std::runtime_error("Release expired");if(mode!="updated")throw std::runtime_error("Owned original write failure");}});});
   const bool held=ready.wait_for(std::chrono::seconds(5))==std::future_status::ready;Json newer;std::future<void> containing;std::promise<void> prepared;auto preparedReady=prepared.get_future();bool captured=mode=="rollback";
   if(held&&mode!="rollback"){CatalogCheckpointTestAccess::observe(manager,[&](const char* stage){if(std::string(stage)=="snapshot-prepared")prepared.set_value();});containing=std::async(std::launch::async,[&]{Lock lock(manager.mutex);if(mode=="updated"){manager.state["BrowserCaptures"][oldToken]["presentation"]={{"id","newer"},{"kind","download"}};newer=manager.state["BrowserCaptures"][oldToken];}manager.state["Settings"]["UserAgent"]="Concurrent cleanup fixture";manager.save();});captured=preparedReady.wait_for(std::chrono::seconds(5))==std::future_status::ready;}
   release.set_value();JobPtr job;try{job=future.get();}catch(const std::exception& e){failure=e.what();}if(containing.valid())containing.get();CatalogCheckpointTestAccess::observe(manager,{});
   check(captured,"Containing snapshot is prepared before the original writer is explicitly released");
   check(held&&early,"Cleanup admission remains detached during a held original write");
   if(mode=="rollback"){check(!job&&!failure.empty()&&manager.snapshot()==before,"Failed cleanup admission restores original live receipts and jobs");manager.stop();Manager reopened(folder/L"state");check(reopened.snapshot()==before,"Failed cleanup leaves the previous durable catalog intact");reopened.stop();}
   else{check(job&&failure.empty()&&str(mediaAdmissionStatus(manager,token),"id")==job->id(),"A containing write preserves acceptance despite original writer failure");check(str(manager.state["Settings"],"UserAgent")=="Concurrent cleanup fixture","Cleanup preserves concurrent non-receipt settings");if(mode=="updated")check(manager.state["BrowserCaptures"][oldToken]==newer,"Conditional cleanup preserves a concurrently updated old receipt");else check(!manager.state["BrowserCaptures"].contains(oldToken),"Containing acceptance and live installation apply the same expired-receipt cleanup");manager.stop();Manager reopened(folder/L"state");check(reopened.state["BrowserCaptures"]==manager.state["BrowserCaptures"],"Restart and live receipt history agree after containing acceptance");reopened.stop();}
  }
 }catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"error",error},{"checks",checks}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}

