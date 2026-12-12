#include "Core.hpp"
#include "CatalogAdmissionReservation.hpp"
#include "BrowserAdmissionContext.hpp"
#include <iostream>
using namespace udm;
static Json checks=Json::array();
static void check(bool ok,const std::string& name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
template<class Action>static void rejects(Action&& action,const std::string& name){bool rejected=false;try{action();}catch(const std::exception&){rejected=true;}check(rejected,name);}
#define UDM_MEDIA_CRASH_FIXTURE_NAME L"Udm.CatalogAdmissionReservationTests.exe"
#include "MediaAdmissionChecks.hpp"
int wmain(int argc,wchar_t** argv){
 BrowserAdmissionContext admissionContext;
 if(argc==4&&std::wstring(argv[1])==L"--media-crash-fixture")return mediaCrashChild(argv[2],utf8(argv[3]));
 if(argc!=2)return 2;const fs::path root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);std::string error;
 try{
  Json job={{"Id","reserved-job"},{"Folder",utf8((root/L"files").wstring())},{"FileName","video.mp4"},{"Status","Awaiting confirmation"},{"Video",nullptr},{"Audio",nullptr}};
  Json receipt={{"protocol",3},{"status","accepted"},{"id","reserved-job"},{"fingerprint","opaque-protected-fixture"}};
  const CatalogAdmissionReservation reservation("operation-a",job,receipt);
  Json base={{"Schema",1},{"Downloads",Json::array()},{"Settings",{{"Keep",true}}}};
  auto merged=base;reservation.overlay(merged);
  check(merged["Downloads"].size()==1&&merged["Downloads"][0]==job&&merged["BrowserCaptures"]["operation-a"]==receipt,"Overlay adds the exact reserved job and receipt together");
  auto once=merged;reservation.overlay(merged);check(merged==once,"Repeating the same reservation is idempotent");
  check(base["Downloads"].empty()&&!base.contains("BrowserCaptures"),"Preparing a persistence overlay leaves the source catalog unchanged");
  auto conflict=once;conflict["Downloads"][0]["FileName"]="changed.mp4";auto previous=conflict;
  rejects([&]{reservation.overlay(conflict);},"Changed job content cannot reuse a reserved identity");check(conflict==previous,"Job conflict leaves the detached snapshot unchanged");
  conflict=once;conflict["BrowserCaptures"]["operation-a"]["fingerprint"]="different";previous=conflict;
  rejects([&]{reservation.overlay(conflict);},"Changed receipt fingerprint cannot reuse a reserved token");check(conflict==previous,"Receipt conflict leaves the detached snapshot unchanged");
  conflict=once;conflict["Downloads"].push_back(job);rejects([&]{reservation.overlay(conflict);},"Duplicate reserved IDs in a snapshot are rejected");
  conflict=base;auto other=job;other["Id"]="other-job";conflict["Downloads"].push_back(other);previous=conflict;
  rejects([&]{reservation.overlay(conflict);},"An unrelated job cannot take a missing reservation's destination");check(conflict==previous,"Destination conflict publishes neither receipt nor reserved job");
  auto secondJob=job;secondJob["Id"]="second-job";secondJob["FileName"]="second.mp4";auto secondReceipt=receipt;secondReceipt["id"]="second-job";
  CatalogAdmissionReservation second("operation-b",secondJob,secondReceipt);second.overlay(merged);reservation.overlay(merged);
  check(merged["Downloads"].size()==2&&merged["BrowserCaptures"].size()==2&&yes(merged["Settings"],"Keep"),"Independent overlays preserve other reservations and unrelated settings");
  auto originalJob=job;job["FileName"]="outside-change.mp4";receipt["fingerprint"]="outside-change";auto detached=base;reservation.overlay(detached);
  check(detached["Downloads"][0]==originalJob&&str(detached["BrowserCaptures"]["operation-a"],"fingerprint")=="opaque-protected-fixture","Reservation owns immutable copies of its supplied job and receipt");
  conflict=base;conflict["BrowserCaptures"]=Json::array();rejects([&]{reservation.overlay(conflict);},"Malformed receipt stores are rejected");
  conflict=base;conflict["BrowserCaptures"]={{"operation-a",nullptr}};previous=conflict;rejects([&]{reservation.overlay(conflict);},"A null media receipt cannot masquerade as an optional expected preparation");check(conflict==previous,"Null receipt rejection leaves the original snapshot unchanged");
  rejects([&]{CatalogAdmissionReservation invalid("",originalJob,secondReceipt);},"An invalid reservation identity is rejected before overlay");
  {
   const Json expired={{"created",epoch()-172800000},{"status","released"},{"protocol",3}};
   const CatalogAdmissionReservation cleanup("operation-a",originalJob,once["BrowserCaptures"]["operation-a"],{{"expired",expired}});
   auto snapshot=base;snapshot["BrowserCaptures"]={{"expired",expired}};cleanup.overlay(snapshot);
   check(snapshot["BrowserCaptures"].size()==1&&!snapshot["BrowserCaptures"].contains("expired"),"An admission overlay removes the exact receipt values retired by its transaction");
   auto unchanged=snapshot;cleanup.overlay(snapshot);check(snapshot==unchanged,"Receipt cleanup is idempotent across containing writes");
   snapshot=base;auto newer=expired;newer["presentation"]={{"id","newer"}};snapshot["BrowserCaptures"]={{"expired",newer}};cleanup.overlay(snapshot);
   check(snapshot["BrowserCaptures"]["expired"]==newer,"An older cleanup reservation cannot remove a newer receipt value");
   Json full=Json::object();for(int i=0;i<2048;++i)full[std::to_string(i)]=expired;
   snapshot=base;snapshot["BrowserCaptures"]=full;auto previous=snapshot;
   rejects([&]{reservation.overlay(snapshot);},"An overlay cannot publish more receipts than the reader accepts");check(snapshot==previous,"Capacity rejection leaves both job and receipt snapshot unchanged");
   const CatalogAdmissionReservation retireAll("operation-a",originalJob,once["BrowserCaptures"]["operation-a"],full);retireAll.overlay(snapshot);
   check(snapshot["BrowserCaptures"].size()==1,"A full expired journal can be cleaned and admitted within the same snapshot");
   rejects([&]{CatalogAdmissionReservation invalid("operation-a",originalJob,once["BrowserCaptures"]["operation-a"],Json::array());},"Malformed cleanup metadata is rejected");
   rejects([&]{CatalogAdmissionReservation invalid("operation-a",originalJob,once["BrowserCaptures"]["operation-a"],{{"operation-a",expired}});},"An admission cannot retire its own accepted token");
  }
  {
   const Json expected={{"protocol",2},{"status","prepared"},{"created",1},{"request","opaque-protected-envelope"}};
   auto accepted=once["BrowserCaptures"]["operation-a"];accepted["protocol"]=2;
   CatalogAdmissionReservation transition("operation-a",originalJob,accepted,Json::object(),expected);auto snapshot=base;snapshot["BrowserCaptures"]={{"operation-a",expected}};transition.overlay(snapshot);
   check(snapshot["BrowserCaptures"]["operation-a"]==accepted&&snapshot["Downloads"].size()==1,"Prepared GET overlay atomically replaces its exact expected receipt and adds its job");auto stable=snapshot;transition.overlay(snapshot);check(snapshot==stable,"Accepted GET transition is idempotent in later containing snapshots");
   for(const std::string change:{"missing","released","changed"}){auto conflict=base;if(change!="missing"){conflict["BrowserCaptures"]={{"operation-a",expected}};if(change=="released")conflict["BrowserCaptures"]["operation-a"]["status"]="released";else conflict["BrowserCaptures"]["operation-a"]["request"]="different envelope";}const auto before=conflict;rejects([&]{transition.overlay(conflict);},"GET transition rejects missing, released or changed preparation");check(conflict==before,"An obsolete GET transition leaves its snapshot unchanged");}
   rejects([&]{CatalogAdmissionReservation invalid("operation-a",originalJob,accepted);},"Protocol 2 cannot use a media reservation without its exact expected preparation");
  }
  // Explicit native New needs its own retained-review and choice ownership.
  for(const auto protocol:{2,3})for(const std::string status:{"review","prepared"}){
   if(protocol==2&&status=="prepared")continue;
   auto next=originalJob;next["QueueMember"]=false;Json expected={{"created",1},{"protocol",protocol},{"status",status},{"request","retained protected request"},{"fingerprint","original-media-fingerprint"}};
   Json accepted={{"created",1},{"protocol",protocol},{"status","accepted"},{"id","reserved-job"},{"fingerprint",protocol==3?"original-media-fingerprint":"ordinary-fingerprint"},{"owner","review-new"},{"choiceBinding","protected-explicit-new-choice"},{"presentation",{{"id","reserved-job"},{"kind","download"}}}};
   CatalogAdmissionReservation fresh("review-new",next,accepted,Json::object(),expected,CatalogAdmissionDisposition::ReviewNew);auto snapshot=base;snapshot["BrowserCaptures"]={{"review-new",expected}};fresh.overlay(snapshot);
   check(snapshot["Downloads"].size()==1&&snapshot["Downloads"][0]==next&&snapshot["BrowserCaptures"]["review-new"]==accepted,"Explicit New overlays the exact new job and accepted retained-review receipt atomically");const auto stable=snapshot;fresh.overlay(snapshot);check(snapshot==stable,"Explicit New is idempotent across containing snapshots before live installation");
   check(fresh.exclusiveDestination()&&fresh.ownsDestination(fs::path(wide(str(next,"Folder")))/wide(str(next,"FileName"))),"Explicit New reserves its output independently of the original target");
   for(const std::string change:{"missing","changed","discarded"}){auto conflict=base;if(change!="missing"){auto row=expected;if(change=="changed")row["request"]="newer protected request";else row["status"]="discarded";conflict["BrowserCaptures"]={{"review-new",row}};}const auto before=conflict;rejects([&]{fresh.overlay(conflict);},"Explicit New cannot overwrite a missing, changed or discarded captured request");check(conflict==before,"Rejected Explicit New preserves the containing snapshot");}
   auto invalid=next;invalid["DuplicateOf"]="old-job";rejects([&]{CatalogAdmissionReservation bad("review-new",invalid,accepted,Json::object(),expected,CatalogAdmissionDisposition::ReviewNew);},"Explicit New never accepts duplicate-policy replacement ownership");
   invalid=next;invalid["QueueMember"]=true;rejects([&]{CatalogAdmissionReservation bad("review-new",invalid,accepted,Json::object(),expected,CatalogAdmissionDisposition::ReviewNew);},"Explicit New cannot become an automatically queued download before confirmation");
   auto wrong=accepted;wrong.erase("choiceBinding");rejects([&]{CatalogAdmissionReservation bad("review-new",next,wrong,Json::object(),expected,CatalogAdmissionDisposition::ReviewNew);},"Explicit New requires its separate native choice binding");
   if(status=="review")rejects([&]{CatalogAdmissionReservation bad("review-new",next,accepted,Json::object(),expected);},"A review transition cannot silently use the generic append disposition");
  }
  for(const int protocol:{2,3})for(const std::string status:{"review","prepared"}){
   if(protocol==2&&status=="prepared")continue;auto target=originalJob;target["Status"]="Paused";const auto key=existingCaptureTarget(target);
   Json expected={{"created",1},{"protocol",protocol},{"status",status},{"request","protected retained refresh"},{"fingerprint","original-media-fingerprint"},{"linkChoiceTarget","reserved-job"}};
   Json accepted={{"created",1},{"protocol",protocol},{"status","accepted"},{"id","reserved-job"},{"fingerprint","original-media-fingerprint"},{"owner","refresh-proposal"},{"choiceBinding","protected-refresh-choice"},{"targetBinding","protected-original-target"},{"proposalBinding","protected-new-proposal"},{"presentation",{{"id","reserved-job"},{"kind","refresh"}}}};
   Json plan={{"Id","reserved-job"},{"Destination",key.at("Destination")},{"Target",key},{"HadProposal",false},{"PreviousProposal",nullptr},{"Proposal","protected-new-offer"},{"PriorPresentations",Json::object()},{"ReviewStatus","Paused"},{"ReviewIndividual",nullptr}};
   const CatalogAdmissionReservation refresh("review-refresh",plan,accepted,Json::object(),expected,CatalogAdmissionDisposition::ReviewRefresh);auto snapshot=base;snapshot["Downloads"].push_back(target);snapshot["BrowserCaptures"]={{"review-refresh",refresh.stagedPreparation()}};refresh.overlay(snapshot);
   check(snapshot["BrowserCaptures"]["review-refresh"]==accepted&&str(snapshot["Downloads"][0],"ProtectedRefreshOffer")=="protected-new-offer","Explicit Review replacement atomically overlays only its exact original proposal and accepted receipt");const auto stable=snapshot;refresh.overlay(snapshot);check(snapshot==stable,"Explicit Review replacement is idempotent across accepted containing snapshots");check(refresh.refreshProposal()&&!refresh.exclusiveDestination(),"A review Refresh owns a proposal rather than a new output destination");
   for(const std::string change:{"request","status","individual","proposal","removed","destination","child"}){
    auto conflict=base;auto current=target;if(change=="request")current["Url"]="https://newer.example.test/file";else if(change=="status")current["Status"]="Downloading";else if(change=="individual")current["IndividualStart"]=true;else if(change=="proposal")current["ProtectedRefreshOffer"]="newer-offer";else if(change=="destination")current["FileName"]="newer-file.mp4";else if(change=="child")current["Video"]={{"Id","newer-child"},{"Url","https://newer.example.test/track"}};if(change!="removed")conflict["Downloads"].push_back(current);conflict["BrowserCaptures"]={{"review-refresh",refresh.stagedPreparation()}};refresh.overlay(conflict);
    check(str(conflict["BrowserCaptures"]["review-refresh"],"status")=="review"&&str(conflict["BrowserCaptures"]["review-refresh"],"request")=="protected retained refresh"&&!conflict["BrowserCaptures"]["review-refresh"].contains("presentation"),"Request/control/proposal/destination/child changes retain protected review instead of accepting an old Refresh");check(change=="removed"?conflict["Downloads"].empty():conflict["Downloads"][0]==current,"A rejected review Refresh never overwrites or resurrects the current original record");
   }
   auto progress=base;target["Received"]=32;target["Description"]="newer independent description";progress["Downloads"].push_back(target);progress["BrowserCaptures"]={{"review-refresh",refresh.stagedPreparation()}};refresh.overlay(progress);check(str(progress["BrowserCaptures"]["review-refresh"],"status")=="accepted"&&num(progress["Downloads"][0],"Received")==32&&str(progress["Downloads"][0],"Description")=="newer independent description","Exact proposal overlay preserves independent progress and descriptive edits");
   auto invalid=accepted;invalid.erase("choiceBinding");rejects([&]{CatalogAdmissionReservation bad("review-refresh",plan,invalid,Json::object(),expected,CatalogAdmissionDisposition::ReviewRefresh);},"A review Refresh requires its explicit native choice binding");
   if(status=="review")rejects([&]{CatalogAdmissionReservation bad("review-refresh",plan,accepted,Json::object(),expected,CatalogAdmissionDisposition::RefreshProposal);},"Generic prepared refresh ownership is not broadened to accept a retained review transition");
  }
  // Exercise the actual integrated admission, rollback, lost acknowledgement,
  // restart and refresh paths using the existing maintained crash fixtures.
  mediaAdmissionChecks(root/L"integrated");
 }catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"error",error},{"checks",checks}}.dump(2),false);
 std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
