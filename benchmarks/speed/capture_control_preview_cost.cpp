#include "../../native/CatalogAdmissionRegistry.hpp"
#include "../../native/Version.hpp"
#include <algorithm>
#include <chrono>
#include <iostream>
using namespace udm;
static double median(std::vector<double> values){std::sort(values.begin(),values.end());return values[values.size()/2];}
int wmain(int argc,wchar_t** argv){if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);Json cases=Json::array();std::string error;
 try{Manager m(root/L"state");m.state["BrowserCaptures"]=Json::object();for(int i=0;i<64;++i)m.state["BrowserCaptures"]["synthetic-"+std::to_string(i)]={{"protocol",2},{"status","accepted"},{"id",guid()},{"fingerprint",std::string(64,'a')}};
  const auto expected=m.state["BrowserCaptures"];
  for(const size_t count:{size_t(0),size_t(128),size_t(4096)}){
   m.jobs.clear();m.jobs.reserve(count);for(size_t i=0;i<count;++i)m.jobs.push_back(std::make_shared<Job>(Json{{"Id",guid()},{"Folder",utf8((root/L"files").wstring())},{"FileName","synthetic-"+std::to_string(i)+".bin"},{"Url","https://example.invalid/synthetic"},{"Status","Paused"},{"Size",16777216},{"Received",12345},{"Segments",Json::array({{{"Index",0},{"Start",0},{"End",16777215},{"Done",12345}}})},{"Description",std::string(256,'x')},{"Queue","Main queue"},{"QueueMember",true},{"Connections",8}}));
   std::vector<double> preview,direct;Json result;const auto timed=[&](bool whole){const auto start=std::chrono::steady_clock::now();result=whole?CatalogAdmissionRegistry::controlCaptureOutcomes(m):Json(m.state.at("BrowserCaptures"));const auto elapsed=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count();if(result!=expected)throw std::runtime_error("Preview changed the canonical receipt output");return elapsed;};
   {Lock lock(m.mutex);timed(true);timed(false);for(int i=0;i<16;++i){if(i%2){direct.push_back(timed(false));preview.push_back(timed(true));}else{preview.push_back(timed(true));direct.push_back(timed(false));}}}
   cases.push_back({{"jobs",count},{"captureRows",expected.size()},{"previewMs",preview},{"directReceiptCopyMs",direct},{"previewMedianMs",median(preview)},{"directMedianMs",median(direct)},{"exactReceiptOutput",true}});
  }
  m.jobs.clear();m.state["BrowserCaptures"]=Json::object();m.stop();
 }catch(const std::exception& e){error=e.what();}
 const Json report={{"version",UDM_VERSION_STRING},{"passed",error.empty()},{"error",error},{"cases",cases},{"scope","In-process optimized native API cost with synthetic paused history and no pending admissions. Alternating samples under the canonical model lock; no network, large payload files, installed app or IDM timing."}};atomicText(root/L"results.json",report.dump(2),false);std::cout<<report.dump(2)<<"\n";return error.empty()?0:1;
}
