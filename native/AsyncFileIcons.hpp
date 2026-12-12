#pragma once
#include "Core.hpp"
#include <shellapi.h>
#include <objbase.h>
#include <deque>
#include <algorithm>

namespace udm {
enum class FileIconMode {Small, LargeWithType, SmallWithType};
struct FileIconResult {
 std::string extension,typeName;uint64_t generation=0;HICON icon=nullptr;
 FileIconResult(std::string value,uint64_t epoch):extension(std::move(value)),generation(epoch){}
 FileIconResult(const FileIconResult&)=delete;FileIconResult& operator=(const FileIconResult&)=delete;
 FileIconResult(FileIconResult&& other)noexcept:extension(std::move(other.extension)),typeName(std::move(other.typeName)),generation(other.generation),icon(other.icon){other.icon=nullptr;}
 ~FileIconResult(){if(icon)DestroyIcon(icon);}
};
// The worker owns shared state only: no CWnd, HWND, manager or image-list access.
// Shutdown abandons a blocked Shell call without waiting on the window thread.
class AsyncFileIcons {
 struct Interest {std::string extension;uint64_t generation=0;std::function<void()> notify;std::atomic_bool active=true,done=false;};
public:
 // A subscription is a wake-up only. Callbacks must retain no raw window or
 // control lifetime; UiTaskSignal::notifier supplies that weak ownership.
 class Watch {
  friend class AsyncFileIcons;std::shared_ptr<Interest> interest;
  explicit Watch(std::shared_ptr<Interest> value):interest(std::move(value)){}
 public:
  Watch()=default;Watch(const Watch&)=delete;Watch& operator=(const Watch&)=delete;Watch(Watch&&)=default;
  Watch& operator=(Watch&& other)noexcept{if(this!=&other){reset();interest=std::move(other.interest);}return *this;}
  ~Watch(){reset();}
  void reset()noexcept{if(interest)interest->active=false;interest.reset();}
  bool pending()const noexcept{return interest&&interest->active&&!interest->done;}
 };
 using Resolver=std::function<FileIconResult(const std::string&,uint64_t)>;
private:
 struct Request {std::string extension;uint64_t generation;};
 struct State {
  explicit State(FileIconMode requestedMode,Resolver resolve):mode(requestedMode),resolver(std::move(resolve)){}
  const FileIconMode mode;const Resolver resolver;
  std::mutex mutex;Handle wake{CreateEventW(nullptr,FALSE,FALSE,nullptr)};
  bool closing=false,running=false,disabled=false;uint64_t generation=1;
  std::deque<Request> requests;std::set<std::string> pending;std::vector<FileIconResult> completed;std::vector<std::weak_ptr<Interest>> interests;
 };
 std::shared_ptr<State> state;
 static bool supports(FileIconMode mode,const std::string& extension){return extension.empty()?mode!=FileIconMode::Small:extension.front()=='.'&&(mode==FileIconMode::LargeWithType?extension.size()<=1024:extension.size()>=2&&extension.size()<=12);}
 static void retireInterests(State& current){for(auto& weak:current.interests)if(auto item=weak.lock())item->active=false;current.interests.clear();}
 static void notify(const std::shared_ptr<Interest>& interest)noexcept{if(interest->active&&interest->notify)try{interest->notify();}catch(...) {}}
 static void disable(const std::shared_ptr<State>& current){
  std::lock_guard<std::mutex> lock(current->mutex);current->disabled=true;current->requests.clear();current->pending.clear();current->completed.clear();retireInterests(*current);
 }
 static void run(const std::shared_ptr<State>& current)noexcept{
  const auto initialized=CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED|COINIT_DISABLE_OLE1DDE);
  if(FAILED(initialized)){disable(current);return;}
  struct ComScope {~ComScope(){CoUninitialize();}} com;
  try{
   for(;;){
    {std::lock_guard<std::mutex> lock(current->mutex);if(current->closing)return;}
    // Shell extensions may create STA COM objects. Pump their messages while
    // idle and between requests rather than leaving an unpumped apartment.
    MSG message{};while(PeekMessageW(&message,nullptr,0,0,PM_REMOVE)){if(message.message==WM_QUIT){disable(current);return;}TranslateMessage(&message);DispatchMessageW(&message);}
    std::optional<Request> request;
    {std::lock_guard<std::mutex> lock(current->mutex);if(current->closing)return;if(!current->requests.empty()){request=std::move(current->requests.front());current->requests.pop_front();}}
    if(!request){HANDLE wake=current->wake.h;if(MsgWaitForMultipleObjects(1,&wake,FALSE,INFINITE,QS_ALLINPUT)==WAIT_FAILED){disable(current);return;}continue;}
    auto result=[&]()->FileIconResult{
     if(current->resolver)return current->resolver(request->extension,request->generation);
     FileIconResult result(request->extension,request->generation);
    {
     SHFILEINFOW info{};const bool typeName=current->mode!=FileIconMode::Small;
     const UINT flags=SHGFI_USEFILEATTRIBUTES|SHGFI_ICON|(typeName?SHGFI_TYPENAME:0)|(current->mode==FileIconMode::LargeWithType?SHGFI_LARGEICON:SHGFI_SMALLICON);
     const auto success=SHGetFileInfoW(wide("file"+request->extension).c_str(),FILE_ATTRIBUTE_NORMAL,&info,sizeof(info),flags);
     result.icon=info.hIcon;if(!success&&result.icon){DestroyIcon(result.icon);result.icon=nullptr;}if(success&&typeName)result.typeName=utf8(info.szTypeName);
    }
     return result;
    }();
    std::vector<std::shared_ptr<Interest>> ready;
    {std::lock_guard<std::mutex> lock(current->mutex);
     if(current->closing)return;
     if(request->generation==current->generation){
      current->completed.push_back(std::move(result));
      for(auto entry=current->interests.begin();entry!=current->interests.end();){auto item=entry->lock();if(!item||!item->active){entry=current->interests.erase(entry);continue;}if(item->generation==request->generation&&item->extension==request->extension){item->done=true;ready.push_back(std::move(item));entry=current->interests.erase(entry);}else ++entry;}
     }
    }
    // A wake can reenter generation()/take(); never call it under State::mutex.
    for(const auto& interest:ready)notify(interest);
   }
  }catch(...){disable(current);}
 }
public:
 explicit AsyncFileIcons(FileIconMode mode=FileIconMode::Small,Resolver resolver={}):state(std::make_shared<State>(mode,std::move(resolver))){}
 AsyncFileIcons(const AsyncFileIcons&)=delete;AsyncFileIcons& operator=(const AsyncFileIcons&)=delete;
 ~AsyncFileIcons(){stop();}
 Watch watch(const std::string& extension,std::function<void()> wake){
  if(!wake||!supports(state->mode,extension))return {};
  auto interest=std::make_shared<Interest>();interest->extension=extension;interest->notify=std::move(wake);bool ready=false;
  {std::lock_guard<std::mutex> lock(state->mutex);if(state->closing||state->disabled)return {};
   interest->generation=state->generation;
   ready=std::any_of(state->completed.begin(),state->completed.end(),[&](const auto& result){return result.extension==extension&&result.generation==interest->generation;});
   state->interests.erase(std::remove_if(state->interests.begin(),state->interests.end(),[](const auto& weak){auto value=weak.lock();return !value||!value->active;}),state->interests.end());
   if(!ready){if(state->interests.size()>=4096)return {};state->interests.push_back(interest);}else interest->done=true;
  }
  if(ready)notify(interest);return Watch(std::move(interest));
 }
 bool request(const std::string& extension){
  if(!supports(state->mode,extension))return false;
  bool launch=false;
  {
   std::lock_guard<std::mutex> lock(state->mutex);
   if(state->closing||state->disabled||!state->wake||state->pending.count(extension)||state->pending.size()>=128)return false;
   auto inserted=state->pending.insert(extension);try{state->requests.push_back({extension,state->generation});}catch(...){state->pending.erase(inserted.first);return false;}
   if(!state->running){state->running=true;launch=true;}
   SetEvent(state->wake.h);
  }
  if(launch)try{auto current=state;std::thread([current]{run(current);std::lock_guard<std::mutex> lock(current->mutex);current->running=false;}).detach();}catch(...){disable(state);std::lock_guard<std::mutex> lock(state->mutex);state->running=false;return false;}
  return true;
 }
 std::vector<FileIconResult> take(){
  std::vector<FileIconResult> result;std::lock_guard<std::mutex> lock(state->mutex);result.swap(state->completed);for(const auto& item:result)state->pending.erase(item.extension);return result;
 }
 uint64_t generation()const{std::lock_guard<std::mutex> lock(state->mutex);return state->generation;}
 void invalidate(){
  std::lock_guard<std::mutex> lock(state->mutex);++state->generation;state->requests.clear();state->pending.clear();state->completed.clear();retireInterests(*state);if(!state->running)state->disabled=false;
 }
 void stop(){
  std::lock_guard<std::mutex> lock(state->mutex);state->closing=true;state->requests.clear();state->pending.clear();state->completed.clear();retireInterests(*state);if(state->wake)SetEvent(state->wake.h);
 }
};
}
