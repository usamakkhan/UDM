#include "QuotaWarningText.hpp"
#include <iostream>
using namespace udm;
int main(int argc,char** argv){if(argc!=2)return 2;const auto root=fs::absolute(wide(argv[1]));if(fs::exists(root))return 2;fs::create_directories(root);Json checks=Json::array();std::string error;
 auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{for(i64 hours:{1,2,168})for(i64 limit:std::initializer_list<i64>{0,1024,1048576,104857600000000LL})for(i64 seconds:{0,1,59,60,3599,3600,604800}){
  Json value={{"Waiting",true},{"LimitBytes",limit},{"Hours",hours},{"Seconds",seconds},{"PeriodStart",123},{"External","& {limit} Ω"}};const auto before=value;
  const auto english="The download limit of "+bytes(limit)+" every "+std::to_string(hours)+" hour(s) has been reached.\r\n\r\n"+quotaWaitText(value)+"\r\nYou can change the limit in Options > Connection.";
  check(quotaWarningText(value,UiLocale::English)==english,"English quota warning preserves the complete existing message");
  const auto spanish="Se alcanzó el límite de descarga de "+bytes(limit)+" cada "+std::to_string(hours)+" hora(s).\r\n\r\n"+progressQuotaText(value,UiLocale::Spanish)+"\r\nPuede cambiar el límite en Opciones > Conexión.";
  check(quotaWarningText(value,UiLocale::Spanish)==spanish,"Spanish quota warning retains every numeric value and translated resumption time");
  check(value==before,"Warning presentation preserves complete quota input including opaque fields");
 }
 for(const auto locale:{UiLocale::English,UiLocale::Spanish}){setActiveUiLocale(locale);Json value={{"Waiting",true},{"LimitBytes",1048576},{"Hours",1},{"Seconds",3665}};check(quotaWarningText(value)==quotaWarningText(value,locale),"Default warning formatting follows the active acknowledged locale");}
 setActiveUiLocale(UiLocale::English);
 }catch(const std::exception& e){error=e.what();}atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks\n";return error.empty()?0:1;}
