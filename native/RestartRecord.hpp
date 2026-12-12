#pragma once
#include "CatalogFormat.hpp"
#include <limits>
namespace udm {
// Decoding is not acceptance: callers still prove ancestry, disposition, current
// inputs and exact file ownership before touching any inventory or receipt.
inline Json parseRestartRecord(const std::string& text){
 auto value=parseCatalogDocument(text);
 const auto fields=[](const Json& row,std::initializer_list<const char*> names){if(!row.is_object()||row.size()!=names.size())return false;for(auto key:names)if(!row.contains(key))return false;return true;};
 const auto identity=[](const Json& row,const char* key){auto it=row.find(key);if(it==row.end()||!it->is_string())return false;const auto& text=it->get_ref<const std::string&>();return text.size()==32&&std::all_of(text.begin(),text.end(),[](char c){return(c>='0'&&c<='9')||(c>='a'&&c<='f')||(c>='A'&&c<='F');});};
 const auto nonnegative=[](const Json& number){return number.is_number_integer()&&(number.is_number_unsigned()||number.get<i64>()>=0);};
 if(!fields(value,{"Schema","Id","Attempt","Parts","Files","Before","Committed"})||!value.at("Schema").is_number_integer()||num(value,"Schema")!=1||!identity(value,"Id")||!identity(value,"Attempt")||!value.at("Parts").is_string()||!value.at("Before").is_object()||!value.at("Files").is_array()||!value.at("Committed").is_boolean())throw std::runtime_error("Invalid or unsupported restart record. Its inventory was preserved.");
 const auto parts=str(value,"Parts");if(parts.empty()||parts.size()>32700||parts.find(char(0))!=std::string::npos||!fs::path(wide(parts)).is_absolute()||!identity(value.at("Before"),"Id")||str(value.at("Before"),"Id")!=str(value,"Id"))throw std::runtime_error("Invalid restart ownership fields. Its inventory was preserved.");
 std::set<std::string> names;
 for(const auto& file:value.at("Files")){
  const bool layout=file.contains("Identity")?fields(file,{"Name","Size","Stamp","Identity"}):fields(file,{"Name","Size","Stamp"});
  if(!layout||!file.at("Name").is_string()||!partialFileName(str(file,"Name"))||!names.insert(lower(str(file,"Name"))).second||!nonnegative(file.at("Size"))||(file.at("Size").is_number_unsigned()&&file.at("Size").get<unsigned long long>()>static_cast<unsigned long long>(std::numeric_limits<i64>::max()))||!file.at("Stamp").is_number_integer())throw std::runtime_error("Invalid or ambiguous restart inventory. All its files were preserved.");
  if(file.contains("Identity")&&!file.at("Identity").is_null()){
   const auto& id=file.at("Identity");if(!fields(id,{"Volume","Id","Size","Created","Written"})||!nonnegative(id.at("Volume"))||!nonnegative(id.at("Size"))||!id.at("Created").is_number_integer()||!id.at("Written").is_number_integer()||!id.at("Id").is_array()||id.at("Id").size()!=16)throw std::runtime_error("Unsupported restart file identity. Its inventory was preserved.");
   bool nonzero=false;for(const auto& byte:id.at("Id")){if(!nonnegative(byte)||(byte.is_number_unsigned()?byte.get<unsigned long long>():static_cast<unsigned long long>(byte.get<i64>()))>255)throw std::runtime_error("Invalid restart file ID. Its inventory was preserved.");nonzero|=byte!=0;}if(!nonzero)throw std::runtime_error("Missing restart file ID. Its inventory was preserved.");
  }
 }
 return value;
}
}
