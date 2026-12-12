#include "ShellAddressTask.hpp"
#include <iostream>
using namespace udm;
template<class F>static bool until(F test){auto end=GetTickCount64()+5000;while(!test()&&GetTickCount64()<end)Sleep(1);return test();}
int wmain(int argc,wchar_t** argv){
 if(argc!=2||fs::exists(argv[1]))return 2;auto root=fs::absolute(argv[1]);fs::create_directories(root);Json checks=Json::array();std::string error;
 const auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{
  ShellAddressTask task;check(!task.valid()&&!task.ready(),"A fresh page handoff owns no worker");
  for(const std::string value:{"file:///C:/test","javascript:alert(1)","ftp://example.invalid/file","relative",""}){bool rejected=false;try{task.start(value);}catch(...){rejected=true;}check(rejected&&!task.valid(),"Non-HTTP page addresses fail before worker admission");}
  const std::string address="https://example.invalid/watch?v=owned#udm-stream-refresh=selection";
  check(ShellAddressTask::validated("  "+address+"  ")==address,"Validation retains the exact query and refresh fragment while trimming whitespace");
  std::promise<void> entered,release;auto gate=release.get_future().share();auto started=entered.get_future();DWORD thread=0;std::atomic_uint notifications=0;
  task.start(address,[&]{++notifications;},[&](const std::string& value){thread=GetCurrentThreadId();entered.set_value();if(gate.wait_for(std::chrono::seconds(5))!=std::future_status::ready)throw std::runtime_error("Owned page deadline");if(value!=address)throw std::runtime_error("Changed page identity");});
  const bool began=started.wait_for(std::chrono::seconds(2))==std::future_status::ready;const bool pending=task.valid()&&!task.ready();bool duplicate=false;try{task.start(address);}catch(...){duplicate=true;}release.set_value();auto result=task.finish();
  check(began&&pending&&thread!=GetCurrentThreadId(),"A held browser handoff runs outside the requesting thread");check(duplicate,"An active launch cannot be replaced or duplicated");check(result.address==address&&result.error.empty()&&notifications==1&&!task.valid(),"Finish joins accepted launch and notification with the original selection intact");
  task.start(address,[]{throw std::runtime_error("Owned notification failure");},[](const std::string&){throw std::runtime_error("Owned browser failure");});result=task.finish();check(result.error=="Owned browser failure"&&result.address==address,"A failed browser handoff remains reportable despite a throwing notification");
  task.start(address,{},[](const std::string&){throw 7;});check(!task.finish().error.empty(),"Unknown browser failures still acknowledge accepted ownership");
  task.start(address,{},[](const std::string&){});check(until([&]{return task.ready();}),"A completed handoff publishes an observable result");check(task.take().error.empty()&&!task.valid(),"Take consumes and joins exactly one handoff");bool rejected=false;try{task.take();}catch(...){rejected=true;}check(rejected,"A page handoff cannot be acknowledged twice");task.finish();task.finish();
 }catch(const std::exception& problem){error=problem.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<error<<"\n";return error.empty()?0:1;
}
