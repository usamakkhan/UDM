#include "BatchPublicationFixture.hpp"
#include <iostream>
namespace udm {struct CatalogCheckpointTestAccess {static void observe(Manager& m,std::function<void(const char*)> f){Lock lock(m.mutex);m.catalogCheckpoint=std::move(f);}};}
using namespace udm;
#ifdef UDM_RESTART_LIVE_PRIOR
static constexpr bool prior=true;
#else
static constexpr bool prior=false;
#endif
static size_t receiptCount(Manager& m){size_t count=0;const auto folder=m.root/L"restarts";if(fs::exists(folder))for(const auto& entry:fs::directory_iterator(folder))if(entry.path().extension()==L".json")++count;return count;}
int wmain(int argc,wchar_t** argv){if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);Json checks=Json::array(),cases=Json::array();std::string error;const auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{size_t index=0;const auto exercise=[&](const std::string& field,const std::string& scope,bool nested){
  const auto folder=root/wide("case-"+std::to_string(index++));Manager m(folder/L"state");auto f=batchPublicationFixture(m,folder,"restart");auto parent=m.add("https://example.invalid/other.bin",utf8((folder/L"other").wstring()),"other.bin","Main queue",true);auto owner=parent;
  if(nested){auto row=parent->data;row["Id"]=guid();row["FileName"]="child.bin";owner=std::make_shared<Job>(row);parent->audio=owner;}
  const auto before=owner->data;fs::path input=scope=="parent"?f.bytes.parent_path().parent_path():scope=="file"?f.bytes:f.bytes.parent_path();fs::path alias;
  if(field=="DefaultMedia"){const auto fresh=m.root/L"media"/wide(owner->id())/f.bytes.filename();fs::create_directories(fresh.parent_path());fs::rename(f.bytes,fresh);f.bytes=fresh;f.original->data["PartsFolder"]=utf8(fresh.parent_path().wstring());}
  if(scope=="hardlink"){alias=folder/L"alias.bin";if(!CreateHardLinkW(alias.c_str(),f.bytes.c_str(),nullptr))throw std::runtime_error("Cannot create live cleanup alias");input=alias;}
  if(field=="PrefixOnly"){input=f.bytes.parent_path();input+=L"-neighbor";fs::create_directories(input);atomicText(input/L"keep.bin","neighbor bytes",false);}
  m.save();bool reached=false;CatalogCheckpointTestAccess::observe(m,[&](const char* phase){if(std::string_view(phase)!="restart-cleanup-ready"||reached)return;reached=true;
   if(field=="SavedTarget"){owner->data["Folder"]=utf8(f.bytes.parent_path().wstring());owner->data["FileName"]=utf8(f.bytes.filename().wstring());owner->data["Status"]="Complete";}
   else if(field!="DefaultMedia")owner->data[field=="PrefixOnly"?"MediaFolder":field]=utf8(input.wstring());m.save();});
  const auto returned=acceptBatch(m,f);CatalogCheckpointTestAccess::observe(m,{});const bool unsafe=prior&&field!="PrefixOnly"&&field!="SavedTarget"&&!(field=="PartsFolder"&&scope=="folder");const bool retain=field!="PrefixOnly"&&!unsafe;
  check(reached&&returned.size()==1&&returned.front()==f.original,"Actual accepted restart observes the current live graph after its cleanup callback");
  check(retain?(fs::exists(f.bytes)&&fileHash(f.bytes)==f.digest&&receiptCount(m)>0):(!fs::exists(f.bytes)&&receiptCount(m)==0),unsafe?"Frozen prior cleanup removes its tiny inventoried file despite a current live reference":"Cleanup retains referenced inventory and permits an unrelated prefix neighbor");
  check(fileHash(f.untouched)==f.untouchedDigest&&(alias.empty()||fileHash(alias)==f.digest)&&(field!="PrefixOnly"||readText(input/L"keep.bin")=="neighbor bytes"),"Cleanup preserves unrelated, hard-linked and neighboring fixture bytes");
  owner->data=before;if(field=="DefaultMedia")owner->data["MediaFolder"]=utf8((folder/L"ended-media").wstring());m.save();m.recoverRestarts();check(!fs::exists(f.bytes)&&receiptCount(m)==0&&fileHash(f.untouched)==f.untouchedDigest,"Once live references end, ordinary recovery retires only the original inventoried file");
  cases.push_back({{"field",field},{"scope",scope},{"nested",nested},{"priorLiveReferenceRetired",unsafe}});m.stop();};
  for(const std::string field:{"PartsFolder","MediaFolder"})for(const std::string scope:{"folder","parent","file","hardlink"})for(bool nested:{false,true})exercise(field,scope,nested);
  for(const std::string field:{"PreviousPath","SavedTarget","DefaultMedia","PrefixOnly"})for(bool nested:{false,true})exercise(field,"file",nested);
 }catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"cases",cases},{"prior",prior},{"error",error},{"scope","Isolated tiny restart inventories only; actual current live ownership, retained receipts and eventual pruning. No real user downloads or IDM comparison."}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
