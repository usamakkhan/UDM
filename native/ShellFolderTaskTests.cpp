#include "ShellFolderTask.hpp"
#include "third_party/json.hpp"
#include <fstream>
#include <atomic>
#include <iostream>
int wmain(int argc,wchar_t** argv){using namespace udm;namespace fs=std::filesystem;using Json=nlohmann::json;
 if(argc!=2||fs::exists(argv[1]))return 2;const fs::path root=fs::absolute(argv[1]);fs::create_directories(root);Json checks=Json::array();std::string error;int exit=1;
 auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{
  ShellFolderTask task;check(!task.valid()&&!task.ready(),"A fresh handoff has no active worker");
  bool rejected=false;try{task.start(L"relative");}catch(const std::exception&){rejected=true;}check(rejected&&!task.valid(),"Relative targets are rejected before worker admission");
  std::promise<void> entered,release;auto gate=release.get_future().share();auto running=entered.get_future();std::atomic_uint notifications=0;DWORD worker=0;fs::path target=root/L"Unicode 文件";
  task.start(target,[&]{++notifications;},[&](const fs::path& path){worker=GetCurrentThreadId();entered.set_value();if(gate.wait_for(std::chrono::seconds(5))!=std::future_status::ready)throw std::runtime_error("Owned launcher watchdog");if(path!=target)throw std::runtime_error("Wrong target");});
  // Always release the worker before any failing assertion can unwind it.
  const bool began=running.wait_for(std::chrono::seconds(2))==std::future_status::ready;const bool pending=task.valid()&&!task.ready();bool duplicate=false;try{task.start(target);}catch(const std::exception&){duplicate=true;}release.set_value();auto result=task.finish();
  check(began&&pending&&worker!=GetCurrentThreadId(),"A held Windows handoff leaves its caller free on a different thread");
  check(duplicate,"An active handoff rejects replacement instead of losing accepted work");check(result.path==target&&result.error.empty(),"The owned Unicode destination survives until joined acknowledgement");check(notifications==1&&!task.valid(),"Finish joins the notifier and retires exactly one result");
  task.start(target,[]{throw std::runtime_error("Owned notifier failure");},[](const fs::path&){throw std::runtime_error("Owned shell failure");});result=task.finish();check(result.path==target&&result.error=="Owned shell failure","Shell failure is returned despite a failed notification");
  task.start(target,{},[](const fs::path&){throw 7;});result=task.finish();check(!result.error.empty(),"Unknown launcher failures still produce an acknowledgement");
  task.start(target,{},[](const fs::path&){});const auto deadline=GetTickCount64()+2000;while(!task.ready()&&GetTickCount64()<deadline)Sleep(1);check(task.ready(),"Successful completion is pollable without a blocking wait");result=task.take();check(result.error.empty()&&!task.valid(),"Take joins and retires the successful worker");
  const auto created=root/L"created"/L"nested";bool launched=false;DWORD preparationThread=0;
  task.start(created,{},[&](const fs::path& path){launched=path==created&&fs::is_directory(path);},true,[&](const fs::path& path){preparationThread=GetCurrentThreadId();fs::create_directories(path);});
  result=task.finish();check(result.directoryPrepared&&result.error.empty()&&launched&&preparationThread!=GetCurrentThreadId(),"Requested directory preparation and launch complete on the owned worker in order");
  std::ofstream(created/L"sentinel.txt")<<"preserved";task.start(created,{},[](const fs::path&){},true);result=task.finish();check(result.directoryPrepared&&result.error.empty()&&fs::file_size(created/L"sentinel.txt")==9,"An existing toolbar directory is reused without altering its contents");
  const auto collision=root/L"collision";std::ofstream(collision)<<"existing file";launched=false;task.start(collision,{},[&](const fs::path&){launched=true;},true);result=task.finish();check(!result.error.empty()&&!result.directoryPrepared&&!launched&&fs::file_size(collision)==13,"A file occupying the requested directory prevents launch and preserves existing bytes");
  const auto failure=root/L"prepare-failure";task.start(failure,{},[](const fs::path&){throw std::runtime_error("Unreachable launcher");},true,[](const fs::path&){throw std::runtime_error("Owned preparation failure");});result=task.finish();check(result.error=="Owned preparation failure"&&!result.directoryPrepared&&!fs::exists(failure),"Directory preparation failure settles without attempting Windows launch");
  task.start(failure,{},[](const fs::path&){throw std::runtime_error("Owned post-create launch failure");},true);result=task.finish();check(result.directoryPrepared&&result.error=="Owned post-create launch failure"&&fs::is_directory(failure),"A later Windows failure retains the completed directory and reports launch separately");
  unsigned preparations=0;const auto untouched=root/L"unrequested";task.start(untouched,{},[](const fs::path&){},false,[&](const fs::path&){++preparations;});result=task.finish();check(!result.directoryPrepared&&preparations==0&&!fs::exists(untouched),"Ordinary existing-folder requests never create a directory or invoke a preparer");
  {
   std::promise<void> entered,release;auto ready=entered.get_future();auto gate=release.get_future().share();const auto waiting=root/L"held-create";launched=false;
   task.start(waiting,{},[&](const fs::path&){launched=true;},true,[&](const fs::path& path){entered.set_value();if(gate.wait_for(std::chrono::seconds(5))!=std::future_status::ready)throw std::runtime_error("Owned preparation watchdog");fs::create_directories(path);});
   const bool began=ready.wait_for(std::chrono::seconds(2))==std::future_status::ready;const bool pending=task.valid()&&!task.ready();release.set_value();result=task.finish();
   check(began&&pending&&result.directoryPrepared&&result.error.empty()&&launched&&fs::is_directory(waiting),"Accepted folder preparation remains owned until it finishes and joins before launch acknowledgement");
  }
  rejected=false;try{task.take();}catch(const std::exception&){rejected=true;}check(rejected,"Retired results cannot be taken twice");exit=0;
 }catch(const std::exception& e){error=e.what();}
 std::ofstream(root/L"results.json")<<Json{{"passed",exit==0},{"checks",checks},{"error",error}}.dump(2);return exit;
}
