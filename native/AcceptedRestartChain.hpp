#pragma once
#include "ReopenedRestartAcceptance.hpp"
namespace udm {
// Independently saved final acceptance for every original source. This owns
// stable facts only; it grants no inventory, record or current-adoption rights.
class AcceptedRestartChain {
public:
 struct Ancestor {std::string attempt,descriptorSha256;RecoveryFingerprint acceptance;};
private:
 friend class RestartInventoryResolution;
 friend class RestartSourceRetirement;
 friend class ReopenedRestartAncestry;
 std::unique_ptr<ReopenedRestartAcceptance> head;
 std::vector<std::unique_ptr<RecoveryJournal>> finalPins;
 const std::vector<Ancestor> accepted;
 AcceptedRestartChain(std::unique_ptr<ReopenedRestartAcceptance>&& original,std::vector<std::unique_ptr<RecoveryJournal>>&& pins,std::vector<Ancestor>&& rows)noexcept:head(std::move(original)),finalPins(std::move(pins)),accepted(std::move(rows)){}
 static void validateCurrent(Manager& manager,const ReopenedRestartAcceptance& original,const std::vector<Ancestor>& rows){
  ReopenedRestartAcceptance::validatePublication(manager,original);auto catalog=RecoveryJournal::snapshot(manager.root/L"state.json");auto current=CatalogRootOrigin::inspect(manager.root,parseCatalogDocument(catalog->text()));
  if(!current||!current->admittedRestarts()||current->admittedRestarts()->physicalRoot().dump()!=original.rootPin->admittedRestarts()->physicalRoot().dump())throw std::runtime_error("The independently accepted chain lost its physical root.");
  const auto& actual=current->admittedRestarts()->preparations();for(const auto& row:rows)if(!actual.contains(row.attempt)||RecoveryFingerprint::digestBytes(actual.at(row.attempt).dump())!=row.descriptorSha256)throw std::runtime_error("An ancestor's actual containing preparation changed. Files preserved.");
 }
public:
 AcceptedRestartChain(const AcceptedRestartChain&)=delete;
 static std::unique_ptr<AcceptedRestartChain> open(Manager& manager,const std::string& attempt,const std::function<void()>& checkpoint={},const std::function<void(const char*)>& observe={}){return openImpl(manager,attempt,checkpoint,observe,false);}
private:
 static std::unique_ptr<AcceptedRestartChain> openImpl(Manager& manager,const std::string& attempt,const std::function<void()>& checkpoint,const std::function<void(const char*)>& observe,bool retiring){
  Lock model(manager.mutex);if(checkpoint)checkpoint();if(observe)observe("accepted-chain-before-head");auto original=ReopenedRestartAcceptance::openImpl(manager,attempt,checkpoint,{},retiring);
  if(original->placement()!=ReopenedRestartAcceptance::Placement::PublishedFinal)throw std::runtime_error("A complete accepted chain requires its original final head acceptance.");
  const auto& head=original->description.json();const auto& chain=head.at("Chain");const auto& ledger=original->rootPin->admittedRestarts()->preparations();const auto directory=original->artifactPath.parent_path();std::vector<std::unique_ptr<RecoveryJournal>> pins;std::vector<Ancestor> rows;pins.reserve(chain.size()-1);rows.reserve(chain.size());
  for(size_t i=0;i<chain.size();++i){
   if(checkpoint)checkpoint();const auto key=str(chain.at(i),"Attempt");if(!ledger.contains(key))throw std::runtime_error("An original ancestor has no independently saved acceptance preparation.");const auto descriptor=RestartAcceptanceDescriptor::parse(ledger.at(key).dump(),checkpoint);const auto& data=descriptor.json();
   if(str(data,"Job")!=str(head,"Job")||str(data,"RootOrigin")!=str(head,"RootOrigin")||data.at("Source").dump()!=chain.at(i).at("Source").dump()||data.at("Chain").size()!=chain.size()-i)throw std::runtime_error("An ancestor's acceptance belongs to a different original chain.");
   for(size_t j=0;j<data.at("Chain").size();++j)if(data.at("Chain").at(j).dump()!=chain.at(i+j).dump())throw std::runtime_error("An independently accepted ancestor has a different source suffix.");
   const auto expected=RecoveryFingerprint::parse(data.at("Acceptance"));if(i){
    if(observe)observe("accepted-chain-before-ancestor");if(checkpoint)checkpoint();const auto stage=directory/wide(str(data,"Stage")),final=directory/wide(str(data,"Final"));if(ReopenedRestartAcceptance::exists(stage)||!ReopenedRestartAcceptance::exists(final))throw std::runtime_error("An ancestor's final acceptance is missing, staged or ambiguous.");
    auto artifact=RecoveryJournal::snapshot(final,RestartAcceptanceDescriptor::maximumBytes);if(!artifact->fingerprint(checkpoint).same(expected))throw std::runtime_error("An ancestor's final acceptance is not its recorded original object.");const auto payload=RestartAcceptanceDescriptor::parsePayload(artifact->text(),checkpoint);for(const auto field:{"Schema","RootOrigin","Job","Attempt","Source","Chain","Decision"})if(payload.at(field).dump()!=data.at(field).dump())throw std::runtime_error("An ancestor's final payload disagrees with its saved preparation.");pins.push_back(RecoveryJournal::pinRead(final,*artifact));
   }else if(!original->fingerprint().same(expected))throw std::runtime_error("The original head acceptance changed.");
   rows.push_back({key,RecoveryFingerprint::digestBytes(data.dump(),checkpoint),expected});if(observe)observe("accepted-chain-ancestor-pinned");
  }
  if(observe)observe("accepted-chain-before-validation");if(checkpoint)checkpoint();validateCurrent(manager,*original,rows);if(observe)observe("accepted-chain-validated");if(checkpoint)checkpoint();validateCurrent(manager,*original,rows);
  return std::unique_ptr<AcceptedRestartChain>(new AcceptedRestartChain(std::move(original),std::move(pins),std::move(rows)));
 }
 public:
 bool isPinned()const noexcept{return head&&head->isPinned()&&head->placement()==ReopenedRestartAcceptance::Placement::PublishedFinal&&accepted.size()==head->sourceCount()&&finalPins.size()+1==accepted.size()&&std::all_of(finalPins.begin(),finalPins.end(),[](const auto& pin){return pin&&pin->isOpen()&&!pin->hasText();});}
 const RestartAcceptanceDescriptor& descriptor()const noexcept{return head->descriptor();}
 const std::vector<Ancestor>& ancestors()const noexcept{return accepted;}
 size_t sourceCount()const noexcept{return head->sourceCount();}
 size_t acceptanceCount()const noexcept{return accepted.size();}
};
}
