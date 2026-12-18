#include "NativeAcknowledgementBinding.hpp"
#include "fixtures/AcknowledgementBindingReference11_19.hpp"
#include <cstdlib>
#include <new>
#include <iostream>
// Count requested allocations only within the synchronous helper call. Fixture
// construction, result serialization, IO and timer calls are outside the gate.
static thread_local bool recording=false;
static thread_local uint64_t allocationCount=0,allocationBytes=0;
void* operator new(size_t n){if(void* p=std::malloc(n?n:1)){if(recording){++allocationCount;allocationBytes+=n;}return p;}throw std::bad_alloc();}
void* operator new[](size_t n){return ::operator new(n);}
void operator delete(void* p)noexcept{std::free(p);}
void operator delete[](void* p)noexcept{std::free(p);}
void operator delete(void* p,size_t)noexcept{std::free(p);}
void operator delete[](void* p,size_t)noexcept{std::free(p);}
using namespace udm;
struct Measurement{uint64_t allocations=0,bytes=0;double microseconds=0;bool value=false;};
template<class F>static Measurement measure(F f){
 LARGE_INTEGER frequency{},start{},end{};QueryPerformanceFrequency(&frequency);allocationCount=allocationBytes=0;QueryPerformanceCounter(&start);recording=true;bool result=false;
 try{result=f();}catch(...){recording=false;throw;}recording=false;QueryPerformanceCounter(&end);return {allocationCount,allocationBytes,1e6*double(end.QuadPart-start.QuadPart)/double(frequency.QuadPart),result};
}
static Json describe(const Measurement& m){return {{"allocations",m.allocations},{"allocatedBytes",m.bytes},{"microseconds",m.microseconds},{"value",m.value}};}
struct Restore{Manager& manager;Json original;explicit Restore(Manager& m):manager(m),original(m.state){}~Restore(){manager.jobs.clear();manager.state.swap(original);}};
static ReferenceEntry entry(size_t bytes){ReferenceEntry e;e.job=std::string(32,'a');e.original={{"Schema",2},{"Operation",std::string(32,'b')},{"Candidate",e.job},{"Original",""},{"Choice","Cancel"},{"CandidateRemoved",true},{"RememberRequested",false},{"NativeAcknowledged",false},{"RetiredCandidate",std::string(bytes,'R')},{"PresentationBindings","bindings"}};e.receipt=e.original;e.receipt["NativeAcknowledged"]=true;e.receipt["NativeAckOperation"]=std::string(32,'b');return e;}
static JobPtr historyJob(size_t payload=4096){return std::make_shared<Job>(Json{{"Id",guid()},{"FileName","history.bin"},{"Comment",std::string(payload,'H')}});}
static void seed(Manager& m,const ReferenceEntry& e,size_t history=0){m.state["Schema"]=2;m.state["DuplicateDecisions"]={{e.job,e.original}};for(size_t n=0;n<history;++n){auto j=historyJob();j->video=historyJob();m.jobs.push_back(j);}}
template<class F>static bool accepts(F f){try{f();return true;}catch(const std::exception&){return false;}}
int wmain(int argc,wchar_t** argv){
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);Json checks=Json::array(),interpretations=Json::array(),measurements=Json::array();std::string error;auto check=[&](bool ok,const char* name){checks.push_back({{"passed",ok},{"message",name}});if(!ok)throw std::runtime_error(name);};
 try{
  for(const std::string scenario:{"pending","large-history","acknowledged-id","acknowledged-presentation","acknowledged-unreferenced","unknown-captures","unknown-id","unknown-presentation","unknown-live-id","stale-serialized-rows","live-candidate","nested-candidate-only","classic-state","future-schema","invalid-settings","invalid-queues","changed-operation","missing-serialized-rows","invalid-serialized-rows","future-decision","invalid-nested-job","missing-schema"}){
   Manager m(root/wide(scenario));Restore restore(m);auto e=entry(256);seed(m,e,scenario=="large-history"?128:1);
   if(scenario.find("acknowledged")==0||scenario.find("unknown")==0){m.state["DuplicateDecisions"][e.job]=e.receipt;if(scenario=="acknowledged-id")m.state["BrowserCaptures"]["historical"]={{"id",e.job}};if(scenario=="acknowledged-presentation")m.state["BrowserCaptures"]["historical"]={{"presentation",{{"id",e.job}}}};if(scenario=="unknown-captures")m.state["BrowserCaptures"]=Json::array();if(scenario=="unknown-id")m.state["BrowserCaptures"]["unknown"]={{"id",1}};if(scenario=="unknown-presentation")m.state["BrowserCaptures"]["unknown"]={{"presentation",Json::object()}};if(scenario=="unknown-live-id")m.jobs.front()->data["Id"]=2;}
   if(scenario=="stale-serialized-rows")m.state["Downloads"]=Json::array({{{"Id",e.job}}});if(scenario=="live-candidate")m.jobs.front()->data["Id"]=e.job;if(scenario=="nested-candidate-only")m.jobs.front()->video=std::make_shared<Job>(Json{{"Id",e.job}});if(scenario=="classic-state")m.state["Schema"]=1;if(scenario=="future-schema")m.state["Schema"]=static_cast<int>(CatalogFormat::GroupedSourceRetirement)+1;if(scenario=="invalid-settings")m.state["Settings"]=0;if(scenario=="invalid-queues")m.state.erase("Queues");if(scenario=="changed-operation")m.state["DuplicateDecisions"][e.job]["Operation"]=std::string(32,'c');if(scenario=="missing-serialized-rows")m.state.erase("Downloads");if(scenario=="invalid-serialized-rows")m.state["Downloads"]=9;if(scenario=="future-decision")m.state["DuplicateDecisions"][std::string(32,'d')]={{"Schema",3},{"RetiredCandidate","future"}};if(scenario=="invalid-nested-job"){m.jobs.front()->video=historyJob();m.jobs.front()->video->data=Json::array();}if(scenario=="missing-schema")m.state.erase("Schema");
   const bool old=accepts([&]{legacyValidate(m,e);}),current=accepts([&]{Lock lock(m.mutex);NativeAcknowledgementBinding::validate(m,e.original,e.receipt);});check(old==current,"Borrowed live binding matches qualified snapshot-path interpretation");interpretations.push_back({{"scenario",scenario},{"referenceAccepted",old},{"currentAccepted",current}});
  }
  for(size_t history:{size_t(0),size_t(128),size_t(1024)})for(size_t bytes:{size_t(64),size_t(4*1024*1024+23)}){
   Manager m(root/wide("measure-"+std::to_string(history)+"-"+std::to_string(bytes)));Restore restore(m);auto e=entry(bytes);seed(m,e,history);Measurement old,current;{Lock lock(m.mutex);old=measure([&]{return legacyValidate(m,e);});current=measure([&]{return NativeAcknowledgementBinding::validate(m,e.original,e.receipt)==NativeAcknowledgementBinding::Phase::Pending;});}
   check(old.value&&current.value,"Both measured paths retain exact pending operation semantics");check(current.allocations==0&&current.bytes==0,"Borrowed acknowledgement binding copies no payload and requests no ordinary allocation");check(old.allocations>current.allocations&&old.bytes>current.bytes,"Qualified snapshot path reproduces allocation work removed by borrowed binding");measurements.push_back({{"historyRows",history},{"nestedTrackRows",history},{"protectedRetiredBytes",bytes},{"reference",describe(old)},{"current",describe(current)}});
  }
 }catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"interpretations",interpretations},{"measurements",measurements},{"error",error},{"scope","Same-cohort qualified 11.19 helper plus unchanged Manager snapshot versus borrowed live acknowledgement binding. Ordinary C++ allocation attribution inside the model lock; not full acknowledgement/save latency or installed UI/IDM timing."}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
