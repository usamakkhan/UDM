#pragma once
#include "StreamProgress.hpp"
#include "Localization.hpp"
namespace udm {
// Presentation only. Unknown imported states and free-form server/user text
// remain literal; serialized values and reference sort keys never enter here.
inline const char* downloadStateResource(const std::string& state)noexcept{
 struct Entry {const char* state;const char* resource;};
 static constexpr Entry entries[]={
  {"Complete","complete"},{"Downloading","downloading"},{"Paused","paused"},{"Pausing","pausing"},{"Queued","queued"},{"Failed","failed"},
  {"Attention","attention"},{"Awaiting confirmation","confirmation"},{"Awaiting duplicate choice","duplicate"},{"Interrupted","interrupted"},{"Merging","merging"},{"Ready","ready"},{"Verifying","verifying"}};
 for(const auto& entry:entries)if(state==entry.state)return entry.resource;return nullptr;
}
inline std::string localizedDownloadStatusText(const Json& data,const std::string& state,int permille,UiLocale locale=activeUiLocale()){
 const auto displayed=downloadStatusText(data,state,permille);if(locale==UiLocale::English)return displayed;
 const auto key=downloadStateResource(state);
 if(!key||displayed.empty())return displayed;
 if(state=="Failed"&&(displayed=="Not Found"||displayed=="Error"))return utf8(uiText(displayed=="Not Found"?"download.status.not-found":"download.status.error",wide(displayed).c_str(),locale));
 if(displayed!=state)return displayed; // Preserve reference coverage/percent formatting.
 return utf8(uiText(std::string("download.status.")+key,wide(displayed).c_str(),locale));
}
inline std::string localizedDownloadQuotaText(UiLocale locale=activeUiLocale()){if(locale==UiLocale::English)return "Waiting for quota";return utf8(uiText("download.status.quota",L"Waiting for quota",locale));}
inline std::string localizedSynchronizationStatusText(const std::string& state,UiLocale locale=activeUiLocale()){
 if(locale==UiLocale::English)return state;
 struct Entry {const char* state;const char* resource;};
 static constexpr Entry entries[]={
  {"Check canceled","canceled"},{"Checking for updates","checking"},{"File recycled","recycled"},{"Previous version","previous"},{"Restored missing file","restored"},
  {"Up to date","current"},{"Updated; previous version retained","updated"},{"Waiting for replacement","replacement"},{"Waiting to retry check","retry"}};
 if(state=="Complete")return utf8(uiText("download.status.complete",L"Complete",locale));
 for(const auto& entry:entries)if(state==entry.state)return utf8(uiText(std::string("download.sync.")+entry.resource,wide(state).c_str(),locale));return state;
}
inline std::string localizedSchedulerStatusText(const Json& data,UiLocale locale=activeUiLocale()){
 const auto state=str(data,"Status");return state=="Complete"?localizedSynchronizationStatusText(str(data,"SyncStatus","Complete"),locale):localizedDownloadStatusText(data,state,downloadPermille(data),locale);
}
}
