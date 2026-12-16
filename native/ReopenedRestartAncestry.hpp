#pragma once
#include "AcceptedRestartChain.hpp"
#include "RestartSourceRecord.hpp"
namespace udm {
// Read-only historical ancestry, including a completely retired independent
// suffix. This creates no source creator, adoption or retirement capability.
class ReopenedRestartAncestry {
 friend class CapturedAcceptedRestartParent;
 struct RetiredSuffix {
  std::unique_ptr<AcceptedRestartChain> accepted;
  Json intents=Json::object(),outcomes=Json::object();
 };
 static void validateRetired(Manager& manager,const RetiredSuffix& facts){
  if(!facts.accepted||!facts.accepted->isPinned())throw std::runtime_error("The original final retired suffix lost its pins.");
  AcceptedRestartChain::validateCurrent(manager,*facts.accepted->head,facts.accepted->accepted);
  auto current=RecoveryJournal::snapshot(manager.root/L"state.json");auto physical=CatalogRootOrigin::inspect(manager.root,parseCatalogDocument(current->text()));
  if(!physical||physical->catalogFormat()<CatalogFormat::RetiredRestart||!physical->admittedRestarts())throw std::runtime_error("Completed retired ancestry needs its actual admitted format-seven root.");
  const auto& admitted=*physical->admittedRestarts();
  for(auto row=facts.intents.begin();row!=facts.intents.end();++row)if(!admitted.sourceRetirements().contains(row.key())||admitted.sourceRetirements().at(row.key()).dump()!=row->dump()||!admitted.retiredSources().contains(row.key())||admitted.retiredSources().at(row.key()).dump()!=facts.outcomes.at(row.key()).dump())throw std::runtime_error("The completed historical source disposition changed.");
 }
 // Only the original native BEFORE owner can reuse its actual held catalog
 // and parsed body. Generic callers use open(), which reads the primary itself.
 static std::unique_ptr<ReopenedRestartAcceptance> openCaptured(Manager& manager,const std::string& attempt,RecoveryJournal& saved,const Json& current,const std::function<void()>& checkpoint={},const std::function<void(const char*)>& observe={}){
  Lock model(manager.mutex);ReopenedRestartAcceptance::requireActiveReader(manager);if(checkpoint)checkpoint();const auto root=manager.root;
  const auto empty=[&](const char* key){const auto found=current.find(key);return found==current.end()||(found->is_object()&&found->empty());};
  if(!empty(RestartGroupedSourceRecord::intentsKey)||!empty(RestartGroupedSourceRecord::outcomesKey)){if(!saved.snapshotStillNamed(root/L"state.json"))throw std::runtime_error("The actual grouped ancestry changed before qualification.");auto original=ReopenedRestartAcceptance::openImpl(manager,attempt,checkpoint,observe,false,ReopenedRestartAcceptance::GroupedMode::Completed);ReopenedRestartAcceptance::validatePublication(manager,*original);return original;}
  if(empty(RestartSourceRecord::intentsKey)&&empty(RestartSourceRecord::outcomesKey))return ReopenedRestartAcceptance::open(manager,attempt,checkpoint,observe);
  if(!saved.snapshotStillNamed(root/L"state.json"))throw std::runtime_error("The actual saved ancestry changed before qualification.");
  auto physical=CatalogRootOrigin::inspect(root,current);const auto admitted=CatalogAdmissionRegistry::admittedRestartsOf(manager);
  if(!physical||!physical->admittedRestarts()||!admitted||physical->admittedRestarts()->physicalRoot()!=admitted->physicalRoot()||physical->admittedRestarts()->origin()!=admitted->origin()||!physical->admittedRestarts()->preparations().contains(attempt))throw std::runtime_error("The ancestry does not belong to this admitted physical root.");
  const auto description=RestartAcceptanceDescriptor::parse(physical->admittedRestarts()->preparations().at(attempt).dump(),checkpoint);const auto& chain=description.json().at("Chain");const auto& intents=physical->admittedRestarts()->sourceRetirements();const auto& outcomes=physical->admittedRestarts()->retiredSources();size_t suffix=chain.size();
  for(size_t i=0;i<chain.size();++i){const auto key=str(chain.at(i),"Attempt");if(intents.contains(key)&&!outcomes.contains(key))throw std::runtime_error("Finish pending source retirement before replacing this generation.");if(outcomes.contains(key)){if(suffix==chain.size())suffix=i;}else if(suffix!=chain.size())throw std::runtime_error("An incomplete retired suffix cannot become historical ancestry.");}
  if(suffix==chain.size())return ReopenedRestartAcceptance::open(manager,attempt,checkpoint,observe);
  if(physical->catalogFormat()<CatalogFormat::RetiredRestart)throw std::runtime_error("Retired ancestry requires its completed format-seven dispositions.");
  const auto check=[&]{if(checkpoint)checkpoint();ReopenedRestartAcceptance::requireActiveReader(manager);if(manager.root!=root||!saved.snapshotStillNamed(root/L"state.json"))throw std::runtime_error("The actual saved ancestry changed during qualification.");};
  const auto event=[&](const char* phase){check();if(observe)observe(phase);check();};
  check();auto retired=AcceptedRestartChain::openImpl(manager,str(chain.at(suffix),"Attempt"),check,event,true);
  if(!retired->isPinned()||retired->sourceCount()!=chain.size()-suffix||str(retired->descriptor().json(),"Job")!=str(description.json(),"Job")||str(retired->descriptor().json(),"RootOrigin")!=str(description.json(),"RootOrigin"))throw std::runtime_error("Missing complete independently final retired ancestry.");
  auto facts=std::make_shared<RetiredSuffix>();
  for(size_t i=suffix;i<chain.size();++i){const auto key=str(chain.at(i),"Attempt");if(chain.at(i).dump()!=retired->descriptor().json().at("Chain").at(i-suffix).dump()||!intents.contains(key)||!outcomes.contains(key))throw std::runtime_error("The completed retired source suffix changed.");facts->intents[key]=intents.at(key);facts->outcomes[key]=outcomes.at(key);}
  facts->accepted=std::move(retired);validateRetired(manager,*facts);check();
  auto original=ReopenedRestartAcceptance::openImpl(manager,attempt,check,event,true);
  if(original->descriptor().json().dump()!=description.json().dump())throw std::runtime_error("The original head changed while qualifying its retired suffix.");
  for(size_t i=0;i<chain.size();++i)if(i<suffix?!original->sources[i]||!original->sources[i]->isOpen()||original->sources[i]->hasText():bool(original->sources[i]))throw std::runtime_error("The original live/retired source boundary is inconsistent.");
  original->retiredValidation=[facts=std::move(facts)](Manager& current){validateRetired(current,*facts);};event("completed-restart-ancestry-ready");ReopenedRestartAcceptance::validatePublication(manager,*original);check();return original;
 }
public:
 ReopenedRestartAncestry()=delete;
 static std::unique_ptr<ReopenedRestartAcceptance> open(Manager& manager,const std::string& attempt,const std::function<void()>& checkpoint={},const std::function<void(const char*)>& observe={}){
  Lock model(manager.mutex);ReopenedRestartAcceptance::requireActiveReader(manager);if(checkpoint)checkpoint();auto saved=RecoveryJournal::snapshot(manager.root/L"state.json");const auto current=parseCatalogDocument(saved->text());return openCaptured(manager,attempt,*saved,current,checkpoint,observe);
 }
};
}
