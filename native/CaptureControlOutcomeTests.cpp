#include "ControlCatalogSave.hpp"
#include "CaptureTransactions.hpp"
#include "BrowserAdmissionContext.hpp"
#include "CapturePresentation.hpp"
#include <future>
#include <iostream>
using namespace udm;
namespace udm {struct CatalogCheckpointTestAccess {static void observe(Manager& m,std::function<void(const char*)> value){Lock lock(m.mutex);m.catalogCheckpoint=std::move(value);}};}
static Json checks=Json::array(),cases=Json::array();
static void check(bool value,const char* name){checks.push_back({{"name",name},{"passed",value}});if(!value)throw std::runtime_error(name);}
static std::string token(){auto id=guid();for(int i:{20,16,12,8})id.insert(i,"-");return std::to_string(epoch())+"-"+id;}
struct Release {std::promise<void>& value;~Release(){try{value.set_value();}catch(...){}}};
static Json request(const char* source){return {{"action","add"},{"url",std::string("https://example.invalid/")+source+"/file.bin"},{"filename","file.bin"}};}
int wmain(int argc,wchar_t** argv){if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);std::string error;
 try{for(bool refresh:{false,true})for(const std::string outcome:{"rejected","published","lost-reply"}){
  auto folder=root/wide(std::string(refresh?"refresh-":"reuse-")+outcome);Manager m(folder/L"state");auto settings=m.state["Settings"];settings["PrefetchFileInfo"]=false;settings["CategoryFolders"]=false;settings["DuplicatePolicy"]="Existing";settings["DownloadFolder"]=utf8((folder/L"files").wstring());m.setSettings(settings);
  auto original=m.receive(request("old"));original->data["Status"]="Paused";m.save();atomicText(original->target(),"original partial",false);auto digest=fileHash(original->target());if(refresh)m.beginAddressRefresh(original);
  const auto capture=token();prepareCapture(m,{{"captureToken",capture},{"download",request(refresh?"new":"old")}});const auto prepared=m.state["BrowserCaptures"][capture];const auto diskBefore=readText(m.root/L"state.json");
  std::promise<void> entered,release,snapshot;auto ready=entered.get_future();auto gate=release.get_future().share();auto captured=snapshot.get_future();Release cleanup{release};std::atomic_bool notified=false;
  auto first=std::async(std::launch::async,[&]{BrowserAdmissionContext context;try{return m.commitBrowserCapture(capture,[&](const char* phase){if(std::string(phase)=="temporary-flushed"){entered.set_value();if(gate.wait_for(std::chrono::seconds(10))!=std::future_status::ready)throw std::runtime_error("Fixture gate expired");throw std::runtime_error("Owned older capture failure");}});}catch(const std::exception& e){return Json{{"fixtureError",e.what()}};}});
  check(ready.wait_for(std::chrono::seconds(5))==std::future_status::ready,"The actual detached browser write reaches its held durable-file boundary");
  {Lock lock(m.mutex);const auto before=m.snapshot();const auto preview=CatalogAdmissionRegistry::controlCaptureOutcomes(m);check(str(preview.at(capture),"status")=="accepted"&&m.snapshot()==before&&str(captureTransactionStatus(m,capture),"status")=="uncertain","Native preview computes an expected receipt without installing or accepting it");}
  CatalogCheckpointTestAccess::observe(m,[&](const char* phase){if(std::string(phase)=="snapshot-prepared"&&!notified.exchange(true))snapshot.set_value();if(outcome!="published"&&std::string(phase)==(outcome=="rejected"?"temporary-flushed":"control-catalog-written"))throw std::runtime_error("Owned containing control interruption");});
  auto second=std::async(std::launch::async,[&]{try{m.remove(original);return false;}catch(...){return true;}});
  const bool containing=captured.wait_for(std::chrono::seconds(5))==std::future_status::ready;release.set_value();const bool failed=second.get();const auto result=first.get();CatalogCheckpointTestAccess::observe(m,{});
  const bool published=outcome!="rejected";check(containing&&failed==!published,"Exact projected receipts allow the containing save and distinguish rejection from a lost reply");
  const auto disk=Json::parse(readText(m.root/L"state.json"));check(fs::exists(original->target())&&fileHash(original->target())==digest,"History removal never deletes or rewrites the final-path partial bytes");
  if(published){check(m.jobs.empty()&&disk["Downloads"].empty(),"Accepted removal stays absent in both live and durable history after the older writer fails");const auto expected=refresh?"review":"accepted";check(str(disk["BrowserCaptures"][capture],"status")==expected&&disk["BrowserCaptures"][capture]==m.state["BrowserCaptures"][capture]&&!m.state["BrowserCaptures"][capture].contains("presentation"),"The native owner publishes exact review or retired-reuse bytes without resurrecting its dialog");check(!result.contains("fixtureError"),"The containing publication resolves the failed older capture through its own outcome witness");}
  else{check(m.jobs.size()==1&&m.jobs.front()==original&&m.state["BrowserCaptures"][capture]==prepared,"Unpublished removal and capture restore the original job and exact protected preparation");check(readText(m.root/L"state.json")==diskBefore&&result.contains("fixtureError"),"Preview alone supplies no acceptance and a double rejection leaves the original catalog unchanged");}
  cases.push_back({{"refresh",refresh},{"outcome",outcome},{"published",published}});m.stop();
 }}catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"cases",cases},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
