#include "Core.hpp"
#include "TransferFixture.hpp"
#include <iostream>
using namespace udm;
namespace udm {struct CatalogCheckpointTestAccess {
 static void observe(Manager& m,std::function<void(const char*)> f){Lock lock(m.mutex);m.catalogCheckpoint=std::move(f);}
 static void automatic(Manager& m){m.checkpointPeriodic();}
 static void start(Manager& m,const JobPtr& j){Lock lock(m.mutex);m.startSynchronization(j);}
};}
int wmain(int argc,wchar_t** argv){
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);WSADATA sockets{};if(WSAStartup(MAKEWORD(2,2),&sockets))return 4;CoInitializeEx(nullptr,COINIT_MULTITHREADED);
 Json checks=Json::array(),cases=Json::array();std::string error;
 auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{
  for(const std::string mode:{"unchanged","replacement","restoration","failure"})for(bool published:{false,true}){
   const auto folder=root/wide(mode+(published?"-published":"-rejected"));TransferFixture origin(32768,0,0);auto owner=std::make_unique<Manager>(folder/L"state");auto& m=*owner;auto settings=m.state["Settings"];settings["DownloadFolder"]=utf8((folder/L"files").wstring());settings["CategoryFolders"]=false;settings["Connections"]=1;settings["Retries"]=0;settings["ProxyMode"]="Connect directly";settings["PrefetchFileInfo"]=false;m.setSettings(settings);
   auto original=m.add(origin.url("/good"),"","original.bin","Main queue",true);original->data["Status"]="Complete";original->data["QueueMember"]=true;original->data["QueueOrigin"]=true;original->data["QueueAttempts"]=2;original->data["IndividualStart"]=false;original->data["Description"]="Keep synchronization result metadata";original->data["ETag"]="\"old-version\"";original->data["Size"]=3;original->data["Received"]=3;
   fs::create_directories(original->target().parent_path());atomicText(original->target(),"old",false);
   if(mode=="unchanged"){origin.expected(original->target());original->data["Size"]=32768;original->data["Received"]=32768;original->data["ETag"]="\"persistent-fixture-v1\"";}
   original->data["Sha256"]=fileHash(original->target());const auto originalHash=str(original->data,"Sha256");
   if(mode=="restoration")fs::remove(original->target());
   if(mode=="failure")original->data["Url"]="file:///unsupported-synchronization-source";
   m.save();const auto unrelated=folder/L"unrelated.bin";atomicText(unrelated,"preserve unrelated bytes",false);const auto unrelatedHash=fileHash(unrelated);
   std::atomic_int completed{0};m.event=[&](JobPtr,bool done){if(done)++completed;};bool armed=false,fault=false;Json atPublication;
   auto finalStatus=[&]{const auto value=str(original->data,"SyncStatus");return value=="Up to date"||value=="Previous version"||value=="Restored missing file"||value.rfind("Check failed:",0)==0;};
   CatalogCheckpointTestAccess::observe(m,[&](const char* phase){const std::string p=phase;if(p=="snapshot-prepared"&&finalStatus()&&!original->data.contains("IndividualStart")&&std::none_of(m.jobs.begin(),m.jobs.end(),[](const JobPtr& j){return j->data.contains("IndividualStart");}))armed=true;if(armed&&!fault&&p==(published?"control-catalog-written":"temporary-flushed")){fault=true;if(published)atPublication=Json::parse(readText(m.root/L"state.json"));throw std::runtime_error("Synchronization final-result save fault");}});
   CatalogCheckpointTestAccess::start(m,original);const auto deadline=GetTickCount64()+20000;bool finished=false;
   do{{Lock lock(m.mutex);finished=true;for(auto j:m.jobs)if(m.isActive(j))finished=false;}if(!finished)Sleep(10);}while(!finished&&GetTickCount64()<deadline);
   check(finished,"Actual synchronization worker finishes within the bounded observation");CatalogCheckpointTestAccess::observe(m,{});
   Json live,disk;bool storageWarning;JobPtr result;{Lock lock(m.mutex);live=m.snapshot();disk=Json::parse(readText(m.root/L"state.json"));storageWarning=!m.storageError.empty();for(auto j:m.jobs)if(j!=original)result=j;}
   check(armed&&fault,"Fault targets the final synchronization result rather than reservation or file publication");
   check(storageWarning==!published,"Only an unaccepted final save retains the native storage warning");
   if(published){check(live==disk&&disk==atPublication,"Lost reply retains the exact actually published final synchronization group");}
   else{check(live!=disk,"Rejected final save does not masquerade as a saved result");}
   check(finalStatus()&&!yes(original->data,"SyncCheckInProgress")&&!original->data.contains("IndividualStart")&&!str((result?result:original)->data,"LastSync").empty(),"Final live result retains its timestamp and clears check/start ownership");
   check(num(original->data,"QueueAttempts")==2&&str(original->data,"Description")=="Keep synchronization result metadata","Result publication preserves unrelated retry and descriptive choices");
   const bool transferred=mode=="replacement"||mode=="restoration";
   if(transferred){auto selected=result?result:original;const auto expected=folder/L"expected.bin";origin.expected(expected);check(str(selected->data,"Status")=="Complete"&&num(selected->data,"Size")==32768&&readText(selected->target())==readText(expected)&&str(selected->data,"Sha256")==fileHash(expected),"Metadata-save rejection never rolls back the complete downloaded file or exact digest");check(str(selected->data,"SyncStatus")== (mode=="restoration"?"Restored missing file":"Updated; previous version retained"),"Restoration and replacement keep their correct distinct final outcomes");}
   else check(fileHash(original->target())==originalHash,"Unchanged and failed checks preserve the original saved bytes");
   if(mode=="replacement")check(result&&fileHash(original->target())==originalHash&&str(original->data,"SyncStatus")=="Previous version","Replacement result preserves both the old file and its paired history");
   if(mode=="failure")check(m.jobs.size()==1&&yes(original->data,"SyncRetryFailed")&&str(original->data,"SyncStatus").rfind("Check failed:",0)==0,"Failed probes retain their retryable error without inventing a downloaded replacement");
   check(fileHash(unrelated)==unrelatedHash,"Every publication outcome preserves unrelated files");
   const auto requestsBeforeRetry=origin.requests.load();CatalogCheckpointTestAccess::automatic(m);
   check(origin.requests.load()==requestsBeforeRetry,"Automatic metadata retry issues no additional download request");
   check(m.storageError.empty()&&m.snapshot()==Json::parse(readText(m.root/L"state.json")),"Automatic checkpoint actually publishes the retained final result");
   m.stop();check(completed.load()==(transferred?1:0),"Actual completion notification remains tied to a completed file, not a metadata retry");m.save();
   check(m.storageError.empty()&&m.snapshot()==Json::parse(readText(m.root/L"state.json")),"Normal checkpoint retry saves the retained result and clears the warning");
   const auto ids=m.jobs.size();const auto expectedStatus=str(original->data,"SyncStatus");owner.reset();{Manager reopened(folder/L"state");check(reopened.jobs.size()==ids&&str(reopened.jobs.front()->data,"SyncStatus")==expectedStatus,"Fresh startup retains the accepted or subsequently retried final history");for(auto j:reopened.jobs)check(str(j->data,"Status")=="Complete"&&fileHash(j->target())==str(j->data,"Sha256"),"Fresh startup retains every complete saved file and exact digest");reopened.stop();}
   cases.push_back({{"mode",mode},{"published",published},{"storageWarningBeforeRetry",storageWarning},{"completedFileNotifications",completed.load()},{"networkRequests",origin.requests.load()}});
  }
 }catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"cases",cases},{"error",error},{"scope","Real native synchronization workers and loopback transfers; final metadata rejection/lost reply, retry and reopen. No installed UI/browser, IDM timing or physical power-loss acceptance."}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";CoUninitialize();WSACleanup();return error.empty()?0:1;
}
