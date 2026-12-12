#pragma once
#include "CategoryEditor.hpp"
#include <future>
namespace udm {
struct CategoryPropertiesDraft {std::string original,name,extensions,hosts,folder;bool remember=false;};
struct CategoryPropertiesResult {Json settings=Json::object();std::vector<std::string> categories;std::string name,error;bool saved=false,cancelled=false;};
inline Json categoryPropertiesPreferences(const Json& settings){Json result=Json::object();for(const auto* key:{"CategoryPaths","CategoryRules","CategoryRememberLast","CustomCategories","HiddenBuiltinCategories","IdmCategoryDefaults","CategoryFolders","DownloadFolder","CategoryTypeOverrides"})if(auto found=settings.find(key);found!=settings.end())result[key]=*found;return result;}
// One owned read or accepted save; no window pointers cross the worker boundary.
class CategoryPropertiesTask {
 std::future<CategoryPropertiesResult> future;std::thread worker;Manager* guard=nullptr;std::atomic_bool cancelled=false;std::mutex mutex;Manager* owner=nullptr;
public:
 CategoryPropertiesTask()=default;CategoryPropertiesTask(const CategoryPropertiesTask&)=delete;CategoryPropertiesTask& operator=(const CategoryPropertiesTask&)=delete;
 ~CategoryPropertiesTask(){finish();}
 bool valid()const noexcept{return future.valid();}
 bool ready()const{return valid()&&future.wait_for(std::chrono::seconds(0))==std::future_status::ready;}
 bool saving()const noexcept{return guard!=nullptr;}
 void start(Manager& manager,std::optional<CategoryPropertiesDraft> draft={},std::function<void()> notify={},std::function<void(const char*)> observe={}){
  if(valid()||worker.joinable())throw std::runtime_error("Category work is already pending.");
  if(draft){bool expected=false;if(!manager.fileInfoDecisionPending.compare_exchange_strong(expected,true))throw std::runtime_error("Another change is being saved. Try again shortly.");guard=&manager;}
  cancelled=false;{std::lock_guard lock(mutex);owner=&manager;}
  try{std::promise<CategoryPropertiesResult> result;future=result.get_future();worker=std::thread([this,&manager,draft=std::move(draft),notify=std::move(notify),observe=std::move(observe),result=std::move(result)]()mutable{
   CategoryPropertiesResult value;
   try{
    for(;;){
     if(!draft&&cancelled){value.cancelled=true;break;}
     std::unique_lock lock(manager.mutex,std::try_to_lock);
     const auto stopped=[&]{return !draft&&cancelled.load();};
     if(!lock.owns_lock()){
      if(observe)observe(draft?"waiting-save":"waiting-read");
      if(draft)manager.mutex.lock();else if(!manager.mutex.lockUnless(stopped)){value.cancelled=true;break;}
      lock=std::unique_lock<ModelMutex>(manager.mutex,std::adopt_lock);
     }
     if(draft||!manager.fileInfoDecisionPending){
      if(!draft&&cancelled){value.cancelled=true;break;}
      if(draft){saveCategoryProperties(manager,draft->original,draft->name,draft->extensions,draft->hosts,draft->folder,draft->remember);value.saved=true;value.name=draft->name;}
      value.settings=categoryPropertiesPreferences(manager.state["Settings"]);value.categories=manager.categories();break;
     }
     lock.unlock();if(observe)observe("waiting-read");const auto ticket=manager.fileInfoDecisionPending.waitTicket();
     if(manager.fileInfoDecisionPending&&!manager.fileInfoDecisionPending.waitForChange(ticket,stopped)){value.cancelled=true;break;}
    }
   }catch(const std::exception& error){value.error=error.what();}catch(...){value.error="The category settings could not be processed.";}
   result.set_value(std::move(value));if(notify)try{notify();}catch(...){}
  });}catch(...){future={};{std::lock_guard lock(mutex);owner=nullptr;}if(guard){guard->fileInfoDecisionPending=false;guard=nullptr;}throw;}
 }
 void cancelRead()noexcept{cancelled=true;std::lock_guard lock(mutex);if(owner){owner->mutex.wakeWaiters();owner->fileInfoDecisionPending.wakeWaiters();}}
 CategoryPropertiesResult take(){if(!ready())throw std::runtime_error("Category settings are still pending.");auto result=future.get();if(worker.joinable())worker.join();{std::lock_guard lock(mutex);owner=nullptr;}if(guard){guard->fileInfoDecisionPending=false;guard=nullptr;}return result;}
 void finish()noexcept{cancelRead();if(worker.joinable())worker.join();future={};{std::lock_guard lock(mutex);owner=nullptr;}if(guard){guard->fileInfoDecisionPending=false;guard=nullptr;}}
};
}
