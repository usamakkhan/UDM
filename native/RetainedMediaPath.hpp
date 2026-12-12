#pragma once
#include "Core.hpp"
namespace udm {
inline fs::path retainedMediaOutputPath(const Json& data,bool inspectLiveDirectories=true){
 const auto receipt=data.find("RetainedMediaOutput");
 if(receipt==data.end()||num(*receipt,"Version")!=1)return {};
 const auto id=str(data,"Id");
 if(id.empty()||id.find_first_not_of("0123456789abcdefABCDEF-")!=std::string::npos)return {};
 auto path=fs::path(wide(str(*receipt,"Path")));
 const auto container=str(*receipt,"Container");
 if(!container.empty()&&container!="mp4"&&container!="m4a"&&container!="ts")return {};
 const auto kind=str(*receipt,"Kind");
 if(kind=="LiveDash"){
  const auto mediaFolder=fs::path(wide(str(data,"MediaFolder")));
  const auto folder=(mediaFolder/L"live-dash").lexically_normal();
  static const std::wregex filename(LR"(assembled-[0-9a-f]{32}\.(mp4|m4a))");
  if(!yes(data,"LiveRecording")||!yes(data,"LiveCaptureSealed")||!mediaFolder.is_absolute()||
     (container!="mp4"&&container!="m4a")||path.parent_path()!=folder||
     path.extension()!=L"."+wide(container)||!std::regex_match(path.filename().wstring(),filename))return {};
  for(auto parent=folder;inspectLiveDirectories&&!parent.empty();parent=parent.parent_path()){
   const auto flags=GetFileAttributesW(parent.c_str());
   if(flags==INVALID_FILE_ATTRIBUTES||!(flags&FILE_ATTRIBUTE_DIRECTORY)||(flags&FILE_ATTRIBUTE_REPARSE_POINT))return {};
   if(parent==parent.root_path())break;
  }
  return path;
 }
 if(!kind.empty()&&(kind!="LiveHls"||container.empty()||!yes(data,"LiveRecording")))return {};
 const auto suffix=container.empty()?(str(data,"MediaOutput")=="audio"?L".muxing.m4a":L".muxing.mp4"):
                   (kind=="LiveHls"?L".live.":L".adaptive.")+wide(container);
 const auto filename=L".udm-"+wide(id)+suffix;
 if(!path.is_absolute()||path.filename()!=filename)return {};
 return path;
}
}
