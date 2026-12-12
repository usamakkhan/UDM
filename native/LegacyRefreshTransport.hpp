#pragma once
#include "Core.hpp"
namespace udm {
// A legacy browser transport can retain a protocol-2 native transaction. Keep
// its original download-only identity separate from the envelope/UI identity.
inline bool legacyRefreshTransport(const Json& row){return num(row,"protocol")==2&&!str(row,"legacyFingerprint").empty();}
inline void inheritLegacyRefreshTransport(Json& next,const Json& previous){if(legacyRefreshTransport(previous))next["legacyFingerprint"]=previous.at("legacyFingerprint");}
inline void retirePendingLegacyRefresh(Json& state,const std::string& id){
 const auto rows=state.find("BrowserCaptures");if(rows==state.end()||!rows->is_object())return;
 for(auto& row:*rows)if(legacyRefreshTransport(row)&&str(row,"status")=="prepared"&&str(row.value("presentation",Json::object()),"id")==id)row.erase("presentation");
}
}
