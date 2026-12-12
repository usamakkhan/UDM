#pragma once
#include "PublicationCatalogProof.hpp"
namespace udm {
// Audited canonical control callers hold the model lock through mutation and
// save. Their rollback runs only when exact publication cannot be established.
// Do not use this synchronous resolver for detached callers holding no lease.
inline void saveControlCatalog(Manager& manager,const std::vector<PublicationCatalogProof::ControlRow>& rows,const std::string& queue={},const Json* project=nullptr,const std::vector<PublicationCatalogProof::ReceiptRow>& receipts={},const PublicationCatalogProof::SettingsRow* settings=nullptr,const std::vector<PublicationCatalogProof::ReceiptRow>& historyRows={},const std::vector<PublicationCatalogProof::RootRow>& rootRows={},const std::vector<std::string>& queueNames={},const std::vector<std::string>& topLevelJobs={}){
 auto proof=PublicationCatalogProof::prepareControl(manager,rows,queue,project,receipts,settings,historyRows,rootRows,queueNames,topLevelJobs);std::exception_ptr failure;
 try{manager.save();}catch(...){failure=std::current_exception();}
 if(proof.resolve()){if(failure)manager.storageError.clear();return;}
 if(failure)std::rethrow_exception(failure);throw std::runtime_error("The native control was not published.");
}
}
