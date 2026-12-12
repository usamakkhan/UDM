#pragma once
#include "Core.hpp"
#include "WindowsPath.hpp"
#include "ExistingCaptureTarget.hpp"
#include "PreparedRefreshView.hpp"
#include "LegacyRefreshTransport.hpp"
#include "PostBodyReferences.hpp"
namespace udm {
enum class CatalogAdmissionDisposition {AppendOwned,ExistingReuse,RefreshProposal,ReviewDiscard,ReviewNew,ReviewRefresh,LegacyPending,LegacyRefreshPrepared,RetainReview};
// Immutable reservation for protocol-3 media or an exact protocol-2 preparation.
// This is not a token registry or an asynchronous acceptance decision. Callers
// must still reserve ownership/lifetime before using overlays concurrently.
class CatalogAdmissionReservation {
 std::string token,id;
 std::wstring destination;
 Json job,receipt,retiredReceipts,expectedReceipt,stagedReceipt;
 const CatalogAdmissionDisposition disposition;
 PreparedRefreshViewPtr refreshView;
 static std::wstring destinationKey(const Json& record){
  const auto folder=str(record,"Folder"),name=str(record,"FileName");
  if(folder.empty()||name.empty()||!fs::path(wide(folder)).is_absolute()||safeName(name)!=name)
   throw std::runtime_error("Invalid reserved media destination.");
  return windowsPath::key(fs::path(wide(folder))/wide(name));
 }
 static bool sameDestination(const std::wstring& a,const std::wstring& b)noexcept{return windowsPath::equal(a,b);}
public:
 CatalogAdmissionReservation(std::string operation,Json download,Json accepted,Json retired=Json::object(),Json expected=Json(),CatalogAdmissionDisposition mode=CatalogAdmissionDisposition::AppendOwned):token(std::move(operation)),id(str(download,"Id")),job(std::move(download)),receipt(std::move(accepted)),retiredReceipts(std::move(retired)),expectedReceipt(std::move(expected)),disposition(mode){
  if(disposition==CatalogAdmissionDisposition::RetainReview){
   const auto protocol=num(expectedReceipt,"protocol");auto next=expectedReceipt;next["status"]="review";
   if(receipt.contains("linkChoiceTarget")){if(!receipt.at("linkChoiceTarget").is_string()||str(receipt,"linkChoiceTarget").empty())throw std::runtime_error("Invalid retained-review target.");next["linkChoiceTarget"]=receipt.at("linkChoiceTarget");}
   if(!next.contains("fingerprint"))next["fingerprint"]=str(receipt,"fingerprint");
   if(token.empty()||!job.is_null()||!retiredReceipts.is_object()||!retiredReceipts.empty()||!expectedReceipt.is_object()||(protocol!=2&&protocol!=3)||str(expectedReceipt,"status")!="prepared"||expectedReceipt.contains("presentation")||str(expectedReceipt,"request").empty()||str(receipt,"fingerprint").empty()||receipt!=next)throw std::runtime_error("Invalid retained-review transition.");
   return;
  }
  if(disposition==CatalogAdmissionDisposition::LegacyRefreshPrepared){
   if(token.empty()||!job.is_null()||!retiredReceipts.is_object()||retiredReceipts.contains(token)||!expectedReceipt.is_null()||!legacyRefreshTransport(receipt)||str(receipt,"status")!="prepared"||num(receipt,"envelope")!=1||str(receipt,"fingerprint").empty()||str(receipt,"request").empty()||receipt.size()!=7)throw std::runtime_error("Invalid retained legacy refresh preparation.");
   return;
  }
  if(disposition==CatalogAdmissionDisposition::LegacyPending){
   if(token.empty()||!job.is_null()||!retiredReceipts.is_object()||retiredReceipts.contains(token)||!expectedReceipt.is_null()||!receipt.is_object()||num(receipt,"protocol")!=1||str(receipt,"status")!="pending"||str(receipt,"fingerprint").empty()||receipt.size()!=4)
    throw std::runtime_error("Invalid legacy capture ownership barrier.");
   return;
  }
  if(disposition==CatalogAdmissionDisposition::ReviewDiscard){
   const auto protocol=num(expectedReceipt,"protocol");const auto status=str(expectedReceipt,"status");
   if(token.empty()||!job.is_null()||!retiredReceipts.is_object()||!retiredReceipts.empty()||!expectedReceipt.is_object()||(protocol!=2&&protocol!=3)||(status!="review"&&!((protocol==3||legacyRefreshTransport(expectedReceipt))&&status=="prepared"))||str(expectedReceipt,"request").empty()||!receipt.is_object()||num(receipt,"protocol")!=protocol||num(receipt,"created")!=num(expectedReceipt,"created")||str(receipt,"status")!="discarded"||str(receipt,"fingerprint").empty()||receipt.size()!=(legacyRefreshTransport(expectedReceipt)?5u:4u)||(legacyRefreshTransport(expectedReceipt)&&str(receipt,"legacyFingerprint")!=str(expectedReceipt,"legacyFingerprint")))
    throw std::runtime_error("Invalid captured-review discard reservation.");
   return;
  }
  const bool legacy=num(receipt,"protocol")==1&&expectedReceipt.is_object()&&num(expectedReceipt,"protocol")==1&&str(expectedReceipt,"status")=="pending"&&str(expectedReceipt,"fingerprint")==str(receipt,"fingerprint")&&!str(receipt,"fingerprint").empty()&&(disposition==CatalogAdmissionDisposition::AppendOwned||disposition==CatalogAdmissionDisposition::ExistingReuse);
  const bool prepared=legacy||((num(receipt,"protocol")==2||num(receipt,"protocol")==3)&&expectedReceipt.is_object()&&num(expectedReceipt,"protocol")==num(receipt,"protocol")&&str(expectedReceipt,"status")=="prepared"&&!str(expectedReceipt,"request").empty());
  const bool reviewed=(disposition==CatalogAdmissionDisposition::ReviewNew||disposition==CatalogAdmissionDisposition::ReviewRefresh)&&expectedReceipt.is_object()&&(num(receipt,"protocol")==2||num(receipt,"protocol")==3)&&num(expectedReceipt,"protocol")==num(receipt,"protocol")&&(str(expectedReceipt,"status")=="review"||((num(receipt,"protocol")==3||legacyRefreshTransport(expectedReceipt))&&str(expectedReceipt,"status")=="prepared"))&&!str(expectedReceipt,"request").empty();
  if(token.empty()||id.empty()||!job.is_object()||!receipt.is_object()||!(prepared||reviewed||(num(receipt,"protocol")==3&&expectedReceipt.is_null()))||str(receipt,"status")!="accepted"||str(receipt,"id")!=id||str(receipt,"fingerprint").empty())
   throw std::runtime_error("Invalid reserved media receipt.");
  if(disposition==CatalogAdmissionDisposition::ReviewNew&&(!reviewed||!retiredReceipts.empty()||str(receipt,"owner")!="review-new"||str(receipt,"choiceBinding").empty()||str(job,"Status")!="Awaiting confirmation"||yes(job,"QueueMember")||yes(job,"IndividualStart")||!str(job,"DuplicateOf").empty()||!str(job,"ReplacementOf").empty()||job.contains("OriginalResponse")||str(receipt.value("presentation",Json::object()),"kind")!="download"||str(receipt.value("presentation",Json::object()),"id")!=id||(num(receipt,"protocol")==3&&str(receipt,"fingerprint")!=str(expectedReceipt,"fingerprint"))))throw std::runtime_error("Invalid explicit new-download review reservation.");
  if(disposition==CatalogAdmissionDisposition::ExistingReuse){
   if(!prepared||(num(receipt,"protocol")!=2&&!legacy)||!retiredReceipts.empty()||expectedReceipt.contains("presentation")||str(receipt,"owner")!="existing-reuse"||str(receipt,"targetBinding").empty()||str(receipt.value("presentation",Json::object()),"kind")!="existing"||str(job,"Destination").empty())throw std::runtime_error("Invalid existing-download receipt reservation.");
   destination=wide(str(job,"Destination"));stagedReceipt=expectedReceipt;stagedReceipt["presentation"]=receipt.at("presentation");
  }else if(disposition==CatalogAdmissionDisposition::RefreshProposal||disposition==CatalogAdmissionDisposition::ReviewRefresh){
   if(!(disposition==CatalogAdmissionDisposition::ReviewRefresh?reviewed:prepared)||!retiredReceipts.empty()||expectedReceipt.contains("presentation")||str(receipt,"owner")!="refresh-proposal"||str(receipt,"targetBinding").empty()||str(receipt,"proposalBinding").empty()||str(receipt.value("presentation",Json::object()),"kind")!="refresh"||str(job,"Destination").empty()||!job.contains("Target")||!job["Target"].is_object()||str(job["Target"],"Id")!=id||str(job["Target"],"Destination")!=str(job,"Destination")||str(job,"Proposal").empty()||!job.contains("HadProposal")||!job["HadProposal"].is_boolean()||!job.contains("PreviousProposal")||(yes(job,"HadProposal")?!job["PreviousProposal"].is_string():!job["PreviousProposal"].is_null()))throw std::runtime_error("Invalid refresh-proposal reservation.");
   if(disposition==CatalogAdmissionDisposition::ReviewRefresh&&(str(receipt,"choiceBinding").empty()||str(job,"ReviewStatus").empty()||!job.contains("ReviewIndividual")||(!job["ReviewIndividual"].is_null()&&!job["ReviewIndividual"].is_boolean())||(num(receipt,"protocol")==3&&str(receipt,"fingerprint")!=str(expectedReceipt,"fingerprint"))))throw std::runtime_error("Invalid explicit refresh review reservation.");
   destination=wide(str(job,"Destination"));stagedReceipt=expectedReceipt;stagedReceipt["presentation"]=receipt.at("presentation");
   const auto prior=job.value("PriorPresentations",Json::object());if(!prior.is_object()||prior.contains(token))throw std::runtime_error("Invalid superseded refresh presentations.");
   for(auto it=prior.begin();it!=prior.end();++it)if(str(it.value(),"status")!="accepted"||str(it.value(),"id")!=id||str(it.value().value("presentation",Json::object()),"id")!=id||str(it.value().value("presentation",Json::object()),"kind")!="refresh")throw std::runtime_error("A superseded refresh presentation belongs to another target.");
   if(job.contains("Display")){const auto& display=job.at("Display");const auto selection=str(display,"fingerprint");if(selection.size()!=64||selection.find_first_not_of("0123456789abcdef")!=std::string::npos||str(display,"address").empty())throw std::runtime_error("Invalid prepared refresh display.");std::shared_ptr<const PreparedRefreshMedia> details;if(display.contains("media")){const auto& media=display.at("media");details=std::make_shared<const PreparedRefreshMedia>(str(media,"format"),str(media,"output"),yes(media,"sabr"),num(media,"retained"),num(media,"completed"));}if((num(receipt,"protocol")==3)!=bool(details))throw std::runtime_error("Prepared refresh display has the wrong media protocol.");refreshView=std::make_shared<const PreparedRefreshView>(token,selection,id,str(display,"name"),str(display,"address"),str(display,"page"),num(display,"received"),(int)num(receipt,"protocol"),std::move(details));}
  }else{if(str(receipt,"owner")=="existing-reuse"||str(receipt,"owner")=="refresh-proposal")throw std::runtime_error("An existing target cannot own an appended job.");destination=destinationKey(job);}
  if(!retiredReceipts.is_object()||retiredReceipts.contains(token))throw std::runtime_error("Invalid reserved receipt cleanup.");
 }
 void retainPostBodyReferences(PostBodyReferences& refs)const{refs.job(job);refs.capture(receipt);refs.capture(expectedReceipt);refs.capture(stagedReceipt);}
 const std::string& operation()const noexcept{return token;}
 const std::string& jobId()const noexcept{return id;}
 const std::string& binding()const{return receipt.at("fingerprint").get_ref<const std::string&>();}
 bool existingReuse()const noexcept{return disposition==CatalogAdmissionDisposition::ExistingReuse;}
 bool refreshProposal()const noexcept{return disposition==CatalogAdmissionDisposition::RefreshProposal||disposition==CatalogAdmissionDisposition::ReviewRefresh;}
 bool reviewDiscard()const noexcept{return disposition==CatalogAdmissionDisposition::ReviewDiscard;}
 PreparedRefreshViewPtr preparedRefreshView()const noexcept{return refreshView;}
 const Json& stagedPreparation()const{return stagedReceipt;}
 bool exclusiveDestination()const{return (disposition==CatalogAdmissionDisposition::AppendOwned||disposition==CatalogAdmissionDisposition::ReviewNew)&&str(job,"DuplicateOf").empty();}
 bool sharesDestination(const CatalogAdmissionReservation& other)const noexcept{return sameDestination(destination,other.destination);}
 bool ownsDestination(const fs::path& path)const{return sameDestination(destination,windowsPath::key(path));}
 bool requiresDirectory(const fs::path& path)const{return windowsPath::descendant(destination,windowsPath::key(path));}
 void mergeDiscardReceipt(Json& rows)const{
  if(!reviewDiscard()||!rows.is_object())throw std::runtime_error("Invalid captured-review discard store.");
  const auto found=rows.find(token);if(found==rows.end()||(*found!=expectedReceipt&&*found!=receipt))throw std::runtime_error("The captured request changed before discard was saved. Review its current details.");
  *found=receipt;
 }
 Json reuseReceipt(const Json& rows)const{
  if(!existingReuse()||!rows.is_object())throw std::runtime_error("Invalid existing capture receipt store.");const auto found=rows.find(token);if(found==rows.end())throw std::runtime_error("The existing capture preparation disappeared.");
  if(*found==stagedReceipt)return receipt;
  auto retired=receipt;retired.erase("presentation");
  // Pause/Resume/Remove and request changes already erase capture presentations
  // in their canonical save. Their newer decision wins over this pending route.
  if(*found==expectedReceipt||*found==retired)return retired;
  if(*found==receipt)return *found;
  throw std::runtime_error("The existing capture receipt changed before acceptance.");
 }
 void mergeReuseReceipts(Json& rows,const Json& currentTarget)const{
  auto accepted=reuseReceipt(rows);
  // A newer request/session/path or removal supersedes the automatic route.
  // Never make its canonical save fail or copy an old job over the new one.
  if(currentTarget.is_null()||currentTarget!=job)accepted.erase("presentation");
  rows[token]=std::move(accepted);
 }
 // Mutate only the proposed field on a current snapshot, never install a saved
 // original job. Conflicts durably retain the protected preparation for review.
 bool mergeRefreshProposal(Json& rows,Json* current)const{
  if(!refreshProposal()||!rows.is_object())throw std::runtime_error("Invalid refresh-proposal store.");const auto found=rows.find(token);if(found==rows.end())throw std::runtime_error("The refresh preparation disappeared.");
  auto review=expectedReceipt;review["status"]="review";review["linkChoiceTarget"]=id;
  auto retired=receipt;retired.erase("presentation");
  if(*found==review||*found==retired)return false;
  const bool staged=*found==stagedReceipt,accepted=*found==receipt;
  if(!staged&&!accepted&&*found!=expectedReceipt)throw std::runtime_error("The refresh preparation changed before acceptance.");
  // The projected target binds ReplacementOf, ReplacementHash and PreviousPath
  // as well as request/destination identity. A proposal never owns either file.
  bool same=false,previous=false,proposed=false;
  if(current){
   same=!current->contains("OriginalResponse")&&str(*current,"Status")!="Complete"&&existingCaptureTarget(*current)==job.at("Target");
   if(disposition==CatalogAdmissionDisposition::ReviewRefresh)same=same&&str(*current,"Status")==str(job,"ReviewStatus")&&current->value("IndividualStart",Json())==job.at("ReviewIndividual");
   const auto value=current->find("ProtectedRefreshOffer");
   previous=(value!=current->end())==yes(job,"HadProposal")&&(value==current->end()||*value==job.at("PreviousProposal"));
   proposed=value!=current->end()&&*value==job.at("Proposal");
  }
  if(same&&((staged&&previous)||(accepted&&proposed))){
   const auto prior=job.value("PriorPresentations",Json::object());
   for(auto it=prior.begin();it!=prior.end();++it){const auto old=rows.find(it.key());if(old!=rows.end()&&*old==it.value())old->erase("presentation");}
   rows[token]=receipt;(*current)["ProtectedRefreshOffer"]=job.at("Proposal");return true;
  }
  rows[token]=std::move(review);return false;
 }
 void mergeReceipts(Json& rows)const{
  if(reviewDiscard()){mergeDiscardReceipt(rows);return;}
  if(existingReuse()||refreshProposal())throw std::runtime_error("An existing-target reservation needs its current target before receipt installation.");
  if(!rows.is_object())throw std::runtime_error("Invalid admission receipt store.");
  const auto found=rows.find(token);
  if((found==rows.end()&&!expectedReceipt.is_null())||(found!=rows.end()&&*found!=receipt&&(expectedReceipt.is_null()||*found!=expectedReceipt)))throw std::runtime_error("The reserved browser operation changed before publication.");
  auto merged=rows;
  // Cleanup is conditional on the exact old value. A newer presentation,
  // cancellation or acceptance must survive this older reservation.
  for(auto it=retiredReceipts.begin();it!=retiredReceipts.end();++it){const auto old=merged.find(it.key());if(old!=merged.end()&&*old==it.value())merged.erase(old);}
  merged[token]=receipt;
  if(merged.size()>2048)throw std::runtime_error("Browser capture journal is full. Leave this download in the browser.");
  rows.swap(merged);
 }
 void overlay(Json& catalog)const{
  if(!catalog.is_object()||!catalog.contains("Downloads")||!catalog["Downloads"].is_array())throw std::runtime_error("Invalid admission catalog snapshot.");
  if(catalog.contains("BrowserCaptures")&&!catalog["BrowserCaptures"].is_object())throw std::runtime_error("Invalid admission receipt store.");
  if(disposition==CatalogAdmissionDisposition::LegacyPending||disposition==CatalogAdmissionDisposition::LegacyRefreshPrepared||disposition==CatalogAdmissionDisposition::RetainReview){auto rows=catalog.value("BrowserCaptures",Json::object());mergeReceipts(rows);catalog["BrowserCaptures"]=std::move(rows);return;}
  if(reviewDiscard()){auto rows=catalog.value("BrowserCaptures",Json::object());mergeDiscardReceipt(rows);catalog["BrowserCaptures"]=std::move(rows);return;}
  // Validate every conflict before mutating the detached snapshot.
  Json* existing=nullptr;
  for(auto& row:catalog["Downloads"])if(str(row,"Id")==id){if(existing)throw std::runtime_error("Duplicate reserved media identity.");existing=&row;}
  if(existingReuse()){
   auto rows=catalog.value("BrowserCaptures",Json::object());mergeReuseReceipts(rows,existing?existingCaptureTarget(*existing):Json());
   if(rows.size()>2048)throw std::runtime_error("Browser capture journal is full.");catalog["BrowserCaptures"]=std::move(rows);return;
  }
  if(refreshProposal()){
   // Build both detached values before changing either part of the snapshot.
   auto rows=catalog.value("BrowserCaptures",Json::object());auto next=existing?*existing:Json();const bool apply=mergeRefreshProposal(rows,existing?&next:nullptr);
   if(rows.size()>2048)throw std::runtime_error("Browser capture journal is full.");if(apply)existing->swap(next);catalog["BrowserCaptures"]=std::move(rows);return;
  }
  if(existing&&*existing!=job)throw std::runtime_error("The reserved media download changed before publication.");
  if(!existing&&str(job,"DuplicateOf").empty())for(const auto& row:catalog["Downloads"])
   if(!str(row,"Folder").empty()&&!str(row,"FileName").empty()&&sameDestination(destinationKey(row),destination))throw std::runtime_error("The reserved media destination is already in use.");
  auto rows=catalog.value("BrowserCaptures",Json::object());mergeReceipts(rows);
  if(!existing)catalog["Downloads"].push_back(job);
  catalog["BrowserCaptures"]=std::move(rows);
 }
};
}
