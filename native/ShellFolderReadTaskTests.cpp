#include "ShellFolderReadTask.hpp"
#include <iostream>
using namespace udm;
int wmain(int argc,wchar_t** argv){
 if(argc!=2||fs::exists(argv[1]))return 2;const auto root=fs::absolute(argv[1]);fs::create_directories(root);Json checks=Json::array();std::string error;
 auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{
  Manager manager(root/L"catalog");ShellFolderReadTask task;auto job=manager.add("https://example.invalid/folder","","owned.bin","Main queue",true);const auto folder=root/L"current Ã¦â€“â€¡Ã¤Â»Â¶";
  check(!task.valid()&&!task.ready(),"A fresh folder read has no worker");
  std::unique_lock hold(manager.mutex);job->data["Folder"]=utf8(folder.wstring());std::atomic_uint notified=0;
  auto began=GetTickCount64();task.start(manager,job,[&]{++notified;});check(GetTickCount64()-began<250&&task.valid()&&!task.ready(),"Admission returns while the catalog is held");
  bool duplicate=false;try{task.start(manager,job);}catch(...){duplicate=true;}check(duplicate,"A pending folder read rejects replacement");
  hold.unlock();auto until=GetTickCount64()+3000;while(!task.ready()&&GetTickCount64()<until)Sleep(1);check(task.ready(),"Release makes the path read ready");auto result=task.take();
  check(result.error.empty()&&!result.cancelled&&result.path==folder,"A live Unicode destination is detached under the model lock");check(notified==1&&!task.valid(),"The completed read joins its notifier once");
  hold.lock();task.start(manager,job);began=GetTickCount64();task.finish();check(GetTickCount64()-began<250&&!task.valid(),"Cancellation joins a blocked read without waiting for catalog ownership");hold.unlock();
  auto absent=std::make_shared<Job>(job->data);task.start(manager,absent);until=GetTickCount64()+3000;while(!task.ready()&&GetTickCount64()<until)Sleep(1);result=task.take();check(!result.error.empty()&&result.path.empty(),"Removed downloads cannot produce a stale shell target");
  task.start(manager,{},[]{throw std::runtime_error("owned notification failure");});until=GetTickCount64()+3000;while(!task.ready()&&GetTickCount64()<until)Sleep(1);result=task.take();check(!result.error.empty(),"Invalid selection still returns an error despite notifier failure");
  bool retired=false;try{task.take();}catch(...){retired=true;}check(retired,"A retired result cannot be read twice");
  for(int attempt=0;attempt<30;++attempt){
   hold.lock();std::atomic_bool waiting=false;std::promise<void> release;auto gate=release.get_future().share();
   struct Release{std::promise<void>& release;~Release(){try{release.set_value();}catch(...){}}} unblock{release};
   task.start(manager,job,{},[&](const char* stage){if(std::string(stage)=="waiting-model"){waiting=true;gate.wait();}});const auto deadline=GetTickCount64()+3000;while(!waiting&&GetTickCount64()<deadline)Sleep(1);
   task.cancelRead();release.set_value();const auto end=GetTickCount64()+3000;while(!task.ready()&&GetTickCount64()<end)Sleep(1);const bool settled=task.ready();hold.unlock();check(waiting&&settled,"Cancellation immediately before a model wait cannot lose its notification");auto cancelled=task.take();check(cancelled.cancelled&&cancelled.path.empty(),"Cancelled folder acquisition cannot hand off a stale target");
  }
  {
   ShellFolderReadTask reusable;{Manager other(root/L"retired-owner");auto selected=other.add("https://example.invalid/other","","other.bin","Main queue",true);reusable.start(other,selected);const auto end=GetTickCount64()+3000;while(!reusable.ready()&&GetTickCount64()<end)Sleep(1);check(reusable.ready()&&reusable.take().error.empty(),"A consumed folder result releases its temporary Manager wake owner");other.stop();}
   reusable.cancelRead();reusable.finish();reusable.start(manager,job);const auto end=GetTickCount64()+3000;while(!reusable.ready()&&GetTickCount64()<end)Sleep(1);check(reusable.ready()&&reusable.take().error.empty(),"An idle folder reader survives its previous Manager and supports another owner");
  }
  manager.stop();
 }catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"error",error},{"checks",checks}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<error<<"\n";return error.empty()?0:1;
}
