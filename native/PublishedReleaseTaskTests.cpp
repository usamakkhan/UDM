#include "PublishedReleaseTask.hpp"
#include <iostream>
using namespace udm;
template<class F>static bool until(F test){const auto end=GetTickCount64()+5000;while(!test()&&GetTickCount64()<end)Sleep(1);return test();}
struct LoaderGate {PublishedReleaseTask& owner;explicit LoaderGate(PublishedReleaseTask& task):owner(task){}std::promise<void> release;std::shared_future<void> gate=release.get_future().share();std::atomic_bool entered=false;bool opened=false;void open(){if(!opened){opened=true;release.set_value();}}~LoaderGate(){open();owner.finish();}};
int wmain(int argc,wchar_t** argv){
 if(argc!=2||fs::exists(argv[1]))return 2;const auto root=fs::absolute(argv[1]);fs::create_directories(root);Json checks=Json::array();std::string error;
 const auto check=[&](bool value,const char* name){checks.push_back({{"name",name},{"passed",value}});if(!value)throw std::runtime_error(name);};
 try{
  PublishedReleaseTask task;task.cancel();check(!task.valid()&&!task.ready(),"A fresh update check has no worker or cancellation target");bool rejected=false;try{task.start({});}catch(...){rejected=true;}check(rejected&&!task.valid(),"A missing loader fails before worker admission");
  const PublishedRelease expected{"v99.0","https://github.com/usamakkhan/UDM/releases/tag/v99.0",true};
  {
   LoaderGate gate(task);DWORD worker=0;ULONGLONG deadline=0;std::atomic_uint notifications=0;const auto begun=GetTickCount64();
   task.start([&](const Cancel& cancel){worker=GetCurrentThreadId();deadline=cancel.deadline;gate.entered=true;if(gate.gate.wait_for(std::chrono::seconds(5))!=std::future_status::ready)throw std::runtime_error("Owned loader deadline");return expected;},[&]{++notifications;});
   check(until([&]{return gate.entered.load();})&&worker!=GetCurrentThreadId()&&task.valid()&&!task.ready(),"A held release loader leaves the requesting thread free");
   check(deadline>=begun+14000&&deadline<=GetTickCount64()+15000,"The owned update request carries the existing bounded deadline");
   rejected=false;try{task.start([&](const Cancel&){return expected;});}catch(...){rejected=true;}check(rejected,"An accepted update check cannot be overwritten by duplicate work");
   task.cancel();check(!task.ready(),"Cancellation retains ownership until an in-flight loader returns");gate.open();check(until([&]{return task.ready();}),"Canceled loader completion publishes a result");auto result=task.take();
   check(result.cancelled&&!result.error.empty()&&result.release.page.empty()&&notifications==1&&!task.valid(),"Cancellation suppresses a late successful release and joins its notifier");
  }
  task.start([&](const Cancel&){return expected;},[]{throw std::runtime_error("Ignored notification failure");});check(until([&]{return task.ready();}),"An ordinary release check becomes ready");auto result=task.take();check(!result.cancelled&&result.error.empty()&&result.release.page==expected.page&&result.release.version==expected.version&&result.release.newer,"Successful metadata survives notification failure and owned acknowledgement");
  task.start([](const Cancel&)->PublishedRelease{throw std::runtime_error("Owned fetch failure");});check(until([&]{return task.ready();})&&task.take().error=="Owned fetch failure","Loader errors settle for explicit inline retry");
  task.start([](const Cancel&)->PublishedRelease{throw 7;});check(until([&]{return task.ready();})&&!task.take().error.empty(),"Unexpected loader failures cannot terminate the update worker");
  task.start([](const Cancel&)->PublishedRelease{throw Cancelled();});check(until([&]{return task.ready();})&&task.take().cancelled,"A canceled or timed-out transport is reported distinctly");
  for(unsigned iteration=0;iteration<20;++iteration){LoaderGate gate(task);task.start([&](const Cancel&){gate.entered=true;if(gate.gate.wait_for(std::chrono::seconds(5))!=std::future_status::ready)throw std::runtime_error("Owned race deadline");return expected;});check(until([&]{return gate.entered.load();}),"The owned race loader reaches its publication gate");task.cancel();gate.open();check(until([&]{return task.ready();})&&task.take().cancelled,"Cancellation immediately before publication cannot expose stale release metadata");}
  task.start([&](const Cancel&){return expected;});check(until([&]{return task.ready();})&&task.take().error.empty(),"The same owner can retry after cancellation or failure");rejected=false;try{task.take();}catch(...){rejected=true;}check(rejected,"An update result can be acknowledged only once");task.finish();task.finish();task.cancel();check(!task.valid(),"Repeated cleanup and idle cancellation are safe");
 }catch(const std::exception& problem){error=problem.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<error<<"\n";return error.empty()?0:1;
}
