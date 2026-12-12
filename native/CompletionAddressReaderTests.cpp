#include "CompletionAddressReader.hpp"
#include <future>
#include <iostream>
using namespace udm;
template<class F>static bool until(F f){const auto end=GetTickCount64()+5000;for(;;){if(f())return true;if(GetTickCount64()>=end)return false;Sleep(1);}}
int wmain(int argc,wchar_t** argv){if(argc!=2)return 2;auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);Json checks=Json::array();std::string error;auto check=[&](bool ok,const char* label){checks.push_back({{"name",label},{"passed",ok}});if(!ok)throw std::runtime_error(label);};
 try{
  CompletionAddressReader reader;const auto encoded=protect("https://example.invalid/media.m3u8");Json input={{"ProtectedAdaptiveDisplayAddress",encoded}};check(CompletionAddressReader::requiresRead(input)&&!CompletionAddressReader::requiresRead(Json{{"Url","https://example.invalid/plain"}}),"Protected addresses use the reader while plain primary links keep their immediate path");
  std::promise<void> release;auto gate=release.get_future().share();std::atomic_bool entered=false,notified=false;
  struct Release {std::promise<void>& value;~Release(){try{value.set_value();}catch(...){}}} unblock{release};
  auto first=reader.request(input,[&]{notified=true;},[&](const char*){entered=true;if(gate.wait_for(std::chrono::seconds(8))!=std::future_status::ready)throw std::runtime_error("Owned gate expired");});
  check(until([&]{return entered.load();})&&!first->take(),"Submitting protected metadata returns while its actual reader remains blocked");
  auto began=GetTickCount64();first->cancel();check(GetTickCount64()-began<100&&!first->take(),"Cancelling a visible address ticket never joins the held Windows-read worker");
  std::atomic_bool skipped=false;auto abandoned=reader.request(input,{},[&](const char*){skipped=true;});abandoned.reset();
  auto next=reader.request(input,[]{throw std::runtime_error("Owned notification failure");});release.set_value();std::optional<CompletionAddressResult> result;
  check(until([&]{result=next->take();return result.has_value();})&&result->address=="https://example.invalid/media.m3u8"&&!result->unavailable,"A later window receives its exact address even when its notification throws");check(!notified&&!skipped&&!next->take(),"Cancelled and abandoned windows receive no result or callback, and results consume once");
  auto damaged=reader.request(Json{{"ProtectedAdaptiveDisplayAddress","not protected metadata"}});check(until([&]{result=damaged->take();return result.has_value();})&&result->unavailable&&result->address.empty(),"Unreadable selected metadata reports unavailable without a guessed source URL");
  auto plain=reader.request(Json{{"Url","https://example.invalid/original"},{"ProtectedResolvedUrl","damaged unused redirect"}});check(until([&]{result=plain->take();return result.has_value();})&&!result->unavailable&&result->address=="https://example.invalid/original","Background resolution preserves primary-source precedence over an unused damaged redirect");
  for(const std::string key:{"ProtectedSabr","ProtectedAdaptive","ProtectedResolvedUrl"}){
   const std::string address="https://example.invalid/selected-"+key;Json metadata;
   if(key=="ProtectedSabr")metadata={{"ProtectedSabr",protect(Json{{"url",address}}.dump())}};
   else if(key=="ProtectedAdaptive")metadata={{"ProtectedAdaptive",protect(Json{{"type","hls"},{"manifestUrl",address}}.dump())}};
   else metadata={{"Url",""},{"ProtectedResolvedUrl",protect(address)}};
   auto selected=reader.request(metadata);check(until([&]{result=selected->take();return result.has_value();})&&!result->unavailable&&result->address==address,"SABR, legacy adaptive and redirected snapshots resolve their exact selected address");
   metadata[key]="damaged selected metadata";selected=reader.request(metadata);check(until([&]{result=selected->take();return result.has_value();})&&result->unavailable&&result->address.empty(),"Every protected address family preserves unavailable semantics on decryption failure");
  }
  bool refused=false;try{reader.request(Json{{"Video",Json{{"Url",Json::array()}}}});}catch(...){refused=true;}check(refused,"Malformed snapshot shapes are refused before queueing");
  refused=false;try{reader.request(Json{{"ProtectedAdaptive",std::string(32u*1024*1024,'x')}});}catch(...){refused=true;}check(refused,"Oversized display snapshots are refused before queueing");
  reader.stop();reader.stop();refused=false;try{reader.request(input);}catch(...){refused=true;}check(refused,"Stopped readers reject later submissions and repeated cleanup is safe");
 }catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<std::endl;return error.empty()?0:1;
}
