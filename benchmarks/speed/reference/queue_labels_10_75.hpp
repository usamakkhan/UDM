#pragma once
#include "NavigationTreeSnapshot.hpp"
#include "Localization.hpp"
namespace udm {
inline bool sameUiLabel(const std::string& a,const std::string& b){auto left=wide(a),right=wide(b);return CompareStringOrdinal(left.c_str(),(int)left.size(),right.c_str(),(int)right.size(),TRUE)==CSTR_EQUAL;}
inline QueueLabels localizedNavigationQueues(const NavigationTreeSnapshot& snapshot,UiLocale locale=activeUiLocale()){
 if(locale==UiLocale::English)return snapshot.queueLabels;QueueLabels result;std::set<std::string> roles;std::vector<std::string> used;
 // Reserve role labels first, even if a colliding custom queue precedes them.
 for(const auto& name:snapshot.queueNames){const auto found=snapshot.queueRoles.find(name);if(found==snapshot.queueRoles.end())continue;const auto& role=found->second;if((role!="Download"&&role!="Synchronization")||!roles.insert(role).second)continue;auto label=utf8(role=="Download"?uiText("queue.download",L"Main download queue",locale):uiText("queue.synchronization",L"Synchronization queue",locale));result[name]=label;used.push_back(std::move(label));}
 for(const auto& name:snapshot.queueNames){if(result.count(name))continue;auto label=name;while(std::any_of(used.begin(),used.end(),[&](const auto& previous){return sameUiLabel(previous,label);}))label+=utf8(uiText("queue.custom-suffix",L" (custom)",locale));result[name]=label;used.push_back(std::move(label));}return result;
}
inline std::string localizedNavigationCategory(const NavigationTreeSnapshot& snapshot,const std::string& name,UiLocale locale=activeUiLocale()){
 const auto fallback=name=="Archives"?"Compressed":name;
 if(snapshot.customCategories.count(name))return name;
 auto label=utf8(uiText("category."+name,wide(fallback).c_str(),locale));if(locale==UiLocale::Spanish)while(std::any_of(snapshot.customCategories.begin(),snapshot.customCategories.end(),[&](const auto& custom){return sameUiLabel(label,custom);}))label+=utf8(uiText("category.builtin-suffix",L" (built-in)",locale));return label;
}
}
