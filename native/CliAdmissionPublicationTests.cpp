#include "Core.hpp"
#include "TransferFixture.hpp"
#include <iostream>
using namespace udm;
namespace udm {struct CatalogCheckpointTestAccess{
 static void observe(Manager& m,std::function<void(const char*)> f){Lock lock(m.mutex);m.catalogCheckpoint=std::move(f);}
 static size_t presentations(Manager& m){return m.pendingOffers.size()+m.existingOffers.size();}
 static size_t hangups(Manager& m){return m.cliHangups.size();}
 static void staging(Manager& m,bool value){m.catalogTransaction=value;}
 static void start(Manager& m,JobPtr job){Lock lock(m.mutex);m.start(job);}
};}
struct Fixture{JobPtr original;Json message;fs::path saved;std::string hash;};
static Fixture seed(Manager& m,const fs::path& folder,int profile){
 Fixture f;auto prefs=m.state["Settings"];prefs["DownloadFolder"]=utf8((folder/L"files").wstring());prefs["CategoryFolders"]=false;prefs["PrefetchFileInfo"]=false;prefs["Connections"]=1;prefs["Retries"]=0;prefs["ProxyMode"]="Connect directly";prefs["DuplicatePolicy"]=profile>=4?"Existing":"Ask";m.setSettings(prefs);
 f.original=m.add("https://example.invalid/original.bin","","original.bin","Main queue",true);f.saved=f.original->target();fs::create_directories(f.saved.parent_path());atomicText(f.saved,"original bytes",false);f.hash=fileHash(f.saved);
 if(profile==5){f.original->data["Status"]="Complete";f.original->data["Size"]=14;f.original->data["Received"]=14;f.original->data["Sha256"]=f.hash;}
 if(profile==6)f.original->data["Status"]="Queued";
 m.save();f.message={{"action","cli-add"},{"url",profile>=3?"https://example.invalid/original.bin":"https://example.invalid/new.bin"},{"filename",profile>=3?"original.bin":"new.bin"},{"folder",utf8((folder/L"files").wstring())},{"paused",profile==1},{"silent",profile==2},{"hangup",profile==7}};return f;
}
static DWORD cut(const fs::path& root,int profile,const char* phase){wchar_t exe[32768];auto n=GetModuleFileNameW(nullptr,exe,32768);auto line=quote(std::wstring(exe,n))+L" --crash "+quote(root.wstring())+L" "+std::to_wstring(profile)+L" "+wide(phase);STARTUPINFOW startup{};startup.cb=sizeof(startup);PROCESS_INFORMATION process{};if(!CreateProcessW(exe,line.data(),nullptr,nullptr,FALSE,CREATE_NO_WINDOW,nullptr,nullptr,&startup,&process))throw std::runtime_error("Owned CLI child launch failed");Handle child(process.hProcess),thread(process.hThread);if(WaitForSingleObject(child.h,20000)!=WAIT_OBJECT_0)throw std::runtime_error("Inspect live CLI child PID "+std::to_string(process.dwProcessId));DWORD code=0;GetExitCodeProcess(child.h,&code);return code;}
int wmain(int argc,wchar_t** argv){
 if(argc==5&&std::wstring(argv[1])==L"--crash"){auto root=fs::absolute(argv[2]);Manager m(root/L"state");const auto message=Json::parse(readText(root/L"message.json"));const auto phase=utf8(argv[4]);CatalogCheckpointTestAccess::observe(m,[&](const char* p){if(phase==p){TerminateProcess(GetCurrentProcess(),197);ExitProcess(198);}});m.receive(message);return 9;}
 if(argc!=2)return 2;auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);Json checks=Json::array(),cases=Json::array(),cuts=Json::array();std::string error;auto check=[&](bool value,const char* name){checks.push_back({{"passed",value},{"name",name}});if(!value)throw std::runtime_error(name);};
 try{
  for(int profile=0;profile<8;++profile)for(bool published:{false,true}){
   auto folder=root/wide(std::to_string(profile)+(published?"-published":"-unpublished"));Manager m(folder/L"state");auto f=seed(m,folder,profile);const auto before=m.snapshot(),original=f.original->data;const auto presentations=CatalogCheckpointTestAccess::presentations(m);bool fault=false,failed=false;JobPtr returned;
   CatalogCheckpointTestAccess::observe(m,[&](const char* phase){if(!fault&&std::string(phase)==(published?"control-catalog-written":"temporary-flushed")){fault=true;throw std::runtime_error("Owned CLI admission save reply fault");}});try{returned=m.receive(f.message);}catch(...){failed=true;}CatalogCheckpointTestAccess::observe(m,{});
   check(fault&&failed==!published,"Only unpublished CLI acceptance fails the caller");check(m.snapshot()==Json::parse(readText(m.root/L"state.json")),"CLI live jobs agree with the actually accepted catalog");check(f.original->data==original&&fileHash(f.saved)==f.hash,"CLI admission preserves original metadata and saved bytes");
   if(!published){check(!returned&&m.snapshot()==before&&CatalogCheckpointTestAccess::presentations(m)==presentations,"Rejected CLI save restores prior membership and presentation ownership");}
   else{
    check(returned&&m.storageError.empty(),"Accepted CLI save returns its actual row and clears its own stale reply error");
    if(profile<4){check(m.jobs.size()==2&&returned!=f.original,"Accepted New and Ask duplicate commands retain their exact added row");check(str(returned->data,"Status")== (profile==3?"Awaiting duplicate choice":profile==1?"Paused":profile==2?"Queued":"Awaiting confirmation"),"CLI silent, paused and duplicate confirmation choices survive reconciliation");}
    else{check(returned==f.original&&m.jobs.size()==1,"Existing CLI acceptance reuses its exact original without another row");check(CatalogCheckpointTestAccess::presentations(m)==presentations+2,"Accepted Existing CLI command retains both existing and pending presentation references");}
   }
   if(profile==7)check(CatalogCheckpointTestAccess::hangups(m)==(published?1:0),"CLI hangup is armed only after accepted non-overwrite admission");
   m.save();check(m.snapshot()==Json::parse(readText(m.root/L"state.json")),"Later saving cannot erase the accepted CLI result");cases.push_back({{"profile",profile},{"published",published},{"failed",failed}});m.stop();
  }
  for(int profile:{0,1,3,4})for(const char* phase:{"temporary-flushed","control-catalog-written"}){
   auto folder=root/wide("cut-"+std::to_string(profile)+"-"+phase);Fixture f;Json before;{Manager m(folder/L"state");f=seed(m,folder,profile);atomicText(folder/L"message.json",f.message.dump(),false);m.stop();before=Json::parse(readText(m.root/L"state.json"));}
   check(cut(folder,profile,phase)==197,"Owned CLI child exits at the real pre/post catalog publication boundary");const bool accepted=std::string(phase)=="control-catalog-written";auto disk=Json::parse(readText(folder/L"state/state.json"));check(disk.at("Downloads").size()==(accepted&&profile<4?2:1),"Fresh disk state contains the complete old or accepted CLI membership");if(!accepted)check(disk==before,"Unpublished CLI process loss preserves the exact previous disk catalog");auto normalized=disk;for(auto& row:normalized["Downloads"]){row["ConfirmationPending"]=false;if(str(row,"Status")=="Awaiting confirmation")row["Status"]="Paused";}{Manager reopened(folder/L"state");check(reopened.jobs.size()==disk.at("Downloads").size()&&fileHash(f.saved)==f.hash,"Fresh native load retains catalog membership and every original byte");check(reopened.snapshot()==normalized,"Fresh CLI load changes only the established startup confirmation normalization");reopened.stop();}cuts.push_back({{"profile",profile},{"phase",phase},{"accepted",accepted}});
  }
  {auto folder=root/L"nested";Manager m(folder/L"state");auto f=seed(m,folder,0);auto before=Json::parse(readText(m.root/L"state.json"));CatalogCheckpointTestAccess::staging(m,true);auto staged=m.receive(f.message);check(staged&&m.jobs.size()==2&&Json::parse(readText(m.root/L"state.json"))==before,"Nested CLI admission remains staged under its containing owner");CatalogCheckpointTestAccess::staging(m,false);m.jobs.pop_back();m.save();m.stop();}
  {auto folder=root/L"actual-transfer";Manager m(folder/L"state");auto f=seed(m,folder,2);WSADATA sockets{};if(WSAStartup(MAKEWORD(2,2),&sockets))throw std::runtime_error("Owned CLI origin initialization failed");struct Cleanup{~Cleanup(){WSACleanup();}}cleanup;TransferFixture origin(32768,0,0);f.message["url"]=origin.url("/good");auto job=m.receive(f.message);check(origin.requests==0&&str(job->data,"Status")=="Queued","Silent CLI admission itself issues no speculative network request");CatalogCheckpointTestAccess::start(m,job);const auto deadline=GetTickCount64()+15000;for(;;){bool complete;{Lock lock(m.mutex);complete=str(job->data,"Status")=="Complete";}if(complete||GetTickCount64()>deadline)break;m.tick();Sleep(10);}m.stop();auto expected=folder/L"expected.bin";origin.expected(expected);check(str(job->data,"Status")=="Complete"&&readText(job->target())==readText(expected)&&str(job->data,"Sha256")==fileHash(expected),"Accepted silent CLI job downloads every local byte and exact final hash");}
 }catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"cases",cases},{"processLossCases",cuts},{"error",error},{"scope","Canonical non-overwrite CLI publication, live Existing presentation, nested staging, process exits and a complete local transfer. Automatic Replace journal and installed UI timing are separate."}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
