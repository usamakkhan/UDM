#include "Core.hpp"
#include <limits>
#include <iostream>
static uint64_t comparisons=0;
static int measuredOrdinal(LPCWCH left,int leftCount,LPCWCH right,int rightCount,BOOL ignoreCase){++comparisons;return ::CompareStringOrdinal(left,leftCount,right,rightCount,ignoreCase);}
#define CompareStringOrdinal measuredOrdinal
#include "MainShellText.hpp"
namespace previous {using namespace ::udm;
#include "reference/queue_labels_10_75.hpp"
}
#undef CompareStringOrdinal
using namespace udm;
static double stamp(){LARGE_INTEGER n,f;QueryPerformanceCounter(&n);QueryPerformanceFrequency(&f);return 1000.0*n.QuadPart/f.QuadPart;}
int wmain(int argc,wchar_t** argv){if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 2;fs::create_directories(root);Json checks=Json::array(),samples=Json::array();std::string error;auto check=[&](bool passed,const char* name){checks.push_back({{"name",name},{"passed",passed}});if(!passed)throw std::runtime_error(name);};
 try{for(int count:{100,1000,4096}){NavigationTreeSnapshot view;view.queueNames={"Primary","Sync"};view.queueRoles={{"Primary","Download"},{"Sync","Synchronization"}};
   for(int i=0;i<count;++i){char suffix[32];sprintf_s(suffix,"%08d",i);view.queueNames.push_back(std::string("Cola ")+suffix+" Ω");}for(const auto& name:view.queueNames)view.queueLabels[name]=name;const auto before=view.structureKey();QueueLabels reference;
   for(bool old:{true,false,false,true}){comparisons=0;auto began=stamp();auto result=old?previous::udm::localizedNavigationQueues(view,UiLocale::Spanish):localizedNavigationQueues(view,UiLocale::Spanish);auto elapsed=stamp()-began;samples.push_back({{"customQueues",count},{"frozen1075",old},{"ordinalCalls",comparisons},{"elapsedMs",elapsed}});if(reference.empty())reference=result;check(result==reference,"Indexed and frozen helpers return identical complete alias maps");if(!old)check(comparisons<static_cast<uint64_t>(count+2)*40,"Indexed alias reservation stays within a logarithmic comparison envelope");else check(comparisons>static_cast<uint64_t>(count)*count/3,"Frozen control retains its known quadratic comparison workload");}
   check(view.structureKey()==before,"Both scale paths leave every queue identity unchanged");
  }
  NavigationTreeSnapshot unicode;unicode.queueNames={"Primary","COLA PRINCIPAL DE DESCARGAS","cola principal de descargas (personalizada)","SYNC","COLA DE SINCRONIZACIÓN","Γειά σου","ΓΕΙΆ ΣΟΥ","User & queue"};unicode.queueRoles={{"Primary","Download"},{"SYNC","Synchronization"}};for(const auto& name:unicode.queueNames)unicode.queueLabels[name]=name;auto current=localizedNavigationQueues(unicode,UiLocale::Spanish),old=previous::udm::localizedNavigationQueues(unicode,UiLocale::Spanish);check(current==old,"Unicode case variants, accents, repeated aliases and ampersands match the frozen oracle");check(current.at("COLA DE SINCRONIZACIÓN")=="COLA DE SINCRONIZACIÓN (personalizada)","Accented ordinal collisions retain the literal custom prefix");check(current.at("ΓΕΙΆ ΣΟΥ")=="ΓΕΙΆ ΣΟΥ (personalizada)","Non-Latin case collisions use the same display-only alias rule");
  Json queues=Json::array();for(const auto& name:unicode.queueNames)queues.push_back({{"Name",name},{"DefaultQueueRole",unicode.queueRoles[name]}});unicode.queueLabels=queueDisplayLabels(queues);check(localizedQueueLabels(queues,UiLocale::Spanish)==localizedNavigationQueues(unicode,UiLocale::Spanish),"Detached catalog and navigation routes produce one complete alias cohort");check(localizedQueueLabels(queues,UiLocale::English)==queueDisplayLabels(queues),"English dynamic-menu labels retain the established catalog presentation");
 }catch(const std::exception& failure){error=failure.what();}atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"samples",samples},{"instrumentedOrdinalCalls",true},{"timingScope","Helper process only; not installed UDM or IDM latency"},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;}
