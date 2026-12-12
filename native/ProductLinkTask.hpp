#pragma once
#include "ProductLinks.hpp"
#include <future>
namespace udm {
struct ProductLinkResult {std::string address,error;};
// An exact allowlist includes the existing mail draft, never an arbitrary URI.
// Own the Windows handoff and notification, not the browser/mail process.
class ProductLinkTask {
 std::future<ProductLinkResult> future;std::thread worker;
public:
 using Launcher=std::function<void(const std::string&)>;
 ProductLinkTask()=default;ProductLinkTask(const ProductLinkTask&)=delete;
 ProductLinkTask& operator=(const ProductLinkTask&)=delete;~ProductLinkTask(){finish();}
 bool valid()const noexcept{return future.valid();}
 bool ready()const{return valid()&&future.wait_for(std::chrono::seconds(0))==std::future_status::ready;}
 static void launch(const std::string& address){
  const auto initialized=CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED|COINIT_DISABLE_OLE1DDE);
  if(FAILED(initialized))throw std::runtime_error("Windows could not initialize this link handoff.");
  struct Apartment{~Apartment(){CoUninitialize();}} apartment;
  const auto target=wide(address);SHELLEXECUTEINFOW info{sizeof(info)};info.fMask=SEE_MASK_NOASYNC|SEE_MASK_FLAG_NO_UI;info.lpVerb=L"open";info.lpFile=target.c_str();info.nShow=SW_SHOWNORMAL;
  if(!ShellExecuteExW(&info))throw std::runtime_error("Windows could not open this link. Check your default browser or email app (error "+std::to_string(GetLastError())+").");
 }
 void start(std::string address,std::function<void()> notify={},Launcher launcher={}){
  if(valid()||worker.joinable())throw std::runtime_error("A product-link handoff is already active.");validateProductLink(address);
  std::promise<ProductLinkResult> promise;future=promise.get_future();
  try{worker=std::thread([address=std::move(address),notify=std::move(notify),launcher=std::move(launcher),promise=std::move(promise)]()mutable{
   ProductLinkResult result;result.address=address;
   try{if(launcher)launcher(address);else launch(address);}catch(const std::exception& error){result.error=error.what();}catch(...){result.error="Windows could not open this product link.";}
   promise.set_value(std::move(result));if(notify)try{notify();}catch(...){}
  });}catch(...){future={};throw;}
 }
 ProductLinkResult take(){if(!ready())throw std::runtime_error("The product-link handoff is not ready.");auto result=future.get();if(worker.joinable())worker.join();return result;}
 ProductLinkResult finish()noexcept{if(worker.joinable())worker.join();ProductLinkResult result;if(future.valid())try{result=future.get();}catch(...){}future={};return result;}
};
#ifdef UDM_TOOLBAR_COMPONENT_TEST
inline ProductLinkTask::Launcher productLinkTestLauncher;
#endif
}
