#pragma once
#include <windows.h>
#include <shellapi.h>
#include <atomic>
#include <condition_variable>
#include <filesystem>
#include <functional>
#include <future>
#include <mutex>
#include <string>
#include <stdexcept>
#include <thread>
namespace udm {
enum class ListedFilePolicy { Ready, Retry, Obsolete };
struct ListedFileResult {
 std::filesystem::path path;std::string error;
 bool regular=false,cancelled=false,retry=false,obsolete=false,launchCommitted=false,launched=false;
};
// One reusable, owned worker. Neither disk inspection nor the noninteractive
// shell handoff runs on the UI thread. A committed handoff is always acknowledged
// before shutdown; cancellation never pretends to revoke a Windows launch.
class ListedFileTask {
 struct State {std::mutex mutex;std::atomic_bool cancelled{false};bool committed=false;std::function<void()> cancelWake;};
 std::shared_ptr<State> state;std::future<ListedFileResult> future;
 std::mutex mutex;std::condition_variable changed;std::function<void()> pending;
 bool stopping=false;std::thread worker;
 void run(){for(;;){std::function<void()> work;{std::unique_lock lock(mutex);changed.wait(lock,[&]{return stopping||bool(pending);});if(stopping&&!pending)return;work=std::move(pending);}work();}}
public:
 using Probe=std::function<bool(const std::filesystem::path&)>;
 using Launcher=std::function<void(const std::filesystem::path&)>;
 using Policy=std::function<ListedFilePolicy(const std::function<bool()>&)>;
 ~ListedFileTask(){cancel();if(future.valid())future.wait();{std::lock_guard lock(mutex);stopping=true;}changed.notify_one();if(worker.joinable())worker.join();}
 bool valid()const{return future.valid();}
 bool ready()const{return valid()&&future.wait_for(std::chrono::seconds(0))==std::future_status::ready;}
 void cancel(){if(state){{std::lock_guard lock(state->mutex);state->cancelled=true;}if(state->cancelWake)try{state->cancelWake();}catch(...){}}}
 static bool inspect(const std::filesystem::path& path){std::error_code error;auto status=std::filesystem::status(path,error);if(std::filesystem::is_regular_file(status))return true;if(error&&error!=std::errc::no_such_file_or_directory&&error!=std::errc::not_a_directory)throw std::filesystem::filesystem_error("Cannot inspect the downloaded file",path,error);return false;}
 static void launch(const std::filesystem::path& path){
  const auto initialized=CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED|COINIT_DISABLE_OLE1DDE);
  if(FAILED(initialized))throw std::runtime_error("Windows could not initialize the file handoff.");
  struct Apartment{~Apartment(){CoUninitialize();}}apartment;
  SHELLEXECUTEINFOW info{sizeof(info)};info.fMask=SEE_MASK_NOASYNC|SEE_MASK_FLAG_NO_UI;info.lpVerb=L"open";info.lpFile=path.c_str();info.nShow=SW_SHOWNORMAL;
  if(!ShellExecuteExW(&info))throw std::runtime_error("Windows could not open this file (error "+std::to_string(GetLastError())+").");
 }
 void start(std::filesystem::path path,bool open,Policy policy,std::function<void()> notify,Probe probe={},Launcher launcher={},std::function<void()> cancelWake={}){
  if(valid())throw std::runtime_error("A downloaded-file handoff is already active.");
  if(path.empty()||!path.is_absolute())throw std::runtime_error("The downloaded-file path must be absolute.");
  if(!worker.joinable())worker=std::thread([this]{run();});
  auto promise=std::make_shared<std::promise<ListedFileResult>>();auto next=std::make_shared<State>();
  next->cancelWake=std::move(cancelWake);
  auto work=[path=std::move(path),open,policy=std::move(policy),notify=std::move(notify),probe=std::move(probe),launcher=std::move(launcher),promise,next]{
   ListedFileResult result;result.path=path;
   const auto cancelled=[next]{return next->cancelled.load();};
   try{
    // An inspection error belongs to the inspected path. Revalidate even on
    // failure so a moved/removed record cannot present an obsolete error.
    if(!cancelled())try{result.regular=probe?probe(path):inspect(path);}
    catch(const std::exception& error){result.error=error.what();}
    catch(...){result.error="Windows could not inspect the downloaded file.";}
    if(!cancelled()){
     const auto verdict=policy(cancelled);result.retry=verdict==ListedFilePolicy::Retry;result.obsolete=verdict==ListedFilePolicy::Obsolete;
     if(result.error.empty()&&result.regular&&open&&verdict==ListedFilePolicy::Ready){
      bool commit=false;{std::lock_guard lock(next->mutex);if(!cancelled()){next->committed=true;commit=true;}}
      if(commit){result.launchCommitted=true;if(launcher)launcher(path);else launch(path);result.launched=true;}
     }
    }
   }catch(const std::exception& error){result.error=error.what();}catch(...){result.error="Windows could not inspect or open the downloaded file.";}
   result.cancelled=cancelled()&&!next->committed;
   promise->set_value(std::move(result));if(notify)try{notify();}catch(...){}
  };
  auto nextFuture=promise->get_future();{std::lock_guard lock(mutex);pending=std::move(work);state=std::move(next);future=std::move(nextFuture);}changed.notify_one();
 }
 ListedFileResult take(){if(!ready())throw std::runtime_error("The downloaded-file handoff is not ready.");auto result=future.get();state.reset();return result;}
 // Forced owner teardown still acknowledges accepted Windows work. Cancel
 // advisory reads first, including their native model/decision waits.
 ListedFileResult finish()noexcept{
  cancel();ListedFileResult result;
  if(future.valid())try{future.wait();result=future.get();}catch(...){result.error="The downloaded-file handoff could not finish.";}
  future={};state.reset();return result;
 }
};
}
