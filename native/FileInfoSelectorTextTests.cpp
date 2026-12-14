#include "FileInfoSelectorText.hpp"
#include <iostream>
using namespace udm;
int main(int argc,char** argv){if(argc!=2)return 2;const auto root=fs::absolute(wide(argv[1]));if(fs::exists(root))return 2;fs::create_directories(root);Json checks=Json::array();std::string error;auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
try{
 const std::vector<std::string> keys={"Archives","Music","Other","User & {category} %s Ω","Música"};
 auto en=fileInfoCategoryLabels(keys,{},UiLocale::English),es=fileInfoCategoryLabels(keys,{},UiLocale::Spanish);
 check(en[0]=="Compressed"&&en[1]=="Music","Built-in English category aliases are preserved");
 check(es[0]=="Comprimidos"&&es[1].find("Música")==0&&es[1]!="Música","Translated built-ins avoid collision with literal custom categories");
 check(es[3]==keys[3]&&es[4]==keys[4],"Custom category data remains literal");
 check(fileInfoCategoryLabels(keys,{"Music","Archives"},UiLocale::Spanish)[1]=="Music","Built-in custom overrides remain literal");
 check(fileInfoCategoryLabels(keys,{"Archives"},UiLocale::English)[0]=="Archives","Custom Archives override is not converted to Compressed");
 auto overrides=fileInfoCustomCategoryOverrides(Json{{"CustomCategories",Json::array({"Music","Archives","User",7,"Music"})}});
 check(overrides==std::set<std::string>({"Music","Archives"}),"Capture only unique recognized built-in override identities");
 check(fileInfoCustomCategoryOverrides(Json{{"CustomCategories",42}}).empty(),"Malformed category metadata does not invent overrides");
 FileInfoInitialView a("job",Json::object(),Json::object(),Json::object(),{},-1,false,true,false,false,keys,"",Json::object(),{"main","Cola principal de descargas","User & Ω"},{{"main","Main download queue"},{"Cola principal de descargas","Cola principal de descargas"},{"User & Ω","User & Ω"}},3,-1,false,{{"main","Download"}});
 auto labels=fileInfoQueueLabels(a,UiLocale::Spanish);
 check(labels.at("main")=="Cola principal de descargas","Explicit default role translates the queue display only");
 check(labels.at("Cola principal de descargas")!="Cola principal de descargas","Custom queue collision gains a display suffix");
 check(labels.at("User & Ω")=="User & Ω","Literal custom queue punctuation and Unicode are preserved");
 check(fileInfoQueueLabels(a,UiLocale::English)==a.queueLabels,"English queue aliases retain their captured labels");
 FileInfoInitialView b("job",a.data,a.preferences,a.addressInputs,a.target,a.savedSize,a.media,a.directResponse,a.formRequest,a.trimResponse,a.categories,"",a.selection,a.queues,a.queueLabels);
 check(!sameFileInfoInitialView(a,b),"Role-only metadata changes invalidate the render cache");
 check(fileInfoQueueLabels(b,UiLocale::Spanish).at("main")=="main","Legacy snapshots do not infer default roles from English labels");
 FileInfoInitialView c("job",a.data,a.preferences,a.addressInputs,a.target,a.savedSize,a.media,a.directResponse,a.formRequest,a.trimResponse,a.categories,"",a.selection,a.queues,a.queueLabels,3,-1,false,a.queueRoles,{"Music"});
 check(!sameFileInfoInitialView(a,c),"Custom override metadata changes invalidate the render cache");
 check(sameFileInfoInitialView(a,a),"Unchanged immutable metadata retains cache equality");
 check(a.queues[1]=="Cola principal de descargas"&&a.categories==keys,"Display projection never changes canonical queue or category identities");
}catch(const std::exception& e){error=e.what();}atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks\n";return error.empty()?0:1;}
