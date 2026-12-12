#pragma once
#include "RecoveryJournal.hpp"
#include <regex>
namespace udm {
// Read-only scheduling hint, never a cached receipt or deletion authority.
// Positive/uncertain results require the unchanged canonical locked reread.
class RestartReceiptProbe {
 static bool ordinary(fs::path path,const std::function<void()>& check){for(;!path.empty();){check();const auto flags=GetFileAttributesW(path.c_str());if(flags!=INVALID_FILE_ATTRIBUTES){if(flags&FILE_ATTRIBUTE_REPARSE_POINT)return false;}else{const auto error=GetLastError();if(error!=ERROR_FILE_NOT_FOUND&&error!=ERROR_PATH_NOT_FOUND)return false;}auto parent=path.parent_path();if(parent==path)break;path=std::move(parent);}return true;}
public:
 struct Result {bool canonical=false,boundedFallback=false;size_t entries=0,bytes=0;};
 static Result inspect(const fs::path& root,const std::function<bool()>& cancelled,const std::function<void(const char*)>& observe={},size_t entryLimit=256,size_t byteLimit=64*1024*1024){
  const auto check=[&]{if(cancelled&&cancelled())throw Cancelled();};
  const auto checkpoint=[&](const char* point){check();if(observe)observe(point);check();};
  Result result;const auto fallback=[&]{result.canonical=true;return result;};
  checkpoint("restart-discovery-enumerate");const auto directory=root/L"restarts";if(!ordinary(directory,check))return fallback();std::error_code error;fs::directory_iterator current(directory,error),end;
  if(error==std::errc::no_such_file_or_directory)return result;if(error)return fallback();
  static const std::regex identifier("[a-fA-F0-9]{32}");
  while(current!=end){check();if(result.entries>=entryLimit||result.bytes>=byteLimit){result.boundedFallback=true;return fallback();}++result.entries;const auto path=current->path();
   if(lower(utf8(path.extension().wstring()))==".json"&&ordinary(path,check)){
    const bool regular=current->is_regular_file(error);if(error)return fallback();
    if(regular){checkpoint("restart-discovery-read");std::unique_ptr<RecoveryJournal> held;
     // Large receipts go straight to canonical recovery without a duplicate body read.
     const auto readLimit=std::min<size_t>(64*1024,byteLimit-result.bytes);
     try{held=RecoveryJournal::snapshot(path,readLimit,[&](const char*){check();});}
     catch(const Cancelled&){throw;}catch(const std::exception&){check();return fallback();}
     // Charge the possible UTF-8 BOM too, conservatively bounding raw reads.
     result.bytes+=std::min(readLimit,held->text().size()+3);checkpoint("restart-discovery-parse");Json operation;bool parsed=false;
     try{operation=Json::parse(held->text(),[&](int,Json::parse_event_t,Json&){check();return true;});parsed=true;}catch(const Json::exception&){}
     checkpoint("restart-discovery-parsed");
     if(parsed&&num(operation,"Schema")==1&&operation.contains("Before")&&operation.at("Before").is_object()&&operation.contains("Files")&&operation.at("Files").is_array()){
      const auto id=str(operation,"Id"),attempt=str(operation,"Attempt");
      if(std::regex_match(id,identifier)&&std::regex_match(attempt,identifier)&&id==str(operation.at("Before"),"Id")&&attempt==utf8(path.stem().wstring()))return fallback();
     }
    }
   }
   current.increment(error);if(error)return fallback();
  }return result;
 }
};
}
