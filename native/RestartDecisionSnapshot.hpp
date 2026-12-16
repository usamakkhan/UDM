#pragma once
#include "CreatedRestartDraft.hpp"
namespace udm {
// A captured-file observation, not publication acknowledgement or cleanup
// authority. Only a live native creator can bind its complete saved generation.
class RestartDecisionSnapshot {
 friend class RestartCatalogDisposition;
 Json decisionValue,sourceValue;std::string originValue,jobValue,attemptValue;int schemaValue;
 RestartDecisionSnapshot(Json decision,Json source,std::string origin,std::string job,std::string attempt,int schema):decisionValue(std::move(decision)),sourceValue(std::move(source)),originValue(std::move(origin)),jobValue(std::move(job)),attemptValue(std::move(attempt)),schemaValue(schema){}
 static Json decode(RecoveryJournal& catalog,const std::function<void()>& checkpoint){
  if(!catalog.isOpen()||!catalog.hasText()||catalog.text().size()>static_cast<size_t>(RecoveryFingerprint::maximumBytes))throw std::runtime_error("The original decision catalog snapshot is unavailable.");
  std::vector<std::set<std::string>> objects;
  return Json::parse(catalog.text(),[&](int depth,Json::parse_event_t event,Json& value){if(checkpoint)checkpoint();if(depth>256)throw std::runtime_error("Restart decision catalog nesting exceeds its supported bound.");if(event==Json::parse_event_t::object_start)objects.emplace_back();else if(event==Json::parse_event_t::object_end)objects.pop_back();else if(event==Json::parse_event_t::key){if(objects.empty()||!objects.back().insert(value.get<std::string>()).second)throw std::runtime_error("Ambiguous restart decision catalog fields.");}return true;});
 }
 static bool integer(const Json& value,const char* key,i64 expected){const auto at=value.find(key);return at!=value.end()&&at->is_number_integer()&&num(value,key)==expected;}
 static std::string routingDigest(const Json& catalog,const Json& generation,const std::function<void()>& checkpoint){
  const auto queue=generation.find("Queue");if(queue==generation.end()||!queue->is_string()||queue->get_ref<const std::string&>().empty())throw std::runtime_error("The restart generation has no supported queue binding.");
  size_t selected=0;std::set<std::string> names;for(const auto& row:catalog.at("Queues")){if(checkpoint)checkpoint();const auto name=str(row,"Name");if(!row.is_object()||name.empty()||!names.insert(lower(name)).second)throw std::runtime_error("Ambiguous restart decision queues.");if(name==queue->get_ref<const std::string&>())++selected;}
  if(selected!=1)throw std::runtime_error("The restart generation queue is not present exactly once.");
  const auto captures=catalog.find("BrowserCaptures");if(captures!=catalog.end()&&!captures->is_null()&&!captures->is_object())throw std::runtime_error("Invalid restart decision capture routing.");
  // Versioned, length-framed normalized JSON; absence and present-null differ.
  // Store only its digest. No protected requests or complete rows enter the DTO.
  const auto queues=catalog.at("Queues").dump();std::string bytes="UDM restart routing snapshot 1\nQueues:"+std::to_string(queues.size())+":"+queues+"\nBrowserCaptures:";
  if(captures==catalog.end())bytes+="absent\n";else{const auto value=captures->dump();bytes+="present:"+std::to_string(value.size())+":"+value+"\n";}
  return RecoveryFingerprint::digestBytes(bytes,checkpoint);
 }
public:
 static RestartDecisionSnapshot capture(RecoveryJournal& catalog,const CreatedRestartDraft& creator,const std::string& expectedOrigin,const std::function<void()>& checkpoint={}){
  if(checkpoint)checkpoint();if(!creator.publicationPinned()||!RecoveryFingerprint::hex(expectedOrigin,32))throw std::runtime_error("The restart decision requires its live original creator and expected root origin.");
  auto state=decode(catalog,checkpoint);if(!state.is_object()||(!integer(state,"Schema",4)&&!integer(state,"Schema",5)&&!integer(state,"Schema",6)&&!integer(state,"Schema",7)&&!integer(state,"Schema",8)&&!integer(state,"Schema",9))||!integer(state,"RootProtocol",1)||(integer(state,"Schema",5)&&!integer(state,"RestartProtocol",1))||(integer(state,"Schema",6)&&!integer(state,"RestartProtocol",2))||(integer(state,"Schema",7)&&!integer(state,"RestartProtocol",3))||(integer(state,"Schema",8)&&!integer(state,"RestartProtocol",4))||(integer(state,"Schema",9)&&!integer(state,"RestartProtocol",5))||str(state,"RootOrigin")!=expectedOrigin)throw std::runtime_error("The decision snapshot has an unsupported or foreign root contract.");
  for(const char* key:{"Settings","Downloads","Queues"})if(!state.contains(key))throw std::runtime_error("Incomplete restart decision catalog.");if(!state.at("Settings").is_object()||!state.at("Downloads").is_array()||!state.at("Queues").is_array())throw std::runtime_error("Invalid restart decision catalog layout.");
  const auto job=str(creator.reference(),"Job"),attempt=str(creator.reference(),"Attempt");const Json* selected=nullptr;std::vector<const Json*> pending;std::set<std::string> identities;
  for(const auto& row:state.at("Downloads")){if(!row.is_object())throw std::runtime_error("Invalid restart decision root row.");if(str(row,"Id")==job){if(selected)throw std::runtime_error("Ambiguous restart decision root generation.");selected=&row;}pending.push_back(&row);}
  while(!pending.empty()){if(checkpoint)checkpoint();const auto* row=pending.back();pending.pop_back();const auto id=str(*row,"Id");if(!RecoveryFingerprint::hex(lower(id),32)||!identities.insert(lower(id)).second)throw std::runtime_error("Restart decision identities alias or are unsupported.");for(const char* key:{"Video","Audio"}){const auto child=row->find(key);if(child==row->end()||child->is_null())continue;if(!child->is_object())throw std::runtime_error("Invalid restart decision descendant.");pending.push_back(&*child);}}
  if(!selected)throw std::runtime_error("The native-created restart is not a unique top-level saved generation.");
  const auto generation=creator.continuationDigest(*selected,checkpoint),routing=routingDigest(state,*selected,checkpoint);Json decision={{"Catalog",catalog.fingerprint(checkpoint).json()},{"GenerationSha256",generation},{"RoutingSha256",routing}};
  return RestartDecisionSnapshot(std::move(decision),creator.reference().at("Source"),expectedOrigin,job,attempt,static_cast<int>(num(state,"Schema")));
 }
 int catalogSchema()const noexcept{return schemaValue;}
 const Json& decision()const noexcept{return decisionValue;}
 const Json& source()const noexcept{return sourceValue;}
 const std::string& origin()const noexcept{return originValue;}
 const std::string& job()const noexcept{return jobValue;}
 const std::string& attempt()const noexcept{return attemptValue;}
};
}
