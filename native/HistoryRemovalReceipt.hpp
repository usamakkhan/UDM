#pragma once
#include "NativeDuplicateOutcome.hpp"
namespace udm {
// A history removal is not a duplicate choice. This protected inventory remains
// pending until its exact files are retired and its own absence is published.
// Shape validation never decrypts or copies potentially large payload strings.
inline bool nativeHistoryRemovalReceipt(const Json& row,const std::string& id){
 if(!row.is_object()||!nativeDuplicateOperation(id))return false;
 const auto version=row.find("Version");if(version==row.end()||!version->is_number_integer()||(num(row,"Version")!=1&&num(row,"Version")!=2))return false;
 const auto kind=nativeDuplicateString(row,"Kind"),selected=nativeDuplicateString(row,"Id"),operation=nativeDuplicateString(row,"Operation"),job=nativeDuplicateString(row,"RetiredJob"),inventory=nativeDuplicateString(row,"Inventory");
 if(!kind||*kind!="HistoryRemoval"||!selected||*selected!=id||!operation||!nativeDuplicateOperation(*operation)||!job||job->empty()||!inventory||inventory->empty())return false;
 const auto removed=row.find("Removed"),cleanup=row.find("CleanupPrefetch");if(removed==row.end()||!removed->is_boolean()||!removed->get<bool>()||cleanup==row.end()||!cleanup->is_boolean())return false;if(num(row,"Version")==2){const auto acknowledged=row.find("Acknowledged");if(acknowledged==row.end()||!acknowledged->is_boolean())return false;if(acknowledged->get<bool>()){const auto ack=nativeDuplicateString(row,"AckOperation"),report=nativeDuplicateString(row,"RetirementReport");if(!ack||*ack!=*operation||!report||report->empty())return false;}}return true;
}
inline bool nativeHistoryRemovalAcknowledged(const Json& row,const std::string& id){
 if(!nativeHistoryRemovalReceipt(row,id)||num(row,"Version")!=2)return false;const auto acknowledged=row.find("Acknowledged");const auto operation=nativeDuplicateString(row,"AckOperation"),report=nativeDuplicateString(row,"RetirementReport");return acknowledged!=row.end()&&acknowledged->is_boolean()&&acknowledged->get<bool>()&&operation&&*operation==*nativeDuplicateString(row,"Operation")&&report&&!report->empty();
}
}
