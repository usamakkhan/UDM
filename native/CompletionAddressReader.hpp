#pragma once
#include "GuiModels.hpp"
#include <condition_variable>
#include <deque>
#include <thread>
namespace udm {
struct CompletionAddressResult {std::string address;bool unavailable=false;};
// Display-only work over owned inputs. No Manager, Job, HWND or catalog access.
// Closing a dialog cancels its ticket without joining a Windows decrypt call.
class CompletionAddressReader {
public:
 class Ticket {
  friend class CompletionAddressReader;
  std::mutex mutex;std::optional<CompletionAddressResult> result;std::atomic_bool cancelled=false;
 public:
  void cancel()noexcept{cancelled=true;}
  std::optional<CompletionAddressResult> take(){std::lock_guard lock(mutex);if(cancelled)return {};auto value=std::move(result);result.reset();return value;}
 };
private:
 struct Work {std::weak_ptr<Ticket> ticket;Json inputs;std::function<void()> notify;std::function<void(const char*)> observe;size_t bytes;};
 std::mutex mutex;std::condition_variable changed;std::deque<Work> pending;std::thread worker;size_t retained=0;bool stopping=false;
 static constexpr size_t maximumBytes=32u*1024*1024,maximumRequests=64;
 static size_t cost(const Json& inputs){
  if(!inputs.is_object()||inputs.size()>8)throw std::runtime_error("Invalid completion address snapshot.");size_t bytes=512;
  const auto add=[&](const std::string& value){if(value.size()>maximumBytes-bytes)throw std::runtime_error("Completion address metadata exceeds its display bound.");bytes+=value.size();};
  for(auto it=inputs.begin();it!=inputs.end();++it){const auto& key=it.key();if(key!="Url"&&key!="SourceUrl"&&key!="Video"&&key!="Audio"&&key!="ProtectedResolvedUrl"&&key!="ProtectedSabr"&&key!="ProtectedAdaptive"&&key!="ProtectedAdaptiveDisplayAddress")throw std::runtime_error("Invalid completion address snapshot.");add(key);const auto& value=it.value();if(value.is_string())add(value.get_ref<const std::string&>());else if((it.key()=="Video"||it.key()=="Audio")&&value.is_object()&&value.size()==1&&value.contains("Url")&&value.at("Url").is_string())add(value.at("Url").get_ref<const std::string&>());else throw std::runtime_error("Invalid completion address snapshot.");}
  return bytes;
 }
 void run()noexcept{
  for(;;){std::optional<Work> work;{
   std::unique_lock lock(mutex);changed.wait(lock,[&]{return stopping||!pending.empty();});if(stopping)return;work=std::move(pending.front());pending.pop_front();retained-=work->bytes;
  }
  auto ticket=work->ticket.lock();if(!ticket||ticket->cancelled)continue;
  CompletionAddressResult result;try{if(work->observe)work->observe("before-read");if(ticket->cancelled)continue;result.address=downloadAddress(work->inputs);}catch(...){result.unavailable=true;}
  if(ticket->cancelled)continue;{std::lock_guard lock(ticket->mutex);if(ticket->cancelled)continue;ticket->result=std::move(result);}
  if(work->notify)try{work->notify();}catch(...){/* Result remains consumable. */}
  }
 }
public:
 CompletionAddressReader()=default;CompletionAddressReader(const CompletionAddressReader&)=delete;CompletionAddressReader& operator=(const CompletionAddressReader&)=delete;~CompletionAddressReader(){stop();}
 static bool requiresRead(const Json& inputs){return hasNonemptyString(inputs,"ProtectedSabr")||hasNonemptyString(inputs,"ProtectedAdaptive")||hasNonemptyString(inputs,"ProtectedAdaptiveDisplayAddress")||hasNonemptyString(inputs,"ProtectedResolvedUrl");}
 std::shared_ptr<Ticket> request(Json inputs,std::function<void()> notify={},std::function<void(const char*)> observe={}){
  const auto bytes=cost(inputs);auto ticket=std::make_shared<Ticket>();std::lock_guard lock(mutex);
  if(stopping)throw std::runtime_error("Completion address reader is closed.");
  // Discard abandoned queued views before applying the bounded queue budget.
  for(auto it=pending.begin();it!=pending.end();){auto owner=it->ticket.lock();if(!owner||owner->cancelled){retained-=it->bytes;it=pending.erase(it);}else ++it;}
  if(pending.size()>=maximumRequests||bytes>maximumBytes-retained)throw std::runtime_error("Completion address reader is busy.");
  if(!worker.joinable())worker=std::thread([this]{run();});
  pending.push_back({ticket,std::move(inputs),std::move(notify),std::move(observe),bytes});retained+=bytes;changed.notify_one();return ticket;
 }
 void stop()noexcept{{std::lock_guard lock(mutex);stopping=true;for(auto& work:pending)if(auto ticket=work.ticket.lock())ticket->cancel();pending.clear();retained=0;}changed.notify_all();if(worker.joinable())worker.join();}
};
#ifdef UDM_TOOLBAR_COMPONENT_TEST
inline std::function<void(const char*)> completionAddressTestObserver;
#endif
}
