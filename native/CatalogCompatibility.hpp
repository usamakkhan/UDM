#pragma once
#include "Core.hpp"
#include "CatalogFormat.hpp"
#include <string_view>
namespace udm {
// Optional announced compatibility, not root migration or a filesystem IO fence.
// No producer is enabled here. Legacy roots have no record and remain unchanged.
class CatalogCompatibility {
 Handle file;FILE_ID_INFO identity{};LONGLONG length=0;
 CatalogCompatibility(Handle value,FILE_ID_INFO id,LONGLONG bytes):file(std::move(value)),identity(id),length(bytes){}
public:
 struct Incompatible:std::runtime_error{using std::runtime_error::runtime_error;};
 bool sameRecord(const CatalogCompatibility& other)const{return length==other.length&&identity.VolumeSerialNumber==other.identity.VolumeSerialNumber&&memcmp(identity.FileId.Identifier,other.identity.FileId.Identifier,sizeof(identity.FileId.Identifier))==0;}
 static std::unique_ptr<CatalogCompatibility> pin(const fs::path& root,int schema){
  const auto path=root/L".udm-catalog-compatibility.json";Handle held(CreateFileW(path.c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr));
  if(!held){const auto error=GetLastError();if(error==ERROR_FILE_NOT_FOUND||error==ERROR_PATH_NOT_FOUND){if(schema>=4)throw Incompatible("Origin-bound roots require their compatibility record. Data preserved.");return {};}throw std::runtime_error("Cannot inspect data-folder compatibility. Its catalog was preserved.");}
  FILE_BASIC_INFO basic{};FILE_STANDARD_INFO standard{};FILE_ID_INFO id{};
  if(GetFileType(held.h)!=FILE_TYPE_DISK||!GetFileInformationByHandleEx(held.h,FileBasicInfo,&basic,sizeof(basic))||!GetFileInformationByHandleEx(held.h,FileStandardInfo,&standard,sizeof(standard))||!GetFileInformationByHandleEx(held.h,FileIdInfo,&id,sizeof(id)))throw std::runtime_error("Cannot inspect the compatibility record. Its catalog was preserved.");
  if(standard.Directory||standard.DeletePending||(basic.FileAttributes&FILE_ATTRIBUTE_REPARSE_POINT)||standard.EndOfFile.QuadPart<0||standard.EndOfFile.QuadPart>4096||std::none_of(std::begin(id.FileId.Identifier),std::end(id.FileId.Identifier),[](BYTE b){return b!=0;}))throw Incompatible("Unsupported data-folder compatibility record. Reopen with a compatible UDM version.");
  std::string text(static_cast<size_t>(standard.EndOfFile.QuadPart),'\0');for(size_t offset=0;offset<text.size();){DWORD got=0;if(!ReadFile(held.h,text.data()+offset,static_cast<DWORD>(text.size()-offset),&got,nullptr)||!got)throw std::runtime_error("Cannot read the compatibility record. Its catalog was preserved.");offset+=got;}if(text.rfind("\xEF\xBB\xBF",0)==0)text.erase(0,3);Json record;
  try{std::set<std::string> keys;record=Json::parse(text,[&](int,Json::parse_event_t event,Json& value){if(event==Json::parse_event_t::key&&!keys.insert(value.get<std::string>()).second)throw Incompatible("Ambiguous data-folder compatibility record. Reopen with a compatible UDM version.");return true;});}catch(const Json::exception&){throw Incompatible("Invalid data-folder compatibility record. Reopen with a compatible UDM version.");}
  if(!record.is_object()||!record.contains("Schema")||!record.at("Schema").is_number_integer()||num(record,"Schema")!=1||!record.contains("MinimumCatalogSchema")||!record.at("MinimumCatalogSchema").is_number_integer())throw Incompatible("Unsupported data-folder compatibility record. Reopen with a compatible UDM version.");
  for(auto i=record.begin();i!=record.end();++i)if(i.key()!="Schema"&&i.key()!="MinimumCatalogSchema"&&i.key()!="RequiredFeatures")throw Incompatible("Unknown data-folder compatibility requirements. Reopen with a compatible UDM version.");
  const auto minimum=num(record,"MinimumCatalogSchema");if(minimum<1||minimum>static_cast<int>(CatalogFormat::GroupedSourceRetirement)||minimum>schema)throw Incompatible("This data folder requires a newer catalog format. Close UDM and reopen with a compatible version.");
  const auto features=record.value("RequiredFeatures",Json::array());Json supported=Json::array();if(schema>=4&&schema<=9){supported.push_back("origin-bound-root-v1");if(schema>=5)supported.push_back("immutable-restart-acceptance-v1");if(schema>=6)supported.push_back("restart-inventory-resolution-v1");if(schema>=7)supported.push_back("restart-source-retirement-v1");if(schema>=8)supported.push_back("restart-grouped-inventory-resolution-v1");if(schema==9)supported.push_back("restart-grouped-source-retirement-v1");}
  if(!features.is_array()||(schema>=4?(schema>9||minimum!=schema||features!=supported):!features.empty()))throw Incompatible("This data folder requires unsupported UDM features. Close UDM and reopen with a compatible version.");
  return std::unique_ptr<CatalogCompatibility>(new CatalogCompatibility(std::move(held),id,standard.EndOfFile.QuadPart));
 }
};
}
