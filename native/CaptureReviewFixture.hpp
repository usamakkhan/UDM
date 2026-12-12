#pragma once
#include "CaptureTransactions.hpp"
#include "MediaAdmission.hpp"
#include "BrowserAdmissionContext.hpp"
#include "PendingMediaRefreshFixture.hpp"
#include <future>
namespace udm {
struct CatalogCheckpointTestAccess {static void observe(Manager& m,std::function<void(const char*)> f){Lock lock(m.mutex);m.catalogCheckpoint=std::move(f);}static Json routing(Manager& m){Lock lock(m.mutex);return Json::array({m.refreshId,m.refreshUntil,m.streamRefreshToken});}};
inline std::string reviewFixtureToken(){auto s=guid();for(int p:{20,16,12,8})s.insert(p,"-");return std::to_string(epoch())+"-"+s;}
struct ReviewFixture {JobPtr original;std::string token;fs::path partial;std::string digest;Json request;};
inline ReviewFixture reviewFixture(Manager& manager,const fs::path& root,const std::string& kind){
 auto settings=manager.state["Settings"];settings["PrefetchFileInfo"]=false;settings["CategoryFolders"]=false;settings["SkipBrowserFileInfo"]=false;settings["DownloadFolder"]=utf8((root/L"files").wstring());manager.setSettings(settings);ReviewFixture f;f.token=reviewFixtureToken();
 const bool media=kind.rfind("media",0)==0||kind=="prepared-media";
 const auto makeMedia=[&](const char* revision){auto value=pendingMediaRequest(kind=="media-direct"?"direct":kind=="media-sabr"?"sabr":kind=="media-audio"?"audio":"adaptive",revision);if(kind=="media-dash"){value["plan"]["type"]="dash";value["plan"]["tracks"][0]["segments"][0]["url"]=std::string("https://cdn.example.test/segment.mp4?revision=")+revision;}return value;};
 f.request=media?makeMedia("captured"):Json{{"action","add"},{"url","https://example.invalid/captured/file.bin"},{"filename","file.bin"}};
 f.original=media?manager.receive(makeMedia("old")):manager.add("https://example.invalid/original/file.bin","","file.bin","Main queue",true);f.original->data["Status"]="Paused";f.original->data["Received"]=7;manager.save();f.partial=f.original->target();atomicText(f.partial,"partial",false);f.digest=fileHash(f.partial);manager.beginAddressRefresh(f.original);
 if(kind=="direct-audio"){
  // Supported retained recovery state, not a claim that normal direct-audio
  // admission produces a media refresh context for an ordinary file.
  f.request={{"action","add"},{"url","https://rr1.googlevideo.com/videoplayback?itag=140&lmt=12345&expire=4102444800&id=direct-audio"},{"youtubeDirectAudio",true},{"youtubePage","https://www.youtube.com/watch?v=abcdefghijk"},{"filename","captured audio.m4a"},{"reportedDirectSize",4096},{"reportedServerName","server audio.m4a"}};
  manager.state["BrowserCaptures"][f.token]={{"created",captureTime(f.token)},{"protocol",3},{"envelope",1},{"status","review"},{"fingerprint",protect(mediaAdmissionDigest(f.request))},{"request",protect(Json{{"download",f.request},{"context",{{"refreshId",f.original->id()},{"url",str(f.original->data,"Url")},{"filename",str(f.original->data,"FileName")}}}}.dump())}};manager.save();
 }else if(!media){if(kind=="post")f.request["request"]={{"method","POST"},{"contentType","application/octet-stream"},{"body",b64(Bytes{0,255,'p','o','s','t'})}};
  prepareCapture(manager,{{"captureToken",f.token},{"download",f.request}});
  if(kind=="post"){
   // Supported retained POST state: synthesis covers recovery input, not a
   // claim that ordinary browser POST preparation creates a refresh context.
   auto& row=manager.state["BrowserCaptures"][f.token];row["status"]="review";row["request"]=protect(Json{{"download",f.request},{"context",{{"refreshId",f.original->id()},{"url",str(f.original->data,"Url")},{"filename",str(f.original->data,"FileName")}}}}.dump());manager.save();
  }else{manager.configure(f.original,{{"Url","https://example.invalid/edited/file.bin"}});BrowserAdmissionContext context;if(str(manager.commitBrowserCapture(f.token),"status")!="review")throw std::runtime_error("Ordinary review fixture was not retained");}
 }else{
  auto message=f.request;message["mediaToken"]=f.token;
  if(kind=="prepared-media"){bool failed=false;BrowserAdmissionContext context;try{manager.receiveBrowserMedia(message,[](const char* phase){if(std::string(phase)=="temporary-flushed")throw std::runtime_error("Owned failed review fixture");});}catch(...){failed=true;}if(!failed)throw std::runtime_error("Expected a failed media preparation");manager.save();}
  else{
   std::promise<void> entered,release;auto ready=entered.get_future();auto gate=release.get_future().share();std::future<void> owner;struct Release{std::promise<void>& p;~Release(){try{p.set_value();}catch(...){}}}guard{release};owner=std::async(std::launch::async,[&]{BrowserAdmissionContext context;try{manager.receiveBrowserMedia(message,[&](const char* phase){if(std::string(phase)=="detached-ready"){entered.set_value();if(gate.wait_for(std::chrono::seconds(8))!=std::future_status::ready)throw std::runtime_error("Review fixture gate expired");}});}catch(...){}});
   if(ready.wait_for(std::chrono::seconds(5))!=std::future_status::ready)throw std::runtime_error("Media fixture did not detach");manager.configure(f.original,{{"ProtectedHeaders",protect(legacyDictionary(Json(Headers{{"User-Agent","changed original"}})).dump())}});release.set_value();owner.get();
  }
 }
 if(manager.browserCaptureReview(f.token).is_null())throw std::runtime_error("Captured review fixture missing");return f;
}
}
