#include "GuiModels.hpp"
#include "BrowserSession.hpp"
#include <iostream>
using namespace udm;
int wmain(int argc,wchar_t** argv){
 if(argc!=2||fs::exists(argv[1]))return 2;auto root=fs::absolute(argv[1]);fs::create_directories(root);Json checks=Json::array();std::string error;
 auto check=[&](bool ok,const char* label){checks.push_back({{"name",label},{"passed",ok}});if(!ok)throw std::runtime_error(label);};
 try{
  const std::string origin="http://127.0.0.1:19001";auto session=validateBrowserSession({{"Origin",origin},{"UserAgent","OwnedCaptured/9"},{"LogoutPages","*/logout*"},{"Cookies",Json::array({Json{{"name","owned"},{"value","cookie"},{"domain","127.0.0.1"},{"path","/"},{"secure",false},{"hostOnly",true}}})}});
  const Headers input={{"USER-AGENT","OwnedAllCaps/1"},{"User-Agent","OwnedUpper/2"},{"user-agent","OwnedLower/3"},{"Cookie","foreign=one"},{"cookie","foreign=two"}};
  auto output=browserSessionHeaders(session,origin+"/file",input);int agents=0,cookies=0;for(const auto& h:output){agents+=lower(h.first)=="user-agent";cookies+=lower(h.first)=="cookie";}
  check(agents==1&&headerValue(output,"User-Agent")=="OwnedCaptured/9","The captured identity replaces every case variant exactly once");
  check(cookies==1&&headerValue(output,"Cookie")=="owned=cookie","Identity normalization preserves scoped cookie replacement");
  auto foreign=browserSessionHeaders(session,"http://127.0.0.1:19002/file",input);cookies=0;for(const auto& h:foreign)cookies+=lower(h.first)=="cookie";
  check(cookies==0,"A foreign port cannot inherit captured or caller cookies");
  check(foreign.count("USER-AGENT")&&foreign.at("USER-AGENT")=="OwnedAllCaps/1"&&foreign.at("user-agent")=="OwnedLower/3","A foreign origin does not acquire this profile's User-Agent");
  auto empty=browserSessionHeaders(Json::object(),origin+"/file",input);check(empty==input,"An absent captured profile leaves explicit request identity unchanged");
  bool rejected=false;try{browserSessionHeaders(session,origin+"/logout?next=/",{});}catch(const std::exception&){rejected=true;}check(rejected,"Logout exclusions remain enforced before request construction");
  auto malformed=session;malformed["UserAgent"]="owned\r\nX-Injected: rejected";rejected=false;try{validateBrowserSession(malformed);}catch(const std::exception&){rejected=true;}check(rejected,"Captured browser identity still rejects header injection");
  malformed=session;malformed["UserAgent"]="";rejected=false;try{validateBrowserSession(malformed);}catch(const std::exception&){rejected=true;}check(rejected,"An empty captured identity cannot silently become the app fallback");
 }catch(const std::exception& e){error=e.what();}
 Json result={{"passed",error.empty()},{"error",error},{"checks",checks}};atomicText(root/L"results.json",result.dump(2),false);std::cout<<checks.size()<<" checks; "<<error<<"\n";return error.empty()?0:1;
}
