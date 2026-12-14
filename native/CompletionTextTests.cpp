#include "Core.hpp"
#include "CompletionText.hpp"
#include <iostream>
using namespace udm;
int wmain(int argc,wchar_t** argv){
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 2;fs::create_directories(root);Json checks=Json::array();std::string error;
 const auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{
  const std::pair<i64,const char*> sizes[]={{-1,""},{0,"0 Bytes"},{1,"1 Bytes"},{1023,"1023 Bytes"},{1024,"1.00  KB (1024 Bytes)"},{1025,"1.00  KB (1025 Bytes)"},{1048575,"1023.99  KB (1048575 Bytes)"},{1048576,"1.00  MB (1048576 Bytes)"},{4194304,"4.00  MB (4194304 Bytes)"},{1099511627776,"1.00  TB (1099511627776 Bytes)"}};
  for(const auto& [size,text]:sizes){check(completionOutputSizeText(size,UiLocale::English)==text,"Reference size formatting preserves exact English bytes and integer hundredths");auto spanish=std::string(text);for(size_t p=0;(p=spanish.find("Bytes",p))!=std::string::npos;p+=5)spanish.replace(p,5,"bytes");check(completionOutputSizeText(size,UiLocale::Spanish)==spanish,"Spanish changes only the owned byte unit while retaining every numeric digit");}
  const auto large=completionOutputSizeText(std::numeric_limits<i64>::max(),UiLocale::Spanish);check(large.find("9223372036854775807 bytes")!=std::string::npos,"Maximum supported size retains its complete exact byte count");
  check(completionSummaryText(4,0,UiLocale::English)=="Download complete\r\nDownloaded 4 Bytes","Ordinary completion retains its exact reference English summary");
  check(completionSummaryText(4,6,UiLocale::English)=="Download complete\r\nDownloaded 6 Bytes\r\nSaved file: 4 Bytes","Track totals and final file sizes remain separate exact values");
  check(completionSummaryText(4,6,UiLocale::Spanish)=="Descarga completada\r\nDescargado 6 bytes\r\nArchivo guardado: 4 bytes","Spanish preserves the downloaded-track versus saved-output distinction");
  check(completionSummaryText(4,4,UiLocale::Spanish)=="Descarga completada\r\nDescargado 4 bytes","Equal track and final sizes do not invent an additional summary line");
  check(completionSummaryText(-1,6,UiLocale::Spanish)=="Descarga completada","Unknown final size preserves the prior summary eligibility rule");
  for(const auto locale:{UiLocale::English,UiLocale::Spanish}){
   check(std::wstring(completionAddressCaption(false,locale))==(locale==UiLocale::Spanish?L"Dirección":L"Address"),"Available source caption follows the explicitly requested locale");
   check(std::wstring(completionAddressCaption(true,locale))==(locale==UiLocale::Spanish?L"Dirección (no disponible)":L"Address (unavailable)"),"Unavailable source never becomes a guessed address");
  }
  for(const auto state:{"Pending","Running","Finished","Attention","Failed","Interrupted","Unknown","External & {state}"}){
   const std::string message="Download complete & {count} %s Ω\r\nraw external diagnostic";Json data={{"ScanResult",{{"Status",state},{"Message",message}}}};const auto before=data;
   check(completionScannerText(data,UiLocale::English)=="Virus check: "+scannerSummary(data),"English scanner summary stays byte-for-byte compatible");
   const auto translated=completionScannerText(data,UiLocale::Spanish);check(translated.rfind("Análisis antivirus: ",0)==0&&translated.substr(translated.size()-message.size())==message&&data==before,"Scanner messages remain literal and immutable under Spanish presentation");
   if(std::string(state)=="External & {state}")check(translated.find(state)!=std::string::npos,"Unknown scanner states remain literal rather than acquiring completion eligibility");
  }
  Json largeMessage={{"ScanResult",{{"Status","Finished"},{"Message",std::string(2*1024*1024,'x')+"{other} & Ω"}}}};const auto message=str(largeMessage["ScanResult"],"Message");const auto shown=completionScannerText(largeMessage,UiLocale::Spanish);check(shown.substr(shown.size()-message.size())==message,"Long external scanner messages are not truncated by the bounded template formatter");
  check(completionScannerText(Json::object(),UiLocale::Spanish)=="Análisis antivirus: No analizado por UDM","Absent scanner details retain an explicit unavailable state");
  check(completionScannerText(Json{{"ScanResult",nullptr}},UiLocale::Spanish)=="Análisis antivirus: No analizado por UDM","Malformed imported scanner details are not presented as a successful scan");
 }catch(const std::exception& e){error=e.what();}
 atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(error.empty()?"passed":error)<<"\n";return error.empty()?0:1;
}
