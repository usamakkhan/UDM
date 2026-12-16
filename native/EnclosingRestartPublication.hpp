#pragma once
#include "EnclosingRestartCatalogObservation.hpp"
namespace udm {
// Defined only in Core.cpp. Every caller keeps its original model lease through
// proposal, native group enrollment and the one actual containing publication.
void EnclosingRestartPublication::save(Manager& manager,RestartDraftScope& scope,const std::vector<PublicationCatalogProof::ControlRow>& rows,const std::string& queue,const std::vector<PublicationCatalogProof::ReceiptRow>& receipts,const PublicationCatalogProof::SettingsRow* settings,const std::vector<std::string>& roots){
 if(!scope.ownedBy(manager)||RestartDraftScope::enclosing(manager)!=&scope)throw std::runtime_error("The containing publication needs this thread's original enclosing scope.");
 Lock model(manager.mutex);if(!scope.active()||scope.empty()||!CatalogAdmissionRegistry::immutableRestartOf(manager))throw std::runtime_error("The containing publication needs its active immutable source cohort.");scope.prepare();
 auto control=PublicationCatalogProof::prepareControl(manager,rows,queue,nullptr,receipts,settings,{},{},{},roots);
 PublicationCatalogProof::bindEnclosingGroup(manager,control,std::make_shared<const int>(0));
 const auto originalState=manager.state;const auto found=manager.state.find("RestartAcceptancePreparations");if(found==manager.state.end()||!found->is_object())throw std::runtime_error("The enclosing admitted root lost its preparation map.");Json originalMap=*found;
 std::vector<std::shared_ptr<const PreparedRestartAcceptance>> owners;std::vector<PublicationCatalogProof::Lease> bindings;owners.reserve(scope.heads.size());bindings.reserve(scope.heads.size());
 std::shared_ptr<const EnclosingRestartCatalogImage> proposal;
 {
  auto guard=scope.guardCatalogImage(true,&proposal);manager.save();if(!proposal||!proposal->isProposal())throw std::runtime_error("The actual enclosing serializer did not return its native proposal.");
  auto file=EnclosingRestartCatalogObservation::capture(manager,proposal);for(const auto& head:scope.heads){auto prepared=file->prepareFor(manager,str(head,"Attempt"),[&](const char* phase){if(proposal->checkpoint)proposal->checkpoint(phase);});owners.emplace_back(std::move(prepared));}
  proposal->validate(manager);if(manager.state.dump()!=originalState.dump())throw std::runtime_error("The native preparation changed unowned catalog metadata.");
 }
 auto projected=Json::parse(proposal->bytes());
 bool changed=false,accepted=false;std::exception_ptr failure;
 try{
  for(const auto& owner:owners){const auto& descriptor=owner->descriptor().json();const auto attempt=str(descriptor,"Attempt");if(manager.state.at("RestartAcceptancePreparations").contains(attempt))throw std::runtime_error("An enclosing preparation cannot replace an earlier native binding.");changed=true;manager.state.at("RestartAcceptancePreparations")[attempt]=descriptor;projected["RestartAcceptancePreparations"]=manager.state.at("RestartAcceptancePreparations");bindings.push_back(PublicationCatalogProof::prepareRetainedRestart(manager,owner->catalogDisposition(),owner,&control,&projected));}
  auto expected=originalState;expected["RestartAcceptancePreparations"]=manager.state.at("RestartAcceptancePreparations");if(manager.state.dump()!=expected.dump())throw std::runtime_error("The enclosing enrollment changed unowned catalog metadata.");
  auto guard=scope.guardCatalogImage();try{manager.save();}catch(...){failure=std::current_exception();}
  accepted=control.resolve();for(auto& proof:bindings){const auto headAccepted=proof.resolve();if(headAccepted!=accepted)std::terminate();}
  if(!accepted){if(failure)std::rethrow_exception(failure);throw std::runtime_error("The complete enclosing group was not acknowledged.");}
  // No fallible final IO after acknowledgement. The existing managed publisher
  // can finish each genuine original stage from its saved native descriptor.
  for(const auto& owner:owners)owner->releasePendingParentCatalog();if(failure)manager.storageError.clear();scope.release();return;
 }catch(...){if(!accepted&&changed)manager.state.at("RestartAcceptancePreparations").swap(originalMap);throw;}
}
}
