#pragma once
#include "ReopenedRestartAncestry.hpp"
namespace udm {
// Actual final acknowledgements partition the original source chain. Missing
// intermediate preparations are covered by their real containing head, never
// synthesized as independently accepted generations. This owns read facts only.
class AcceptedRestartCohort {
 friend class RestartSourceRetirement;
public:
 struct Group {
  std::string attempt,descriptorSha256;
  RecoveryFingerprint acceptance;
  size_t firstSource,sourceCount;
 };
 struct Source {
  std::string attempt,previous;
  RecoveryFingerprint original;
  size_t group;
 };
private:
 std::unique_ptr<ReopenedRestartAcceptance> head;
 std::vector<std::unique_ptr<RecoveryJournal>> finalPins;
 const std::vector<Group> acknowledged;
 const std::vector<Source> originals;
 AcceptedRestartCohort(std::unique_ptr<ReopenedRestartAcceptance> original,std::vector<std::unique_ptr<RecoveryJournal>> pins,std::vector<Group> groups,std::vector<Source> sources)
  :head(std::move(original)),finalPins(std::move(pins)),acknowledged(std::move(groups)),originals(std::move(sources)){}
 void validateCurrent(Manager& manager)const {
  if(!isPinned())throw std::runtime_error("The accepted source cohort lost its original pins.");
  ReopenedRestartAcceptance::validatePublication(manager,*head);
  auto saved=RecoveryJournal::snapshot(manager.root/L"state.json");
  auto physical=CatalogRootOrigin::inspect(manager.root,parseCatalogDocument(saved->text()));
  if(!physical||!physical->admittedRestarts()||physical->admittedRestarts()->physicalRoot()!=head->rootPin->admittedRestarts()->physicalRoot())throw std::runtime_error("The accepted cohort lost its original physical root.");
  const auto& ledger=physical->admittedRestarts()->preparations();
  for(size_t i=0;i<originals.size();++i){
   const auto& source=originals[i];const auto& group=acknowledged.at(source.group);
   if(i==group.firstSource){
    if(!ledger.contains(source.attempt)||RecoveryFingerprint::digestBytes(ledger.at(source.attempt).dump())!=group.descriptorSha256)throw std::runtime_error("An actual containing acknowledgement changed.");
    if(ReopenedRestartAcceptance::exists(manager.root/L"acceptances"/wide(str(ledger.at(source.attempt),"Stage"))))throw std::runtime_error("A containing acceptance name became ambiguous.");
   }else if(ledger.contains(source.attempt))throw std::runtime_error("The actual acknowledgement partition changed.");
  }
 }
public:
 AcceptedRestartCohort(const AcceptedRestartCohort&)=delete;
 static std::unique_ptr<AcceptedRestartCohort> open(Manager& manager,const std::string& attempt,const std::function<void()>& checkpoint={},const std::function<void(const char*)>& observe={}){return openImpl(manager,attempt,checkpoint,observe,false);}
private:
 static std::unique_ptr<AcceptedRestartCohort> openImpl(Manager& manager,const std::string& attempt,const std::function<void()>& checkpoint,const std::function<void(const char*)>& observe,bool pending){
  Lock model(manager.mutex);const auto root=manager.root;
  const auto check=[&]{if(checkpoint)checkpoint();ReopenedRestartAcceptance::requireActiveReader(manager);if(manager.root!=root)throw std::runtime_error("The accepted cohort's Manager root changed.");};
  const auto event=[&](const char* phase){check();if(observe)observe(phase);check();};
  event("accepted-cohort-before-head");auto original=pending?ReopenedRestartAcceptance::openImpl(manager,attempt,check,{},false,ReopenedRestartAcceptance::GroupedMode::Pending):ReopenedRestartAncestry::open(manager,attempt,check);
  if(original->placement()!=ReopenedRestartAcceptance::Placement::PublishedFinal)throw std::runtime_error("An accepted source cohort requires its original final head.");
  const auto& description=original->descriptor().json();const auto& chain=description.at("Chain");const auto& ledger=original->rootPin->admittedRestarts()->preparations();
  const auto admitted=CatalogAdmissionRegistry::admittedRestartsOf(manager);
  for(const auto& node:chain){const auto key=str(node,"Attempt");if(admitted->preparations().contains(key)&&(!ledger.contains(key)||ledger.at(key)!=admitted->preparations().at(key)))throw std::runtime_error("A previously admitted covering acknowledgement disappeared or changed.");}
  std::vector<Group> groups;std::vector<Source> sources;std::vector<std::unique_ptr<RecoveryJournal>> pins;
  sources.reserve(chain.size());groups.reserve(chain.size());pins.reserve(chain.size()-1);
  for(size_t i=0;i<chain.size();++i){
   check();const auto& node=chain.at(i);const auto key=str(node,"Attempt");
   if(ledger.contains(key)){
    const auto descriptor=RestartAcceptanceDescriptor::parse(ledger.at(key).dump(),check);const auto& data=descriptor.json();
    if(str(data,"Job")!=str(description,"Job")||str(data,"RootOrigin")!=str(description,"RootOrigin")||data.at("Source")!=node.at("Source")||data.at("Chain").size()!=chain.size()-i)throw std::runtime_error("A containing acknowledgement belongs to another source suffix.");
    for(size_t j=0;j<data.at("Chain").size();++j)if(data.at("Chain").at(j)!=chain.at(i+j))throw std::runtime_error("A containing acknowledgement changed its original suffix.");
    const auto expected=RecoveryFingerprint::parse(data.at("Acceptance"));
    if(i){
     event("accepted-cohort-before-acceptance");const auto folder=original->artifactPath.parent_path();const auto stage=folder/wide(str(data,"Stage")),final=folder/wide(str(data,"Final"));
     if(ReopenedRestartAcceptance::exists(stage)||!ReopenedRestartAcceptance::exists(final))throw std::runtime_error("A containing acceptance is staged, missing or ambiguous.");
     auto artifact=RecoveryJournal::snapshot(final,RestartAcceptanceDescriptor::maximumBytes);
     if(!artifact->fingerprint(check).same(expected))throw std::runtime_error("A different object occupies a containing acceptance name.");
     const auto payload=RestartAcceptanceDescriptor::parsePayload(artifact->text(),check);
     for(const auto field:{"Schema","RootOrigin","Job","Attempt","Source","Chain","Decision"})if(payload.at(field)!=data.at(field))throw std::runtime_error("A containing final payload changed.");
     pins.push_back(RecoveryJournal::pinRead(final,*artifact));
    }else if(!original->fingerprint().same(expected))throw std::runtime_error("The accepted cohort head changed.");
    if(!groups.empty())groups.back().sourceCount=i-groups.back().firstSource;
    groups.push_back({key,RecoveryFingerprint::digestBytes(data.dump(),check),expected,i,0});
    event("accepted-cohort-acceptance-pinned");
   }
   if(groups.empty())throw std::runtime_error("No actual head acknowledgement covers this source.");
   sources.push_back({key,str(node,"Previous"),RecoveryFingerprint::parse(node.at("Source")),groups.size()-1});
  }
  groups.back().sourceCount=chain.size()-groups.back().firstSource;
  auto result=std::unique_ptr<AcceptedRestartCohort>(new AcceptedRestartCohort(std::move(original),std::move(pins),std::move(groups),std::move(sources)));
  event("accepted-cohort-before-validation");result->validateCurrent(manager);event("accepted-cohort-validated");result->validateCurrent(manager);return result;
 }
public:
 void validate(Manager& manager)const{Lock model(manager.mutex);validateCurrent(manager);}
 bool isPinned()const noexcept{return head&&head->isPinned()&&head->placement()==ReopenedRestartAcceptance::Placement::PublishedFinal&&!acknowledged.empty()&&originals.size()==head->sourceCount()&&finalPins.size()+1==acknowledged.size()&&std::all_of(finalPins.begin(),finalPins.end(),[](const auto& pin){return pin&&pin->isOpen()&&!pin->hasText();});}
 const RestartAcceptanceDescriptor& descriptor()const noexcept{return head->descriptor();}
 const std::vector<Group>& groups()const noexcept{return acknowledged;}
 const std::vector<Source>& sources()const noexcept{return originals;}
 size_t sourceCount()const noexcept{return originals.size();}
 size_t acceptanceCount()const noexcept{return acknowledged.size();}
};
}
