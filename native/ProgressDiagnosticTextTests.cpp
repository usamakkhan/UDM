#include "ProgressValueText.hpp"
#include <iostream>
using namespace udm;
int wmain(int argc,wchar_t** argv){
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 2;fs::create_directories(root);Json checks=Json::array();std::string error;
 const auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{
  const std::pair<const char*,const char*> states[]={{"Pending","Pendiente"},{"Running","En curso"},{"Finished","Finalizado"},{"Attention","Requiere atención"},{"Failed","Fallido"},{"Interrupted","Interrumpido"},{"Unknown","Desconocido"},{"Finalizado","Finalizado"},{"Custom {state} Ω","Custom {state} Ω"}};
  const std::string message="Finished {path} %n & Ω";
  for(const auto& state:states)for(int exit:{0,1}){
   Json data={{"ScanResult",{{"Status",state.first},{"Message",message},{"ExitCode",exit}}}};const auto before=data;const bool gate=scannerAllowsCompletion(data);
   check(progressScannerText(data,UiLocale::English)==scannerSummary(data),"English scanner summary remains byte compatible");
   check(progressScannerText(data,UiLocale::Spanish)==std::string(state.second)+": "+message,"Only known scanner status is translated; external message stays literal");
   check(data==before&&scannerAllowsCompletion(data)==gate&&gate==(std::string(state.first)=="Finished"&&exit==0),"Display text cannot grant completion or mutate scanner evidence");
  }
  for(const Json result:{Json(),Json("Finished"),Json(0),Json::array()}){Json data={{"ScanResult",result}};const auto before=data;check(progressScannerText(data,UiLocale::English)=="Not scanned by UDM"&&progressScannerText(data,UiLocale::Spanish)=="No analizado por UDM"&&data==before,"Malformed scanner data retains the no-scan display without mutation");}
  check(progressScannerText(Json::object(),UiLocale::Spanish)=="No analizado por UDM"&&scannerAllowsCompletion(Json::object()),"Absent scanner evidence retains existing completion semantics");
  Json missing={{"ScanResult",Json::object()}};check(progressScannerText(missing,UiLocale::Spanish)=="Desconocido: "&&!scannerAllowsCompletion(missing),"Missing status uses translated Unknown without granting completion");
  const std::pair<const char*,const char*> phases[]={{"Assembling file","Ensamblando archivo"},{"Combining streams","Combinando pistas"},{"Complete","Completada"},{"Complete (no captions in recorded interval)","Completada (sin subtítulos en el intervalo grabado)"},{"Paused","En pausa"},{"Publishing prepared file","Publicando archivo preparado"},{"Receiving segments","Recibiendo segmentos"},{"Receiving streams","Recibiendo pistas"},{"Retrying connection","Reintentando conexión"},{"Streams retained","Pistas retenidas"},{"Verifying output","Verificando la salida"},{"Verifying saved tracks","Verificando pistas guardadas"},{"Waiting for confirmation","Esperando confirmación"},{"Failed","Fallida"}};
  for(const auto& phase:phases){check(progressMediaPhaseText(phase.first,UiLocale::English)==phase.first,"English media phases retain producer wording");check(progressMediaPhaseText(phase.first,UiLocale::Spanish)==phase.second,"Known media phases receive resource translations");}
  for(const std::string phase:{"","Server busy; retrying in 2 sec","Failed {phase} Ω","Completada"})check(progressMediaPhaseText(phase,UiLocale::Spanish)==phase,"Unrecognized or parameterized media diagnostics remain literal");
  const std::string large=std::string(2*1024*1024,'x')+message;Json data={{"MediaPhase","Receiving streams"},{"ScanResult",{{"Status","Finished"},{"Message",large},{"ExitCode",0}}}};const auto before=data;
  const auto english=progressInformationText(data,"Paused","sample.bin","",UiLocale::English),spanish=progressInformationText(data,"Paused","sample.bin","",UiLocale::Spanish);
  check(english.find("Media phase: Receiving streams")!=std::string::npos&&english.find("Virus check: Finished: "+large)!=std::string::npos,"English Information retains phase and complete scanner evidence");
  check(spanish.find("Combinando pistas")==std::string::npos&&spanish.find("Recibiendo pistas")!=std::string::npos&&spanish.find("Finalizado: "+large)!=std::string::npos&&data==before,"Information translates structured fields without truncation, recursive formatting or state mutation");
 }catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
