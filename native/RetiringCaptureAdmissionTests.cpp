#ifdef UDM_RETIRING_CAPTURE_BASELINE
#include "LegacyDuplicateChoicePersistence.hpp"
#include "LegacyPublicationOwnership.hpp"
#else
#include "DuplicateChoicePersistence.hpp"
#include "PublicationOwnership.hpp"
#endif
#include "CaptureTransactions.hpp"
#include "BrowserAdmissionContext.hpp"
#include "MediaAdmission.hpp"
#include <iostream>
using namespace udm;
static std::string captureToken(){auto id=guid();for(int p:{20,16,12,8})id.insert(p,"-");return std::to_string(epoch())+"-"+id;}
static Json stage(Manager& m,const Bytes& bytes){auto start=beginStagedPostBody(m,{{"size",bytes.size()},{"sha256",sha256Hex(bytes)},{"contentType","application/octet-stream"}});const auto token=str(start,"bodyToken");for(size_t at=0;at<bytes.size();at+=PostBodyChunkBytes){auto end=std::min(bytes.size(),at+PostBodyChunkBytes);appendStagedPostBody(m,{{"bodyToken",token},{"offset",at},{"data",b64(Bytes(bytes.begin()+at,bytes.begin()+end))}});}return finishStagedPostBody(m,{{"bodyToken",token}}).at("request");}
struct Fixture{JobPtr original,candidate;Json message;Bytes body;};
static Fixture seed(Manager& m,const fs::path& root,const std::string& bodyKind,bool audio,bool video){
 auto settings=m.state["Settings"];settings["DownloadFolder"]=utf8((root/L"files").wstring());settings["CategoryFolders"]=false;settings["PrefetchFileInfo"]=false;settings["SkipBrowserFileInfo"]=false;settings["DuplicatePolicy"]="Ask";m.setSettings(settings);
 Fixture f;const std::string address=audio?"https://r1.googlevideo.com/videoplayback?itag=140&expire=4102444800&id=retirement-audio":"https://example.invalid/captured.bin";f.message={{"action","add"},{"url",address},{"filename",audio?"audio.m4a":"captured.bin"},{"headers",{{"Cookie","capture-retirement=synthetic-secret"},{"User-Agent","retirement-fixture"}}}};
 if(audio){f.message["youtubeDirectAudio"]=true;f.message["youtubePage"]="https://www.youtube.com/watch?v=abcdefghijk";}
 if(video){f.message["action"]="media";f.message["url"]="https://www.youtube.com/watch?v=abcdefghijk";f.message["filename"]="capture.mp4";f.message["height"]=720;f.message["pixelHeight"]=720;f.message["formatId"]="137";f.message["exactQuality"]=true;f.message["videoUrl"]="https://r1.googlevideo.com/videoplayback?itag=137&expire=4102444800&id=retirement-fixture";f.message["audioUrl"]="https://r2.googlevideo.com/videoplayback?itag=140&expire=4102444800&id=retirement-fixture";}
 if(bodyKind=="inline"){f.body={0,255,37,0,128,42};f.message["request"]={{"method","POST"},{"contentType","application/octet-stream"},{"body",b64(f.body)}};}
 if(bodyKind=="staged"){f.body=Bytes(MaxBrowserPostBytes+23,37);f.message["request"]=stage(m,f.body);}
 f.original=m.receive(f.message);atomicText(f.original->target(),"saved original",false);f.original->data["Status"]="Complete";f.original->data["Sha256"]=fileHash(f.original->target());f.original->data["Size"]=14;m.save();f.candidate=m.receive(f.message);if(video){f.candidate->data["DuplicateOf"]=f.original->id();f.candidate->data["Status"]="Awaiting duplicate choice";}if(f.candidate==f.original||str(f.candidate->data,"DuplicateOf")!=f.original->id())throw std::runtime_error("Fixture did not create a native duplicate candidate");
 m.state["BrowserCaptures"]["older"]={{"protocol",2},{"status","accepted"},{"id",f.candidate->id()},{"fingerprint",protect("earlier capture")},{"presentation",{{"id",f.candidate->id()},{"kind","download"}}}};m.save();return f;
}
static Json receive(Manager& m,const Json& message,const std::string& protocol,const std::string& token){
 if(protocol=="modern"){prepareCapture(m,{{"captureToken",token},{"download",message}});BrowserAdmissionContext admission;return m.commitBrowserCapture(token);}
 if(protocol=="legacy"){auto request=message;request["captureToken"]=token;BrowserAdmissionContext admission;auto job=m.receiveLegacyBrowserCapture(request);return {{"status","accepted"},{"id",job->id()}};}
 if(protocol=="canonical"){auto request=message;request["captureToken"]=token;BrowserAdmissionContext admission(false);auto job=m.receive(request);return {{"status","accepted"},{"id",job->id()}};}
 auto request=message;request["mediaToken"]=token;BrowserAdmissionContext admission;auto job=m.receiveBrowserMedia(request);return {{"status","accepted"},{"id",job->id()}};
}
int wmain(int argc,wchar_t** argv){
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);Json checks=Json::array(),cases=Json::array();std::string error;auto check=[&](bool ok,const char* name){checks.push_back({{"passed",ok},{"message",name}});if(!ok)throw std::runtime_error(name);};
 try{
  for(bool orphan:{false,true})for(bool existing:{false,true})for(const std::string protocol:{"modern","legacy","canonical","audio","video"})for(const std::string bodyKind:{"get","inline","staged"}){
   if(((protocol=="audio"||protocol=="video"||orphan)&&bodyKind!="get"))continue;const auto folder=root/wide(std::string(orphan?"orphan-":"owned-")+(existing?"existing-":"cancel-")+protocol+"-"+bodyKind);auto owner=std::make_unique<Manager>(folder/L"state");auto& m=*owner;auto f=seed(m,folder,bodyKind,protocol=="audio",protocol=="video");const auto token=captureToken();Json reply;std::string failure;JobPtr captured;
   if(orphan){std::unique_lock lock(m.mutex);PublicationOwnership owner(m,{f.candidate},{f.candidate->target()});owner.beginCommit();auto abandoned=DuplicateChoicePersistence::removal(m,f.candidate,existing?DuplicateRemovalPlan::Choice::Existing:DuplicateRemovalPlan::Choice::Cancel);lock.unlock();m.save();check(abandoned.resolve(),"The fixture publishes removal before losing its live installation owner");}
   {std::unique_lock lock(m.mutex);PublicationOwnership owner(m,{f.candidate},{f.candidate->target()});owner.beginCommit();std::optional<DuplicateChoicePersistence::Lease> removal;if(!orphan)removal.emplace(DuplicateChoicePersistence::removal(m,f.candidate,existing?DuplicateRemovalPlan::Choice::Existing:DuplicateRemovalPlan::Choice::Cancel));auto matched=m.findDuplicate(str(f.message,"url"),browserHeaders(f.message),{},f.message.value("request",Json::object()));
#ifdef UDM_RETIRING_CAPTURE_BASELINE
    check(protocol=="video"?!matched:matched==f.candidate,"Qualified old ordinary matcher selects the retiring row; source video uses its separate reuse path");
#else
    check(protocol=="video"?!matched:matched==f.original,"The shared matcher excludes the privately retiring candidate and preserves ordinary original matching");
#endif
    lock.unlock();try{reply=receive(m,f.message,protocol,token);}catch(const std::exception& e){failure=e.what();}cases.push_back({{"orphan",orphan},{"existing",existing},{"protocol",protocol},{"body",bodyKind},{"captureAccepted",str(reply,"status")=="accepted"},{"captureError",failure}});const auto rows=captureStore(m);const auto received=rows.find(token);bool referencesRetiring=received!=rows.end()&&str(*received,"id")==f.candidate->id();
#ifdef UDM_RETIRING_CAPTURE_BASELINE
    check(!failure.empty()||referencesRetiring,"The old actual capture fails or attaches to the retiring row");
    check(referencesRetiring||failure=="A newer browser capture owns this duplicate. Review it before removing the record."||failure=="A file publication owns this browser download destination. Try again after it finishes.","The baseline rejection comes from retiring ownership rather than an invalid capture fixture");
    // The source browser still owns a failed legacy/media response. A modern
    // preparation remains protected but has no accepted independent download.
    if(protocol=="modern")check(received!=rows.end()&&str(*received,"status")=="prepared"&&preparedCaptureEnvelope(*received).at("download")==f.message,"Old modern failure retains only the exact preparation for reconciliation");
#else
    check(failure.empty()&&str(reply,"status")=="accepted"&&!referencesRetiring,"Actual capture acceptance uses an independent identity while removal is private");const auto id=str(reply,"id");{Lock current(m.mutex);for(const auto& job:m.jobs)if(job->id()==id)captured=job;}check(captured&&captured!=f.candidate&&captured!=f.original&&(protocol=="video"?str(captured->data,"DuplicateOf").empty():str(captured->data,"DuplicateOf")==f.original->id()),"The new capture retains its independent ordinary duplicate choice or source-video offer");check(readHeaders(captured->data).at("Cookie")=="capture-retirement=synthetic-secret","The independently admitted row retains its request credentials");if(!f.body.empty()){auto post=readPostRequest(captured->data);check(post==validatePostRequest(f.message.at("request"),str(f.message,"url")),"The complete inline or staged form request survives admission without reinterpretation");if(bodyKind=="staged")check(readStagedPostBody(m,post)==f.body,"Every staged form byte survives simultaneous accepted removal and capture");}
    check(received!=rows.end()&&str(*received,"status")=="accepted"&&str(*received,"id")==id,"The durable browser receipt names the independently admitted row");
#endif
    // A fresh containing save proves removal even when a baseline failed before
    // acceptance; installation must never consume a newer receipt as its own.
    m.save();if(orphan){lock.lock();removal.emplace(DuplicateChoicePersistence::removal(m,f.candidate,existing?DuplicateRemovalPlan::Choice::Existing:DuplicateRemovalPlan::Choice::Cancel));lock.unlock();}check(removal->resolve(),"The actual catalog writer proves the complete older removal delta");lock.lock();removal->install(m,f.candidate);check(std::find(m.jobs.begin(),m.jobs.end(),f.candidate)==m.jobs.end()&&readText(f.original->target())=="saved original","Older removal installs without changing the original file");
#ifndef UDM_RETIRING_CAPTURE_BASELINE
    check(std::find(m.jobs.begin(),m.jobs.end(),captured)!=m.jobs.end()&&str(m.state.at("BrowserCaptures").at(token),"id")==captured->id(),"Installing the older choice preserves the new download and its accepted receipt");const auto oldOutcome=m.state.at("DuplicateDecisions").at(f.candidate->id());check(str(oldOutcome,"Choice")== (existing?"Existing":"Cancel")&&nativeDuplicateOutcomePending(oldOutcome,f.candidate->id()),"The older explicit outcome keeps its own pending retirement identity");
#endif
   }
   m.stop();owner.reset();
#ifndef UDM_RETIRING_CAPTURE_BASELINE
   {Manager reopened(folder/L"state");auto receipt=captureStore(reopened).at(token);check(str(receipt,"status")=="accepted"&&str(receipt,"id")==captured->id(),"Reopen retains the independent accepted capture after candidate removal");JobPtr restored;for(auto job:reopened.jobs)if(job->id()==captured->id())restored=job;check(restored&&readHeaders(restored->data).at("Cookie")=="capture-retirement=synthetic-secret","Reopen retains the independent protected request credentials");if(bodyKind=="staged")check(readStagedPostBody(reopened,readPostRequest(restored->data))==f.body,"Reopen preserves every protected staged input byte for the new capture");reopened.stop();}
#endif
  }
 }catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"cases",cases},{"error",error},{"scope","Actual modern, detached legacy, canonical legacy and direct-audio native capture entry points around typed removal publication. No installed browser, automatic overwrite/restart, physical dialog or IDM timing acceptance."}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
