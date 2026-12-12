#pragma once
#include "Core.hpp"
#include "NativeDuplicateOutcome.hpp"
#include "HistoryRemovalReceipt.hpp"
#include <algorithm>
namespace udm {
// Reference discovery never deletes or acknowledges storage. If a protected
// owner cannot be inspected, the caller must retain sealed files conservatively.
struct PostBodyReferences {
 std::set<std::string> tokens;bool uncertain=false;
 static bool token(const std::string& value){return value.size()==32&&std::all_of(value.begin(),value.end(),[](char c){return (c>='0'&&c<='9')||(c>='a'&&c<='f');});}
 void request(const Json& value){if(!value.is_object()){if(!value.is_null())uncertain=true;return;}const auto p=value.find("bodyFile");if(p==value.end())return;if(!p->is_string()||!token(p->get_ref<const std::string&>())){uncertain=true;return;}tokens.insert(p->get<std::string>());}
 void download(const Json& value){if(!value.is_object()){uncertain=true;return;}const auto p=value.find("request");if(p!=value.end())request(*p);}
 void offer(const std::string& value){if(value.empty())return;try{const auto parsed=Json::parse(reveal(value));if(parsed.contains("message"))download(parsed.at("message"));else download(parsed);}catch(const std::exception&){uncertain=true;}}
 void job(const Json& value){if(!value.is_object())return;const auto p=value.find("ProtectedRequest");if(p!=value.end()){try{if(!p->is_string())uncertain=true;else if(!p->get_ref<const std::string&>().empty())request(Json::parse(reveal(p->get_ref<const std::string&>())));}catch(const std::exception&){uncertain=true;}}for(const auto* key:{"ProtectedRefreshOffer","Proposal"}){auto v=value.find(key);if(v!=value.end()){if(v->is_string())offer(v->get_ref<const std::string&>());else if(!v->is_null())uncertain=true;}}for(const auto* key:{"Video","Audio"})if(value.contains(key))job(value.at(key));}
 void capture(const Json& row){if(!row.is_object())return;const auto status=str(row,"status");if(status!="prepared"&&status!="review")return;if(num(row,"protocol")!=2&&num(row,"protocol")!=3)return;try{const auto value=str(row,"request");if(value.empty()){uncertain=true;return;}auto stored=Json::parse(reveal(value));download(num(row,"envelope")==1?stored.at("download"):stored);const auto context=stored.find("context");if(context!=stored.end()&&context->is_object()){const auto prior=context->find("previousProposal");if(prior!=context->end()&&!prior->is_null()){if(prior->is_string())offer(prior->get_ref<const std::string&>());else uncertain=true;}}}catch(const std::exception&){uncertain=true;}}
 void snapshot(const Json& state){if(state.contains("Downloads")){if(!state.at("Downloads").is_array())uncertain=true;else for(const auto& row:state.at("Downloads"))job(row);}if(state.contains("BrowserCaptures")){if(!state.at("BrowserCaptures").is_object())uncertain=true;else for(const auto& row:state.at("BrowserCaptures"))capture(row);}auto decisions=state.find("DuplicateDecisions");if(decisions!=state.end()){if(!decisions->is_object())uncertain=true;else for(auto row=decisions->begin();row!=decisions->end();++row)if(nativeDuplicateOutcomePending(row.value(),row.key())){try{job(Json::parse(reveal(str(row.value(),"RetiredCandidate"))));}catch(...){uncertain=true;}}}auto history=state.find("HistoryRemovals");if(history!=state.end()){if(!history->is_object())uncertain=true;else for(auto row=history->begin();row!=history->end();++row){try{if(nativeHistoryRemovalAcknowledged(row.value(),row.key()))continue;if(!nativeHistoryRemovalReceipt(row.value(),row.key()))throw std::runtime_error("Uninspectable history cleanup.");auto retired=Json::parse(reveal(str(row.value(),"RetiredJob")));if(str(retired,"Id")!=row.key())throw std::runtime_error("History cleanup identity changed.");job(retired);}catch(...){uncertain=true;}}}}
};
}
