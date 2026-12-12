#include "ControlCatalogSave.hpp"
#include "CaptureTransactions.hpp"
#include "CapturePresentation.hpp"
#include "MediaAdmission.hpp"
#include "Version.hpp"
#include <iostream>
using namespace udm;
namespace udm {struct CatalogCheckpointTestAccess {static CatalogAdmissionRegistry& registry(Manager& m){return *m.admissionRegistry;}};}
static std::string token(){auto id=guid();for(int i:{20,16,12,8})id.insert(i,"-");return std::to_string(epoch())+"-"+id;}
int wmain(int argc,wchar_t** argv){if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);Json checks=Json::array(),observed;std::string error;
 try{{Manager m(root/L"state");auto settings=m.state["Settings"];settings["PrefetchFileInfo"]=false;settings["CategoryFolders"]=false;settings["DuplicatePolicy"]="Existing";settings["DownloadFolder"]=utf8((root/L"files").wstring());m.setSettings(settings);const Json request={{"action","add"},{"url","https://example.invalid/file.bin"},{"filename","file.bin"}};auto original=m.receive(request);original->data["Status"]="Paused";m.save();fs::create_directories(original->target().parent_path());atomicText(original->target(),"original partial",false);const auto digest=fileHash(original->target());const auto capture=token();prepareCapture(m,{{"captureToken",capture},{"download",request}});const auto prepared=m.state["BrowserCaptures"][capture];const auto envelope=preparedCaptureEnvelope(prepared);const auto fingerprint=mediaAdmissionDigest(envelope),binding=protect(fingerprint);const auto key=existingCaptureTarget(*original);
  auto& registry=CatalogCheckpointTestAccess::registry(m);auto native=registry.acquire(capture,binding,fingerprint);Json accepted={{"created",num(prepared,"created")},{"protocol",2},{"status","accepted"},{"id",original->id()},{"fingerprint",binding},{"owner","existing-reuse"},{"targetBinding",protect(mediaAdmissionDigest(key))},{"presentation",{{"id",original->id()},{"kind","existing"}}}};auto reservation=std::make_shared<const CatalogAdmissionReservation>(capture,key,accepted,Json::object(),prepared,CatalogAdmissionDisposition::ExistingReuse);native.prepare(reservation);m.state["BrowserCaptures"][capture]=reservation->stagedPreparation();
  const auto selected=original->snapshot();const auto beforeDisk=readText(m.root/L"state.json");bool saved=false,oldAccepted=false;std::string rejection;
  {Lock lock(m.mutex);m.jobs.clear();eraseCapturePresentations(m.state,original->id());auto expected=CatalogAdmissionRegistry::controlCaptureOutcomes(m);observed["previewStatus"]=str(expected[capture],"status");observed["previewHasPresentation"]=expected[capture].contains("presentation");auto proof=PublicationCatalogProof::prepareControl(m,{{selected,selected,false}},{},nullptr,{{capture,&m.state["BrowserCaptures"][capture]}});
   // The original captured write has just failed and released its final ticket.
   // Its resolver can run outside Manager::mutex before this newer save starts.
   oldAccepted=native.resolve();try{m.save();}catch(const std::exception& e){rejection=e.what();}saved=proof.resolve();
  }
  const auto disk=Json::parse(readText(m.root/L"state.json"));observed.update({{"olderCaptureAccepted",oldAccepted},{"newerControlAccepted",saved},{"rejection",rejection},{"diskJobs",disk["Downloads"].size()},{"diskCaptureStatus",str(disk["BrowserCaptures"][capture],"status")},{"catalogUnchangedBeforeRollback",readText(m.root/L"state.json")==beforeDisk},{"partialPreserved",fs::exists(original->target())&&fileHash(original->target())==digest}});
  if(!saved){m.jobs={original};m.state["BrowserCaptures"][capture]=prepared;}native.release();m.stop();
  const bool ok=saved&&!oldAccepted&&observed["partialPreserved"]==true&&observed["diskJobs"]==0&&str(observed,"diskCaptureStatus")=="prepared";checks.push_back({{"name","A failed older capture resolver cannot reject an independently published newer removal"},{"passed",ok}});if(!ok)throw std::runtime_error("Newer Remove was rejected because its receipt preview became stale");
 }}catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"version",UDM_VERSION_STRING},{"passed",error.empty()},{"checks",checks},{"observed",observed},{"error",error},{"scope","Native registry preparation and control proof with the older resolver exhausted before the actual catalog snapshot. No GUI, browser input or IDM comparison."}}.dump(2),false);std::cout<<observed.dump(2)<<"\n";return error.empty()?0:1;
}
