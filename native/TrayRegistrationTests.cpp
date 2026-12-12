#include "Core.hpp"
#include "TrayRegistration.hpp"
namespace udm {
static Json checks=Json::array();
static void check(bool ok,const char* name){checks.push_back({{"passed",ok},{"name",name}});if(!ok)throw std::runtime_error(name);}
struct Shell {
 bool present=false;unsigned failures=0;std::vector<TrayOperation> calls;
 bool operator()(TrayOperation op){calls.push_back(op);if(failures){--failures;return false;}if(op==TrayOperation::Add){if(present)return false;present=true;return true;}if(!present)return false;if(op==TrayOperation::Remove)present=false;return true;}
 void reset(){calls.clear();}
};
static void run(){
 TrayRegistration registration;Shell shell;auto notify=[&](TrayOperation op){return shell(op);};
 check(registration.hide(notify)&&shell.calls.empty(),"Hidden startup makes no Shell request");
 check(registration.show(notify)&&shell.present&&shell.calls==std::vector<TrayOperation>{TrayOperation::Add},"Visible startup needs one successful ADD");shell.reset();
 check(registration.show(notify)&&shell.calls==std::vector<TrayOperation>{TrayOperation::Modify},"Appearance change updates an existing icon once");shell.reset();
 shell.present=false;
 check(registration.show(notify)&&shell.present&&shell.calls==std::vector<TrayOperation>{TrayOperation::Modify,TrayOperation::Add},"Unannounced icon loss is recovered after a failed MODIFY");shell.reset();
 registration.shellRestarted();shell.present=false;
 check(registration.show(notify)&&shell.calls==std::vector<TrayOperation>{TrayOperation::Add},"Announced Explorer restart restores the icon in one request");shell.reset();
 registration.shellRestarted();
 check(registration.show(notify)&&shell.present&&shell.calls==std::vector<TrayOperation>{TrayOperation::Add,TrayOperation::Modify},"Repeated restart notification retains an already present icon");shell.reset();
 shell.failures=2;
 check(!registration.show(notify)&&shell.calls.size()==2,"Two failed Shell requests report failure without spinning");shell.reset();
 check(registration.show(notify)&&shell.calls==std::vector<TrayOperation>{TrayOperation::Add,TrayOperation::Modify},"Failed registration remains uncertain and is retried against the Shell");shell.reset();
 shell.failures=1;
 check(!registration.hide(notify)&&shell.present&&shell.calls==std::vector<TrayOperation>{TrayOperation::Remove},"A failed delete does not claim that the icon is absent");shell.reset();
 check(registration.hide(notify)&&!shell.present&&shell.calls==std::vector<TrayOperation>{TrayOperation::Remove},"A later hide retries the failed delete");shell.reset();
 check(registration.hide(notify)&&shell.calls.empty(),"Repeated hidden appearance and shutdown need no delete");
 check(registration.show(notify)&&shell.present&&shell.calls==std::vector<TrayOperation>{TrayOperation::Add},"Hidden to visible registers once");shell.reset();
 // Simulate a successful Shell side effect whose response was lost.
 TrayRegistration uncertain;Shell preexisting;preexisting.present=true;
 check(uncertain.show([&](TrayOperation op){return preexisting(op);})&&preexisting.present&&preexisting.calls==std::vector<TrayOperation>{TrayOperation::Add,TrayOperation::Modify},"An already registered icon can be adopted without duplicates");
 TrayRegistration interrupted;Shell sideEffect;
 try{interrupted.show([&](TrayOperation op)->bool{sideEffect(op);throw std::runtime_error("interrupted response");});}catch(const std::runtime_error&){}
 sideEffect.reset();check(interrupted.hide([&](TrayOperation op){return sideEffect(op);})&&!sideEffect.present&&sideEffect.calls.size()==1,"Interrupted registration still attempts owned-icon cleanup");
 registration.shellRestarted();shell.present=false;shell.reset();
 check(!registration.hide(notify)&&shell.calls.size()==1,"A missing icon after restart permits one bounded delete attempt");shell.reset();
 check(registration.show(notify)&&shell.present&&shell.calls==std::vector<TrayOperation>{TrayOperation::Add},"A failed delete does not block subsequent visible recovery");
}
}
int wmain(int argc,wchar_t** argv){using namespace udm;fs::path output;std::string error;bool passed=false;try{if(argc!=2)throw std::runtime_error("Pass fresh output directory");output=fs::absolute(argv[1]);if(fs::exists(output))throw std::runtime_error("Fresh output required");fs::create_directories(output);run();passed=true;}catch(const std::exception& e){error=e.what();}if(!output.empty())atomicText(output/L"results.json",Json{{"passed",passed},{"error",error},{"checks",checks}}.dump(2),false);return passed?0:1;}
