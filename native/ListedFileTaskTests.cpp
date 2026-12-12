#include "ListedFileTask.hpp"
#include <iostream>
#include <stdexcept>
using namespace udm;
static unsigned checks=0;
static void check(bool ok,const char* message){if(!ok)throw std::runtime_error(message);++checks;}
static ListedFileResult take(ListedFileTask& task){auto until=GetTickCount64()+5000;while(!task.ready()&&GetTickCount64()<until)Sleep(1);check(task.ready(),"owned work timed out");return task.take();}
int main(){try{
 const auto path=std::filesystem::temp_directory_path()/L"UDM-owned-inspection.bin";
 ListedFileTask task;std::atomic<unsigned> launches{0},notices{0};std::thread::id first;
 const auto ready=[](const std::function<bool()>&){return ListedFilePolicy::Ready;};
 for(unsigned n=0;n<3;++n){task.start(path,true,ready,[&]{++notices;},[&](const auto&){if(first!=std::thread::id{})check(first==std::this_thread::get_id(),"worker was not reused");first=std::this_thread::get_id();return true;},[&](const auto& target){check(target==path,"target changed");++launches;});auto result=take(task);check(result.launched&&result.regular&&!result.cancelled,"ready launch failed");}
 check(first!=std::this_thread::get_id()&&launches==3,"launch ran on caller");
 for(auto verdict:{ListedFilePolicy::Retry,ListedFilePolicy::Obsolete}){task.start(path,true,[=](const auto&){return verdict;},{},[](const auto&){return true;},[&](const auto&){++launches;});auto result=take(task);check(!result.launched&&(result.retry||result.obsolete),"changed policy launched");}
 task.start(path,true,ready,{},[](const auto&){return false;},[&](const auto&){++launches;});check(!take(task).regular&&launches==3,"missing file launched");
 task.start(path,true,ready,{},[](const auto&)->bool{throw std::runtime_error("probe error");});check(take(task).error=="probe error","probe error lost");
 for(auto verdict:{ListedFilePolicy::Ready,ListedFilePolicy::Retry,ListedFilePolicy::Obsolete}){
  unsigned policyCalls=0;
  task.start(path,true,[&](const auto&){++policyCalls;return verdict;},{},[](const auto&)->bool{throw std::runtime_error("old path error");});
  auto failure=take(task);check(policyCalls==1&&failure.retry==(verdict==ListedFilePolicy::Retry)&&failure.obsolete==(verdict==ListedFilePolicy::Obsolete),"inspection failure skipped current policy");
  check(failure.error=="old path error"&&!failure.launchCommitted&&!failure.launched,"failed inspection committed a launch");
 }
 task.start(path,true,ready,{},[](const auto&){return true;},[](const auto&){throw std::runtime_error("launch error");});auto launchFailure=take(task);check(launchFailure.error=="launch error"&&launchFailure.launchCommitted&&!launchFailure.launched,"committed launch error lost");
 {std::promise<void> entered,release;auto held=entered.get_future(),released=release.get_future();
  task.start(path,true,ready,{},[&](const auto&){entered.set_value();released.wait();return true;},[&](const auto&){++launches;});held.wait();task.cancel();check(!task.ready(),"cancel fabricated acknowledgement");release.set_value();auto result=take(task);check(result.cancelled&&!result.launched&&launches==3,"cancelled probe launched");}
 {std::promise<void> entered,release;auto held=entered.get_future(),released=release.get_future();
  task.start(path,true,ready,{},[](const auto&){return true;},[&](const auto&){entered.set_value();released.wait();++launches;});held.wait();task.cancel();check(!task.ready(),"committed launch was detached");release.set_value();auto result=take(task);check(result.launched&&!result.cancelled&&launches==4,"committed launch falsely cancelled");}
 task.start(path,false,ready,{},[](const auto&){return true;},[&](const auto&){++launches;});auto chooser=take(task);check(chooser.regular&&!chooser.launched&&launches==4,"chooser launched on worker");
 {std::promise<void> entered,release;auto held=entered.get_future(),released=release.get_future();unsigned wakes=0;
  task.start(path,true,ready,{},[&](const auto&){entered.set_value();released.wait();return true;},{},[&]{++wakes;throw std::runtime_error("owned wake failure");});held.wait();task.cancel();release.set_value();auto result=take(task);check(result.cancelled&&wakes==1&&!result.launched,"a failed cancellation wake suppressed cancellation");}
 check(!ListedFileTask::inspect(path),"nonexistent fixture reported present");
 {std::mutex mutex;std::condition_variable changed;std::promise<void> entered;auto held=entered.get_future();
  task.start(path,true,[&](const auto& cancelled){entered.set_value();std::unique_lock lock(mutex);changed.wait(lock,[&]{return cancelled();});return ListedFilePolicy::Obsolete;},{},[](const auto&){return true;},{},[&]{std::lock_guard lock(mutex);changed.notify_all();});held.wait();auto result=task.finish();check(result.cancelled&&!result.launchCommitted&&!task.valid(),"finish did not cancel and acknowledge the owned policy wait");}
 {std::promise<void> entered;auto held=entered.get_future();task.start(path,true,ready,{},[](const auto&){return true;},[&](const auto&){entered.set_value();throw std::runtime_error("owned finish error");});held.wait();auto result=task.finish();check(result.launchCommitted&&result.error=="owned finish error"&&!task.valid(),"finish discarded the committed Windows failure");}
 check(task.finish().error.empty()&&!task.valid(),"empty finish was not idempotent");
 std::cout<<"{\"passed\":true,\"checks\":"<<checks<<",\"realShellInvoked\":false}\n"<<checks<<" passed, 0 failed\n";return 0;
}catch(const std::exception& error){std::cerr<<error.what()<<'\n';return 1;}}
