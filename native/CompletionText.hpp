#pragma once
#include "ProgressValueText.hpp"
namespace udm {
inline std::string completionUiText(std::string_view id,const char* english,UiLocale locale=activeUiLocale()){
 return locale==UiLocale::English?english:utf8(uiText(id,wide(english).c_str(),locale));
}
// Preserve the reference's integer hundredths and exact byte count. Only the
// owned unit/captions are translated; filenames and captured text never enter.
inline std::string completionOutputSizeText(i64 size,UiLocale locale=activeUiLocale()){
 if(size<0)return {};const auto exact=std::to_string(size)+" "+completionUiText("completion.bytes","Bytes",locale);if(size<1024)return exact;
 static constexpr const char* units[]={"KB","MB","GB","TB"};i64 divisor=1024;size_t unit=0;while(unit+1<std::size(units)&&size/divisor>=1024){divisor*=1024;++unit;}
 const auto hundredths=(size%divisor)*100/divisor;return std::to_string(size/divisor)+"."+(hundredths<10?"0":"")+std::to_string(hundredths)+"  "+units[unit]+" ("+exact+")";
}
inline std::string completionSummaryText(i64 size,i64 trackBytes,UiLocale locale=activeUiLocale()){
 auto result=completionUiText("completion.title","Download complete",locale);if(size>=0){result+="\r\n"+completionUiText("completion.downloaded","Downloaded ",locale)+completionOutputSizeText(trackBytes?trackBytes:size,locale);if(trackBytes&&trackBytes!=size)result+="\r\n"+completionUiText("completion.saved-size","Saved file: ",locale)+completionOutputSizeText(size,locale);}return result;
}
inline const wchar_t* completionAddressCaption(bool unavailable,UiLocale locale=activeUiLocale())noexcept{
 return unavailable?uiText("completion.address-unavailable",L"Address (unavailable)",locale):uiText("completion.address",L"Address",locale);
}
inline std::string completionScannerText(const Json& inputs,UiLocale locale=activeUiLocale()){
 // External diagnostic strings are appended literally and may be long.
 return completionUiText("completion.scanner","Virus check: ",locale)+progressScannerText(inputs,locale);
}
}
