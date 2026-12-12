#include "Core.hpp"
#include <iostream>
using namespace udm;
int wmain(int argc,wchar_t** argv){if(argc!=3)return 2;Json result;try{Manager m(fs::absolute(argv[1]));result={{"opened",true},{"snapshotSchema",num(m.snapshot(),"Schema")},{"jobs",m.jobs.size()}};m.stop();}catch(const std::exception& e){result={{"opened",false},{"error",e.what()}};}atomicText(fs::absolute(argv[2]),result.dump(2),false);std::cout<<result.dump()<<"\n";return 0;}
