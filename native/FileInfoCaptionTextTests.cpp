#include "FileInfoCaptionText.hpp"
#include <iostream>
using namespace udm;
int main(int argc,char** argv){if(argc!=2)return 2;const auto root=fs::absolute(wide(argv[1]));if(fs::exists(root))return 2;fs::create_directories(root);Json checks=Json::array();std::string error;auto check=[&](bool ok,const char* name){checks.push_back({{"name",name},{"passed",ok}});if(!ok)throw std::runtime_error(name);};
 try{std::set<std::string> keys,english;for(const auto& spec:fileInfoCaptionSpecs()){
  check(keys.insert(spec.key).second&&english.insert(spec.english).second,"Owned File Info captions have unique explicit identities and English labels");
  check(fileInfoCaptionText(spec,UiLocale::English)==spec.english,"English File Info captions retain their original literal spelling and accelerators");
  check(fileInfoCaptionText(spec,UiLocale::Spanish)==utf8(uiText(spec.key,L"missing",UiLocale::Spanish)),"Spanish File Info captions resolve their explicit resource");
  check(&fileInfoCaptionSpec(spec.english)==&spec,"Caption lookup retains the immutable resource identity");
 }
 for(const auto name:{"Other","A & B {category} %s Ω","", "<private> && filename"}){std::string escaped;for(char c:std::string(name)){if(c=='&')escaped+='&';escaped+=c;}check(fileInfoPathCaption(name,UiLocale::English)=="Remember this path for \""+escaped+"\" category","English category path caption retains literal data and ampersand escaping");check(fileInfoPathCaption(name,UiLocale::Spanish)=="Recordar esta ruta para la categoría \""+escaped+"\"","Spanish category path caption never interprets embedded braces or percent sequences");}
 const auto large=std::string(2*1024*1024,'x')+"& {category} Ω";const auto shown=fileInfoPathCaption(large,UiLocale::Spanish);check(shown.find(std::string(2*1024*1024,'x'))!=std::string::npos&&shown.find("&& {category} Ω")!=std::string::npos,"Literal category data is not truncated by short-template formatting limits");
 bool refused=false;try{fileInfoCaptionSpec("Opaque user-supplied title");}catch(const std::invalid_argument&){refused=true;}check(refused,"The owned caption catalog does not silently translate arbitrary external values");
 }catch(const std::exception& e){error=e.what();}atomicText(root/L"results.json",Json{{"passed",error.empty()},{"checks",checks},{"error",error}}.dump(2),false);std::cout<<checks.size()<<" checks\n";return error.empty()?0:1;}
