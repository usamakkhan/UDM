#include "ModelMutex.hpp"
#include <atomic>
#include <algorithm>
#include <future>
#include <iostream>
#include <vector>
using namespace udm;
static unsigned checks=0;
static void check(bool ok,const char* message){if(!ok)throw std::runtime_error(message);++checks;}
static const auto never=[] {return false;};
template<class T>static bool ready(std::future<T>& result){return result.wait_for(std::chrono::seconds(5))==std::future_status::ready;}
struct CancelWait {std::atomic_bool& cancelled;ModelMutex& mutex;~CancelWait(){cancelled=true;mutex.wakeWaiters();}};
int main(){try{
 ModelMutex mutex;
 {Lock first(mutex);Lock second(mutex);auto other=std::async(std::launch::async,[&]{if(!mutex.try_lock())return false;mutex.unlock();return true;});check(!other.get(),"recursive ownership admitted another thread");}
 check(mutex.try_lock(),"recursive ownership did not fully retire");mutex.unlock();
 {std::recursive_mutex legacy;Lock first(legacy);Lock second(legacy);check(legacy.try_lock(),"legacy recursive guards changed");legacy.unlock();}
 {ModelWakeSignal signal;auto ticket=signal.waitTicket();signal.wakeWaiters();check(signal.waitForChange(ticket,never),"a release before waiting was lost");check(!signal.waitForChange(signal.waitTicket(),[]{return true;}),"an already cancelled wait blocked");}
 {
  std::unique_lock owner(mutex);std::atomic_bool cancelled{false};std::promise<void> entered;auto began=entered.get_future();
  auto result=std::async(std::launch::async,[&]{entered.set_value();const auto acquired=mutex.lockUnless([&]{return cancelled.load();});if(acquired)mutex.unlock();return acquired;});CancelWait cleanup{cancelled,mutex};
  began.wait();check(result.wait_for(std::chrono::milliseconds(5))!=std::future_status::ready,"a held model mutex was bypassed");
  owner.unlock();check(ready(result)&&result.get(),"release did not wake the owned reader");
 }
 {
  std::unique_lock owner(mutex);std::atomic_bool cancelled{false};std::promise<void> entered;auto began=entered.get_future();
  auto result=std::async(std::launch::async,[&]{entered.set_value();const auto acquired=mutex.lockUnless([&]{return cancelled.load();});if(acquired)mutex.unlock();return acquired;});CancelWait cleanup{cancelled,mutex};
  began.wait();for(unsigned n=0;n<100;++n)mutex.wakeWaiters();check(result.wait_for(std::chrono::milliseconds(5))!=std::future_status::ready,"a signal granted ownership without release");
  cancelled=true;mutex.wakeWaiters();check(ready(result)&&!result.get()&&owner.owns_lock(),"cancellation required the catalog owner to unlock");
 }
 {
  ModelDecisionFlag pending;pending=true;const auto ticket=pending.waitTicket();
  auto result=std::async(std::launch::async,[&]{return pending.waitForChange(ticket,never)&&!pending.load();});
  pending=false;check(ready(result)&&result.get(),"decision completion outside the model lock lost its wake");
  bool expected=false;check(pending.compare_exchange_strong(expected,true)&&pending.load(),"decision admission failed");const auto unchanged=pending.waitTicket();expected=false;
  check(!pending.compare_exchange_strong(expected,true)&&expected&&pending.waitTicket()==unchanged,"failed decision admission changed ownership or signalled a transition");
  expected=true;check(pending.compare_exchange_strong(expected,false)&&!pending,"decision release failed");
 }
 {
  ModelDecisionFlag pending;pending=true;const auto ticket=pending.waitTicket();std::vector<std::future<bool>> readers;
  for(unsigned n=0;n<8;++n)readers.emplace_back(std::async(std::launch::async,[&]{return pending.waitForChange(ticket,never)&&!pending.load();}));
  pending=false;for(auto& reader:readers)check(ready(reader)&&reader.get(),"decision release did not wake every reader");
 }
 {
  std::atomic_bool cancelled{false};std::vector<std::future<unsigned>> readers;unsigned protectedCount=0,active=0,peak=0;
  for(unsigned n=0;n<4;++n)readers.emplace_back(std::async(std::launch::async,[&]{unsigned completed=0;for(unsigned i=0;i<2000;++i){if(!mutex.lockUnless([&]{return cancelled.load();}))break;std::unique_lock owner(mutex,std::adopt_lock);++active;peak=std::max(peak,active);if(i%17==0){Lock nested(mutex);++protectedCount;}else ++protectedCount;--active;++completed;}return completed;}));
  CancelWait cleanup{cancelled,mutex};unsigned total=0;for(auto& reader:readers){check(ready(reader),"contended ownership failed to make progress");total+=reader.get();}
  check(total==8000&&protectedCount==8000&&peak==1&&active==0,"mutual exclusion or recursive release failed under contention");
 }
 // Repeated cancellation racing registration exercises both sides of the
 // compare-and-wait boundary without altering timer resolution or priorities.
 for(unsigned n=0;n<200;++n){
  std::unique_lock owner(mutex);std::atomic_bool cancelled{false};auto result=std::async(std::launch::async,[&]{const auto acquired=mutex.lockUnless([&]{return cancelled.load();});if(acquired)mutex.unlock();return acquired;});CancelWait cleanup{cancelled,mutex};
  cancelled=true;mutex.wakeWaiters();check(ready(result)&&!result.get(),"cancellation raced past waiter registration");
 }
 std::cout<<checks<<" passed, 0 failed\n";return 0;
}catch(const std::exception& error){std::cerr<<error.what()<<'\n';return 1;}}
