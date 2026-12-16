#include "RestartCatalogTestFixture.hpp"
#include "RestartInventoryResolution.hpp"
#include "RestartSourceRetirement.hpp"
#include "RetainedRestartPublication.hpp"

struct FinalFixture:Fixture {
 explicit FinalFixture(const fs::path& root):Fixture(root,CatalogFormat::RetiredRestart){
  auto lease=RetainedRestartPublication::prepare(manager,prepared);manager.save();
  if(!lease.resolve())throw std::runtime_error("Missing actual containing acknowledgement");
  auto final=RetainedRestartPublication::publish(manager,lease,prepared);
  if(!final->isPinned())throw std::runtime_error("Missing original final acceptance");prepared.reset();
 }
 void resolve(){auto owner=RestartInventoryResolution::prepareAccepted(manager,attempt);RestartInventoryResolution::commit(manager,owner);}
};
static Json saved(const fs::path& root){return parseCatalogDocument(readText(root/L"state.json"));}
int wmain(int argc,wchar_t** argv){
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);
 Json checks=Json::array();std::string error;
 auto check=[&](bool good,const char* name){checks.push_back({{"name",name},{"passed",good}});std::cerr<<(good?"PASS ":"FAIL ")<<name<<std::endl;};
 try{
  for(bool acknowledged:{false,true}){
   FinalFixture f(root/(acknowledged?L"inventory-lost-reply":L"inventory-rejected"));auto owner=RestartInventoryResolution::prepareAccepted(f.manager,f.attempt);
   const auto before=saved(f.manager.root);bool cut=false;size_t writes=0;
   CatalogCheckpointTestAccess::observe(f.manager,[&](const char* phase){if(std::string_view(phase)=="bytes-written")++writes;if(!cut&&std::string_view(phase)==(acknowledged?"control-catalog-written":"temporary-flushed")){cut=true;throw std::runtime_error("Controlled inventory reply failure");}});
   const bool failed=refuses([&]{RestartInventoryResolution::commit(f.manager,owner);});CatalogCheckpointTestAccess::observe(f.manager,{});
   check(cut&&failed!=acknowledged,"Inventory commit follows actual durable acknowledgement rather than successful reply delivery");
   check(acknowledged?f.manager.storageError.empty():!f.manager.storageError.empty(),"Inventory clears only an acknowledged reply error and retains an actual rejected-write error");
   check(acknowledged?saved(f.manager.root).at(RestartResolutionRecord::key)==owner->resolvedRecords():saved(f.manager.root)==before,"Inventory result is in actual containing bytes only after publication");
   const auto after=readText(f.manager.root/L"state.json");size_t retryWrites=0;CatalogCheckpointTestAccess::observe(f.manager,[&](const char* phase){if(std::string_view(phase)=="bytes-written")++retryWrites;});
   RestartInventoryResolution::commit(f.manager,owner);f.manager.stop();CatalogCheckpointTestAccess::observe(f.manager,{});
   check(retryWrites==(acknowledged?0u:1u)&&f.manager.storageError.empty(),"Inventory retry plus final Stop performs no redundant write after acknowledgement and one real write after rejection");
   check(!acknowledged||readText(f.manager.root/L"state.json")==after,"Completed inventory retry and shutdown leave exact acknowledged primary bytes unchanged");
  }
  for(bool outcome:{false,true})for(bool acknowledged:{false,true}){
   FinalFixture f(root/L"source"/(outcome?L"outcome":L"intent")/(acknowledged?L"lost-reply":L"rejected"));f.resolve();auto owner=RestartSourceRetirement::prepare(f.manager,f.attempt);
   const auto source=f.manager.root/L"restarts"/wide(f.attempt+".json");const auto final=f.manager.root/L"acceptances"/wide(str(f.preparations.at(f.attempt),"Final"));const auto finalHash=fileHash(final);const auto finalBytes=readText(final);int selected=0;bool cut=false,observed=false,cleanAtIntent=false;
   CatalogCheckpointTestAccess::observe(f.manager,[&](const char* phase){if(std::string_view(phase)==(acknowledged?"control-catalog-written":"temporary-flushed")&&++selected==(outcome?2:1)){cut=true;throw std::runtime_error("Controlled source reply failure");}});
   const bool failed=refuses([&]{owner->retire(f.manager,{},[&](const char* phase){if(!outcome&&std::string_view(phase)=="source-retirement-intent-acknowledged"){observed=true;cleanAtIntent=f.manager.storageError.empty();throw Cancelled();}});});CatalogCheckpointTestAccess::observe(f.manager,{});
   check(cut&&(outcome?failed!=acknowledged:failed),"Source intent and outcome cuts follow their actual containing acknowledgement boundaries");
   check(outcome?(acknowledged?f.manager.storageError.empty():!f.manager.storageError.empty()):(acknowledged?observed&&cleanAtIntent:!observed&&!f.manager.storageError.empty()),"Acknowledged source intent or outcome is clean immediately; rejected saves remain errors");
   check(fs::exists(source)!=outcome,"Paused intent leaves the actual source intact; outcome handling follows actual source deletion");
   const auto persisted=saved(f.manager.root);check(persisted.at(RestartSourceRecord::intentsKey).size()==(outcome||acknowledged?1u:0u)&&persisted.at(RestartSourceRecord::outcomesKey).size()==(outcome&&acknowledged?1u:0u),"Only genuinely acknowledged source intent and outcome enter the durable ledgers");
   size_t writes=0;CatalogCheckpointTestAccess::observe(f.manager,[&](const char* phase){if(std::string_view(phase)=="bytes-written")++writes;});
   owner->retire(f.manager);const auto durable=readText(f.manager.root/L"state.json");owner->retire(f.manager);f.manager.stop();CatalogCheckpointTestAccess::observe(f.manager,{});
   check(owner->phase()==RestartSourceRetirement::Phase::Durable&&f.manager.storageError.empty()&&writes==(outcome?(acknowledged?0u:1u):(acknowledged?1u:2u)),"Source retry publishes only missing dispositions; completed retries and all final Stop work add no writes");
   check(!fs::exists(source)&&readText(f.manager.root/L"state.json")==durable&&fileHash(final)==finalHash&&readText(final)==finalBytes,"Source completion preserves original final acceptance and exact durable primary through shutdown");
  }
 }catch(const std::exception& e){error=e.what();}
 if(error.empty()&&!fixtureCleanupError.empty())error=fixtureCleanupError;bool passed=error.empty();for(const auto& row:checks)passed=passed&&yes(row,"passed");
 atomicText(root/L"results.json",Json{{"passed",passed},{"checks",checks},{"error",error},{"scope","Actual independent inventory, source intent and source outcome acknowledgement versus rejected-write controls, immediate diagnostic state, exact retry/write counts and complete final Stop work. Original final acceptance and physical primary preserved. No grouped source retirement, installation or IDM timing claim."}}.dump(2),false);
 std::cout<<checks.size()<<" checks; "<<(passed?"passed":"failed")<<std::endl;return passed?0:1;
}
