#include "Core.hpp"
#include <iostream>
using namespace udm;
static Json inventory(const fs::path& root){Json r=Json::object();for(const auto& e:fs::recursive_directory_iterator(root))if(e.is_regular_file())r[utf8(e.path().lexically_relative(root).wstring())]={{"hash",fileHash(e.path())},{"bytes",e.file_size()},{"stamp",e.last_write_time().time_since_epoch().count()}};return r;}
int wmain(int argc,wchar_t**argv){if(argc!=2)return 2;auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);Json checks=Json::array(),cases=Json::array();std::string error;auto check=[&](bool ok,const char* label){checks.push_back({{"passed",ok},{"name",label}});};
try{for(const std::string mode:{"schema","settings","downloads","queues","nested-setting","nested-job","escaped-key","same-value"}){
 const auto data=root/wide(mode);std::string id;
 {Manager m(data);m.state["Settings"]["PrefetchFileInfo"]=false;auto j=m.add("https://example.invalid/ambiguity","","retained.bin","Main queue",true);id=j->id();m.save();m.stop();}
 auto text=readText(data/L"state.json");std::string extra;
 if(mode=="schema")extra=R"("Schema":99,)";
 if(mode=="settings")extra=R"("Settings":{},)";
 if(mode=="downloads")extra=R"("Downloads":[],)";
 if(mode=="queues")extra=R"("Queues":[],)";
 if(mode=="same-value")extra=R"("Schema":1,)";
 if(mode=="escaped-key")extra=R"("\u0053chema":99,)";
 if(!extra.empty())text.insert(1,extra);
 if(mode=="nested-setting"||mode=="nested-job"){auto pos=text.find(mode=="nested-job"?"\"Downloads\"":"\"Settings\"");auto open=text.find('{',pos);if(open==std::string::npos)throw std::runtime_error("Missing fixture object");text.insert(open+1,mode=="nested-job"?R"("Id":"foreign-first-value",)":R"("Parallel":99,)");}
 atomicText(data/L"state.json",text,false);atomicText(data/L"restarts"/L"unrelated.json","{unrecognized receipt",false);atomicText(data/L"parts"/L"foreign.bin","foreign retained bytes",false);
 bool valid=true;try{auto ignored=Json::parse(text);}catch(...){valid=false;}
 const auto before=inventory(data);bool refused=false;try{Manager m(data);m.stop();}catch(...){refused=true;}const bool preserved=inventory(data)==before;
 check(valid&&refused,"Repeated catalog member names refuse actual startup before adoption");
 check(preserved,"Refusal preserves primary, backups, receipt and foreign inventory bytes and timestamps");
 atomicText(data/L"state.json",Json::parse(text).dump(),false);bool reopened=false;try{Manager m(data);reopened=m.jobs.size()==1&&m.jobs.front()->id()==id;m.stop();}catch(...){}
 check(reopened,"An explicitly repaired fixture reopens after failed construction releases root ownership");cases.push_back({{"mode",mode},{"validJson",valid},{"adoptionRefused",refused},{"inventoryPreserved",preserved}});
}
for(int schema:{1,2,3}){auto data=root/(L"valid-"+std::to_wstring(schema));{Manager m(data);m.state["Schema"]=schema;m.state["Settings"]["AmbiguityRegression"]={{"left",{{"name","left"},{"items",Json::array({Json{{"name","one"}},Json{{"name","two"}}})}}},{"right",{{"name","right"}}}};m.save();m.stop();}bool good=false;try{Manager m(data);auto j=m.snapshot();good=num(j,"Schema")==schema&&str(j["Settings"]["AmbiguityRegression"]["right"],"name")=="right";m.save();m.stop();}catch(...){}check(good,"Names repeated in separate nested objects and array elements remain valid in schemas 1-3");}
}catch(const std::exception&e){error=e.what();}bool passed=error.empty()&&std::all_of(checks.begin(),checks.end(),[](const Json&c){return yes(c,"passed");});atomicText(root/L"results.json",Json{{"passed",passed},{"checks",checks},{"cases",cases},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(passed?"passed":"failed")<<"\n";return passed?0:1;}
