#include "CatalogAdmissionRegistry.hpp"
#include <future>
#include <iostream>
using namespace udm;
namespace udm {struct CatalogCheckpointTestAccess {static CatalogAdmissionRegistry& registry(Manager& m){return *m.admissionRegistry;}};}
static Json checks=Json::array();
static void check(bool value,const char* name){checks.push_back({{"name",name},{"passed",value}});if(!value)throw std::runtime_error(name);}
static bool refused(const std::function<void()>& action){try{action();return false;}catch(const std::exception&){return true;}}
int wmain(int argc,wchar_t** argv){if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);std::string error;
 try{Manager m(root/L"state"),other(root/L"other");m.state["BrowserCaptures"]=Json::object();other.state["BrowserCaptures"]=Json::object();auto& registry=CatalogCheckpointTestAccess::registry(m);
  const auto preview=[&]{Lock lock(m.mutex);return CatalogAdmissionRegistry::controlCaptureOutcomes(m);};
  check(preview()==m.state["BrowserCaptures"],"An empty registry returns exact canonical capture rows");
  auto lease=registry.acquire("fixture","binding");check(preview().empty()&&!lease.committed(),"A preparing owner without a reservation neither projects nor accepts a capture");
  const auto id=guid();auto proposal=std::make_shared<const CatalogAdmissionReservation>("fixture",Json{{"Id",id},{"Folder",utf8((root/L"files").wstring())},{"FileName","file.bin"},{"Status","Awaiting confirmation"}},Json{{"protocol",3},{"status","accepted"},{"id",id},{"fingerprint","binding"}});lease.prepare(proposal);
  auto before=m.snapshot();auto projected=preview();check(projected.size()==1&&str(projected["fixture"],"status")=="accepted"&&!lease.committed()&&m.snapshot()==before,"An active preview projects immutable native intent without installing state or acknowledging it");
  {Lock lock(other.mutex);check(CatalogAdmissionRegistry::controlCaptureOutcomes(other).empty(),"Another Manager cannot observe or adopt this pending reservation");}
  auto snapshot=m.snapshot();auto ticket=registry.overlay(snapshot);check(snapshot["BrowserCaptures"]==projected&&snapshot["Downloads"].size()==1,"Actual publication and preview select the same prepared reservation");
  auto resolving=std::async(std::launch::async,[&]{return lease.resolve();});bool held=false;for(int i=0;i<2000;++i){if(registry.lookup("fixture").phase==CatalogAdmissionRegistry::Phase::Resolving){held=true;break;}Sleep(1);}
  const bool previewRefused=refused([&]{preview();});const bool writerRefused=refused([&]{auto next=m.snapshot();registry.overlay(next);});ticket={};const bool accepted=resolving.get();
  check(held&&previewRefused&&writerRefused,"Preview and publication refuse the same unresolved captured-write outcome");check(!accepted&&!lease.committed()&&preview()==m.state["BrowserCaptures"],"An exhausted resolving owner supplies no previewed acceptance after every uncommitted ticket retires");
  auto rejected=m.snapshot();auto noTicket=registry.overlay(rejected);check(!noTicket&&rejected==m.snapshot(),"An uncommitted resolved owner is omitted from both paths");lease.release();check(registry.lookup("fixture").phase==CatalogAdmissionRegistry::Phase::Missing,"Failed ownership retires after its real captured-ticket lifetime ends");
  auto committed=registry.acquire("fixture","binding");committed.prepare(proposal);auto published=m.snapshot();auto durable=registry.overlay(published);durable.published(1);check(committed.resolve()&&preview()==published["BrowserCaptures"]&&m.snapshot()==before,"Synthetic ticket acknowledgement retains projection until live installation; preview itself stays read only");
  {Lock lock(m.mutex);m.state["BrowserCaptures"]=published["BrowserCaptures"];m.jobs.push_back(std::make_shared<Job>(published["Downloads"].at(0)));committed.installed();}
  auto installed=m.snapshot();auto installedTicket=registry.overlay(installed);check(!installedTicket&&preview()==installed["BrowserCaptures"]&&installed["Downloads"].size()==1,"Installed ownership uses canonical receipts without adding another job or publication ticket");
  durable={};committed.release();check(registry.lookup("fixture").phase==CatalogAdmissionRegistry::Phase::Missing,"Installed native ownership retires without leaving a stale projection");
  m.jobs.clear();m.state["BrowserCaptures"]=Json::object();m.stop();other.stop();
 }catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"error",error},{"scope","Selection/preview unit checks with real native registry ownership and synthetic publication tickets. No ticket in this harness proves physical file durability; real containing-write tests run separately."}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
