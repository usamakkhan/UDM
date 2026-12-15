#include "FreshCatalogRoot.hpp"
#include "RestartDraftScope.hpp"
#include <type_traits>
#include <iostream>
using namespace udm;
namespace udm {struct CatalogCheckpointTestAccess {static void observe(Manager& m,std::function<void(const char*)> f){m.catalogCheckpoint=std::move(f);}};}
static_assert(!std::is_default_constructible_v<RestartDraftScope::Before>);
static_assert(!std::is_copy_constructible_v<RestartDraftScope::Before>);
static_assert(!std::is_move_constructible_v<RestartDraftScope::Before>);
template<class F>static bool refuses(F&& f){try{f();}catch(const std::exception&){return true;}return false;}
struct Fixture {
 fs::path folder;Manager m;JobPtr job;Json original;
 static fs::path initialize(const fs::path& root,CatalogFormat format){fs::create_directories(root);FreshCatalogRoot::create(root/L"state",{},format);return root/L"state";}
 Fixture(fs::path root,CatalogFormat format=CatalogFormat::RetiredRestart):folder(std::move(root)),m(initialize(folder,format)){
  auto settings=m.state["Settings"];settings["DownloadFolder"]=utf8((folder/L"files").wstring());settings["CategoryFolders"]=false;settings["PrefetchFileInfo"]=false;settings["DuplicatePolicy"]="Replace";m.setSettings(settings);
  job=m.add("https://example.invalid/before.bin","","before.bin","Main queue",true);original=job->data;
 }
 ~Fixture(){CatalogCheckpointTestAccess::observe(m,{});job->video.reset();job->audio.reset();job->data=original;m.jobs={job};m.stop();}
 struct Stage {Json next,operation;std::unique_ptr<CreatedRestartDraft> source;};
 Stage stage(bool pin=true){
  const auto attempt=guid();auto next=job->data;next["RestartAttempt"]=attempt;next["Restarted"]="2026-12-15";next["Status"]="Paused";next["PartsFolder"]=utf8((m.root/L"parts"/wide(attempt)).wstring());next.erase("DuplicateOf");
  auto parts=str(job->data,"PartsFolder");if(parts.empty())parts=utf8((m.root/L"parts"/wide(job->id())).wstring());
  Json operation={{"Schema",1},{"Id",job->id()},{"Attempt",attempt},{"Before",job->data},{"Parts",parts},{"Files",Json::array()},{"Committed",false}};
  auto generation=next;generation["Video"]=job->video?job->video->snapshot():Json();generation["Audio"]=job->audio?job->audio->snapshot():Json();
  const auto path=m.root/L"restarts"/(wide(attempt)+L".json");fs::create_directories(path.parent_path());auto source=CreatedRestartDraft::create(path,operation,generation);if(pin)source->pinGeneration(generation);return {next,operation,std::move(source)};
 }
 void pin(Stage& stage){auto generation=stage.next;generation["Video"]=job->video?job->video->snapshot():Json();generation["Audio"]=job->audio?job->audio->snapshot():Json();stage.source->pinGeneration(generation);}
};
int wmain(int argc,wchar_t** argv){if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);Json checks=Json::array();std::string error;
 auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{
 {Fixture f(root/L"legacy",CatalogFormat::OriginBound);RestartDraftScope scope(f.m);int observed=0;auto before=RestartDraftScope::captureBefore(f.m,f.job,[&](const char*){++observed;});check(!before&&observed==0,"Default format-four returns without allocating a BEFORE or invoking its observer");auto stage=f.stage();f.job->data=stage.next;check(RestartDraftScope::retain(f.m,std::move(stage.source)),"Legacy enclosing enrollment remains compatible without immutable BEFORE ownership");scope.prepare();scope.release();}
 {Fixture f(root/L"normal");check(!RestartDraftScope::captureBefore(f.m,f.job),"Unscoped production callers do not fabricate an enclosing owner");RestartDraftScope scope(f.m);int observed=0;auto before=RestartDraftScope::captureBefore(f.m,f.job,[&](const char* phase){if(std::string(phase)=="restart-before-captured")++observed;});check(bool(before)&&observed==1,"An admitted immutable scope captures the actual original producer before creating a source");auto stage=f.stage();const auto bytes=readText(stage.source->journalPath());RestartDraftScope::bindBefore(f.m,*before,*stage.source,stage.operation);RestartDraftScope::bindBefore(f.m,*before,*stage.source,stage.operation);f.job->data=stage.next;check(RestartDraftScope::retain(f.m,std::move(stage.source),{},std::move(before))&&!before&&!stage.source,"The native creator and its bound BEFORE transfer together into the live frame");f.job->data["Description"]="Authorized final metadata";scope.prepare();check(scope.preparedHeads().size()==1&&str(scope.preparedHeads()[0],"GenerationSha256")==RecoveryFingerprint::digestBytes(f.job->snapshot().dump()),"Final metadata remains authorized while the same native producer is retained");scope.release();check(!scope.active()&&scope.empty(),"Release expires the native frame and releases both retained owners");}
 {Fixture f(root/L"no-before");RestartDraftScope scope(f.m);auto stage=f.stage();f.job->data=stage.next;check(refuses([&]{RestartDraftScope::retain(f.m,std::move(stage.source));})&&bool(stage.source),"Immutable enrollment refuses a creator without captured native BEFORE and preserves caller ownership");check(stage.source->rollback(),"Refused enrollment retains exact-original rollback rather than leaking a deletion right");}
 for(const auto& mode:{"old-data","producer-clone","nested-clone","wrong-body","wrong-before","unpinned","wrong-manager","wrong-root","wrong-thread","nested-frame","released","destroyed"}){
  Fixture f(root/wide(mode));auto scope=std::make_unique<RestartDraftScope>(f.m);
  auto child=std::make_shared<Job>(f.job->data);child->data["Id"]=guid();f.job->video=child;
  auto before=RestartDraftScope::captureBefore(f.m,f.job);auto stage=f.stage(std::string(mode)!="unpinned");const auto oldRoot=f.m.root;bool rejected=false;
  if(std::string(mode)=="old-data")f.job->data["Description"]="Changed old metadata";
  if(std::string(mode)=="producer-clone")f.m.jobs={std::make_shared<Job>(f.job->snapshot())};
  if(std::string(mode)=="nested-clone")f.job->video=std::make_shared<Job>(child->snapshot());
  auto supplied=stage.operation;if(std::string(mode)=="wrong-body")supplied["Files"]=Json::array({{{"Name","0000.part"},{"Size",0},{"Stamp",0},{"Identity",Json()}}});if(std::string(mode)=="wrong-before")supplied["Before"]["Description"]="Forged predecessor";
  if(std::string(mode)=="wrong-root")f.m.root=f.folder/L"other-state";
  if(std::string(mode)=="released")scope->release();if(std::string(mode)=="destroyed")scope.reset();
  if(std::string(mode)=="wrong-thread"){std::thread worker([&]{rejected=refuses([&]{RestartDraftScope::bindBefore(f.m,*before,*stage.source,supplied);});});worker.join();}
  else if(std::string(mode)=="nested-frame"){RestartDraftScope inner(f.m);rejected=refuses([&]{RestartDraftScope::bindBefore(f.m,*before,*stage.source,supplied);});}
  else if(std::string(mode)=="wrong-manager"){Fixture other(root/L"other-owner");RestartDraftScope inner(other.m);rejected=refuses([&]{RestartDraftScope::bindBefore(other.m,*before,*stage.source,supplied);});}
  else rejected=refuses([&]{RestartDraftScope::bindBefore(f.m,*before,*stage.source,supplied);});
  f.m.root=oldRoot;check(rejected&&bool(before)&&bool(stage.source),"Changed BEFORE, copied producer, foreign body or expired/foreign frame refuses without transferring caller ownership");
  if(std::string(mode)=="unpinned"){f.pin(stage);RestartDraftScope::bindBefore(f.m,*before,*stage.source,stage.operation);check(true,"An unpinned refusal leaves both original owners usable for a correctly pinned retry");}
  check(stage.source->rollback(),"Every rejected binding preserves exact-original caller rollback");
 }
 for(const auto& mode:{"capture-metadata","capture-clone","cycle","alias","duplicate-root","null-root","depth"}){
  Fixture f(root/wide(mode));RestartDraftScope scope(f.m);auto child=std::make_shared<Job>(f.job->data);child->data["Id"]=guid();
  if(std::string(mode)=="cycle")f.job->video=f.job;
  if(std::string(mode)=="alias"){f.job->video=child;f.job->audio=child;}
  if(std::string(mode)=="duplicate-root")f.m.jobs.push_back(std::make_shared<Job>(f.job->snapshot()));if(std::string(mode)=="null-root")f.m.jobs.push_back({});
  if(std::string(mode)=="depth"){auto last=f.job;for(int n=0;n<256;++n){last->video=std::make_shared<Job>(child->data);last=last->video;}}
  const bool rejected=refuses([&]{RestartDraftScope::captureBefore(f.m,f.job,[&](const char*){if(std::string(mode)=="capture-metadata")f.job->data["Description"]="Callback changed predecessor";if(std::string(mode)=="capture-clone")f.m.jobs={std::make_shared<Job>(f.job->snapshot())};});});
  check(rejected&&!fs::exists(f.m.root/L"restarts"),"Capture rejects callback changes and ambiguous/cyclic/oversized native graphs before any source file is created");
 }
 for(bool sealed:{false,true}){
  Fixture f(root/(sealed?L"sealed-clone":L"retained-clone"));RestartDraftScope scope(f.m);auto before=RestartDraftScope::captureBefore(f.m,f.job);auto stage=f.stage();RestartDraftScope::bindBefore(f.m,*before,*stage.source,stage.operation);f.job->data=stage.next;RestartDraftScope::retain(f.m,std::move(stage.source),{},std::move(before));if(sealed)scope.prepare();const auto saved=readText(f.m.root/L"state.json");f.m.jobs={std::make_shared<Job>(f.job->snapshot())};check(refuses([&]{scope.prepare();})&&readText(f.m.root/L"state.json")==saved,"An equal-JSON producer replacement refuses before or after scope preparation without publishing");scope.release();
 }
 {Fixture f(root/L"retain-refusal");RestartDraftScope scope(f.m);auto before=RestartDraftScope::captureBefore(f.m,f.job);auto stage=f.stage();RestartDraftScope::bindBefore(f.m,*before,*stage.source,stage.operation);f.job->data=stage.next;f.m.jobs={std::make_shared<Job>(f.job->snapshot())};check(refuses([&]{RestartDraftScope::retain(f.m,std::move(stage.source),{},std::move(before));})&&bool(stage.source)&&bool(before)&&scope.empty(),"Rejected enrollment preserves both supplied owners when a clone replaces the bound producer");check(stage.source->rollback(),"Enrollment refusal retains the original source rollback capability");}
 {Fixture f(root/L"repeated");RestartDraftScope scope(f.m);for(int n=0;n<3;++n){auto before=RestartDraftScope::captureBefore(f.m,f.job);auto stage=f.stage();RestartDraftScope::bindBefore(f.m,*before,*stage.source,stage.operation);f.job->data=stage.next;RestartDraftScope::retain(f.m,std::move(stage.source),{},std::move(before));}scope.prepare();check(scope.size()==3&&scope.preparedHeads().size()==1,"Repeated generations keep distinct native BEFORE captures for one actual producer and one selected head");scope.release();}
 for(const auto& mode:{"accept","capture-failure","journal-clone"}){
  Fixture f(root/wide(std::string("actual-")+mode));const auto original=f.job;const auto saved=readText(f.m.root/L"state.json");size_t captures=0,journals=0;CatalogCheckpointTestAccess::observe(f.m,[&](const char* phase){if(std::string(phase)=="restart-before-captured"){++captures;if(std::string(mode)=="capture-failure")throw std::runtime_error("Injected BEFORE observer refusal");}if(std::string(phase)=="restart-journal-written"){++journals;if(std::string(mode)=="journal-clone"){auto clone=std::make_shared<Job>(original->snapshot());for(auto& job:f.m.jobs)if(job==original)job=clone;}}});
  if(std::string(mode)=="accept"){auto result=f.m.offerDownload("https://example.invalid/before.bin","","before.bin","Main queue",true);check(result==original&&captures==1&&journals==1,"The actual ordinary immutable Replace path captures and binds its native BEFORE exactly once");check(f.m.state["RestartAcceptancePreparations"].contains(str(result->data,"RestartAttempt"))&&Json::parse(readText(f.m.root/L"state.json")).at("RestartAcceptancePreparations").at(str(result->data,"RestartAttempt")).dump()==f.m.state["RestartAcceptancePreparations"].at(str(result->data,"RestartAttempt")).dump(),"The actual containing writer now anchors the original native acceptance before releasing its BEFORE owner");}
  else{check(refuses([&]{f.m.offerDownload("https://example.invalid/before.bin","","before.bin","Main queue",true);})&&f.m.jobs.size()==1&&f.m.jobs.front()==original&&readText(f.m.root/L"state.json")==saved,"Actual admission callback refusal restores the original native producer and exact saved catalog");size_t sources=0;if(fs::exists(f.m.root/L"restarts"))for(const auto& item:fs::directory_iterator(f.m.root/L"restarts"))++sources;check(sources==0,"Failed native capture/binding leaves no created source file behind");}
  CatalogCheckpointTestAccess::observe(f.m,{});
 }
 }catch(const std::exception& e){error=e.what();}
 const bool passed=error.empty()&&std::all_of(checks.begin(),checks.end(),[](const Json& c){return yes(c,"passed");});atomicText(root/L"results.json",Json{{"passed",passed},{"checks",checks},{"error",error},{"scope","Native live BEFORE producer/graph/frame binding only; no saved BEFORE, durable acceptance, adoption, retirement or IDM timing claim."}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(passed?"passed":error)<<std::endl;return passed?0:1;
}
