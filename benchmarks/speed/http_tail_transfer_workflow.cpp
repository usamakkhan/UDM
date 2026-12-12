#include "Core.hpp"
#include <iostream>
using namespace udm;
int wmain(int argc,wchar_t** argv){
 if(argc!=6||fs::exists(argv[1]))return 2;
 const auto root=fs::absolute(argv[1]);fs::create_directories(root);Json checks=Json::array(),record;std::string error;
 auto check=[&](bool ok,const char* label){checks.push_back({{"name",label},{"passed",ok}});if(!ok)throw std::runtime_error(label);};
 try{
  WSADATA wsa{};if(WSAStartup(MAKEWORD(2,2),&wsa))throw std::runtime_error("Socket startup");
  const auto url=utf8(argv[2]),digest=utf8(argv[3]),mode=utf8(argv[4]);const auto bytes=std::stoll(argv[5]);
  Manager manager(root/L"catalog");auto prefs=manager.state["Settings"];
  prefs["DownloadFolder"]=utf8((root/L"files").wstring());prefs["CategoryFolders"]=false;
  prefs["ProxyMode"]="Connect directly";prefs["Retries"]=mode=="short"||mode=="excess"?0:3;
  prefs["StopOnWebPage"]=false;prefs["CorrectFileExtensions"]=false;prefs["PrefetchFileInfo"]=false;
  manager.setSettings(prefs);auto job=manager.add(url,"","payload.bin","Main queue",true);job->data["Connections"]=8;
  auto cancel=std::make_shared<Cancel>();cancel->deadline=GetTickCount64()+45000;
  bool rejected=false;std::string rejection;
  try{transfer(manager,job,cancel);}catch(const std::exception& failure){rejected=true;rejection=failure.what();}
  record=job->data;
  if(mode=="short"||mode=="excess"){
   check(rejected,"A short or excess response still fails the transfer");
   check(str(record,"Status")!="Complete"&&!fs::exists(job->target()),"Invalid response cannot publish a completed file");
  }else{
   check(!rejected&&str(record,"Status")=="Complete","Actual production transfer completes");
   check(fs::file_size(job->target())==static_cast<uintmax_t>(bytes),"Final file length is exact");
   check(fileHash(job->target())==digest&&str(record,"Sha256")==digest,"Saved bytes and catalog digest match the independent origin");
   check(num(record,"Received")==bytes,"Range credit covers the exact final representation");
   auto segments=record["Segments"];std::sort(segments.begin(),segments.end(),[](const Json& a,const Json& b){return num(a,"Start")<num(b,"Start");});
   i64 at=0;bool covered=true;
   for(const auto& s:segments){covered&=num(s,"Start")==at&&num(s,"Done")==num(s,"End")-num(s,"Start")+1;at=num(s,"End")+1;}
   check(covered&&at==bytes,"Final ownership has no gaps, overlaps or missing credit");
   if(mode=="restore")check(num(record,"DynamicSplits")==0&&segments.size()==2,"An early refused helper restores its untouched tail to the live donor");
   if(mode=="retired")check(num(record,"DynamicSplits")>=1&&segments.size()>=3,"A refusal after retirement leaves its tail available to another response");
  }
  record["FixtureRejection"]=rejection;manager.stop();
 }catch(const std::exception& failure){error=failure.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"error",error},{"checks",checks},{"job",record}}.dump(2),false);
 std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
