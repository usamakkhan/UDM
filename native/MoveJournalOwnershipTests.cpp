#include "Core.hpp"
#include "PublicationOwnership.hpp"
#include <future>
#include <iostream>
namespace udm {struct CatalogCheckpointTestAccess {static void observe(Manager& m,std::function<void(const char*)> f){Lock lock(m.mutex);m.catalogCheckpoint=std::move(f);}static bool closing(Manager& m){Lock lock(m.mutex);return m.stopping;}};}
using namespace udm;
#ifdef UDM_MOVE_OWNER_PRIOR
static constexpr bool prior=true;
#else
static constexpr bool prior=false;
#endif
struct MoveGate {
 std::promise<void> entered,released;std::shared_future<void> ready=entered.get_future().share(),wait=released.get_future().share();std::atomic_bool held=false,unlocked=false;
 void hold(){if(!held.exchange(true)){entered.set_value();if(wait.wait_for(std::chrono::seconds(10))!=std::future_status::ready)throw std::runtime_error("Move gate deadline");}}
 void release(){if(!unlocked.exchange(true))released.set_value();}~MoveGate(){release();}
};
int wmain(int argc,wchar_t** argv){if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);Json checks=Json::array(),cases=Json::array();std::string error;const auto check=[&](bool ok,const char* label){checks.push_back({{"name",label},{"passed",ok}});if(!ok)throw std::runtime_error(label);};
 try{for(const std::string mode:{"source","journal","destination","cancel","rollback","case-only"}){
  auto folder=root/wide(mode);Manager m(folder/L"state");auto job=m.add("https://example.invalid/saved.bin",utf8((folder/L"files").wstring()),"saved.bin","Main queue",true);auto source=job->target(),dest=folder/L"files"/(mode=="case-only"?L"SAVED.bin":L"moved.bin"),journal=m.root/L"file-operation.json";atomicText(source,"owned move bytes",false);const auto digest=fileHash(source);job->data["Status"]="Complete";job->data["Size"]=16;job->data["Received"]=16;job->data["Sha256"]=digest;m.save();bool injected=false;
  if(mode=="rollback")CatalogCheckpointTestAccess::observe(m,[&](const char* stage){if(std::string_view(stage)=="snapshot-prepared"&&!injected){injected=true;throw std::runtime_error("Owned catalog-save interruption");}});
  const auto phase=mode=="source"?RelocationPhase::VerifyingSource:(mode=="destination"||mode=="rollback")?RelocationPhase::VerifyingDestination:RelocationPhase::Moving;
  auto gate=std::make_shared<MoveGate>();Cancel cancellation;auto moving=std::async(std::launch::async,[&]{try{m.relocate(job,dest,&cancellation,[&](const RelocationProgress& progress){if(progress.phase==phase)gate->hold();});return std::string{};}catch(const std::exception& e){return std::string(e.what());}});
  // Release before the async future joins, including assertion failures.
  struct Release {std::shared_ptr<MoveGate> gate;~Release(){gate->release();}} release{gate};
  check(gate->ready.wait_for(std::chrono::seconds(5))==std::future_status::ready,"Actual Move/Rename reaches its detached filesystem phase");
  {Lock lock(m.mutex);auto inspection=PublicationOwnership::discovery(m);const bool owns=PublicationOwnership::owned(m,job),idle=PublicationOwnership::idle(m),isolated=inspection.isolatedDiscovery();
   check(owns==!prior&&!idle&&isolated==prior,prior?"Prior actual move is absent from publication ownership and admits isolated discovery":"Actual move owns its job and prevents detached inspection from claiming isolation");
   check(PublicationOwnership::reserved(m,source)==!prior&&PublicationOwnership::reserved(m,dest)==!prior&&PublicationOwnership::reserved(m,journal)==!prior,prior?"Prior move leaves source, destination and journal outside publication reservations":"Move reserves source, destination and journal throughout detached work");
   check(!prior?PublicationOwnership::requiresDirectory(m,journal.parent_path()):!PublicationOwnership::requiresDirectory(m,journal.parent_path()),"Journal parent protection follows the actual move ownership lifetime");
  }
  check((mode=="source")?!fs::exists(journal):fs::exists(journal),"Gate distinguishes pre-journal preparation from durable journal phases");
  if(mode=="cancel")cancellation.stop=true;gate->release();check(moving.wait_for(std::chrono::seconds(10))==std::future_status::ready,"Move joins after its gate opens");const auto failure=moving.get();CatalogCheckpointTestAccess::observe(m,{});
  const bool reverted=mode=="cancel"||mode=="rollback";check(reverted?!failure.empty():failure.empty(),"Success, cancellation and injected save rollback have expected outcomes");
  check(fileHash(job->target())==digest&&job->target()==(reverted?source:dest)&&!fs::exists(journal)&&(mode!="rollback"||injected),"Exact bytes and catalog path survive publication, cancellation or rollback without an orphan journal");
  {Lock lock(m.mutex);check(!m.isActive(job)&&PublicationOwnership::idle(m)&&!PublicationOwnership::reserved(m,source)&&!PublicationOwnership::reserved(m,dest)&&!PublicationOwnership::reserved(m,journal),"All job, path and journal ownership is released on every exit");}
  check(Json::parse(readText(m.root/L"state.json"))["Downloads"][0]["FileName"]==job->data["FileName"],"Persisted catalog agrees with the verified final path");m.stop();cases.push_back({{"mode",mode},{"priorMissingOwner",prior}});
 }
 {auto folder=root/L"open-failure";Manager m(folder/L"state");auto job=m.add("https://example.invalid/locked.bin",utf8((folder/L"files").wstring()),"locked.bin","Main queue",true);const auto source=job->target(),dest=folder/L"files/moved.bin";atomicText(source,"open failure bytes",false);const auto digest=fileHash(source);job->data["Status"]="Complete";m.save();std::string failure;
  {Handle blocker(CreateFileW(source.c_str(),GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,nullptr,OPEN_EXISTING,0,nullptr));check(bool(blocker),"Open-failure fixture keeps a writer open on its own saved file");try{m.relocate(job,dest);}catch(const std::exception& e){failure=e.what();}}
  check(failure.find("protected move")!=std::string::npos,"A denied source lease fails after move ownership enrollment");
  check(job->target()==source&&fileHash(source)==digest&&!fs::exists(dest)&&!fs::exists(m.root/L"file-operation.json"),"Failed source open preserves bytes and path without creating a journal");
  {Lock lock(m.mutex);check(PublicationOwnership::idle(m)&&!m.isActive(job),"Source-open failure releases both publication and active bookkeeping");}
  check(Json::parse(readText(m.root/L"state.json"))["Downloads"][0]["FileName"]==job->data["FileName"],"Source-open failure leaves the physical catalog unchanged");m.stop();cases.push_back({{"mode","open-failure"},{"priorMissingOwner",false}});
 }
 {auto folder=root/L"shutdown";Manager m(folder/L"state");auto job=m.add("https://example.invalid/shutdown.bin",utf8((folder/L"files").wstring()),"shutdown.bin","Main queue",true);const auto source=job->target(),dest=folder/L"files/moved.bin";atomicText(source,"shutdown move bytes",false);const auto digest=fileHash(source);job->data["Status"]="Complete";m.save();auto gate=std::make_shared<MoveGate>();std::future<std::string> stopping;
  auto moving=std::async(std::launch::async,[&]{try{m.relocate(job,dest,nullptr,[&](const RelocationProgress& progress){if(progress.phase==RelocationPhase::VerifyingSource)gate->hold();});return std::string{};}catch(const std::exception& e){return std::string(e.what());}});
  struct Release {std::shared_ptr<MoveGate> gate;~Release(){gate->release();}} release{gate};
  check(gate->ready.wait_for(std::chrono::seconds(5))==std::future_status::ready,"Shutdown fixture reaches actual detached move preparation");
  {Lock lock(m.mutex);check(PublicationOwnership::owned(m,job)&&m.isActive(job),"Actual move holds both registered ownership and managed cancellation before stop");}
  stopping=std::async(std::launch::async,[&]{try{m.stop();return std::string{};}catch(const std::exception& e){return std::string(e.what());}});
  const auto until=GetTickCount64()+3000;while(!CatalogCheckpointTestAccess::closing(m)&&GetTickCount64()<until)Sleep(1);
  check(CatalogCheckpointTestAccess::closing(m),"Stop is admitted while actual move work is gated");
  check(stopping.wait_for(std::chrono::milliseconds(30))==std::future_status::timeout,"Stop waits for the actual move instead of returning with registered work alive");gate->release();
  check(moving.wait_for(std::chrono::seconds(5))==std::future_status::ready&&stopping.wait_for(std::chrono::seconds(5))==std::future_status::ready,"Cancelled move and shutdown both join after the gate opens");
  check(!moving.get().empty()&&stopping.get().empty(),"Shutdown cancels preparation and completes its final catalog barrier");
  check(job->target()==source&&fileHash(source)==digest&&!fs::exists(dest)&&!fs::exists(m.root/L"file-operation.json"),"Shutdown preserves the saved bytes and original location without an orphan journal");
  {Lock lock(m.mutex);check(PublicationOwnership::idle(m)&&!m.isActive(job),"Shutdown leaves no publication or active-job ownership behind");}cases.push_back({{"mode","shutdown"},{"priorMissingOwner",false}});
 }
 }catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"cases",cases},{"prior",prior},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
