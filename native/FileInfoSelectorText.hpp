#pragma once
#include "FileInfoInitialView.hpp"
#include "MainShellText.hpp"
namespace udm {
inline std::vector<std::string> fileInfoCategoryLabels(const std::vector<std::string>& keys,const std::set<std::string>& overrides,UiLocale locale=activeUiLocale()){
 NavigationTreeSnapshot view;for(const auto& key:keys)if(!fileInfoBuiltinCategory(key)||overrides.count(key))view.customCategories.insert(key);
 std::vector<std::string> labels;labels.reserve(keys.size());for(const auto& key:keys)labels.push_back(localizedNavigationCategory(view,key,locale));return labels;
}
inline QueueLabels fileInfoQueueLabels(const FileInfoInitialView& source,UiLocale locale=activeUiLocale()){
 if(locale==UiLocale::English)return source.queueLabels;NavigationTreeSnapshot view;view.queueNames=source.queues;view.queueLabels=source.queueLabels;view.queueRoles=source.queueRoles;return localizedNavigationQueues(view,locale);
}
}
