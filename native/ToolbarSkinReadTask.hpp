#pragma once
#include "ToolbarModel.hpp"
#include <future>
namespace udm {
struct ToolbarSkinReadResult {std::string path,error;std::shared_ptr<const ToolbarSkin> skin;bool cancelled=false;};
// Read-only, owned path and decoded pixels. No Manager or Windows control is
// borrowed. Cancel suppresses adoption; it does not interrupt a filesystem call.
class ToolbarSkinReadTask {
 std::future<ToolbarSkinReadResult> future;std::thread worker;std::atomic_bool cancelled=false;
public:
 ToolbarSkinReadTask()=default;ToolbarSkinReadTask(const ToolbarSkinReadTask&)=delete;ToolbarSkinReadTask& operator=(const ToolbarSkinReadTask&)=delete;~ToolbarSkinReadTask(){finish();}
 bool valid()const noexcept{return future.valid();}bool ready()const{return valid()&&future.wait_for(std::chrono::seconds(0))==std::future_status::ready;}
 void cancelRead()noexcept{cancelled=true;}
 void start(std::string path,std::function<void()> notify={},std::function<void(const char*)> observe={}){
  if(valid()||worker.joinable())throw std::runtime_error("A toolbar skin read is already pending.");validateToolbarSettings(Json{{"ToolbarSkin",path}});if(path.empty())throw std::invalid_argument("Missing toolbar skin path.");
  cancelled=false;std::promise<ToolbarSkinReadResult> promise;future=promise.get_future();
  try{worker=std::thread([this,path=std::move(path),notify=std::move(notify),observe=std::move(observe),promise=std::move(promise)]()mutable{
   ToolbarSkinReadResult result;result.path=std::move(path);
   try{if(!cancelled){if(observe)observe("before-read");if(!cancelled)result.skin=std::make_shared<const ToolbarSkin>(loadToolbarSkin(fs::path(wide(result.path))));}}
   catch(const std::exception& error){result.error=error.what();}catch(...){result.error="Toolbar images could not be read.";}
   result.cancelled=cancelled.load();if(result.cancelled){result.skin.reset();result.error.clear();}
   promise.set_value(std::move(result));if(notify)try{notify();}catch(...){/* Owned result remains available. */}
  });}catch(...){future={};throw;}
 }
 ToolbarSkinReadResult take(){if(!ready())throw std::runtime_error("Toolbar images are not ready.");if(worker.joinable())worker.join();auto result=future.get();if(cancelled.load()){result.cancelled=true;result.skin.reset();result.error.clear();}return result;}
 void finish()noexcept{cancelRead();if(worker.joinable())worker.join();if(future.valid())try{future.get();}catch(...){}future={};}
};
#ifdef UDM_TOOLBAR_COMPONENT_TEST
inline std::function<void(const char*)> toolbarSkinReadTestObserver;
#endif
}
