#pragma once
#include "PreparedRestartAcceptance.hpp"
#include "PublicationCatalogProof.hpp"
#include "PublishedRestartAcceptance.hpp"
namespace udm {
// Enrollment owns the actual stage and creator pins through every captured
// writer. The accepted floor retains only proof data after that work retires.
class RetainedRestartPublication {
 static Handle pinDirectory(const fs::path& path){Handle directory(CreateFileW(path.c_str(),FILE_LIST_DIRECTORY|FILE_READ_ATTRIBUTES,FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,OPEN_EXISTING,FILE_FLAG_BACKUP_SEMANTICS|FILE_FLAG_OPEN_REPARSE_POINT,nullptr));FILE_ATTRIBUTE_TAG_INFO attributes{};if(!directory||!GetFileInformationByHandleEx(directory.h,FileAttributeTagInfo,&attributes,sizeof(attributes))||!(attributes.FileAttributes&FILE_ATTRIBUTE_DIRECTORY)||(attributes.FileAttributes&FILE_ATTRIBUTE_REPARSE_POINT))throw std::runtime_error("Acceptance publication requires its ordinary pinned namespaces.");return directory;}
public:
 class MaintenanceTask;
 // Synchronous bounded IO under the model lock until caller/adoption fencing
 // permits an off-lock coordinator. Never wait for an unresolved lease here.
 static std::unique_ptr<PublishedRestartAcceptance> publish(Manager& manager,const PublicationCatalogProof::Lease& proof,std::shared_ptr<const PreparedRestartAcceptance> owner,const std::function<void()>& checkpoint={},const std::function<void(const char*)>& observe={}){
  if(!owner)throw std::runtime_error("Final publication requires its original prepared owner.");PreparedRestartAcceptance::PublicationGuard operation(*owner);Lock model(manager.mutex);if(manager.stopping)throw Cancelled();if(checkpoint)checkpoint();
  auto canonical=std::static_pointer_cast<const PreparedRestartAcceptance>(PublicationCatalogProof::authorizeRestartPublication(manager,proof,owner,owner->catalogDisposition()));
  canonical->validateRetiredParent(manager);if(!canonical->sourcesPinned())throw std::runtime_error("The original restart sources are no longer pinned.");auto acceptanceDirectory=pinDirectory(manager.root/L"acceptances");auto restartDirectory=pinDirectory(manager.root/L"restarts");canonical->requireNamespace(manager.root,acceptanceDirectory.h);auto sourceNames=canonical->pinSourceNames();
  auto result=std::unique_ptr<PublishedRestartAcceptance>(new PublishedRestartAcceptance(canonical));
  if(canonical->phase()==PreparedRestartAcceptance::PublicationPhase::Prepared){if(observe)observe("restart-acceptance-before-publication");if(checkpoint)checkpoint();if(manager.stopping)throw Cancelled();(void)PublicationCatalogProof::authorizeRestartPublication(manager,proof,canonical,canonical->catalogDisposition());canonical->validateRetiredParent(manager);if(!canonical->sourcesPinned())throw std::runtime_error("The original creator cohort changed before publication.");canonical->requireNamespace(manager.root,acceptanceDirectory.h);}
  canonical->finishPublication(observe);return result;
 }
 static PublicationCatalogProof::Lease prepare(Manager& manager,std::shared_ptr<const PreparedRestartAcceptance> owner){
  if(!owner||!owner->publicationPinned())throw std::runtime_error("Restart persistence requires its live original stage and source pins.");
  Lock model(manager.mutex);owner->validateRetiredParent(manager);const auto& disposition=owner->catalogDisposition();
  return PublicationCatalogProof::prepareRetainedRestart(manager,disposition,std::move(owner));
 }
};
}
