#pragma once
#include "NavigationTreeSnapshot.hpp"
#include "Localization.hpp"
#include <limits>
namespace udm {
inline bool sameUiLabel(const std::string& a,const std::string& b){auto left=wide(a),right=wide(b);return CompareStringOrdinal(left.c_str(),(int)left.size(),right.c_str(),(int)right.size(),TRUE)==CSTR_EQUAL;}
struct OrdinalUiLabelLess {
 bool operator()(const std::wstring& left,const std::wstring& right)const{
  if(left.size()>static_cast<size_t>((std::numeric_limits<int>::max)())||right.size()>static_cast<size_t>((std::numeric_limits<int>::max)()))throw std::runtime_error("Queue label is too long.");
  const auto order=CompareStringOrdinal(left.data(),static_cast<int>(left.size()),right.data(),static_cast<int>(right.size()),TRUE);if(!order)throw std::runtime_error("Cannot compare queue labels.");return order==CSTR_LESS_THAN;
 }
};
inline QueueLabels localizedNavigationQueues(const NavigationTreeSnapshot& snapshot,UiLocale locale=activeUiLocale()){
 if(locale==UiLocale::English)return snapshot.queueLabels;QueueLabels result;std::set<std::string> roles;std::set<std::wstring,OrdinalUiLabelLess> used;
 // Reserve role labels first, even if a colliding custom queue precedes them.
 for(const auto& name:snapshot.queueNames){const auto found=snapshot.queueRoles.find(name);if(found==snapshot.queueRoles.end())continue;const auto& role=found->second;if((role!="Download"&&role!="Synchronization")||!roles.insert(role).second)continue;auto label=utf8(role=="Download"?uiText("queue.download",L"Main download queue",locale):uiText("queue.synchronization",L"Synchronization queue",locale));result[name]=label;used.insert(wide(label));}
 for(const auto& name:snapshot.queueNames){if(result.count(name))continue;auto label=name;while(!used.insert(wide(label)).second)label+=utf8(uiText("queue.custom-suffix",L" (custom)",locale));result[name]=std::move(label);}return result;
}
inline QueueLabels localizedQueueLabels(const Json& queues,UiLocale locale=activeUiLocale()){
 NavigationTreeSnapshot view;view.queueLabels=queueDisplayLabels(queues);for(const auto& queue:queues){auto name=str(queue,"Name");view.queueNames.push_back(name);view.queueRoles[name]=str(queue,"DefaultQueueRole");}return localizedNavigationQueues(view,locale);
}
inline std::string localizedNavigationCategory(const NavigationTreeSnapshot& snapshot,const std::string& name,UiLocale locale=activeUiLocale()){
 const auto fallback=name=="Archives"?"Compressed":name;
 if(snapshot.customCategories.count(name))return name;
 auto label=utf8(uiText("category."+name,wide(fallback).c_str(),locale));if(locale==UiLocale::Spanish)while(std::any_of(snapshot.customCategories.begin(),snapshot.customCategories.end(),[&](const auto& custom){return sameUiLabel(label,custom);}))label+=utf8(uiText("category.builtin-suffix",L" (built-in)",locale));return label;
}
}
