#pragma once
#include "PreparedRestartAcceptance.hpp"
#include "PublicationCatalogProof.hpp"
namespace udm {
// Enrollment owns the actual stage and creator pins through every captured
// writer. The accepted floor retains only proof data after that work retires.
class RetainedRestartPublication {
public:
 static PublicationCatalogProof::Lease prepare(Manager& manager,std::shared_ptr<const PreparedRestartAcceptance> owner){
  if(!owner||!owner->publicationPinned())throw std::runtime_error("Restart persistence requires its live original stage and source pins.");
  Lock model(manager.mutex);const auto& disposition=owner->catalogDisposition();
  return PublicationCatalogProof::prepareRetainedRestart(manager,disposition,std::move(owner));
 }
};
}
