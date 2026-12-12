#pragma once
#include "DuplicateChoiceBinding.hpp"
#include "ExistingCaptureTarget.hpp"
#include "NativeDuplicateOutcome.hpp"
#include "CatalogFormat.hpp"
#include "DuplicateRetirementInventory.hpp"
namespace udm {
// Immutable detached-state planner. It grants no live job/path ownership and
// does not publish, clean files, acknowledge, resume or present a download.
// Its future caller must own and revalidate those lifetimes before applying it.
class DuplicateRemovalPlan {
public:
 enum class Choice {Existing,Cancel};
private:
 Choice choice;std::string candidate,original;Json candidateKey,originalKey,presentations,afterPresentations,outcome,priorPolicy;bool remember;
 std::shared_ptr<const DuplicateRetirementInventory> retirement;
 static const Json& uniqueRow(const Json& catalog,const std::string& id){
  auto rows=catalog.find("Downloads");if(rows==catalog.end()||!rows->is_array())throw std::runtime_error("Invalid download inventory.");const Json* result=nullptr;
  for(const auto& row:*rows){if(!row.is_object())throw std::runtime_error("Invalid download record.");if(str(row,"Id")==id){if(result)throw std::runtime_error("Ambiguous download identity.");result=&row;}}
  if(!result)throw std::runtime_error("The selected download was removed.");return *result;
 }
 static Json captureBindings(const Json& catalog,const std::string& id){
  Json result=Json::object();auto rows=catalog.find("BrowserCaptures");if(rows==catalog.end())return result;if(!rows->is_object())throw std::runtime_error("Invalid browser capture inventory.");
  for(auto it=rows->begin();it!=rows->end();++it){const auto& row=it.value();if(!row.is_object())throw std::runtime_error("Invalid browser capture record.");auto identity=row.find("id");if(identity!=row.end()&&!identity->is_string())throw std::runtime_error("Invalid browser identity.");auto presentation=row.find("presentation");if(presentation!=row.end()&&(!presentation->is_object()||!presentation->contains("id")||!presentation->at("id").is_string()||str(*presentation,"id").empty()||str(*presentation,"kind").empty()))throw std::runtime_error("Invalid browser presentation.");
   if(str(row,"id")!=id&&(presentation==row.end()||str(*presentation,"id")!=id))continue;
   Json key=Json::object();for(const auto* field:{"created","protocol","status","id","owner","fingerprint","legacyFingerprint","choiceBinding","targetBinding","proposalBinding","presentation"})if(row.contains(field))key[field]=row.at(field);result[it.key()]=std::move(key);
  }return result;
 }
 static Json baseOutcome(Json value){value.erase("NativeAcknowledged");value.erase("NativeAckOperation");return value;}
public:
 static Json captureOwnership(const Json& catalog,const std::string& id){return captureBindings(catalog,id);}
 DuplicateRemovalPlan(const Json& catalog,std::string id,Choice selected,bool rememberPolicy=false,std::shared_ptr<const DuplicateRetirementInventory> inventory={}):choice(selected),candidate(std::move(id)),remember(rememberPolicy),retirement(std::move(inventory)){
  readCatalogFormat(catalog);
  if(!nativeDuplicateOperation(candidate)||(choice==Choice::Cancel&&remember))throw std::runtime_error("Invalid removed-duplicate decision.");
  const auto& row=uniqueRow(catalog,candidate);candidateKey=row;if(str(row,"DuplicateOf").empty())throw std::runtime_error("There is no pending duplicate decision.");
  if(retirement&&!retirement->matches(row))throw std::runtime_error("The candidate changed after storage inventory preparation.");
  if(choice==Choice::Existing){original=str(row,"DuplicateOf");if(original==candidate||!nativeDuplicateOperation(original))throw std::runtime_error("Invalid original identity.");const auto& prior=uniqueRow(catalog,original);if(prior.contains("OriginalResponse"))throw std::runtime_error("Captured-response reuse needs its own removal owner.");originalKey=existingCaptureTarget(prior);}
  if(remember){auto prefs=catalog.find("Settings");if(prefs==catalog.end()||!prefs->is_object())throw std::runtime_error("Invalid remembered-policy source.");priorPolicy=prefs->value("DuplicatePolicy",Json("Ask"));}
  presentations=captureBindings(catalog,candidate);afterPresentations=presentations;
  for(auto& binding:afterPresentations)if(binding.contains("presentation")&&str(binding.at("presentation"),"id")==candidate){if(choice==Choice::Existing){if(!str(binding,"owner").empty())throw std::runtime_error("This browser owner needs its own retargeting plan.");binding["presentation"]={{"id",original},{"kind","existing"}};}else binding.erase("presentation");}
  outcome={{"Schema",2},{"Operation",guid()},{"Choice",choice==Choice::Existing?"Existing":"Cancel"},{"Candidate",candidate},{"CandidateRemoved",true},{"Original",original},{"RememberRequested",remember},{"RetiredCandidate",protect(row.dump())},{"PresentationBindings",protect(Json{{"before",presentations},{"after",afterPresentations}}.dump())},{"NativeAcknowledged",false}};
  if(choice==Choice::Existing)outcome["OriginalBinding"]=protect(originalKey.dump());
  if(retirement)outcome["Retirement"]=retirement->bind(str(outcome,"Operation"));
  if(!nativeRemovalOutcome(outcome,candidate))throw std::runtime_error("Invalid native removal plan.");
 }
 const Json& receipt()const noexcept{return outcome;}
 // Retries bind the immutable selection, not newly generated protection bytes
 // or operation ids. An accepted orphan must keep its original durable receipt.
 bool sameSelection(const DuplicateRemovalPlan& other)const{return choice==other.choice&&candidate==other.candidate&&original==other.original&&candidateKey==other.candidateKey&&originalKey==other.originalKey&&presentations==other.presentations&&afterPresentations==other.afterPresentations&&priorPolicy==other.priorPolicy&&remember==other.remember&&bool(retirement)==bool(other.retirement)&&(!retirement||retirement->equivalent(*other.retirement));}
 Json apply(const Json& current)const{
  if(!current.is_object())throw std::runtime_error("Invalid current catalog.");
  readCatalogFormat(current);
  auto rows=current.find("Downloads");if(rows==current.end()||!rows->is_array())throw std::runtime_error("Invalid download inventory.");
  size_t matches=0;for(const auto& row:*rows){if(!row.is_object())throw std::runtime_error("Invalid download record.");if(str(row,"Id")==candidate)++matches;}
  // An accepted retry observes the same explicit outcome and presentation group;
  // absence alone cannot prove a choice or authorize a resume of the original.
  if(!matches){auto ledger=current.find("DuplicateDecisions");if(ledger!=current.end()&&ledger->is_object()){auto saved=ledger->find(candidate);if(saved!=ledger->end()&&baseOutcome(*saved)==baseOutcome(outcome)&&captureBindings(current,candidate)==afterPresentations)return current;}throw std::runtime_error("Missing candidate does not prove this removal decision.");}
  if(matches!=1||uniqueRow(current,candidate)!=candidateKey)throw std::runtime_error("The duplicate request changed before removal.");
  if(choice==Choice::Existing&&existingCaptureTarget(uniqueRow(current,original))!=originalKey)throw std::runtime_error("The original request changed before reuse.");
  if(captureBindings(current,candidate)!=presentations)throw std::runtime_error("A newer browser capture owns this duplicate. Review it before removing the record.");
  if(remember){auto prefs=current.find("Settings");if(prefs==current.end()||!prefs->is_object()||prefs->value("DuplicatePolicy",Json("Ask"))!=priorPolicy)throw std::runtime_error("The remembered duplicate policy changed before acceptance.");}
  Json next=current;next["Schema"]=std::max(num(current,"Schema"),static_cast<i64>(CatalogFormat::RemovalTransactions));auto& downloads=next.at("Downloads");downloads.erase(std::remove_if(downloads.begin(),downloads.end(),[&](const Json& row){return str(row,"Id")==candidate;}),downloads.end());
  for(auto it=afterPresentations.begin();it!=afterPresentations.end();++it){auto& row=next.at("BrowserCaptures").at(it.key());if(it.value().contains("presentation"))row["presentation"]=it.value().at("presentation");else row.erase("presentation");}
  auto& ledger=next["DuplicateDecisions"];if(ledger.is_null())ledger=Json::object();if(!ledger.is_object())throw std::runtime_error("Invalid native decision ledger.");auto prior=ledger.find(candidate);if(prior!=ledger.end()&&*prior!=outcome)throw std::runtime_error("Another native outcome already owns this candidate.");ledger[candidate]=outcome;
  if(remember){auto prefs=next.find("Settings");if(prefs==next.end()||!prefs->is_object())throw std::runtime_error("Invalid remembered-policy target.");(*prefs)["DuplicatePolicy"]="Existing";}
  return next;
 }
};
}
