#pragma once
#include "Localization.hpp"
#include <array>
#include <initializer_list>
#include <stdexcept>
namespace udm {
struct UiTextArgument {std::wstring name,value;};
// Templates are owned resources. Values are appended once, never parsed as
// markup or additional placeholders. Reject resource/argument contract drift.
inline std::wstring uiFormatText(std::string_view id,const wchar_t* fallback,std::initializer_list<UiTextArgument> arguments,UiLocale locale=activeUiLocale()){
 constexpr size_t maximum=65536;const auto pattern=uiText(id,fallback,locale);if(!pattern)throw std::invalid_argument("Missing UI text template.");if(arguments.size()>32)throw std::invalid_argument("Too many UI text arguments.");
 auto identifier=[](std::wstring_view name){if(name.empty()||name.size()>64)return false;for(size_t i=0;i<name.size();++i){auto c=name[i];if(!((c>=L'a'&&c<=L'z')||(c>=L'A'&&c<=L'Z')||c==L'_'||(i>0&&c>=L'0'&&c<=L'9')))return false;}return true;};
 size_t index=0;for(const auto& argument:arguments){if(!identifier(argument.name))throw std::invalid_argument("Invalid UI argument name.");size_t other=0;for(const auto& prior:arguments){if(other++==index)break;if(prior.name==argument.name)throw std::invalid_argument("Duplicate UI text argument.");}++index;}
 const std::wstring_view format(pattern);if(format.size()>maximum)throw std::length_error("UI template is too long.");std::wstring result;std::array<bool,32> used{};
 auto append=[&](std::wstring_view value){if(value.size()>maximum-result.size())throw std::length_error("UI text is too long.");result.append(value);};
 for(size_t i=0;i<format.size();){
  if(format[i]==L'{'&&i+1<format.size()&&format[i+1]==L'{'){append(L"{");i+=2;continue;}
  if(format[i]==L'}'&&i+1<format.size()&&format[i+1]==L'}'){append(L"}");i+=2;continue;}
  if(format[i]==L'}')throw std::invalid_argument("Unmatched UI template brace.");
  if(format[i]!=L'{'){append(format.substr(i++,1));continue;}
  const auto end=format.find(L'}',i+1);if(end==std::wstring_view::npos)throw std::invalid_argument("Unmatched UI template brace.");const auto name=format.substr(i+1,end-i-1);if(!identifier(name))throw std::invalid_argument("Invalid UI placeholder.");bool found=false;index=0;
  for(const auto& argument:arguments){if(argument.name==name){append(argument.value);used[index]=true;found=true;break;}++index;}
  if(!found)throw std::invalid_argument("Missing UI text argument.");i=end+1;
 }
 for(size_t i=0;i<arguments.size();++i)if(!used[i])throw std::invalid_argument("Unused UI text argument.");return result;
}
}
