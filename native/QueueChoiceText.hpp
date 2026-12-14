#pragma once
#include "QueueChoiceTask.hpp"
#include "MainShellText.hpp"
namespace udm {
inline const wchar_t* queueChoiceText(std::string_view key,UiLocale locale=activeUiLocale()){
 const auto id=std::string("queue-choice.")+std::string(key);return uiText(id,L"",locale);
}
inline QueueLabels queueChoiceLabels(const QueueChoiceView& source,UiLocale locale=activeUiLocale()){
 NavigationTreeSnapshot view;view.queueNames=source.names;view.queueLabels=source.labels;view.queueRoles=source.roles;return localizedNavigationQueues(view,locale);
}
}
