#pragma once
#include "Updates.hpp"
#include <future>
namespace udm {
struct PublishedReleaseResult {PublishedRelease release;bool cancelled=false;std::string error;};
// A scoped, cancellable advisory fetch. UI closure waits for its completion
// message; finish is the final lifetime fence, never a detached request.
class PublishedReleaseTask {
 std::future<PublishedReleaseResult> future;std::thread worker;std::shared_ptr<Cancel> token;
public:
 PublishedReleaseTask()=default;PublishedReleaseTask(const PublishedReleaseTask&)=delete;
 PublishedReleaseTask& operator=(const PublishedReleaseTask&)=delete;~PublishedReleaseTask(){finish();}
 bool valid()const noexcept{return future.valid();}
 bool ready()const{return valid()&&future.wait_for(std::chrono::seconds(0))==std::future_status::ready;}
 void start(ReleaseLoader loader,std::function<void()> notify={}){
  if(valid()||worker.joinable())throw std::runtime_error("An update check is already active.");
  if(!loader)throw std::runtime_error("The update loader is unavailable.");
  token=std::make_shared<Cancel>();token->deadline=GetTickCount64()+15000;
  std::promise<PublishedReleaseResult> promise;future=promise.get_future();
  try{worker=std::thread([cancel=token,loader=std::move(loader),notify=std::move(notify),promise=std::move(promise)]()mutable{
   PublishedReleaseResult result;
   try{cancel->check();result.release=loader(*cancel);cancel->check();}
   catch(const Cancelled&){result.cancelled=true;result.error="The update check was canceled or timed out.";}
   catch(const std::exception& error){result.error=error.what();}
   catch(...){result.error="The update check could not be completed.";}
   if(cancel->cancelled()){result.cancelled=true;result.release={};if(result.error.empty())result.error="The update check was canceled or timed out.";}
   promise.set_value(std::move(result));if(notify)try{notify();}catch(...){}
  });}catch(...){future={};token.reset();throw;}
 }
 void cancel()noexcept{if(token)token->stop=true;}
 PublishedReleaseResult take(){if(!ready())throw std::runtime_error("The update check is not ready.");auto result=future.get();if(worker.joinable())worker.join();token.reset();return result;}
 PublishedReleaseResult finish()noexcept{cancel();if(worker.joinable())worker.join();PublishedReleaseResult result;if(future.valid())try{result=future.get();}catch(...){}future={};token.reset();return result;}
};
}
