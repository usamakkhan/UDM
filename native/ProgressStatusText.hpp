#pragma once
#include "DownloadStatusText.hpp"
#include "UiTextFormat.hpp"
namespace udm {
inline std::string progressStatusText(std::string_view id,const char* english,UiLocale locale=activeUiLocale()){
 if(locale==UiLocale::English)return english;return utf8(uiText(id,wide(english).c_str(),locale));
}
inline std::string progressStatusFormat(std::string_view id,const wchar_t* english,std::initializer_list<UiTextArgument> arguments,UiLocale locale=activeUiLocale()){
 return utf8(uiFormatText(id,english,arguments,locale));
}
inline std::string progressConnectionText(const Json& data,const std::string& state,UiLocale locale=activeUiLocale()){
 // Only an absent/non-string override falls back to an owned state caption.
 // A captured or imported explicit override remains literal, even if its text
 // resembles a native state or includes braces/format-like server content.
 const auto override=data.find("ConnectionStatus");if(override!=data.end()&&override->is_string())return override->get<std::string>();
 const auto key=downloadStateResource(state);if(!key||locale==UiLocale::English)return state;return utf8(uiText(std::string("download.status.")+key,wide(state).c_str(),locale));
}
}
