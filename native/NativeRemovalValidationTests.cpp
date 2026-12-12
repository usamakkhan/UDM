#ifdef UDM_REMOVAL_VALIDATION_BASELINE
#include "LegacyNativeDuplicateOutcome.hpp"
#include "LegacyCatalogFormat.hpp"
#else
#include "NativeDuplicateOutcome.hpp"
#include "CatalogFormat.hpp"
#endif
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
int wmain(int argc,wchar_t** argv){
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);Json checks=Json::array(),cases=Json::array(),measurements=Json::array();std::string error;
 const auto check=[&](bool ok,const char* message){checks.push_back({{"passed",ok},{"message",message}});if(!ok)throw std::runtime_error(message);};
 try{
  const std::string id(32,'a'),operation(32,'b'),original(32,'c');
  const auto make=[&](bool existing,size_t bytes){Json row={{"Schema",2},{"Operation",operation},{"Candidate",id},{"Original",existing?original:""},{"Choice",existing?"Existing":"Cancel"},{"CandidateRemoved",true},{"RememberRequested",false},{"NativeAcknowledged",false},{"RetiredCandidate",std::string(bytes,'R')},{"PresentationBindings",std::string(bytes/8+1,'P')}};if(existing)row["OriginalBinding"]=std::string(bytes/2+1,'O');return row;};
  const auto verify=[&](const Json& row,bool valid,bool pending,const char* label){const bool v=nativeRemovalOutcome(row,id),p=nativeDuplicateOutcomePending(row,id);check(v==valid&&p==pending,label);cases.push_back({{"label",label},{"valid",v},{"pending",p}});};
  for(bool existing:{false,true}){
   auto row=make(existing,64);verify(row,true,true,existing?"Existing record is valid and pending":"Cancel record is valid and pending");
   for(const char* field:{"Operation","Candidate","Original","RetiredCandidate","PresentationBindings","Choice"}){auto changed=row;changed[field]=17;verify(changed,false,true,"Wrong required string type remains invalid and conservatively pending");}
   for(const char* field:{"CandidateRemoved","RememberRequested","NativeAcknowledged"}){auto changed=row;changed[field]="true";verify(changed,false,true,"Wrong required boolean type remains invalid and conservatively pending");}
   for(const char* field:{"Operation","Candidate","Original","RetiredCandidate","PresentationBindings","Choice","CandidateRemoved","RememberRequested","NativeAcknowledged"}){auto changed=row;changed.erase(field);verify(changed,false,true,"Missing required ownership metadata remains invalid and conservatively pending");}
   for(const Json version:{Json(),Json("2"),Json(1),Json(2.5)}){auto changed=row;changed["Schema"]=version;verify(changed,false,false,"Non-removal schema values retain their prior non-pending interpretation");}
   for(const char* field:{"RetiredCandidate","PresentationBindings"}){auto changed=row;changed[field]="";verify(changed,false,true,"Empty protected ownership cannot prove a valid removal");}
   {auto changed=row;changed["Operation"]="wrong";verify(changed,false,true,"Malformed operation cannot prove removal");}
   {auto changed=row;changed["Candidate"]=original;verify(changed,false,true,"Another candidate cannot consume the record");}
   {auto changed=row;changed["CandidateRemoved"]=false;verify(changed,false,true,"An unremoved candidate is not a removal outcome");}
   {auto changed=row;changed["Choice"]="Numbered";verify(changed,false,true,"Another duplicate choice is not silently interpreted as removal");}
   {auto changed=row;changed["Schema"]=3;verify(changed,false,true,"Future removal schema remains conservatively pending");}
   {auto changed=row;changed["NativeAcknowledged"]=true;verify(changed,true,true,"Bare acknowledgement does not release pending ownership");changed["NativeAckOperation"]=operation;verify(changed,true,false,"Exact operation acknowledgement releases pending ownership");changed["NativeAckOperation"]=original;verify(changed,true,true,"Wrong-operation acknowledgement retains pending ownership");changed["NativeAckOperation"]=9;verify(changed,true,true,"Wrong acknowledgement type retains pending ownership");}
   if(existing){for(const Json value:{Json(),Json(4),Json(""),Json::array()}){auto changed=row;changed["OriginalBinding"]=value;verify(changed,false,true,"Missing or malformed Existing ownership binding remains invalid");}auto changed=row;changed.erase("OriginalBinding");verify(changed,false,true,"Existing requires its original ownership binding");}
   else{auto changed=row;changed["Original"]=original;verify(changed,false,true,"Cancel cannot retarget an original");changed=row;changed["RememberRequested"]=true;verify(changed,false,true,"Cancel cannot remember another duplicate policy");}
   for(size_t bytes:{size_t(64),size_t(4*1024*1024+23)}){
    auto large=make(existing,bytes);const auto measureRow=[&](const char* label){auto m=measure([&]{bool value=true;for(int n=0;n<16;++n)value= nativeRemovalOutcome(large,id)&&nativeDuplicateOutcomePending(large,id)&&value;return value;});measurements.push_back({{"choice",existing?"Existing":"Cancel"},{"retiredBytes",bytes},{"phase",label},{"iterations",16},{"measurement",describe(m)}});check(m.value,"Repeated validation preserves the complete removal decision");
#ifndef UDM_REMOVAL_VALIDATION_BASELINE
     check(m.allocations==0&&m.bytes==0,"Current large and small removal validation allocate no payload copies");
#endif
    };
    measureRow("pending");large["NativeAcknowledged"]=true;large["NativeAckOperation"]=operation;
    auto acknowledged=measure([&]{bool value=true;for(int n=0;n<16;++n)value=nativeRemovalOutcome(large,id)&&!nativeDuplicateOutcomePending(large,id)&&value;return value;});check(acknowledged.value,"Acknowledged validation preserves exact operation semantics");
#ifndef UDM_REMOVAL_VALIDATION_BASELINE
    check(acknowledged.allocations==0&&acknowledged.bytes==0,"Acknowledged large and small validation allocate no payload copies");
#endif
    measurements.push_back({{"choice",existing?"Existing":"Cancel"},{"retiredBytes",bytes},{"phase","acknowledged"},{"iterations",16},{"measurement",describe(acknowledged)}});
   }
  }
  verify(Json(),false,false,"Non-object data remains outside the removal schema");
  Json catalog={{"Schema",2},{"DuplicateDecisions",{{id,make(true,4*1024*1024+23)}}}};auto m=measure([&]{bool result=true;for(int n=0;n<16;++n)result=(requiredCatalogFormat(catalog)==CatalogFormat::RemovalTransactions)&&result;return result;});check(m.value,"Actual catalog-format scan recognizes the large pending removal");
#ifndef UDM_REMOVAL_VALIDATION_BASELINE
  check(m.allocations==0&&m.bytes==0,"Actual catalog-format scan validates the large pending record without allocations");
#endif
  measurements.push_back({{"phase","requiredCatalogFormat"},{"iterations",16},{"measurement",describe(m)}});
 }catch(const std::exception& e){error=e.what();}
 const Json report={{"passed",error.empty()},{"checks",checks},{"cases",cases},{"measurements",measurements},{"error",error},{"scope","Synchronous native structural-validator allocation instrumentation. Protected-shaped opaque fixtures; no decryption, full-save allocation, installed dialog, browser or IDM timing acceptance."}};atomicText(root/L"results.json",report.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
