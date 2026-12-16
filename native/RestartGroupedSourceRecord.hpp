#pragma once
#include "RestartGroupedResolutionRecord.hpp"
namespace udm {
// Closed group data is not an original-object claim or a creator capability.
class RestartGroupedSourceRecord {
 static void fields(const Json& row,std::initializer_list<const char*> names){if(!row.is_object()||row.size()!=names.size()||row.dump().size()>64*1024)throw std::runtime_error("Unsupported grouped source disposition.");for(auto name:names)if(!row.contains(name))throw std::runtime_error("Incomplete grouped source disposition.");if(!row.at("Schema").is_number_integer()||num(row,"Schema")!=1)throw std::runtime_error("Future grouped source disposition.");}
 static void binding(const Json& row,const Json& preparation){for(auto name:{"RootOrigin","Job","Attempt","Source","Acceptance"})if(row.at(name).dump()!=preparation.at(name).dump())throw std::runtime_error("Foreign grouped source acknowledgement.");if(!row.at("PreparationSha256").is_string()||str(row,"PreparationSha256")!=RecoveryFingerprint::digestBytes(preparation.dump()))throw std::runtime_error("Changed grouped source preparation.");}
public:
 static constexpr const char* intentsKey="RestartGroupedSourceRetirements";
 static constexpr const char* outcomesKey="RestartGroupedRetiredSources";
 static Json inputDigests(Json snapshot){
  std::vector<Json*> pending;for(auto& row:snapshot.at("Downloads"))pending.push_back(&row);size_t nodes=0;
  while(!pending.empty()){auto& row=*pending.back();pending.pop_back();if(++nodes>256)throw std::runtime_error("Grouped source inputs exceed their graph bound.");auto flag=row.find("ConfirmationPending");if(flag==row.end())row["ConfirmationPending"]=false;else if(!flag->is_boolean()||flag->get<bool>())throw std::runtime_error("A pending or unknown confirmation protects grouped sources.");for(auto key:{"Video","Audio"}){auto child=row.find(key);if(child!=row.end()&&child->is_object())pending.push_back(&*child);}}
  Json result=Json::object();for(auto key:{"Schema","RootProtocol","RestartProtocol","RootOrigin","Downloads","Queues","BrowserCaptures","HistoryRemovals"}){auto found=snapshot.find(key);if(found==snapshot.end()){result[key]=nullptr;continue;}std::vector<const Json*> values{&*found};while(!values.empty()){const auto& value=*values.back();values.pop_back();if(value.is_binary()||value.is_discarded()||(value.is_number_float()&&!std::isfinite(value.get<double>())))throw std::runtime_error("Unsupported grouped source input.");if(value.is_structured())for(const auto& child:value)values.push_back(&child);}result[key]=RecoveryFingerprint::digestBytes(found->dump());}return result;
 }
 static void intent(const Json& row,const Json& preparation,const Json& resolved,const Json& preparations){
  fields(row,{"Schema","Kind","RootOrigin","Job","Attempt","Source","Acceptance","PreparationSha256","ResolutionSha256","InputSha256","Sources"});binding(row,preparation);RestartGroupedResolutionRecord::validate(resolved,preparations);
  if(!row.at("Kind").is_string()||str(row,"Kind")!="UDM retiring restart group sources"||!row.at("ResolutionSha256").is_string()||str(row,"ResolutionSha256")!=RecoveryFingerprint::digestBytes(resolved.dump())||!row.at("InputSha256").is_string()||!RecoveryFingerprint::hex(str(row,"InputSha256"),64)||row.at("Sources").dump()!=resolved.at("Sources").dump())throw std::runtime_error("Incomplete or detached grouped source intent.");
 }
 static void outcome(const Json& row,const Json& preparation,const Json& retiring){
  fields(row,{"Schema","Kind","RootOrigin","Job","Attempt","Source","Acceptance","PreparationSha256","IntentSha256","Sources"});binding(row,preparation);
  if(!row.at("Kind").is_string()||str(row,"Kind")!="UDM retired restart group sources"||!row.at("IntentSha256").is_string()||str(row,"IntentSha256")!=RecoveryFingerprint::digestBytes(retiring.dump())||!row.at("Sources").is_array()||row.at("Sources").size()!=retiring.at("Sources").size())throw std::runtime_error("Unsupported grouped source outcome.");
  for(size_t i=0;i<row.at("Sources").size();++i){const auto& source=row.at("Sources").at(i);if(!source.is_object()||source.size()!=4)throw std::runtime_error("Unsupported grouped source outcome node.");for(auto key:{"Attempt","Previous","Source"})if(source.at(key).dump()!=retiring.at("Sources").at(i).at(key).dump())throw std::runtime_error("Changed grouped outcome source coverage.");if(!source.at("Outcome").is_string()||(str(source,"Outcome")!="Deleted"&&str(source,"Outcome")!="Missing"&&str(source,"Outcome")!="Foreign"))throw std::runtime_error("Unknown grouped source outcome.");}
 }
 static Json ledger(const Json& catalog,const Json& preparations,const Json& resolved,bool finished){
  const auto key=finished?outcomesKey:intentsKey;const auto found=catalog.find(key);
  if(num(catalog,"Schema")!=9){if(found!=catalog.end())throw std::runtime_error("Grouped source retirement needs its separately sealed format-nine contract.");return Json::object();}
  if(!catalog.at("RestartSourceRetirements").empty()||!catalog.at("RestartRetiredSources").empty())throw std::runtime_error("Grouped source retirement cannot manufacture independent source dispositions.");
  if(found==catalog.end()||!found->is_object()||found->size()>128)throw std::runtime_error("Missing or oversized grouped source ledger.");size_t bytes=0;std::set<std::string> sources;
  const auto intents=catalog.find(intentsKey);
  for(auto row=found->begin();row!=found->end();++row){if(row.key()!=str(row.value(),"Attempt")||!preparations.contains(row.key())||!resolved.contains(row.key()))throw std::runtime_error("Grouped source disposition has no actual covering inventory closure.");
   if(finished){if(intents==catalog.end()||!intents->is_object()||!intents->contains(row.key()))throw std::runtime_error("Grouped source outcome needs its durable intent.");intent(intents->at(row.key()),preparations.at(row.key()),resolved.at(row.key()),preparations);outcome(row.value(),preparations.at(row.key()),intents->at(row.key()));}else intent(row.value(),preparations.at(row.key()),resolved.at(row.key()),preparations);
   const auto length=row->dump().size();if(length>4*1024*1024-bytes)throw std::runtime_error("Grouped source ledger exceeds its aggregate bound.");bytes+=length;
   for(const auto& source:row->at("Sources"))if(!sources.insert(str(source,"Attempt")).second)throw std::runtime_error("A grouped source has conflicting retirement coverage.");
  }return *found;
 }
};
}
