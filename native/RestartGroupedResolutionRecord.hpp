#pragma once
#include "RestartResolutionRecord.hpp"
namespace udm {
// Closed format-eight data. Coverage comes from actual containing heads, not
// invented per-source preparations. Structural validation grants no file rights.
class RestartGroupedResolutionRecord {
 static void fields(const Json& row,std::initializer_list<const char*> names){if(!row.is_object()||row.size()!=names.size())throw std::runtime_error("Unsupported grouped inventory layout.");for(auto name:names)if(!row.contains(name))throw std::runtime_error("Incomplete grouped inventory record.");}
public:
 static constexpr const char* key="RestartGroupedInventoryResolutions";
 static constexpr size_t maximumBytes=64*1024,maximumLedgerBytes=8*1024*1024;
 static void validate(const Json& row,const Json& preparations){
  fields(row,{"Schema","Kind","RootOrigin","Job","Attempt","Source","Acceptance","PreparationSha256","InputSha256","Sources"});
  if(!row.at("Schema").is_number_integer()||num(row,"Schema")!=1||!row.at("Kind").is_string()||str(row,"Kind")!="UDM resolved restart group inventory"||row.dump().size()>maximumBytes||!row.at("Attempt").is_string()||!preparations.contains(str(row,"Attempt")))throw std::runtime_error("Unsupported grouped inventory contract.");
  const auto& preparation=preparations.at(str(row,"Attempt"));
  for(auto name:{"RootOrigin","Job","Attempt","Source","Acceptance"})if(row.at(name).dump()!=preparation.at(name).dump())throw std::runtime_error("Foreign grouped inventory acknowledgement.");
  if(!row.at("PreparationSha256").is_string()||str(row,"PreparationSha256")!=RecoveryFingerprint::digestBytes(preparation.dump())||!row.at("InputSha256").is_string()||!RecoveryFingerprint::hex(str(row,"InputSha256"),64))throw std::runtime_error("Invalid grouped inventory binding.");
  const auto& chain=preparation.at("Chain");size_t covered=1;
  while(covered<chain.size()&&!preparations.contains(str(chain.at(covered),"Attempt")))++covered;
  const auto& sources=row.at("Sources");if(!sources.is_array()||sources.size()!=covered)throw std::runtime_error("Grouped inventory changed its actual acknowledgement boundary.");
  size_t files=0;
  for(size_t i=0;i<covered;++i){
   const auto& source=sources.at(i);fields(source,{"Attempt","Previous","Source","InventorySha256","Files","Counts"});
   for(auto name:{"Attempt","Previous","Source"})if(source.at(name).dump()!=chain.at(i).at(name).dump())throw std::runtime_error("Grouped inventory changed its original source coverage.");
   if(!source.at("InventorySha256").is_string()||!RecoveryFingerprint::hex(str(source,"InventorySha256"),64))throw std::runtime_error("Invalid grouped original inventory digest.");
   if(!source.at("Files").is_number_integer()||num(source,"Files",-1)<0||num(source,"Files")>static_cast<i64>(RestartResolutionRecord::maximumFiles))throw std::runtime_error("Invalid grouped original file count.");
   const auto& counts=source.at("Counts");fields(counts,{"Deleted","Missing","Foreign"});const auto prior=files;
   for(auto name:{"Deleted","Missing","Foreign"}){if(!counts.at(name).is_number_integer()||num(counts,name,-1)<0||num(counts,name)>static_cast<i64>(RestartResolutionRecord::maximumFiles-files))throw std::runtime_error("Grouped inventory exceeds its original file bound.");files+=static_cast<size_t>(num(counts,name));}
   if(files-prior!=static_cast<size_t>(num(source,"Files")))throw std::runtime_error("Grouped inventory does not close every original file.");
  }
 }
 static Json ledger(const Json& catalog,const Json& preparations,const Json& independent){
  const auto found=catalog.find(key);
  if(num(catalog,"Schema")!=8&&num(catalog,"Schema")!=9){if(found!=catalog.end())throw std::runtime_error("Grouped inventory requires its separately sealed format-eight contract.");return Json::object();}
  if(found==catalog.end()||!found->is_object()||found->size()>128)throw std::runtime_error("Missing or oversized grouped inventory ledger.");
  size_t bytes=0;std::set<std::string> sources;
  for(auto row=found->begin();row!=found->end();++row){
   if(row.key()!=str(row.value(),"Attempt")||!preparations.contains(row.key()))throw std::runtime_error("Grouped inventory has no actual covering preparation.");
   validate(row.value(),preparations);const auto length=row->dump().size();if(length>maximumLedgerBytes-bytes)throw std::runtime_error("Grouped inventory ledger exceeds its bound.");bytes+=length;
   for(const auto& source:row->at("Sources")){const auto attempt=str(source,"Attempt");if(independent.contains(attempt)||!sources.insert(attempt).second)throw std::runtime_error("Original inventory has conflicting independent/grouped dispositions.");}
  }
  return *found;
 }
};
}
