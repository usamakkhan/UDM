#include "FreshCatalogRoot.hpp"
#include "RestartDraftScope.hpp"
#include <iostream>
#include <type_traits>
using namespace udm;
namespace udm {struct CatalogCheckpointTestAccess {static void observe(Manager& m,std::function<void(const char*)> f){m.catalogCheckpoint=std::move(f);}static unsigned long long sequence(Manager& m){return m.catalogSequence;}};}
template<class T,class=void>struct PublicImageCapture:std::false_type{};
template<class T>struct PublicImageCapture<T,std::void_t<decltype(std::declval<T&>().guardCatalogImage(false,nullptr))>>:std::true_type{};
static_assert(!PublicImageCapture<RestartDraftScope>::value,"Only the native containing helper may enroll a mutable capture context.");
static_assert(!std::is_default_constructible_v<EnclosingRestartCatalogImage>);
static_assert(!std::is_copy_constructible_v<EnclosingRestartCatalogImage>);
static_assert(!std::is_move_constructible_v<EnclosingRestartCatalogImage>);
static_assert(!std::is_constructible_v<EnclosingRestartCatalogImage,std::string>);
template<class F>static bool refuses(F&& f){try{f();}catch(const std::exception&){return true;}return false;}
struct Fixture {
 fs::path folder,root,partial;Manager m;JobPtr job,track;Json original;std::string disk,partialHash;
 static fs::path initialize(const fs::path& root,CatalogFormat format){fs::create_directories(root);FreshCatalogRoot::create(root/L"state",{},format);return root/L"state";}
 Fixture(fs::path path,CatalogFormat format=CatalogFormat::RetiredRestart):folder(std::move(path)),root(folder/L"state"),m(initialize(folder,format)){
  auto prefs=m.state["Settings"];prefs["DownloadFolder"]=utf8((folder/L"files").wstring());prefs["CategoryFolders"]=false;prefs["PrefetchFileInfo"]=false;prefs["DuplicatePolicy"]="Replace";m.setSettings(prefs);
  job=m.add("https://example.invalid/image.bin","","image.bin","Main queue",true);track=m.add("https://example.invalid/track.bin","","track.bin","Main queue",true);m.jobs.erase(std::remove(m.jobs.begin(),m.jobs.end(),track),m.jobs.end());job->video=track;
  partial=root/L"parts"/wide(job->id())/L"0000.part";atomicText(partial,"owned original partial",false);job->data["PartsFolder"]=utf8(partial.parent_path().wstring());job->data["Received"]=fs::file_size(partial);m.save();original=job->data;disk=readText(root/L"state.json");partialHash=fileHash(partial);
 }
 ~Fixture(){CatalogCheckpointTestAccess::observe(m,{});m.root=root;job->video=track;job->audio.reset();m.stop();}
 JobPtr replace(){return m.offerDownload("https://example.invalid/image.bin","","image.bin","Main queue",true);}
};
int wmain(int argc,wchar_t** argv){if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);Json checks=Json::array(),cases=Json::array();std::string error;
 auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{
 for(auto format:{CatalogFormat::ImmutableRestart,CatalogFormat::ResolvedRestart,CatalogFormat::RetiredRestart}){
  Fixture f(root/(L"accepted-"+std::to_wstring(static_cast<int>(format))),format);std::shared_ptr<const EnclosingRestartCatalogImage> image;size_t frozen=0,writes=0;bool exact=false,validated=false;
  CatalogCheckpointTestAccess::observe(f.m,[&](const char* phase){if(std::string(phase)=="restart-catalog-image-frozen"){++frozen;image=RestartDraftScope::capturedFor(f.m);if(image){image->validate(f.m);validated=true;}}if(std::string(phase)=="control-catalog-written"){++writes;exact=image&&image->bytes()==readText(f.root/L"state.json");}});
  auto result=f.replace();CatalogCheckpointTestAccess::observe(f.m,{});
  check(result==f.job&&frozen==1&&writes==1&&exact&&validated,"The real enclosing writer freezes and publishes the exact same native serializer buffer once");
  check(image&&image->observedWriterSequence()>0&&Json::parse(image->bytes())==f.m.snapshot(),"The image includes the actual final job tree, routing and complete catalog overlays");
  check(refuses([&]{image->validate(f.m);})&&!RestartDraftScope::capturedFor(f.m),"A completed enclosing frame cannot reuse its immutable image as live input authority");
  check(fileHash(f.partial)==f.partialHash,"Image ownership grants no partial-file retirement permission");
  size_t ordinary=0;CatalogCheckpointTestAccess::observe(f.m,[&](const char* phase){if(std::string(phase)=="restart-catalog-image-frozen")++ordinary;});f.m.save();CatalogCheckpointTestAccess::observe(f.m,{});check(ordinary==0,"An ordinary immutable-root save outside its enclosing owner creates no image capture");
 }
 {Fixture f(root/L"legacy",CatalogFormat::OriginBound);size_t frozen=0;CatalogCheckpointTestAccess::observe(f.m,[&](const char* phase){if(std::string(phase)=="restart-catalog-image-frozen")++frozen;});auto result=f.replace();CatalogCheckpointTestAccess::observe(f.m,{});check(result==f.job&&frozen==0&&!RestartDraftScope::capturedFor(f.m),"Default format-four performs its original enclosing write without an image, graph capture or new callback");check(!fs::exists(f.partial),"Default legacy canonical retirement retains its established accepted outcome");}
 for(const std::string phase:{"restart-catalog-image-frozen","snapshot-prepared","directories-ready","temporary-opened","bytes-written","temporary-flushed"})for(const std::string mode:{"producer","child","metadata","root","cycle","routing"}){
  Fixture f(root/wide(phase+"-"+mode));bool injected=false,failed=false;size_t writes=0;std::shared_ptr<const EnclosingRestartCatalogImage> image;
  CatalogCheckpointTestAccess::observe(f.m,[&](const char* point){if(std::string(point)=="restart-catalog-image-frozen")image=RestartDraftScope::capturedFor(f.m);if(std::string(point)=="control-catalog-written")++writes;if(!injected&&point==phase){injected=true;if(mode=="producer"){auto clone=std::make_shared<Job>(f.job->snapshot());for(auto& job:f.m.jobs)if(job==f.job)job=clone;}if(mode=="child")f.job->video=std::make_shared<Job>(f.track->snapshot());if(mode=="metadata")f.job->data["Description"]="Changed after freezing";if(mode=="root")f.m.root=f.folder/L"foreign-state";if(mode=="cycle")f.job->video=f.job;if(mode=="routing")f.m.state["Queues"][0]["Enabled"]=!yes(f.m.state["Queues"][0],"Enabled");}});
  try{f.replace();}catch(const std::exception&){failed=true;}CatalogCheckpointTestAccess::observe(f.m,{});f.m.root=f.root;
  check(injected&&failed&&writes==0,"Changed native inputs at every pre-publication callback refuse before any containing acknowledgement");
  check(f.m.jobs.size()==1&&f.m.jobs.front()==f.job&&f.job->video==f.track&&f.job->data==f.original&&readText(f.root/L"state.json")==f.disk,"Rejected actual admission restores the original producer, nested identity, job metadata and saved catalog");
  check(fileHash(f.partial)==f.partialHash,"Refused image publication preserves every original partial byte");
  check(image&&refuses([&]{image->validate(f.m);}),"A refused frame's retained image remains an observation without reusable native authorization");if(mode=="routing")check(!yes(f.m.state["Queues"][0],"Enabled"),"A job-only rollback preserves an unowned routing change for its own later checkpoint");cases.push_back({{"phase",phase},{"mode",mode},{"writes",writes}});
 }
 {Fixture f(root/L"reentrant");bool refused=false,same=false;size_t frozen=0,writes=0;CatalogCheckpointTestAccess::observe(f.m,[&](const char* phase){if(std::string(phase)=="restart-catalog-image-frozen"){++frozen;const auto sequence=CatalogCheckpointTestAccess::sequence(f.m);refused=refuses([&]{f.m.save();});same=CatalogCheckpointTestAccess::sequence(f.m)==sequence;}if(std::string(phase)=="control-catalog-written")++writes;});auto result=f.replace();CatalogCheckpointTestAccess::observe(f.m,{});check(result==f.job&&refused&&same,"A reentrant writer refuses before allocating another catalog sequence");check(frozen==1&&writes==1&&f.m.snapshot()==Json::parse(readText(f.root/L"state.json")),"Reentrant refusal keeps one complete accepted enclosing publication");}
 {Fixture f(root/L"foreign");bool wrongManager=false,wrongThread=false,valid=false;CatalogCheckpointTestAccess::observe(f.m,[&](const char* phase){if(std::string(phase)!="restart-catalog-image-frozen")return;auto image=RestartDraftScope::capturedFor(f.m);Fixture other(root/L"other-root",CatalogFormat::OriginBound);wrongManager=refuses([&]{image->validate(other.m);});std::thread worker([&]{wrongThread=refuses([&]{image->validate(f.m);});});worker.join();image->validate(f.m);valid=true;});f.replace();CatalogCheckpointTestAccess::observe(f.m,{});check(wrongManager&&wrongThread&&valid,"Image ownership remains bound to the actual Manager, thread and live frame while another root saves normally");}
 {Fixture f(root/L"lost-reply");bool lost=false;size_t writes=0;CatalogCheckpointTestAccess::observe(f.m,[&](const char* phase){if(std::string(phase)=="control-catalog-written"){++writes;lost=true;throw std::runtime_error("Injected acknowledged containing reply loss");}});auto result=f.replace();CatalogCheckpointTestAccess::observe(f.m,{});check(lost&&writes==1&&result==f.job&&f.m.storageError.empty()&&f.m.snapshot()==Json::parse(readText(f.root/L"state.json")),"Acknowledged reply loss preserves the accepted AFTER state rather than restoring BEFORE");}
 }catch(const std::exception& e){error=e.what();}
 const bool passed=error.empty()&&std::all_of(checks.begin(),checks.end(),[](const Json& c){return yes(c,"passed");});atomicText(root/L"results.json",Json{{"passed",passed},{"checks",checks},{"cases",cases},{"error",error},{"scope","Exact native in-memory serializer image and final graph/frame publication fences. Not a file fingerprint, saved BEFORE, durable restart acceptance, adoption, source deletion or installed IDM timing."}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(passed?"passed":error)<<std::endl;return passed?0:1;
}
