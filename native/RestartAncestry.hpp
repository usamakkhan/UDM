#pragma once
#include "Core.hpp"
#include <unordered_map>
#include <set>
namespace udm {
// Structural eligibility only: this never proves acceptance or file ownership.
// Present invalid ancestors block descendants even when old Committed flags exist.
class RestartAncestry {
public:
 template<class Entries,class Generation>
 static std::vector<bool> valid(const Entries& entries,const std::unordered_map<std::string,size_t>& byAttempt,Generation generation,const std::set<std::string>& unavailable={}){
  // Iterative, memoized traversal: each receipt/edge is evaluated once; no
  // recursion or copies of Before/request payloads, including shared ancestors.
  std::vector<unsigned char> state(entries.size(),0);std::vector<size_t> path;path.reserve(entries.size());
  for(size_t origin=0;origin<entries.size();++origin){if(state[origin])continue;path.clear();size_t current=origin;bool eligible=true;
   for(;;){if(state[current]){eligible=state[current]==2;break;}state[current]=1;path.push_back(current);const auto& entry=entries[current];const auto& before=entry.operation.at("Before");const auto previous=str(before,"RestartAttempt");const auto prior=byAttempt.find(lower(previous));
    // A missing predecessor may already have retired. Preserve legacy markers.
    if(previous.empty())break;
    // A present but unreadable/unknown record is not a retired predecessor.
    if(unavailable.count(lower(previous))){eligible=false;break;}
    if(prior==byAttempt.end())break;
    if(prior->second>=entries.size()||entries[prior->second].id!=entry.id||!generation(before,entry.id,previous)){eligible=false;break;}current=prior->second;
   }
   for(const auto index:path)state[index]=eligible?2:3;
  }
  std::vector<bool> result;result.reserve(state.size());for(const auto item:state)result.push_back(item==2);return result;
 }
};
}
