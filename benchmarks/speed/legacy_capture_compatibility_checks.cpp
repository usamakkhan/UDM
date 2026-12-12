#include "Core.hpp"
#include <iostream>
using namespace udm;
static Json checks=Json::array();
static void check(bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);}
template<class Action>static void rejects(Action action,const char* name){bool rejected=false;try{action();}catch(const std::exception&){rejected=true;}check(rejected,name);}
#include "CaptureReceiptChecks.hpp"
#include "CaptureLegacyChecks.hpp"
int wmain(int argc,wchar_t** argv){
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);std::string error;
 try{captureReceiptChecks(root);captureLegacyChecks(root);}catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
