#ifndef UDM_RECEIPT_HEADER
#define UDM_RECEIPT_HEADER "ListedFileTask.hpp"
#endif
#include UDM_RECEIPT_HEADER
#include <iostream>
using namespace udm;
int main(){unsigned passed=0,total=0;
 for(bool unknown:{false,true})for(auto verdict:{ListedFilePolicy::Ready,ListedFilePolicy::Retry,ListedFilePolicy::Obsolete}){
  ListedFileTask task;unsigned policyCalls=0;bool launch=false;
  task.start(std::filesystem::temp_directory_path()/L"owned-receipt.bin",true,[&](const auto&){++policyCalls;return verdict;},{},[&](const auto&)->bool{if(unknown)throw 7;throw std::runtime_error("stale path error");},[&](const auto&){launch=true;});
  auto until=GetTickCount64()+5000;while(!task.ready()&&GetTickCount64()<until)Sleep(1);
  ++total;if(task.ready()){auto result=task.take();if(policyCalls==1&&!launch&&!result.error.empty()&&result.retry==(verdict==ListedFilePolicy::Retry)&&result.obsolete==(verdict==ListedFilePolicy::Obsolete))++passed;}
 }
 std::cout<<"{\"passed\":"<<(passed==total?"true":"false")<<",\"cases\":"<<total<<",\"correctPolicyOutcomes\":"<<passed<<",\"realShellInvoked\":false}\n";return passed==total?0:1;
}
