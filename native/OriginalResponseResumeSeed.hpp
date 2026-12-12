#pragma once
#include "Core.hpp"
#include "OriginalResponseResumeContext.hpp"
#include "../drivers/signed-network/DurableResponseSink.hpp"
namespace udm::originalResponseResume {
// Fields consumed by preparation or by the eventual request. Unrelated notes
// and limits remain live and are never installed from this old snapshot.
inline Json key(const Json& data){Json result=Json::object();for(const auto* name:{"Id","OriginalResponse","OriginalResponseHistory","Url","FileName","Folder","PartsFolder","Segments","Size","Received","ETag","Modified","ProtectedHeaders","ProtectedRequest","ProtectedBrowserProxy","ProtectedBrowserSession","SourceUrl","ProtectedAdaptive","ProtectedSabr","Queue","QueueMember","QueueOrigin","DuplicateOf","ReplacementOf","PreviousPath","ExpectedSha256","RequiresRequestCapture","RequiresMediaCapture","SabrSessionRefreshRequired"})if(auto found=data.find(name);found!=data.end())result[name]=*found;return result;}
// Caller pins the job separately. Held body/receipt handles exclude a writer;
// private seeds are durable and verified before any catalog adoption.
inline void stage(const fs::path& root,const std::string& id,Json& next,const Cancel* cancel=nullptr,const OriginalResponseResumeObserver* observer=nullptr){
 const auto check=[&]{if(cancel)cancel->check();};
 const auto phase=[&](const char* name){check();if(observer&&*observer)(*observer)(name);check();};
 const auto response=next.find("OriginalResponse");
 if(response==next.end()||str(*response,"State")!="Interrupted")throw std::runtime_error("This captured response is not an interrupted download.");
 const auto length=num(next,"Size",-1);
 if(length<=0||(str(next,"ETag").empty()&&str(next,"Modified").empty()))throw std::runtime_error("The captured response has no reliable file identity for resume. Refresh its address or add a new download.");
 phase("opening");const auto folder=root/L"responses"/wide(id);
 Handle body(CreateFileW((folder/L"body").c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr));
 Handle receipt(CreateFileW((folder/L"receipt").c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr));
 if(!body||!receipt)throw std::runtime_error("The original response is unavailable or still being written.");
 const auto received=udmnet::DurableResponseSink::recover(body.h,receipt.h);
 if(received.complete||!received.received||received.received>=static_cast<uint64_t>(length))throw std::runtime_error("The captured partial file cannot be continued as a byte range.");
 auto parts=folder/L"continuation";fs::create_directories(parts);auto part=parts/L"0000.part";
 phase("hashing-body");const auto hash=fileHash(body.h,check);
 if(!fs::exists(part)){
  auto staging=parts/(L".seed-"+wide(guid())+L".tmp");bool created=false;
  try{
   {Handle output(CreateFileW(staging.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,0,nullptr));if(!output)throw std::runtime_error("Cannot prepare captured bytes for resume.");created=true;
    LARGE_INTEGER beginning{};if(!SetFilePointerEx(body.h,beginning,nullptr,FILE_BEGIN))throw std::runtime_error("Cannot seek captured resume data.");
    phase("copying");std::vector<char> buffer(65536);DWORD count=0;
    for(;;){check();if(!ReadFile(body.h,buffer.data(),static_cast<DWORD>(buffer.size()),&count,nullptr))throw std::runtime_error("Cannot read captured resume data.");if(!count)break;for(DWORD offset=0;offset<count;){check();DWORD written=0;if(!WriteFile(output.h,buffer.data()+offset,count-offset,&written,nullptr)||!written)throw std::runtime_error("Cannot write captured resume data.");offset+=written;}}
    phase("flushing-seed");if(!FlushFileBuffers(output.h))throw std::runtime_error("Cannot flush captured resume data.");}
   phase("verifying-seed");if(fileHash(staging,check)!=hash)throw std::runtime_error("Captured resume staging failed verification.");
   phase("publishing-seed");if(!MoveFileExW(staging.c_str(),part.c_str(),MOVEFILE_WRITE_THROUGH))throw std::runtime_error("Cannot publish captured resume staging; existing data was preserved.");
  }catch(...){if(created){std::error_code error;fs::remove(staging,error);}throw;}
 }
 {Handle staged(CreateFileW(part.c_str(),GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_EXISTING,0,nullptr));if(!staged)throw std::runtime_error("Cannot open captured resume data exclusively.");
  phase("verifying-part");if(fileHash(staged.h,check)!=hash)throw std::runtime_error("Resume staging differs from the original response; both files were preserved.");
  phase("flushing-part");if(!FlushFileBuffers(staged.h))throw std::runtime_error("Cannot flush captured resume data.");}
 phase("prepared");next["OriginalResponseHistory"]=*response;next.erase("OriginalResponse");next["PartsFolder"]=utf8(parts.wstring());next["Segments"]=Json::array({{{"Index",0},{"Start",0},{"End",length-1},{"Done",received.received}}});next["Received"]=received.received;next["PreserveResumeIdentity"]=true;next["RefreshPendingValidation"]=true;
}
}
