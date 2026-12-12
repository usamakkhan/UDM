#pragma once
#include <afxwin.h>
#include "Localization.hpp"
#include <set>
#include <stdexcept>
namespace udm {
inline std::wstring withoutUiMnemonic(std::wstring_view text){
 std::wstring result;for(size_t i=0;i<text.size();++i){if(text[i]!=L'&')result+=text[i];else if(i+1<text.size()&&text[i+1]==L'&'){result+=L'&';++i;}}return result;
}
inline std::wstring uniqueUiMnemonic(std::wstring_view text,std::set<wchar_t>& used){
 auto plain=withoutUiMnemonic(text);size_t choice=std::wstring::npos;
 for(size_t i=0;i<plain.size()&&plain[i]!=L'\t';++i){WORD type=0;if(!GetStringTypeW(CT_CTYPE1,&plain[i],1,&type)||(type&(C1_ALPHA|C1_DIGIT))==0)continue;auto key=plain[i];CharUpperBuffW(&key,1);if(used.insert(key).second){choice=i;break;}}
 std::wstring result;for(size_t i=0;i<plain.size();++i){if(i==choice)result+=L'&';result+=plain[i];if(plain[i]==L'&')result+=L'&';}return result;
}
// Called only on the freshly constructed static main-menu recipe. Runtime
// queue names/context menus never enter this translation boundary.
inline void localizeStaticMenu(HMENU menu,UiLocale locale){
 if(locale==UiLocale::English)return;std::set<wchar_t> used;
 for(int i=0;i<GetMenuItemCount(menu);++i){wchar_t text[1024]{};MENUITEMINFOW item{sizeof(item)};item.fMask=MIIM_FTYPE|MIIM_SUBMENU;if(!GetMenuItemInfoW(menu,i,TRUE,&item))throw std::runtime_error("Cannot read the application menu.");
  if((item.fType&MFT_SEPARATOR)==0){if(GetMenuStringW(menu,i,text,1024,MF_BYPOSITION)<=0)throw std::runtime_error("Cannot read the application menu label.");auto translated=staticMenuText(text,locale);auto label=uniqueUiMnemonic(translated?translated:text,used);MENUITEMINFOW update{sizeof(update)};update.fMask=MIIM_STRING;update.dwTypeData=label.data();if(!SetMenuItemInfoW(menu,i,TRUE,&update))throw std::runtime_error("Cannot translate the application menu.");}
  if(item.hSubMenu)localizeStaticMenu(item.hSubMenu,locale);
 }
}
}
