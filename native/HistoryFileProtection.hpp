#pragma once
#include "HistoryRemovalReceipt.hpp"
#include "RetainedMediaPath.hpp"
#include "WindowsPath.hpp"
#include "PublicationCatalogProof.hpp"
namespace udm {
// Canonical legacy cleanup callers retain the model lock through the subsequent
// handle deletion. Uninspectable ownership always preserves the candidate.
inline bool historyProtectsPath(Manager& manager,const fs::path& candidate,bool savedOnly=false,bool storageFolder=false)noexcept{try{
 Lock lock(manager.mutex);const auto history=manager.state.find("HistoryRemovals");if(history!=manager.state.end()&&!history->is_object())return true;
 const auto same=[&](const fs::path& a,const fs::path& b){if(windowsPath::equal(windowsPath::key(a),windowsPath::key(b)))return true;std::error_code error;const bool equivalent=fs::equivalent(a,b,error);if(error&&error!=std::errc::no_such_file_or_directory)throw std::runtime_error("Uninspectable history path identity.");return equivalent;};
 const auto folderOwns=[&](const fs::path& folder,const fs::path& leaf){if(!folder.is_absolute())throw std::runtime_error("Invalid history folder reference.");if(windowsPath::descendant(windowsPath::key(leaf),windowsPath::key(folder)))return true;unsigned depth=0;for(auto parent=leaf.parent_path();!parent.empty();parent=parent.parent_path()){if(same(parent,folder))return true;if(parent==parent.root_path())break;if(++depth>256)throw std::runtime_error("Uninspectable history ancestry.");}return false;};
 const auto protects=[&](const Json& row,bool onlySaved){std::vector<std::pair<const Json*,unsigned>> pending{{&row,0}};
  while(!pending.empty()){auto [value,depth]=pending.back();pending.pop_back();if(!value->is_object()||depth>64)return true;const auto folder=fs::path(wide(str(*value,"Folder")));const auto name=str(*value,"FileName");if(!folder.is_absolute()||name.empty()||safeName(name)!=name)return true;const auto target=folder/wide(name);if(same(candidate,target)||(storageFolder&&folderOwns(candidate,target)))return true;auto previous=str(*value,"PreviousPath");if(!previous.empty()){auto path=fs::path(wide(previous));if(same(candidate,path)||(storageFolder&&folderOwns(candidate,path)))return true;}
   if(!onlySaved){if(value->contains("RetainedMediaOutput")){auto retained=retainedMediaOutputPath(*value,false);if(retained.empty()||same(candidate,retained))return true;}for(const auto* field:{"PartsFolder","MediaFolder"}){auto path=str(*value,field);auto root=std::string(field)=="PartsFolder"?L"parts":L"media";auto directory=path.empty()?manager.root/root/wide(str(*value,"Id")):fs::path(wide(path));if(folderOwns(directory,candidate))return true;}}
   for(const auto* field:{"Video","Audio"})if(value->contains(field)&&!value->at(field).is_null())pending.push_back({&value->at(field),depth+1});
  }return false;
 };
 for(const auto& plan:PublicationCatalogProof::historyRemovalPlans(manager))if(protects(plan->source(),savedOnly))return true;
 if(history!=manager.state.end())for(auto i=history->begin();i!=history->end();++i){if(!nativeHistoryRemovalReceipt(i.value(),i.key()))return true;const auto row=Json::parse(reveal(str(i.value(),"RetiredJob")));if(str(row,"Id")!=i.key())return true;if(protects(row,savedOnly||nativeHistoryRemovalAcknowledged(i.value(),i.key())))return true;}
 return false;
}catch(...){return true;}}
}
