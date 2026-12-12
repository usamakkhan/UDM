#pragma once
#include "ToolbarModel.hpp"
#include <future>
namespace udm {
struct ToolbarCatalogEntry {fs::path path;std::string label;};
struct ToolbarCatalogResult {std::vector<ToolbarCatalogEntry> entries;bool cancelled=false;std::string error;};
// Read-only filesystem work. No manager, window, menu, or mutable UI state is borrowed.
class ToolbarCatalogTask {
 std::future<ToolbarCatalogResult> future;std::thread worker;std::atomic_bool cancelled=false;
public:
 ToolbarCatalogTask()=default;ToolbarCatalogTask(const ToolbarCatalogTask&)=delete;ToolbarCatalogTask& operator=(const ToolbarCatalogTask&)=delete;~ToolbarCatalogTask(){finish();}
 bool valid()const noexcept{return future.valid();}bool ready()const{return valid()&&future.wait_for(std::chrono::seconds(0))==std::future_status::ready;}
 void cancelRead()noexcept{cancelled=true;}
 void start(std::vector<fs::path> folders,fs::path saved,std::string savedName,std::function<void()> notify={},std::function<void(const char*)> observe={}){
  if(valid()||worker.joinable())throw std::runtime_error("Toolbar discovery is already pending.");cancelled=false;
  try{std::promise<ToolbarCatalogResult> promise;future=promise.get_future();worker=std::thread([this,folders=std::move(folders),saved=std::move(saved),savedName=std::move(savedName),notify=std::move(notify),observe=std::move(observe),promise=std::move(promise)]()mutable{
   ToolbarCatalogResult result;try{
    if(observe)observe("before-discovery");std::vector<fs::path> paths;std::set<std::wstring> seen;
    for(const auto& folder:folders){if(cancelled)break;std::error_code error;for(auto it=fs::directory_iterator(folder,error);!cancelled&&!error&&it!=fs::directory_iterator()&&paths.size()<64;it.increment(error)){auto path=it->path();if(it->is_regular_file(error)&&lower(utf8(path.extension().wstring()))==".tbi"&&seen.insert(wide(lower(utf8(path.lexically_normal().wstring())))).second)paths.push_back(std::move(path));}}
    std::sort(paths.begin(),paths.end());if(!saved.empty()&&std::find(paths.begin(),paths.end(),saved)==paths.end()&&paths.size()<64)paths.push_back(saved);
    for(const auto& path:paths){if(cancelled)break;if(observe)observe("before-descriptor");if(cancelled)break;auto label=utf8(path.stem().wstring());try{label=toolbarInformation(path).at("name");}catch(const std::exception&){if(path==saved&&!savedName.empty())label=savedName;}result.entries.push_back({path,std::move(label)});}
   }catch(const std::exception& error){result.error=error.what();}catch(...){result.error="Toolbar skins could not be read.";}
   result.cancelled=cancelled.load();if(result.cancelled)result.entries.clear();promise.set_value(std::move(result));if(notify)try{notify();}catch(...){}
  });}catch(...){future={};throw;}
 }
 ToolbarCatalogResult take(){if(!ready())throw std::runtime_error("Toolbar discovery is not ready.");auto result=future.get();if(worker.joinable())worker.join();return result;}
 void finish()noexcept{cancelRead();if(worker.joinable())worker.join();if(future.valid())try{future.get();}catch(...){}future={};}
};
}
