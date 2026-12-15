#pragma once
#include "PreparedRestartAcceptance.hpp"
#include "FreshCatalogRoot.hpp"
#ifdef UDM_RESTART_CATALOG_PROOF_BASELINE
#include UDM_RESTART_CATALOG_PROOF_BASELINE
#else
#include "PublicationCatalogProof.hpp"
#endif
#include <iostream>
using namespace udm;
namespace udm {struct CatalogCheckpointTestAccess{static void observe(Manager& m,std::function<void(const char*)> fn){Lock lock(m.mutex);m.catalogCheckpoint=std::move(fn);}static void automatic(Manager& m){m.saveCatalog(true);}};}
template<class F>static bool refuses(F fn){try{fn();}catch(const std::exception&){return true;}return false;}
static std::string fixtureCleanupError;
static bool writable(const fs::path& path){Handle file(CreateFileW(path.c_str(),GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,nullptr,OPEN_EXISTING,0,nullptr));return static_cast<bool>(file);}
struct Fixture {
 fs::path root;Manager manager;JobPtr job;std::string origin,attempt=guid();Json generation,preparations;std::unique_ptr<RecoveryJournal> captured;std::shared_ptr<PreparedRestartAcceptance> prepared;CreatedRestartDraft* originalCreator=nullptr;
 static fs::path fresh(const fs::path& root,CatalogFormat format){fs::create_directories(root);const auto target=root/L"state";FreshCatalogRoot::create(target,{},format);return target;}
 explicit Fixture(fs::path path,CatalogFormat format=CatalogFormat::OriginBound,size_t chainLength=1):root(std::move(path)),manager(fresh(root,format)){
  auto prefs=manager.state["Settings"];prefs["DownloadFolder"]=utf8((root/L"files").wstring());prefs["CategoryFolders"]=false;prefs["PrefetchFileInfo"]=false;manager.setSettings(prefs);origin=str(manager.state,"RootOrigin");job=manager.add("https://example.invalid/owned","","owned.bin","Main queue",true);const auto before=job->snapshot();generation=before;generation["RestartAttempt"]=attempt;generation["Restarted"]="2026-12-14";generation["PartsFolder"]=utf8((manager.root/L"parts"/wide(attempt)).wstring());generation["Status"]="Paused";generation["FixtureTyped"]=1;generation["NullableFixture"]=nullptr;generation["ProtectedRequest"]="DO-NOT-COPY-PROTECTED-REQUEST";
  const auto restarts=manager.root/L"restarts",acceptances=manager.root/L"acceptances";fs::create_directories(restarts);fs::create_directories(acceptances);const auto prior=str(before,"PartsFolder").empty()?manager.root/L"parts"/wide(job->id()):fs::path(wide(str(before,"PartsFolder")));Json operation={{"Schema",1},{"Id",job->id()},{"Attempt",attempt},{"Before",before},{"Parts",utf8(prior.wstring())},{"Files",Json::array()},{"Committed",false}};
  if(!chainLength||chainLength>128)throw std::runtime_error("Unsupported fixture source count");std::vector<std::unique_ptr<CreatedRestartDraft>> originals;
  for(size_t i=0;i<chainLength;++i){if(i){const auto previous=generation;attempt=guid();generation["RestartAttempt"]=attempt;generation["PartsFolder"]=utf8((manager.root/L"parts"/wide(attempt)).wstring());operation["Attempt"]=attempt;operation["Before"]=previous;operation["Parts"]=previous.at("PartsFolder");}auto creator=CreatedRestartDraft::create(restarts/wide(attempt+".json"),operation,generation);creator->pinGeneration(generation);originalCreator=creator.get();originals.push_back(std::move(creator));}std::reverse(originals.begin(),originals.end());job->data=generation;manager.state["Queues"][0]["NullableFixture"]=nullptr;manager.state["BrowserCaptures"]={{"retained",{{"id",job->id()},{"status","accepted"},{"NullableFixture",nullptr},{"ProtectedRequest","DO-NOT-COPY-PROTECTED-ROUTING"}}}};manager.save();captured=RecoveryJournal::snapshot(manager.root/L"state.json");prepared=PreparedRestartAcceptance::prepare(acceptances,*captured,originals,origin);captured.reset();preparations={{attempt,prepared->descriptor().json()}};manager.state["RestartAcceptancePreparations"]=preparations;
 }
 ~Fixture(){CatalogCheckpointTestAccess::observe(manager,{});prepared.reset();captured.reset();try{manager.stop();}catch(const std::exception& e){fixtureCleanupError=e.what();std::cerr<<"fixture stop failed: "<<e.what()<<std::endl;}}
 static PublicationCatalogProof::Lease bindFor(Manager& manager,const Json& preparations,const RestartCatalogDisposition& requirements){
  return PublicationCatalogProof::prepareControl(manager,{}, {},nullptr,{},nullptr,{},{{"RestartAcceptancePreparations",&preparations}},{},{}
#if !defined(UDM_RESTART_CATALOG_PROOF_BASELINE) || defined(UDM_LIVE_FLOOR_BASELINE)
   ,&requirements
#endif
  );
 }
 PublicationCatalogProof::Lease bind(){return bindFor(manager,preparations,prepared->catalogDisposition());}
};
