#pragma once
#include "RestartAcceptanceDescriptor.hpp"
namespace udm {
// Closed durable data, never inventory deletion or source-retirement authority.
class RestartResolutionRecord {
public:
 static constexpr const char* key="RestartInventoryResolutions";
 static constexpr size_t maximumBytes=2048,maximumFiles=65536;
 static void validate(const Json& row,const Json& preparation){
  static const char* fields[]={"Schema","Kind","RootOrigin","Job","Attempt","Source","Acceptance","PreparationSha256","InventorySha256","InputSha256","Counts"};
  if(!row.is_object()||row.size()!=std::size(fields))throw std::runtime_error("Unsupported restart inventory resolution layout.");for(auto field:fields)if(!row.contains(field))throw std::runtime_error("Incomplete restart inventory resolution.");
  if(!row.at("Schema").is_number_integer()||num(row,"Schema")!=1||str(row,"Kind")!="UDM resolved restart inventory"||row.dump().size()>maximumBytes)throw std::runtime_error("Unsupported restart inventory resolution contract.");
  for(auto field:{"RootOrigin","Job","Attempt"})if(!row.at(field).is_string()||str(row,field)!=str(preparation,field))throw std::runtime_error("Foreign restart inventory resolution identity.");
  for(auto field:{"Source","Acceptance"})if(RecoveryFingerprint::parse(row.at(field)).json().dump()!=preparation.at(field).dump())throw std::runtime_error("Restart resolution changed its original object binding.");
  for(auto field:{"PreparationSha256","InventorySha256","InputSha256"})if(!row.at(field).is_string()||!RecoveryFingerprint::hex(str(row,field),64))throw std::runtime_error("Invalid restart resolution digest.");
  if(str(row,"PreparationSha256")!=RecoveryFingerprint::digestBytes(preparation.dump()))throw std::runtime_error("Restart resolution belongs to another saved preparation.");
  const auto& counts=row.at("Counts");if(!counts.is_object()||counts.size()!=3)throw std::runtime_error("Invalid restart resolution outcome counts.");size_t total=0;for(auto field:{"Deleted","Missing","Foreign"}){if(!counts.contains(field)||!counts.at(field).is_number_integer()||num(counts,field,-1)<0||num(counts,field)>static_cast<i64>(maximumFiles)-static_cast<i64>(total))throw std::runtime_error("Unsupported restart resolution count.");total+=static_cast<size_t>(num(counts,field));}
 }
 static Json ledger(const Json& catalog,const Json& preparations){
  const auto rows=catalog.find(key);if(num(catalog,"Schema")!=6&&num(catalog,"Schema")!=7&&num(catalog,"Schema")!=8&&num(catalog,"Schema")!=9){if(rows!=catalog.end())throw std::runtime_error("Resolved inventory requires the sealed format-six contract.");return Json::object();}if(rows==catalog.end())throw std::runtime_error("Missing admitted restart resolution ledger.");if(!rows->is_object()||rows->size()>128)throw std::runtime_error("Unsupported restart resolution ledger.");size_t bytes=0;
  for(auto row=rows->begin();row!=rows->end();++row){if(!RecoveryFingerprint::hex(row.key(),32)||!preparations.contains(row.key()))throw std::runtime_error("Resolution has no independently saved preparation.");validate(row.value(),preparations.at(row.key()));const auto length=row->dump().size();if(length>256*1024-bytes)throw std::runtime_error("Restart resolution ledger exceeds its bound.");bytes+=length;}
  return *rows;
 }
};
}
