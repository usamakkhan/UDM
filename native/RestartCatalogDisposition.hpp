#pragma once
#include "RestartDecisionSnapshot.hpp"
namespace udm {
class PreparedRestartAcceptance;
// Additional serialized-snapshot requirements, not acceptance or IO authority.
// Retain only identities/digests; never full job or request/routing bodies.
class RestartCatalogDisposition {
 friend class PreparedRestartAcceptance;
 friend class PublicationCatalogProof;
 std::string origin,job,attempt,generation,routing,preparation;int schema;
 explicit RestartCatalogDisposition(const RestartDecisionSnapshot& captured,const Json& descriptor):origin(captured.origin()),job(captured.job()),attempt(captured.attempt()),generation(str(captured.decision(),"GenerationSha256")),routing(str(captured.decision(),"RoutingSha256")),preparation(RecoveryFingerprint::digestBytes(descriptor.dump())),schema(captured.catalogSchema()){}
 static void supported(const Json& root){
  std::vector<const Json*> pending{&root};while(!pending.empty()){const auto& value=*pending.back();pending.pop_back();if(value.is_binary()||value.is_discarded()||(value.is_number_float()&&!std::isfinite(value.get<double>())))throw std::runtime_error("Unsupported restart disposition value.");if(value.is_structured())for(const auto& child:value)pending.push_back(&child);}
 }
 bool matchesEnvelope(const Json& state)const{
  return state.is_object()&&RestartDecisionSnapshot::integer(state,"Schema",schema)&&RestartDecisionSnapshot::integer(state,"RootProtocol",1)&&(schema<5||RestartDecisionSnapshot::integer(state,"RestartProtocol",schema>=6?schema-4:1))&&str(state,"RootOrigin")==origin;
 }
public:
 RestartCatalogDisposition(const RestartCatalogDisposition&)=default;
 RestartCatalogDisposition(RestartCatalogDisposition&&) noexcept=default;
 bool matches(const Json& state)const{
  try{
   if(!matchesEnvelope(state))return false;
   for(const char* key:{"Settings","Downloads","Queues"})if(!state.contains(key))return false;
   if(!state.at("Settings").is_object()||!state.at("Downloads").is_array()||!state.at("Queues").is_array())return false;
   const auto anchors=state.find("RestartAcceptancePreparations");if(anchors==state.end()||!anchors->is_object())return false;const auto retained=anchors->find(attempt);if(retained==anchors->end()||!retained->is_object())return false;supported(*retained);const auto prepared=retained->dump();if(prepared.size()>64*1024||RecoveryFingerprint::digestBytes(prepared)!=preparation)return false;
   const Json* selected=nullptr;std::vector<const Json*> pending;std::set<std::string> identities;
   for(const auto& row:state.at("Downloads")){if(!row.is_object())return false;if(str(row,"Id")==job){if(selected)return false;selected=&row;}pending.push_back(&row);}
   while(!pending.empty()){const auto* row=pending.back();pending.pop_back();const auto id=str(*row,"Id");if(!RecoveryFingerprint::hex(lower(id),32)||!identities.insert(lower(id)).second)return false;for(const char* key:{"Video","Audio"}){auto child=row->find(key);if(child==row->end()||child->is_null())continue;if(!child->is_object())return false;pending.push_back(&*child);}}
   if(!selected||str(*selected,"RestartAttempt")!=attempt)return false;
   supported(*selected);supported(state.at("Queues"));auto captures=state.find("BrowserCaptures");if(captures!=state.end())supported(*captures);
   const auto raw=selected->dump();if(raw.size()>static_cast<size_t>(RecoveryFingerprint::maximumBytes)||RecoveryFingerprint::digestBytes(raw)!=generation)return false;
   return RestartDecisionSnapshot::routingDigest(state,*selected,{})==routing;
  }catch(const std::exception&){return false;}
 }
};
}
