#pragma once
#include "HistoryRemovalPersistence.hpp"
namespace udm {
// Two native confirmation flags only. No general settings replacement, runtime
// side effect, or error-clearing authority is granted by this private owner.
class RemovalPreferencesPersistence {
public:
 static void save(Manager& manager,bool completed,bool incomplete,const std::function<void(const char*)>& observer={},std::string* warning=nullptr){
  PublicationCatalogProof::Lease publication;
  {Lock lock(manager.mutex);HistoryRemovalPersistence::checkPreferenceOwner(manager);publication=PublicationCatalogProof::prepareRemovalPreferences(manager,completed,incomplete);}
  if(!publication)return;
  bool accepted=false;
  try{if(observer)observer("removal-preferences-private-prepared");std::exception_ptr failure;try{manager.save();}catch(...){failure=std::current_exception();}accepted=publication.resolve();if(!accepted){if(failure)std::rethrow_exception(failure);throw std::runtime_error("Removal preferences were not published.");}if(observer)observer("removal-preferences-before-install");publication.installRemovalPreferences(manager);if(observer)observer("removal-preferences-installed");}
  catch(const std::exception& e){if(!accepted)accepted=publication.resolve();if(!accepted)throw;if(warning)try{*warning="Removal preferences were saved; live recovery is pending: "+std::string(e.what()).substr(0,4096);}catch(...){} }
  catch(...){if(!accepted)accepted=publication.resolve();if(!accepted)throw;if(warning)try{*warning="Removal preferences were saved; live recovery is pending.";}catch(...){} }
 }
};
}
