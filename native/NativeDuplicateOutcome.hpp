#pragma once
#include "Core.hpp"
namespace udm {
inline bool nativeDuplicateOperation(const std::string& value){return value.size()==32&&std::all_of(value.begin(),value.end(),[](char c){return (c>='0'&&c<='9')||(c>='a'&&c<='f');});}
// Inspect protected payloads in place. Their size can exceed the inline POST
// limit; ordinary snapshot validation must not copy them merely to test shape.
inline const std::string* nativeDuplicateString(const Json& row,const char* key){
 const auto found=row.find(key);return found!=row.end()&&found->is_string()?&found->get_ref<const std::string&>():nullptr;
}
inline bool nativeRemovalOutcome(const Json& row,const std::string& candidate){
 if(!row.is_object())return false;for(const auto* key:{"Operation","Candidate","Original","RetiredCandidate","PresentationBindings","Choice"})if(!row.contains(key)||!row.at(key).is_string())return false;for(const auto* key:{"CandidateRemoved","RememberRequested","NativeAcknowledged"})if(!row.contains(key)||!row.at(key).is_boolean())return false;
 if(!row.contains("Schema")||!row.at("Schema").is_number_integer()||num(row,"Schema")!=2||!nativeDuplicateOperation(candidate)||*nativeDuplicateString(row,"Candidate")!=candidate||!nativeDuplicateOperation(*nativeDuplicateString(row,"Operation"))||!row.find("CandidateRemoved")->get<bool>()||nativeDuplicateString(row,"RetiredCandidate")->empty()||nativeDuplicateString(row,"PresentationBindings")->empty())return false;
 const auto& kind=*nativeDuplicateString(row,"Choice");const auto& original=*nativeDuplicateString(row,"Original");const auto binding=nativeDuplicateString(row,"OriginalBinding");return kind=="Cancel"?original.empty()&&!row.find("RememberRequested")->get<bool>():(kind=="Existing"&&nativeDuplicateOperation(original)&&binding&&!binding->empty());
}
// Retain unknown future/malformed removal outcomes conservatively. A bare true
// acknowledgement cannot retire a different operation's accepted outcome.
inline bool nativeDuplicateOutcomePending(const Json& row,const std::string& candidate){
 if(!row.is_object()||num(row,"Schema")<2)return false;
 if(!nativeRemovalOutcome(row,candidate)||!row.find("NativeAcknowledged")->get<bool>())return true;const auto acknowledgement=nativeDuplicateString(row,"NativeAckOperation");return !acknowledgement||*acknowledgement!=*nativeDuplicateString(row,"Operation");
}
// Call only after the native owner has installed the exact accepted result and
// finished its owned cleanup. This is not a browser action or an IO operation.
inline void acknowledgeNativeRemoval(Json& catalog,const Json& expected){
 const auto id=str(expected,"Candidate");if(!nativeRemovalOutcome(expected,id))throw std::runtime_error("Invalid native removal acknowledgement.");
 auto rows=catalog.find("DuplicateDecisions");if(rows==catalog.end()||!rows->is_object())throw std::runtime_error("The native removal outcome is missing.");auto found=rows->find(id);
 if(found==rows->end()||*found!=expected)throw std::runtime_error("The native removal outcome changed before acknowledgement.");
 auto next=*found;next["NativeAcknowledged"]=true;next["NativeAckOperation"]=str(expected,"Operation");found->swap(next);
}
}
