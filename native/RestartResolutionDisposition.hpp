#pragma once
#include "RestartResolutionRecord.hpp"
namespace udm {
class RestartInventoryResolution;
class PublicationCatalogProof;
// Minted only by the native resolution owner after its actual inventory pass.
class RestartResolutionDisposition {
 friend class RestartInventoryResolution;
 friend class RestartSourceRetirement;
 friend class PublicationCatalogProof;
 std::string origin,job,ledgerKey=RestartResolutionRecord::key;int schema=6;Json inputs,records,preparations;
 static Json inputDigests(const Json& catalog){
  Json result=Json::object();for(auto key:{"Schema","RootProtocol","RestartProtocol","RootOrigin","Downloads","Queues","BrowserCaptures","HistoryRemovals"}){auto found=catalog.find(key);if(found==catalog.end()){result[key]=nullptr;continue;}
   std::vector<const Json*> pending{&*found};while(!pending.empty()){const auto& value=*pending.back();pending.pop_back();if(value.is_binary()||value.is_discarded()||(value.is_number_float()&&!std::isfinite(value.get<double>())))throw std::runtime_error("Unsupported resolution input value.");if(value.is_structured())for(const auto& child:value)pending.push_back(&child);}
   result[key]=RecoveryFingerprint::digestBytes(found->dump());
  }return result;
 }
 RestartResolutionDisposition(const Json& catalog,std::string selected,Json resolutions,Json preparationDigests,std::string key=RestartResolutionRecord::key):origin(str(catalog,"RootOrigin")),job(std::move(selected)),ledgerKey(std::move(key)),schema(static_cast<int>(num(catalog,"Schema"))),inputs(inputDigests(catalog)),records(std::move(resolutions)),preparations(std::move(preparationDigests)){}
 bool matches(const Json& catalog)const{try{
  if(num(catalog,"Schema")!=schema||((ledgerKey=="RestartGroupedInventoryResolutions")?(schema!=8&&schema!=9):((ledgerKey=="RestartGroupedSourceRetirements"||ledgerKey=="RestartGroupedRetiredSources")?schema!=9:(schema!=6&&schema!=7)))||num(catalog,"RootProtocol")!=1||num(catalog,"RestartProtocol")!=schema-4||str(catalog,"RootOrigin")!=origin||inputDigests(catalog)!=inputs)return false;
  auto actual=catalog.find(ledgerKey),prepared=catalog.find("RestartAcceptancePreparations");if(actual==catalog.end()||!actual->is_object()||prepared==catalog.end()||!prepared->is_object())return false;
  for(auto row=records.begin();row!=records.end();++row)if(!actual->contains(row.key())||actual->at(row.key()).dump()!=row->dump())return false;
  for(auto row=preparations.begin();row!=preparations.end();++row)if(!prepared->contains(row.key())||RecoveryFingerprint::digestBytes(prepared->at(row.key()).dump())!=row->get<std::string>())return false;
  return true;
 }catch(...){return false;}}
public:
 RestartResolutionDisposition(const RestartResolutionDisposition&)=default;
};
}
