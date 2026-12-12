#pragma once
#include <windows.h>
#include <mutex>
#include <atomic>
#include <system_error>
#pragma comment(lib,"Synchronization.lib")
namespace udm {
// Preserve the native recursive mutex's lock/try_lock behavior. Background
// readers can additionally wait for release or cancellation without polling.
// wakeWaiters changes the compared value, so a wake between the cancellation
// check and WaitOnAddress cannot be lost. It never grants mutex ownership.
class ModelWakeSignal {
 alignas(8) volatile LONG64 sequence=0;
public:
 ModelWakeSignal()=default;ModelWakeSignal(const ModelWakeSignal&)=delete;ModelWakeSignal& operator=(const ModelWakeSignal&)=delete;
 void wakeWaiters()noexcept{InterlockedIncrement64(&sequence);WakeByAddressAll(const_cast<LONG64*>(&sequence));}
 LONG64 waitTicket()noexcept{return InterlockedCompareExchange64(&sequence,0,0);}
 template<class Cancelled> bool waitForChange(LONG64 observed,const Cancelled& cancelled){
  while(waitTicket()==observed){
   if(cancelled())return false;
   if(!WaitOnAddress(&sequence,&observed,sizeof(observed),INFINITE))
    throw std::system_error(static_cast<int>(GetLastError()),std::system_category(),"Cannot wait for download state");
  }
  return !cancelled();
 }
};
class ModelMutex {
 std::recursive_mutex owned;ModelWakeSignal changed;
public:
 ModelMutex()=default;ModelMutex(const ModelMutex&)=delete;ModelMutex& operator=(const ModelMutex&)=delete;
 void lock(){owned.lock();}
 bool try_lock()noexcept{return owned.try_lock();}
 void wakeWaiters()noexcept{changed.wakeWaiters();}
 void unlock()noexcept{owned.unlock();wakeWaiters();}
 template<class Cancelled> bool lockUnless(const Cancelled& cancelled){
  if(cancelled())return false;
  if(owned.try_lock())return true;
  for(;;){
   const auto observed=changed.waitTicket();
   if(cancelled())return false;
   if(owned.try_lock())return true;
   if(!changed.waitForChange(observed,cancelled))return false;
  }
 }
};
// A decision can finish outside the catalog lock. Publish that transition to
// the same waiters without requiring a timer or a UI message to release them.
class ModelDecisionFlag {
 std::atomic_bool value{false};ModelWakeSignal changed;
public:
 void wakeWaiters()noexcept{changed.wakeWaiters();}
 LONG64 waitTicket()noexcept{return changed.waitTicket();}
 template<class Cancelled> bool waitForChange(LONG64 ticket,const Cancelled& cancelled){return changed.waitForChange(ticket,cancelled);}
 bool load(std::memory_order order=std::memory_order_seq_cst)const noexcept{return value.load(order);}
 operator bool()const noexcept{return load();}
 void store(bool desired,std::memory_order order=std::memory_order_seq_cst)noexcept{value.store(desired,order);wakeWaiters();}
 bool operator=(bool desired)noexcept{store(desired);return desired;}
 bool compare_exchange_strong(bool& expected,bool desired,std::memory_order order=std::memory_order_seq_cst)noexcept{const auto stored=value.compare_exchange_strong(expected,desired,order);if(stored)wakeWaiters();return stored;}
};
// Existing non-model recursive mutexes keep their original guard and behavior.
template<class Mutex> class Lock:public std::lock_guard<Mutex> {
public:explicit Lock(Mutex& mutex):std::lock_guard<Mutex>(mutex){}
};
template<class Mutex> Lock(Mutex&)->Lock<Mutex>;
}
