#pragma once
#include "DuplicateChoicePersistence.hpp"
namespace udm {
// Detached inspection image only. Borrow capture identities synchronously from
// a leased source; never copy/cache request payloads or retain source pointers.
class HistoryGuardOwnership {
public:
 static Json capture(const Json& state,Json downloads){
  if(!state.is_object()||!downloads.is_array())throw std::runtime_error("Invalid history ownership snapshot.");
  Json result={{"Downloads",std::move(downloads)}};
  for(const char* key:{"HistoryRemovals","DuplicateDecisions","PublicationReceipts"}){auto value=state.find(key);if(value!=state.end())result[key]=*value;}
  auto captures=state.find("BrowserCaptures");DuplicateChoicePersistence::prune(result,captures==state.end()?nullptr:&*captures);return result;
 }
};
}
