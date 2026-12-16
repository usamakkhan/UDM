#pragma once
#include "NativeDuplicateOutcome.hpp"
#include "HistoryRemovalReceipt.hpp"
namespace udm {
// Reject repeated member names within the same object before adopting a catalog.
// Separate objects may legitimately reuse names (for example each download Id).
inline Json parseCatalogDocument(const std::string& text){
 std::vector<std::set<std::string>> objects;
 return Json::parse(text,[&](int,Json::parse_event_t event,Json& value){
  if(event==Json::parse_event_t::object_start)objects.emplace_back();
  else if(event==Json::parse_event_t::object_end)objects.pop_back();
  else if(event==Json::parse_event_t::key){if(objects.empty()||!objects.back().insert(value.get<std::string>()).second)throw std::runtime_error("Ambiguous UDM catalog fields. Original preserved; restore an unambiguous catalog before reopening.");}
  return true;
 });
}
enum class CatalogFormat {Classic=1,RemovalTransactions=2,HistoryRetirements=3,OriginBound=4,ImmutableRestart=5,ResolvedRestart=6,RetiredRestart=7,GroupedRestart=8,GroupedSourceRetirement=9};
inline CatalogFormat readCatalogFormat(const Json& catalog){
 if(!catalog.is_object()||!catalog.contains("Schema")||!catalog.at("Schema").is_number_integer())throw std::runtime_error("Unsupported or invalid UDM catalog format. Original preserved.");
 const auto schema=num(catalog,"Schema");if(schema==1)return CatalogFormat::Classic;if(schema==2)return CatalogFormat::RemovalTransactions;if(schema==3)return CatalogFormat::HistoryRetirements;if(schema==4||schema==5||schema==6||schema==7||schema==8||schema==9){if(!catalog.contains("RootProtocol")||!catalog.at("RootProtocol").is_number_integer()||num(catalog,"RootProtocol")!=1||!catalog.contains("RootOrigin")||!catalog.at("RootOrigin").is_string()||(str(catalog,"RootOrigin").size()!=32||!std::all_of(catalog.at("RootOrigin").get_ref<const std::string&>().begin(),catalog.at("RootOrigin").get_ref<const std::string&>().end(),[](char c){return(c>='0'&&c<='9')||(c>='a'&&c<='f');})))throw std::runtime_error("Incomplete or unsupported root-origin contract. Original preserved.");if(schema==5||schema==6||schema==7||schema==8||schema==9){if(!catalog.contains("RestartProtocol")||!catalog.at("RestartProtocol").is_number_integer()||num(catalog,"RestartProtocol")!=(schema>=6?schema-4:1))throw std::runtime_error("Incomplete or unsupported immutable-restart contract. Original preserved.");return static_cast<CatalogFormat>(schema);}if(catalog.contains("RestartProtocol"))throw std::runtime_error("A format-four root cannot announce an immutable-restart protocol. Original preserved.");return CatalogFormat::OriginBound;}
 throw std::runtime_error("This UDM catalog requires a different application version. Original preserved.");
}
inline CatalogFormat requiredCatalogFormat(const Json& catalog){
 auto format=readCatalogFormat(catalog);if(catalog.contains("RestartInventoryResolutions")&&format<CatalogFormat::ResolvedRestart)throw std::runtime_error("Restart inventory resolutions require an admitted format-six root.");if((catalog.contains("RestartSourceRetirements")||catalog.contains("RestartRetiredSources"))&&format<CatalogFormat::RetiredRestart)throw std::runtime_error("Source retirement requires its sealed format-seven contract.");if(catalog.contains("RestartGroupedInventoryResolutions")&&format<CatalogFormat::GroupedRestart)throw std::runtime_error("Grouped inventory requires its sealed format-eight contract.");if((catalog.contains("RestartGroupedSourceRetirements")||catalog.contains("RestartGroupedRetiredSources"))&&format!=CatalogFormat::GroupedSourceRetirement)throw std::runtime_error("Grouped source retirement requires its sealed format-nine contract.");auto history=catalog.find("HistoryRemovals");
 if(history!=catalog.end()){
  if(!history->is_object())throw std::runtime_error("Invalid pending history cleanup. Original preserved.");
  for(auto row=history->begin();row!=history->end();++row)if(!nativeHistoryRemovalReceipt(row.value(),row.key()))throw std::runtime_error("Pending history cleanup requires a compatible application. Original preserved.");
  if(!history->empty()&&format<CatalogFormat::HistoryRetirements)format=CatalogFormat::HistoryRetirements;
 }
 auto rows=catalog.find("DuplicateDecisions");if(rows==catalog.end()||rows->is_null())return format;
 if(!rows->is_object())throw std::runtime_error("Invalid native duplicate history. Original preserved.");
 for(auto row=rows->begin();row!=rows->end();++row){const auto& value=row.value();if(!value.is_object())continue;auto schema=value.find("Schema");const bool removal=value.contains("RetiredCandidate")||value.contains("CandidateRemoved");
  if(schema==value.end()||!schema->is_number_integer()){if(removal)throw std::runtime_error("Invalid native removal format. Original preserved.");continue;}
  const auto version=num(value,"Schema");if(version>2)throw std::runtime_error("Native duplicate history requires a newer UDM version. Original preserved.");
  if(version==2){if(!nativeRemovalOutcome(value,row.key()))throw std::runtime_error("Invalid native removal outcome. Original preserved.");if(format<CatalogFormat::RemovalTransactions)format=CatalogFormat::RemovalTransactions;}
  else if(removal)throw std::runtime_error("Invalid legacy native removal format. Original preserved.");
 }return format;
}
inline CatalogFormat validateCatalogFormat(const Json& catalog){
 const auto format=requiredCatalogFormat(catalog);
 for(const auto* key:{"Settings","Downloads","Queues"})if(!catalog.contains(key))throw std::runtime_error("Invalid UDM catalog layout. Original preserved.");
 if(!catalog.at("Settings").is_object()||!catalog.at("Downloads").is_array()||!catalog.at("Queues").is_array())throw std::runtime_error("Invalid UDM catalog layout. Original preserved.");return format;
}
}
