#include "BatchPublicationFixture.hpp"
#include "PublicationOwnership.hpp"
#include <iostream>
namespace udm {struct CatalogCheckpointTestAccess {static void observe(Manager& m,std::function<void(const char*)> f){Lock lock(m.mutex);m.catalogCheckpoint=std::move(f);}};}
using namespace udm;
#ifdef UDM_RESTART_OWNER_PRIOR
static constexpr bool prior=true;
#else
static constexpr bool prior=false;
#endif
static size_t receipts(Manager& m){size_t n=0;auto p=m.root/L"restarts";if(fs::exists(p))for(auto& e:fs::directory_iterator(p))if(e.path().extension()==L".json")++n;return n;}
static DWORD cut(const fs::path& root){wchar_t exe[32768];auto size=GetModuleFileNameW(nullptr,exe,32768);auto line=quote(std::wstring(exe,size))+L" --cut "+quote(root.wstring());STARTUPINFOW si{};si.cb=sizeof(si);PROCESS_INFORMATION pi{};if(!CreateProcessW(exe,line.data(),nullptr,nullptr,FALSE,CREATE_NO_WINDOW,nullptr,nullptr,&si,&pi))throw std::runtime_error("Cannot start owned restart child");Handle process(pi.hProcess),thread(pi.hThread);if(WaitForSingleObject(process.h,15000)!=WAIT_OBJECT_0)throw std::runtime_error("Inspect live restart child "+std::to_string(pi.dwProcessId));DWORD code=0;GetExitCodeProcess(process.h,&code);return code;}
int wmain(int argc,wchar_t** argv){if(argc==3&&std::wstring(argv[1])==L"--cut"){Manager m(fs::absolute(argv[2])/L"state");DownloadQueueChoice choice;choice.name="Main queue";std::vector<BatchDownloadEntry> entries{{str(m.jobs.front()->data,"Url"),str(m.jobs.front()->data,"Folder"),str(m.jobs.front()->data,"FileName"),"Restart cut",{}}};CatalogCheckpointTestAccess::observe(m,[&](const char* phase){if(std::string_view(phase)=="restart-journal-written"){TerminateProcess(GetCurrentProcess(),197);ExitProcess(198);}});m.offerDownloadBatch(entries,choice.name,true,"Other",&choice);return 9;}
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);Json checks=Json::array(),cases=Json::array(),cuts=Json::array();std::string error;const auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{for(const std::string mode:{"healthy","repeat","pre","post","journal"}){if(prior&&mode=="journal")continue;auto folder=root/wide(mode);Manager m(folder/L"state");auto f=batchPublicationFixture(m,folder,"restart");if(mode=="repeat")for(int i=1;i<3;++i)f.entries.push_back(f.entries.front());bool injected=false,failed=false;unsigned written=0,marked=0,ready=0;
 CatalogCheckpointTestAccess::observe(m,[&](const char* phase){const std::string_view p=phase;if(p=="restart-journal-written"||p=="restart-chain-marked"||p=="restart-cleanup-ready"){
  if(p=="restart-journal-written")++written;if(p=="restart-chain-marked")++marked;if(p=="restart-cleanup-ready")++ready;
  check(PublicationOwnership::idle(m)==prior,prior?"Prior canonical restart recovery is absent from runtime ownership":"Actual restart journal/recovery lifetime is registered before its observed IO boundary");
  auto inspection=PublicationOwnership::discovery(m);check(inspection.isolatedDiscovery()==prior,prior?"Prior recovery permits an isolated discovery claim during its actual work":"An independent discovery cannot claim isolation while actual restart work remains enrolled");
  check(PublicationOwnership::destinations(m).empty()&&!PublicationOwnership::owned(m,f.original),"Discovery lifetime invents no saved job/path ownership or catalog record");
 }
 if(!injected&&((mode=="pre"&&p=="temporary-flushed")||(mode=="post"&&p=="control-catalog-written")||(mode=="journal"&&p=="restart-journal-written"))){injected=true;throw std::runtime_error("Owned restart lifetime interruption");}});
 std::vector<JobPtr> returned;try{returned=acceptBatch(m,f);}catch(...){failed=true;}CatalogCheckpointTestAccess::observe(m,{});const bool accepted=mode!="pre"&&mode!="journal";const unsigned depth=mode=="repeat"?3:1;
 check(failed==!accepted&&(accepted?returned.size()==depth:returned.empty())&&((mode=="healthy"||mode=="repeat")||injected),"Acceptance, rejection and lost accepted reply preserve the original batch disposition");
 check(m.snapshot()==Json::parse(readText(m.root/L"state.json"))&&fileHash(f.untouched)==f.untouchedDigest&&(accepted?!fs::exists(f.bytes):(fs::exists(f.bytes)&&fileHash(f.bytes)==f.digest))&&receipts(m)==0,"Settled restart retains exact accepted/restored state and the correct old-byte outcome");
 check(PublicationOwnership::idle(m)&&PublicationOwnership::destinations(m).empty()&&!m.isActive(f.original),"Every restart success or exception releases all of its discovery lifetimes");
 check(written==(prior?0:depth)&&marked==(accepted?depth:0)&&ready==(mode=="journal"?0u:1u),"Generation, marker and cleanup observations cover exactly the expected durable path");m.stop();cases.push_back({{"mode",mode},{"written",written},{"marked",marked},{"ready",ready},{"accepted",accepted}});
 }
 {Manager m(root/L"unchanged-pass");fs::create_directories(m.root/L"restarts");auto unknown=m.root/L"restarts/unknown.json";atomicText(unknown,"{unknown receipt",false);const auto before=m.snapshot();
  {Lock lock(m.mutex);auto inspection=PublicationOwnership::discovery(m);check(inspection.isolatedDiscovery(),"An independent discovery starts uncontested before canonical recovery");m.recoverRestarts();check(inspection.isolatedDiscovery()==prior,prior?"Prior recovery can start and end unnoticed by an overlapping discovery":"Completed recovery invalidates an overlapping discovery even with unchanged model state");check(m.snapshot()==before&&readText(unknown)=="{unknown receipt","Uninspectable receipt and catalog remain unchanged during the transient recovery pass");}
  check(PublicationOwnership::idle(m),"Transient recovery and independent inspection release only their own lifetimes");m.stop();}
 if(!prior){auto folder=root/L"cut";BatchPublicationFixture f;Json before;{Manager m(folder/L"state");f=batchPublicationFixture(m,folder,"restart");f.original->data["ConfirmationPending"]=false;m.save();m.stop();before=Json::parse(readText(m.root/L"state.json"));}
 check(cut(folder)==197,"Owned process exits after the real journal write and before live generation adoption");
 check(Json::parse(readText(folder/L"state/state.json"))==before&&fileHash(f.bytes)==f.digest,"Pre-adoption process loss preserves the exact accepted predecessor and its bytes");
 {Manager m(folder/L"state");check(m.snapshot()==before&&fileHash(f.bytes)==f.digest&&fileHash(f.untouched)==f.untouchedDigest&&receipts(m)==0,"Fresh recovery rejects the draft journal without retiring predecessor bytes");check(PublicationOwnership::idle(m),"A fresh process retains no stale runtime lifetime from the exited writer");m.stop();}cuts.push_back({{"phase","restart-journal-written"},{"accepted",false}});
 {Manager m(root/L"stopped");m.stop();bool called=false;CatalogCheckpointTestAccess::observe(m,[&](const char*){called=true;});const auto before=m.snapshot();m.recoverRestarts();check(!called&&m.snapshot()==before,"A closed manager does not admit a new restart recovery pass");check(PublicationOwnership::idle(m),"Closed-manager recovery leaves no discovery lifetime behind");CatalogCheckpointTestAccess::observe(m,{});}
 }
 }catch(const std::exception& e){error=e.what();}
 const bool passed=error.empty()&&std::all_of(checks.begin(),checks.end(),[](const Json& c){return yes(c,"passed");});
 atomicText(root/L"results.json",Json{{"passed",passed},{"checks",checks},{"cases",cases},{"processLossCases",cuts},{"prior",prior},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return passed?0:1;
}
