#include "RestartDraftScope.hpp"
#include "Version.hpp"
#include <iostream>
using namespace udm;
namespace udm {struct CatalogCheckpointTestAccess {static void transaction(Manager& m,bool value){m.catalogTransaction=value;}};}
int wmain(int argc,wchar_t** argv){
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);Json checks=Json::array(),cases=Json::array();std::string error;
 const auto check=[&](bool passed,const char* name){checks.push_back({{"name",name},{"passed",passed}});};
 try{for(const std::string mode:{"missing","foreign","closed"}){
  const auto folder=root/wide(mode);Manager m(folder/L"state");auto settings=m.state["Settings"];settings["DownloadFolder"]=utf8((folder/L"files").wstring());settings["CategoryFolders"]=false;settings["PrefetchFileInfo"]=false;settings["DuplicatePolicy"]="Ask";m.setSettings(settings);
  auto original=m.add("https://example.invalid/owned.bin","","owned.bin","Main queue",true);const auto part=m.root/L"parts"/wide(original->id())/L"0000.part";atomicText(part,"previous partial bytes",false);original->data["PartsFolder"]=utf8(part.parent_path().wstring());m.save();auto candidate=m.offerDownload("https://example.invalid/owned.bin","","owned.bin","Main queue",true);const auto before=m.snapshot(),oldOriginal=original->data,oldCandidate=candidate->data;const auto disk=readText(m.root/L"state.json"),digest=fileHash(part);
  std::unique_ptr<Manager> foreign;std::unique_ptr<RestartDraftScope> scope;
  if(mode=="foreign"){foreign=std::make_unique<Manager>(folder/L"foreign-state");scope=std::make_unique<RestartDraftScope>(*foreign);}
  if(mode=="closed"){scope=std::make_unique<RestartDraftScope>(m);scope->release();}
  bool rejected=false;std::string message;CatalogCheckpointTestAccess::transaction(m,true);
  try{m.resolveDuplicate(candidate,"Replace",false);}catch(const std::exception& e){rejected=true;message=e.what();}
  CatalogCheckpointTestAccess::transaction(m,false);
  check(rejected,"An enclosing transaction without an active same-Manager restart owner rejects replacement");
  check(m.snapshot()==before&&original->data==oldOriginal&&candidate->data==oldCandidate&&m.jobs.size()==2,"Refused enrollment restores both original and candidate rows");
  check(readText(m.root/L"state.json")==disk,"Refused enrollment leaves the durable catalog unchanged");
  m.recoverRestarts();
  check(fs::exists(part)&&fileHash(part)==digest,"Recovery after refusal preserves every previous partial byte");
  check(!original->data.contains("RestartAttempt")&&str(candidate->data,"DuplicateOf")==original->id(),"Refusal retains the pending duplicate choice without an unpublished restart");
  size_t journals=0;if(fs::exists(m.root/L"restarts"))for(const auto& e:fs::directory_iterator(m.root/L"restarts"))if(e.path().extension()==L".json")++journals;
  check(journals==0,"Same-object rollback retires only the refused draft");
  cases.push_back({{"mode",mode},{"rejected",rejected},{"message",message},{"partialExists",fs::exists(part)},{"journals",journals}});
  scope.reset();if(foreign)foreign->stop();m.stop();
 }}catch(const std::exception& e){error=e.what();}
 const bool passed=error.empty()&&std::all_of(checks.begin(),checks.end(),[](const auto& c){return yes(c,"passed");});atomicText(root/L"results.json",Json{{"version",UDM_VERSION_STRING},{"passed",passed},{"checks",checks},{"cases",cases},{"error",error},{"scope","Actual duplicate restart rejects missing, foreign and closed enclosing owners; model/catalog/partial preservation and same-object rollback. No live GUI or IDM timing claim."}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(passed?"passed":"failed")<<std::endl;return passed?0:1;
}
