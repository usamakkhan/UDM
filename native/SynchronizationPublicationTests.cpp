#include "Core.hpp"
#include "DuplicateChoicePersistence.hpp"
#include "PublicationOwnership.hpp"
#include "TransferFixture.hpp"
#include <iostream>
using namespace udm;
namespace udm {struct CatalogCheckpointTestAccess {
 static void observe(Manager& m,std::function<void(const char*)> f){Lock lock(m.mutex);m.catalogCheckpoint=std::move(f);}
 static void start(Manager& m,const JobPtr& j){Lock lock(m.mutex);m.startSynchronization(j);}
};}
struct Seed {JobPtr original;fs::path bytes,unrelated;std::string hash,unrelatedHash;};
static Seed seed(Manager& m,const fs::path& root,const std::string& url,bool missing){
 auto settings=m.state["Settings"];settings["DownloadFolder"]=utf8((root/L"files").wstring());settings["CategoryFolders"]=false;settings["Connections"]=1;settings["Retries"]=0;settings["ProxyMode"]="Connect directly";settings["PrefetchFileInfo"]=false;m.setSettings(settings);
 Seed s;s.original=m.add(url,"","original.bin","Main queue",true);s.original->data["Status"]="Complete";s.original->data["QueueMember"]=true;s.original->data["QueueOrigin"]=true;s.original->data["QueueAttempts"]=2;s.original->data["IndividualStart"]=false;s.original->data["Description"]="Keep exact synchronization metadata";s.original->data["LimitKbps"]=0;s.original->data["ETag"]="\"old-version\"";s.original->data["Size"]=3;s.original->data["Received"]=3;
 s.bytes=missing?m.root/L"parts"/wide(s.original->id())/L"0000.part":s.original->target();fs::create_directories(s.bytes.parent_path());atomicText(s.bytes,"old",false);s.hash=fileHash(s.bytes);s.original->data["Sha256"]=s.hash;if(missing)s.original->data["PartsFolder"]=utf8(s.bytes.parent_path().wstring());
 s.unrelated=root/L"unrelated.bin";atomicText(s.unrelated,"untouched",false);s.unrelatedHash=fileHash(s.unrelated);m.state["BrowserCaptures"]["original"]={{"protocol",2},{"status","accepted"},{"id",s.original->id()},{"presentation",{{"id",s.original->id()},{"kind","download"}}}};m.save();return s;
}
static JobPtr reservation(Manager& m){for(auto& j:m.jobs)if(str(j->data,"Status")=="Downloading"&&(yes(j->data,"SynchronizationReplacement")||yes(j->data,"SynchronizationRestoration")))return j;return {};}
int wmain(int argc,wchar_t** argv){
 if(argc!=2&&argc!=3)return 2;const bool legacy=argc==3;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);WSADATA sockets{};if(WSAStartup(MAKEWORD(2,2),&sockets))return 4;CoInitializeEx(nullptr,COINIT_MULTITHREADED);
 Json checks=Json::array(),cases=Json::array();std::string error;auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{
  for(bool missing:{false,true})for(bool published:{false,true}){
   const auto folder=root/wide(std::string(missing?"restoration":"replacement")+(published?"-published":"-rejected"));TransferFixture origin(32768,0,0);auto owner=std::make_unique<Manager>(folder/L"state");auto& m=*owner;const auto s=seed(m,folder,origin.url("/good"),missing);auto other=m.add("https://example.invalid/other.bin","","other.bin","Main queue",true);auto independent=m.offerDownload("https://example.invalid/other.bin","","other.bin","Main queue",true);
   std::unique_lock model(m.mutex);PublicationOwnership ownership(m,{independent},{independent->target()});ownership.beginCommit();std::optional<DuplicateChoicePersistence::Lease> removal{DuplicateChoicePersistence::removal(m,independent,DuplicateRemovalPlan::Choice::Cancel,false)};model.unlock();
   std::atomic_bool fault=false;bool armed=false;Json acceptedSnapshot;std::string admitted;
   CatalogCheckpointTestAccess::observe(m,[&](const char* phase){const std::string p=phase;if(p=="snapshot-prepared"&&!fault){if(auto j=reservation(m)){armed=true;admitted=j->id();}}if(armed&&!fault&&p==(published?"duplicate-choice-catalog-written":"temporary-flushed")){fault=true;if(published)acceptedSnapshot=Json::parse(readText(m.root/L"state.json"));throw std::runtime_error("Owned synchronization reservation reply loss");}});
   CatalogCheckpointTestAccess::start(m,s.original);const auto deadline=GetTickCount64()+20000;bool finished=false;
   do{{Lock lock(m.mutex);finished=!m.isActive(s.original);if(finished)for(auto j:m.jobs)if(j!=independent&&m.isActive(j))finished=false;}if(!finished)Sleep(10);}while(!finished&&GetTickCount64()<deadline);
   check(finished,"Synchronization worker finishes within its bounded native observation");CatalogCheckpointTestAccess::observe(m,{});const bool containing=removal->resolve();if(containing)removal->install(m,independent);ownership.release();m.stop();m.save();check(containing,"Independent removal is eventually published without granting reservation acceptance");check(fault&&!admitted.empty(),"Fault occurs only at the real complete synchronization reservation save");
   const bool accepted=published&&!legacy;JobPtr selected;for(auto j:m.jobs)if(j->id()==admitted)selected=j;
   check(fileHash(s.unrelated)==s.unrelatedHash,"Synchronization reconciliation preserves unrelated bytes");
   check(m.snapshot()==Json::parse(readText(m.root/L"state.json")),"Final live and saved catalogs agree after reservation reconciliation");
   if(published){bool stored=false;for(const auto& row:acceptedSnapshot.at("Downloads"))if(str(row,"Id")==admitted)stored=str(row,"Status")=="Downloading"&&yes(row,missing?"SynchronizationRestoration":"SynchronizationReplacement")&&str(row,"Description")=="Keep exact synchronization metadata";check(stored,"The failed reply follows actual publication of the complete reservation");}
   if(accepted){
    check(selected&&str(selected->data,"Status")=="Complete","Published reservation retains exact identity through complete transfer");
    const auto expected=folder/L"expected.bin";origin.expected(expected);check(readText(selected->target())==readText(expected)&&str(selected->data,"Sha256")==fileHash(expected),"Accepted synchronization downloads every byte and exact final SHA-256");
    check(str(selected->data,"Description")=="Keep exact synchronization metadata"&&num(selected->data,"QueueAttempts")==2&&yes(selected->data,"QueueOrigin")&&yes(selected->data,"SuppressCompletionDialog"),"Accepted transfer retains its original metadata, queue retry budget and presentation intent");
    check(str(selected->data,"SyncStatus")== (missing?"Restored missing file":"Updated; previous version retained"),"Synchronization records the correct completed restoration or replacement outcome");
    if(missing)check(selected==s.original&&!fs::exists(s.bytes),"Accepted restoration keeps original identity and retires old partial bytes");else check(selected!=s.original&&fileHash(s.original->target())==s.hash,"Accepted replacement preserves the exact previous completed file");
   }else{
    check(m.jobs.size()==2&&m.jobs.front()==s.original&&str(s.original->data,"Status")=="Complete","Rejected or legacy lost-reply reservation creates no accepted synchronization record");
    check(fileHash(s.bytes)==s.hash,"Unaccepted synchronization preserves original complete or partial bytes");
    check(!yes(s.original->data,"SynchronizationRestoration")&&!yes(s.original->data,"SynchronizationReplacement")&&str(s.original->data,"SyncStatus").find("Check failed:")==0,"Unaccepted reservation reports failure instead of claiming updated bytes");
   }
   const auto disk=Json::parse(readText(m.root/L"state.json"));const auto expectedJobs=m.jobs.size();removal.reset();model.release();owner.reset();{Manager reopened(folder/L"state");check(reopened.jobs.size()==expectedJobs,"Fresh startup retains exact accepted or rejected synchronization membership");if(accepted){JobPtr copy;for(auto j:reopened.jobs)if(j->id()==admitted)copy=j;check(copy&&str(copy->data,"Status")=="Complete"&&fileHash(copy->target())==str(copy->data,"Sha256"),"Fresh startup preserves complete accepted bytes and digest");}reopened.stop();}
   cases.push_back({{"missingDestination",missing},{"published",published},{"accepted",accepted},{"legacyReproduced",published&&legacy}});
  }
 }catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"cases",cases},{"error",error},{"reproduced",legacy},{"scope","Native synchronization reservation publication, real loopback transfer, old-file preservation and fresh startup. No installed browser, IDM timing or physical power-loss acceptance."}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";CoUninitialize();WSACleanup();return error.empty()?0:1;
}
