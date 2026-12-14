#pragma once
#include "ProgressValueText.hpp"
namespace udm {
inline std::string quotaWarningText(const Json& quota,UiLocale locale=activeUiLocale()){
 return progressStatusFormat("quota.warning.message",L"The download limit of {limit} every {hours} hour(s) has been reached.\r\n\r\n{wait}\r\nYou can change the limit in Options > Connection.",{{L"limit",wide(bytes(num(quota,"LimitBytes")))},{L"hours",std::to_wstring(num(quota,"Hours"))},{L"wait",wide(progressQuotaText(quota,locale))}},locale);
}
}
