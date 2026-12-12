// Compile this actor instead of Transfer.obj so the tests use the actual local
// retirement guard, not a second implementation of its lifetime rules.
#include "../../native/Transfer.cpp"
#include <atomic>
using namespace udm;
namespace {
std::atomic_uint closingCallbacks{0};
std::atomic_bool delayClosing{false};
std::mutex relayMutex;std::condition_variable relayChanged;
bool closingAllowed=true,closingQueued=false,deliveryAborted=false;
HINTERNET queuedRequest=nullptr;DWORD_PTR queuedContext=0;
void CALLBACK relay(HINTERNET request,DWORD_PTR context,DWORD status,void* info,DWORD bytes){
 if(status==WINHTTP_CALLBACK_STATUS_HANDLE_CLOSING){
  ++closingCallbacks;
  if(delayClosing.load()){
   bool queued=false;
   {std::lock_guard lock(relayMutex);if(!deliveryAborted){queuedRequest=request;queuedContext=context;closingQueued=true;queued=true;}}
   if(queued){relayChanged.notify_all();return;}
  }
 }
 HttpAsyncState::callback(request,context,status,info,bytes);
}
struct DelayedClosing {
 HttpAsyncState* state=nullptr;bool closeStarted=false;std::thread release,delivery;
 void allow()noexcept{{std::lock_guard lock(relayMutex);closingAllowed=true;}relayChanged.notify_all();}
 ~DelayedClosing(){
  if(!closeStarted){delayClosing=false;{std::lock_guard lock(relayMutex);deliveryAborted=true;}relayChanged.notify_all();}
  allow();if(release.joinable())release.join();if(delivery.joinable())delivery.join();
  if(closeStarted){std::unique_lock lock(state->mutex);state->changed.wait(lock,[&]{return state->closed;});}
 }
};
struct ReleaseOnFailure {
 DelayedClosing& owner;int initial=std::uncaught_exceptions();
 ~ReleaseOnFailure(){if(std::uncaught_exceptions()>initial)owner.allow();}
};
}
int wmain(int argc,wchar_t** argv){
 if(argc!=4)return 2;
 const auto address=utf8(argv[1]),mode=utf8(argv[3]);const fs::path report=fs::absolute(argv[2]);
 if(address.rfind("http://127.0.0.1:",0)!=0||fs::exists(report)||!fs::exists(report.parent_path()/L".udm-http-tail-control"))return 2;
 if(mode!="ordinary"&&mode!="early"&&mode!="pending"&&mode!="delayed"&&mode!="disabled"&&mode!="ownership")return 2;
 delayClosing=mode=="delayed";Json checks=Json::array(),result;std::string error;
 auto check=[&](bool ok,const char* label){checks.push_back({{"name",label},{"passed",ok}});if(!ok)throw std::runtime_error(label);};
 if(mode=="ownership"){
  try{
   std::vector<int> owners={0,1};std::vector<size_t> parents={SIZE_MAX,0,SIZE_MAX};std::vector<unsigned char> accepted={1,0,1};
   check(httpTailReturnPending(owners,parents,accepted,0,0),"A pending donor child defers retirement");
   check(accepted==std::vector<unsigned char>({1,0,1}),"Admission inspection does not mark the storage-busy donor unaccepted");
   owners.push_back(2);check(httpTailReturnPending(owners,parents,accepted,0,0),"A non-last pending child remains protected if later slots disappear");
   accepted[1]=1;check(!httpTailReturnPending(owners,parents,accepted,0,0),"An accepted child no longer needs refused-open tail restoration");
   accepted[1]=0;owners[1]=-1;check(!httpTailReturnPending(owners,parents,accepted,0,0),"An unowned tail is left for ordinary range admission");
   owners[1]=-2;check(!httpTailReturnPending(owners,parents,accepted,0,0),"A completed child does not defer retirement");
   owners[1]=1;parents[1]=2;check(!httpTailReturnPending(owners,parents,accepted,0,0),"Another donor's pending child does not prevent this retirement");
   check(!httpTailReturnPending({0},{0},{0},0,0),"The donor itself is not mistaken for a pending child");
   check(!httpTailReturnPending({},parents,accepted,0,0),"An empty assignment map has no pending return");
   check(httpTailReturnPending({0,3},{SIZE_MAX,0},{1,0},0,0),"An inconsistent child index conservatively keeps ordinary teardown");
   parents[1]=0;owners.pop_back();check(httpTailReturnPending(owners,parents,accepted,0,0),"A still-live pending child remains eligible after a sibling's removal");
   accepted[1]=1;check(!httpTailReturnPending(owners,parents,accepted,0,0),"Retirement becomes eligible after the pending admission resolves");
  }catch(const std::exception& failure){error=failure.what();}
  std::ofstream out(report,std::ios::binary);if(!out)return 3;out<<Json{{"passed",error.empty()},{"error",error},{"mode",mode},{"checks",checks}}.dump(2);return error.empty()?0:1;
 }
 try{
  LARGE_INTEGER hz{},began{},readDone{},signaled{},consumerDone{},returned{};QueryPerformanceFrequency(&hz);QueryPerformanceCounter(&began);
  size_t consumed=0;std::string prefixHash;bool closedDuringConsumer=false,joined=false;
  {
   Cancel cancel;Json prefs={{"ProxyMode","Connect directly"},{"DisableHttp2",true},{"UseHttp3",false}};
   Http response(address,{},prefs,cancel);success(response);
   check(response.status==200&&response.request,"Uses an owned Windows full response");
   DWORD_PTR address=0;DWORD size=sizeof(address);
   check(WinHttpQueryOption(response.request,WINHTTP_OPTION_CONTEXT_VALUE,&address,&size)&&size==sizeof(address)&&address,"Observes its actual callback context");
   auto* state=reinterpret_cast<HttpAsyncState*>(address);
   const auto previous=WinHttpSetStatusCallback(response.request,relay,WINHTTP_CALLBACK_FLAG_ALL_COMPLETIONS|WINHTTP_CALLBACK_FLAG_HANDLES,0);
   check(previous==HttpAsyncState::callback,"Relay forwards the original callback without changing its context");
   DelayedClosing delayed;delayed.state=state;
   std::array<BYTE,4096> prefix{};
   {
    HttpUnreadBodyRetirement retirement(response,mode!="disabled");
    ReleaseOnFailure releaseOnFailure{delayed};
    check(retirement.available()==(mode!="disabled"),"Disabled retirement keeps the ordinary request path");
    if(mode=="pending"){
     response.beginRead(prefix.data(),prefix.size(),cancel);
     check(!retirement.begin(true)&&response.request,"A pending read cannot retire its caller-owned buffer");
     consumed=response.finishRead(cancel);
    }
    while(consumed<prefix.size()){
     auto count=response.read(prefix.data()+consumed,prefix.size()-consumed,cancel);
     if(!count)throw std::runtime_error("Response ended before the assigned prefix");consumed+=count;
    }
    StreamHash hash;hash.update(prefix.data(),prefix.size());prefixHash=hash.finish();QueryPerformanceCounter(&readDone);
    if(mode=="early"||mode=="pending"||mode=="delayed"){
     if(mode=="delayed"){
      {std::lock_guard lock(relayMutex);closingAllowed=false;closingQueued=false;deliveryAborted=false;}
      // Windows may invoke HANDLE_CLOSING inline in WinHttpCloseHandle. Queue
      // only the application's closing notification; never block that native
      // callback waiting for the close call itself to return.
      delayed.delivery=std::thread([]{
       std::unique_lock lock(relayMutex);
       relayChanged.wait(lock,[]{return deliveryAborted||(closingQueued&&closingAllowed);});
       if(!closingQueued)return;
       const auto request=queuedRequest;const auto context=queuedContext;lock.unlock();
       HttpAsyncState::callback(request,context,WINHTTP_CALLBACK_STATUS_HANDLE_CLOSING,nullptr,0);
      });
     }
     const bool started=retirement.begin(false);delayed.closeStarted=started;
     check(started&&!response.request,"Closing is signaled without releasing Http's callback context");
     check(retirement.begin(false),"Repeated retirement cannot close the handle twice");
    }else if(mode=="disabled")check(!retirement.begin(false)&&response.request,"An unavailable guard retains ordinary teardown");
    QueryPerformanceCounter(&signaled);Sleep(400);QueryPerformanceCounter(&consumerDone);
    {std::lock_guard lock(state->mutex);closedDuringConsumer=state->closed;}
    if(mode=="delayed")check(!closedDuringConsumer,"The delayed final callback still owns its context during consumer work");
    if(mode=="delayed")delayed.release=std::thread([&]{Sleep(120);delayed.allow();});
   }
   // Http still owns state here. A premature context release or a missing join
   // is observable before its normal destructor is allowed to run.
   if(mode=="early"||mode=="pending"||mode=="delayed"){
    std::lock_guard lock(state->mutex);joined=state->closed;
    check(joined,"The actual guard joins HANDLE_CLOSING before Http destroys its context");
   }
  }
  QueryPerformanceCounter(&returned);
  check(closingCallbacks.load()==1,"Exactly one closing callback is delivered");
  const auto ms=[&](LONGLONG a,LONGLONG b){return (b-a)*1000.0/hz.QuadPart;};
  result={{"consumed",consumed},{"prefixSha256",prefixHash},{"closedDuringConsumer",closedDuringConsumer},
   {"closingAcknowledgedBeforeContextRelease",joined||mode=="ordinary"||mode=="disabled"},
   {"closeSignalMs",ms(readDone.QuadPart,signaled.QuadPart)},{"consumerMs",ms(signaled.QuadPart,consumerDone.QuadPart)},
   {"postConsumerDisposalMs",ms(consumerDone.QuadPart,returned.QuadPart)},{"totalMs",ms(began.QuadPart,returned.QuadPart)},
   {"fullFileDownloaded",false},{"performanceComparisonWithIdm",false}};
 }catch(const std::exception& failure){error=failure.what();}
 result["passed"]=error.empty();result["error"]=error;result["checks"]=checks;result["mode"]=mode;
 std::ofstream out(report,std::ios::binary);if(!out)return 3;out<<result.dump(2);return error.empty()?0:1;
}
