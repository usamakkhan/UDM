#pragma once
static void checkpointChecks(const udm::fs::path& root){
 using namespace udm;
 Manager manager(root/L"checkpoint-state");manager.save();const auto file=manager.root/L"state.json";
 const auto stamp=fs::last_write_time(file)-std::chrono::hours(24);fs::last_write_time(file,stamp);
 // The background worker reports errors through storageError, independently of ticks.
 auto awaitCheckpoint=[&](int retries,bool failed){
  const auto deadline=GetTickCount64()+10000;
  do{
   {Lock lock(manager.mutex);
    if((!manager.storageError.empty())==failed&&Json::parse(readText(file))["Settings"]["Retries"]==retries)return true;}
   Sleep(50);
  }while(GetTickCount64()<deadline);
  return false;
 };
 manager.tick();
 Sleep(1800);
 check(fs::last_write_time(file)==stamp,"Idle checkpoints avoid unchanged state writes and flushes");
 {Lock lock(manager.mutex);manager.state["Settings"]["Retries"]=1;}
 check(awaitCheckpoint(1,false)&&fs::last_write_time(file)!=stamp,"Changed checkpoint is persisted atomically");
 Handle held(CreateFileW(file.c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr));
 check((bool)held,"Checkpoint fixture prevents replacement");
 {Lock lock(manager.mutex);manager.state["Settings"]["Retries"]=2;}
 check(awaitCheckpoint(1,true),"Periodic failure is reported while the prior checkpoint remains intact");
 CloseHandle(held.h);held.h=INVALID_HANDLE_VALUE;
 check(awaitCheckpoint(2,false),"Failed checkpoint is retried successfully after storage recovers");
 Handle brieflyHeld(CreateFileW(file.c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr));
 check((bool)brieflyHeld,"Fixture holds a temporary reader without delete sharing");
 HANDLE handle=brieflyHeld.h;brieflyHeld.h=INVALID_HANDLE_VALUE;
 std::thread releaseReader([handle]{Sleep(100);CloseHandle(handle);});
 {Lock lock(manager.mutex);manager.state["Settings"]["Retries"]=3;}bool recovered=false;
 try{manager.save();recovered=true;}catch(...){}releaseReader.join();
 check(recovered&&manager.storageError.empty()&&Json::parse(readText(file))["Settings"]["Retries"]==3,"Transient reader lock is retried without surfacing a state failure");
 check(Json::parse(readText(file.wstring()+L".bak"))["Settings"]["Retries"]==2,"Successful retry retains the previous valid checkpoint as backup");
}
