#pragma once
#include "Core.hpp"
#include <shellapi.h>
#include <future>
namespace udm {
struct ShellAddressResult {std::string address,error;};
// Own the Windows handoff, never the browser process or a window pointer.
// Accepted launches settle and join even when their originating dialog closes.
class ShellAddressTask {
 std::future<ShellAddressResult> future;std::thread worker;
public:
 using Launcher=std::function<void(const std::string&)>;
 ShellAddressTask()=default;ShellAddressTask(const ShellAddressTask&)=delete;
 ShellAddressTask& operator=(const ShellAddressTask&)=delete;~ShellAddressTask(){finish();}
 bool valid()const noexcept{return future.valid();}
 bool ready()const{return valid()&&future.wait_for(std::chrono::seconds(0))==std::future_status::ready;}
 static std::string validated(const std::string& value){Url url(trim(value));if(url.scheme!="http"&&url.scheme!="https")throw std::runtime_error("Enter the original HTTP or HTTPS download page.");return url.full;}
 static void launch(const std::string& address){
  const auto initialized=CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED|COINIT_DISABLE_OLE1DDE);
  if(FAILED(initialized))throw std::runtime_error("Windows could not initialize the browser handoff.");
  struct Apartment{~Apartment(){CoUninitialize();}} apartment;
  const auto target=wide(address);SHELLEXECUTEINFOW info{sizeof(info)};
  info.fMask=SEE_MASK_NOASYNC|SEE_MASK_FLAG_NO_UI;info.lpVerb=L"open";info.lpFile=target.c_str();info.nShow=SW_SHOWNORMAL;
  if(!ShellExecuteExW(&info))throw std::runtime_error("Windows could not open the download page (error "+std::to_string(GetLastError())+"). Use Open page to try again.");
 }
 void start(std::string address,std::function<void()> notify={},Launcher launcher={}){
  if(valid()||worker.joinable())throw std::runtime_error("A browser handoff is already active.");
  address=validated(address);std::promise<ShellAddressResult> promise;future=promise.get_future();
  try{worker=std::thread([address=std::move(address),notify=std::move(notify),launcher=std::move(launcher),promise=std::move(promise)]()mutable{
   ShellAddressResult result;result.address=address;
   try{if(launcher)launcher(address);else launch(address);}catch(const std::exception& error){result.error=error.what();}catch(...){result.error="Windows could not open the download page.";}
   promise.set_value(std::move(result));if(notify)try{notify();}catch(...){}
  });}catch(...){future={};throw;}
 }
 ShellAddressResult take(){if(!ready())throw std::runtime_error("The browser handoff is not ready.");auto result=future.get();if(worker.joinable())worker.join();return result;}
 ShellAddressResult finish()noexcept{if(worker.joinable())worker.join();ShellAddressResult result;if(future.valid())try{result=future.get();}catch(...){}future={};return result;}
};
}
