#pragma once
#include "Core.hpp"
namespace udm {
inline bool fileInfoBuiltinCategory(std::string_view name){for(const auto key:{"Archives","Documents","Music","Programs","Video","Images","Other"})if(name==key)return true;return false;}
// Only built-in overrides require additional metadata. Other keys remain literal.
inline std::set<std::string> fileInfoCustomCategoryOverrides(const Json& settings){std::set<std::string> result;const auto custom=settings.find("CustomCategories");if(custom!=settings.end()&&custom->is_array())for(const auto& value:*custom)if(value.is_string()){const auto& key=value.get_ref<const std::string&>();if(fileInfoBuiltinCategory(key))result.insert(key);}return result;}
}
