#include "DuplicateDecisionTask.hpp"
#include "PublicationOwnership.hpp"
#include <iostream>
using namespace udm;
namespace udm {struct CatalogCheckpointTestAccess {
 static void observe(Manager& m,std::function<void(const char*)> f){Lock lock(m.mutex);m.catalogCheckpoint=std::move(f);}
 static bool offered(Manager& m,const JobPtr& j){Lock lock(m.mutex);return m.existingOffers.count(j->id())!=0;}
};}
static bool has(const Manager& m,const JobPtr& job){return std::find(m.jobs.begin(),m.jobs.end(),job)!=m.jobs.end();}
struct Fixture {JobPtr original,candidate,independent;fs::path originalBytes,mux,unrelated;std::string digest,unrelatedDigest;};
static Fixture seed(Manager& m,const fs::path& folder,bool complete){
 auto prefs=m.state["Settings"];prefs["DownloadFolder"]=utf8((folder/L"files").wstring());prefs["CategoryFolders"]=false;prefs["PrefetchFileInfo"]=false;prefs["DuplicatePolicy"]="Ask";m.setSettings(prefs);
 Fixture f;f.original=m.add("https://example.invalid/original.bin","","original.bin","Main queue",true);f.originalBytes=f.original->target();atomicText(f.originalBytes,"original bytes",false);f.digest=fileHash(f.originalBytes);f.original->data["Description"]="Original configuration";f.original->data["Status"]=complete?"Complete":"Paused";f.original->data["Size"]=14;f.original->data["Received"]=14;f.original->data["Sha256"]=f.digest;m.save();f.candidate=m.offerDownload("https://example.invalid/original.bin","","original.bin","Main queue",true);
 if(f.candidate==f.original)throw std::runtime_error("Missing selected duplicate");f.mux=folder/L"files"/(L".udm-"+wide(f.candidate->id())+L".muxing.mp4");atomicText(f.mux,"retained bytes",false);f.candidate->data["RetainedMediaOutput"]={{"Version",1},{"Path",utf8(f.mux.wstring())}};
 m.state["BrowserCaptures"]["selected"]={{"protocol",2},{"status","accepted"},{"id",f.candidate->id()},{"presentation",{{"id",f.candidate->id()},{"kind","download"}}}};
 m.add("https://example.invalid/other.bin","","other.bin","Main queue",true);f.independent=m.offerDownload("https://example.invalid/other.bin","","other.bin","Main queue",true);f.unrelated=folder/L"unrelated.bin";atomicText(f.unrelated,"unrelated bytes",false);f.unrelatedDigest=fileHash(f.unrelated);m.save();return f;
}
int wmain(int argc,wchar_t** argv){
 if(argc!=2)return 2;const bool legacy=false;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);Json checks=Json::array(),cases=Json::array();std::string error;
 auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{
  for(const std::string mode:{"Existing","RememberExisting","Cancel"})for(bool complete:{false,true})for(bool worker:{false,true})for(bool published:{false,true}){
   const bool existing=mode!="Cancel",remember=mode=="RememberExisting";const auto choice=existing?"Existing":"Cancel";const auto folder=root/wide(mode+(complete?"-complete":"-paused")+(worker?"-worker":"-canonical")+(published?"-published":"-rejected"));auto catalogWriter=std::make_unique<Manager>(folder/L"state");auto& m=*catalogWriter;auto f=seed(m,folder,complete);const auto before=m.snapshot();auto view=captureDuplicatePrompt(m,f.candidate);
   std::optional<PublicationOwnership> ownership;std::optional<DuplicateChoicePersistence::Lease> independent;{Lock model(m.mutex);if(!worker){ownership.emplace(m,std::vector<JobPtr>{f.independent},std::vector<fs::path>{f.independent->target()});ownership->beginCommit();independent.emplace(DuplicateChoicePersistence::removal(m,f.independent,DuplicateRemovalPlan::Choice::Cancel,false));}}
   bool fault=false,armed=false,failed=false;JobPtr returned;DuplicateChoiceResult result;Json physical;
   CatalogCheckpointTestAccess::observe(m,[&](const char* point){const std::string p=point;if(p=="snapshot-prepared"&&!fault&&(!has(m,f.candidate)||(worker&&DuplicateChoicePersistence::retiring(m,f.candidate))))armed=true;if(armed&&!fault&&p==(published?"duplicate-choice-catalog-written":"temporary-flushed")){fault=true;if(published)physical=Json::parse(readText(m.root/L"state.json"));throw std::runtime_error("Owned selected removal reply loss");}});
   try{if(worker){DuplicateDecisionTask task;task.start(m,view,choice,remember,{},[&](const char* p){if(existing&&!complete&&std::string(p)=="choice-saved")m.pause(f.original);});const auto deadline=GetTickCount64()+10000;while(!task.ready()&&GetTickCount64()<deadline)Sleep(1);if(!task.ready())throw std::runtime_error("Inspect live owned duplicate worker");result=task.take();returned=result.job;}else returned=m.resolveDuplicate(f.candidate,choice,remember);}catch(...){failed=true;}
   CatalogCheckpointTestAccess::observe(m,{});const bool accepted=published&&!legacy;
   check(fault&&failed==!accepted,"Only an unpublished or legacy rejected selected removal fails its caller");
   check(has(m,f.candidate)==!accepted&&has(m,f.original),"Live candidate absence follows exact selected removal acceptance");
   check(fileHash(f.originalBytes)==f.digest&&fileHash(f.unrelated)==f.unrelatedDigest,"Selected removal preserves original and unrelated file bytes");
   check(fs::exists(f.mux)==!accepted,"Only accepted selected removal retires its retained media output");
   const auto capture=m.state.at("BrowserCaptures").at("selected");check(str(capture,"id")==f.candidate->id(),"Selected removal preserves the accepted historical capture id");
   check(accepted?(existing?(worker&&!complete?!capture.contains("presentation"):str(capture.at("presentation"),"id")==f.original->id()):!capture.contains("presentation")):capture==before.at("BrowserCaptures").at("selected"),"Capture presentation agrees with the exact accepted or restored choice");
   check(str(m.state.at("Settings"),"DuplicatePolicy")== (accepted&&remember?"Existing":"Ask"),"Only an accepted remembered Existing choice changes duplicate policy");
   if(published){bool removed=true;for(const auto& row:physical.at("Downloads"))if(str(row,"Id")==f.candidate->id())removed=false;const auto& storedCapture=physical.at("BrowserCaptures").at("selected");check(removed&&str(storedCapture,"id")==f.candidate->id()&&(existing?str(storedCapture.at("presentation"),"id")==f.original->id():!storedCapture.contains("presentation")),"The reply fault follows actual publication of selected absence, history and exact presentation");}
   if(accepted){check(returned==(existing?f.original:JobPtr{})&&(!worker||result.chosen),"Accepted canonical and actual dialog worker return their exact selected outcome");if(existing){check(worker?!CatalogCheckpointTestAccess::offered(m,f.original):CatalogCheckpointTestAccess::offered(m,f.original),"Existing intent is available canonically and consumed by actual presentation");if(worker&&!complete)check(str(f.original->data,"Status")=="Paused"&&!yes(f.original->data,"IndividualStart")&&result.presentation==OfferPresentation::Information,"A newer successful Pause still prevents accepted Existing from resuming");}check(m.storageError.empty(),"Accepted removal clears only its own failed save reply");}
   else check(!returned&&!CatalogCheckpointTestAccess::offered(m,f.original),"Rejected removal grants no new Existing presentation or resume intent");
   m.save();if(independent){check(independent->resolve(),"The independently selected removal is durably accepted without authorizing this choice");independent->install(m,f.independent);ownership->release();}else check(m.pendingModelWork()==0,"Actual detached removal joins its retained save, retirement and acknowledgement work");m.stop();m.save();check(m.snapshot()==Json::parse(readText(m.root/L"state.json")),"Later save preserves exact live selected choice without stale rollback overwrite");
   {catalogWriter.reset();
   Manager reopened(folder/L"state");bool present=false;for(const auto& j:reopened.jobs)if(j->id()==f.candidate->id())present=true;check(present==!accepted&&fileHash(f.originalBytes)==f.digest,"Fresh native startup preserves selected membership and original bytes");reopened.stop();}
   cases.push_back({{"mode",mode},{"complete",complete},{"worker",worker},{"published",published},{"accepted",accepted}});
  }
 }catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"cases",cases},{"error",error},{"reproduced",legacy&&error.empty()},{"scope","Canonical and actual owned dialog Existing/Cancel grouped save acceptance, capture/policy/intent, retained output and fresh startup. Model-locked IO remains canonical; no installed UI/IDM latency or power-loss acceptance."}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
