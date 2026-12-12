#include "FileInfoInitialTask.hpp"
#include <iostream>
using namespace udm;
template<class F>static bool until(F f){const auto end=GetTickCount64()+5000;while(!f()&&GetTickCount64()<end)Sleep(1);return f();}
struct DetailsGate {std::promise<void> release;std::shared_future<void> ready=release.get_future().share();std::atomic_bool entered=false;void open(){try{release.set_value();}catch(...){}}};
int wmain(int argc,wchar_t** argv){if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);Json checks=Json::array();std::string error;auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{
  std::shared_ptr<const FileInfoInitialView> prepared;
  {Manager manager(root/L"state");auto settings=manager.state["Settings"];settings["DownloadFolder"]=utf8((root/L"files").wstring());settings["CategoryFolders"]=false;manager.setSettings(settings);Headers headers;setBasicLogin(headers,"synthetic-user","synthetic-password");auto job=manager.add("https://example.invalid/prepared.bin","","prepared.bin","Main queue",true,headers);prepared=captureFileInfoInitialView(manager,*job,"private-prepared-identity",2);manager.stop();}
  const auto data=prepared->data,selection=prepared->selection;const auto catalog=root/L"state/state.json";const auto bytes=readText(catalog);const auto stamp=fs::last_write_time(catalog);FileInfoInitialTask task;
  auto gate=std::make_shared<DetailsGate>();struct Release {std::shared_ptr<DetailsGate> gate;~Release(){gate->open();}} unblock{gate};
  task.startPrepared(prepared,{},[gate](const char* stage){if(std::string(stage)=="before-details"){gate->entered=true;if(gate->ready.wait_for(std::chrono::seconds(8))!=std::future_status::ready)throw std::runtime_error("Prepared details gate expired");}});
  check(until([&]{return gate->entered.load();})&&!task.ready(),"Prepared private details run asynchronously after their original Manager has been destroyed");
  bool refused=false;try{task.startPrepared(prepared);}catch(...){refused=true;}check(refused&&task.valid(),"A second preparation cannot overwrite the pending immutable read");
  gate->open();check(until([&]{return task.ready();}),"Prepared details settle without acquiring a live catalog owner");auto result=task.take();
  check(!result.cancelled&&result.view==prepared&&result.address=="https://example.invalid/prepared.bin","The exact prepared identity and primary address survive the owned read");
  check(result.basic&&result.login.first=="synthetic-user"&&result.login.second=="synthetic-password","Captured basic credentials are decoded off the UI thread from owned prepared inputs");
  check(prepared->data==data&&prepared->selection==selection&&readText(catalog)==bytes&&fs::last_write_time(catalog)==stamp,"Advisory preparation changes neither immutable selection nor durable catalog bytes or timestamp");
  gate=std::make_shared<DetailsGate>();Release cancelRelease{gate};task.startPrepared(prepared,{},[gate](const char* stage){if(std::string(stage)=="before-details"){gate->entered=true;if(gate->ready.wait_for(std::chrono::seconds(8))!=std::future_status::ready)throw std::runtime_error("Prepared cancellation gate expired");}});
  check(until([&]{return gate->entered.load();})&&!task.ready(),"Cancellation fixture reaches the owned private-details stage");task.cancel();gate->open();check(until([&]{return task.ready();}),"Cancelling a prepared read needs no former Manager wake owner");result=task.take();check(result.cancelled&&!result.view&&result.address.empty()&&result.login.first.empty()&&result.login.second.empty(),"A cancelled preparation exposes no stale view, address or credentials");
  task.startPrepared(prepared,{},[](const char* stage){if(std::string(stage)=="before-details")throw std::runtime_error("Owned prepared-detail failure");});check(until([&]{return task.ready();}),"A private read failure settles for explicit retry");refused=false;try{task.take();}catch(const std::exception& e){refused=std::string(e.what())=="Owned prepared-detail failure";}check(refused&&!task.valid(),"Preparation failure is consumed without silently accepting the capture");
  task.startPrepared(prepared,[]{throw std::runtime_error("Owned wake failure");});check(until([&]{return task.ready();})&&!task.take().cancelled,"A failed notification does not discard the exact successful retry");
  refused=false;try{task.startPrepared({});}catch(const std::invalid_argument&){refused=true;}check(refused&&!task.valid(),"A missing prepared view is rejected without creating an operation");task.finish();task.finish();check(!task.valid()&&readText(catalog)==bytes,"Repeated cleanup leaves no model work or redundant catalog checkpoint");
 }catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"error",error},{"scope","Prepared immutable File Info address/login read without a Manager lifetime, cancellation, explicit retry and no persistent writes."}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<std::endl;return error.empty()?0:1;
}
