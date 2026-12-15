#pragma once
#include "RecoveryJournal.hpp"
#include "RestartRecord.hpp"
#include "WindowsPath.hpp"
#include <cmath>
namespace udm {
// Only native creation can produce this live owner. The exposed small record
// is data, not a way to reconstruct its capability or prove catalog acceptance.
class CreatedRestartDraft {
 std::unique_ptr<RecoveryJournal> source,pin;const fs::path path,parts,previousParts;const Json description;
 CreatedRestartDraft(std::unique_ptr<RecoveryJournal> owned,fs::path destination,Json reference,fs::path fresh,fs::path prior):source(std::move(owned)),path(std::move(destination)),parts(std::move(fresh)),previousParts(std::move(prior)),description(std::move(reference)){}
 static std::string serialized(const Json& generation,const std::function<void()>& checkpoint){
  std::vector<const Json*> pending{&generation};while(!pending.empty()){if(checkpoint)checkpoint();const auto& value=*pending.back();pending.pop_back();if(value.is_binary()||value.is_discarded()||(value.is_number_float()&&!std::isfinite(value.get<double>())))throw std::runtime_error("Unsupported restart generation value.");if(value.is_structured())for(const auto& child:value)pending.push_back(&child);}
  auto raw=generation.dump();if(raw.size()>static_cast<size_t>(RecoveryFingerprint::maximumBytes))throw std::runtime_error("Restart generation exceeds its supported bound.");return raw;
 }
 static std::string generationDigest(const Json& generation,const std::function<void()>& checkpoint){return RecoveryFingerprint::digestBytes(serialized(generation,checkpoint),checkpoint);}
 static bool samePath(const fs::path& left,const fs::path& right){return left.is_absolute()&&right.is_absolute()&&windowsPath::equal(windowsPath::key(left),windowsPath::key(right));}
public:
 CreatedRestartDraft(const CreatedRestartDraft&)=delete;CreatedRestartDraft& operator=(const CreatedRestartDraft&)=delete;
 static std::unique_ptr<CreatedRestartDraft> create(const fs::path& destination,const Json& operation,const Json& generation,const std::function<void(const char*)>& observe={},const std::function<void()>& checkpoint={}){
  if(checkpoint)checkpoint();const auto raw=serialized(operation,checkpoint);const auto record=parseRestartRecord(raw);const auto attempt=str(record,"Attempt"),job=str(record,"Id");const auto& before=record.at("Before");
  if(yes(record,"Committed")||!RecoveryFingerprint::hex(attempt,32)||!destination.is_absolute()||destination.filename()!=wide(attempt+".json")||!windowsPath::equal(destination.parent_path().filename().wstring(),L"restarts"))throw std::runtime_error("A new restart needs its original uncommitted destination.");
  std::string previous;if(before.contains("RestartAttempt")){if(!before.at("RestartAttempt").is_string())throw std::runtime_error("Invalid previous restart identity.");previous=str(before,"RestartAttempt");if(!previous.empty()&&(!RecoveryFingerprint::hex(lower(previous),32)||lower(previous)==attempt))throw std::runtime_error("Invalid previous restart identity.");}
  const auto priorText=str(before,"PartsFolder");const auto prior=priorText.empty()?destination.parent_path().parent_path()/L"parts"/wide(job):fs::path(wide(priorText));
  if(!samePath(prior,fs::path(wide(str(record,"Parts")))))throw std::runtime_error("Restart inventory differs from the original generation.");
  const auto fresh=fs::path(wide(str(generation,"PartsFolder")));const auto status=str(generation,"Status");
  if(!generation.is_object()||str(generation,"Id")!=job||str(generation,"RestartAttempt")!=attempt||!fresh.is_absolute()||fresh.filename()!=wide(attempt)||samePath(fresh,prior)||(status!="Paused"&&status!="Queued")||str(generation,"Restarted").empty()||generation.contains("DuplicateOf")||!fs::path(wide(str(generation,"Folder"))).is_absolute()||str(generation,"FileName").empty()||safeName(str(generation,"FileName"))!=str(generation,"FileName"))throw std::runtime_error("Restart draft does not describe the expected next generation.");
  const auto digest=generationDigest(generation,checkpoint);auto created=RecoveryJournal::createNew(destination,raw,[&](const char* event){if(checkpoint)checkpoint();if(observe)observe(event);});
  Json reference={{"Schema",1},{"Kind","UDM created restart generation"},{"Job",job},{"Attempt",attempt},{"Previous",previous},{"Source",created->fingerprint(checkpoint).json()},{"GenerationSha256",digest}};
  created->discardSnapshotText();
  return std::unique_ptr<CreatedRestartDraft>(new CreatedRestartDraft(std::move(created),destination,std::move(reference),fresh,prior));
 }
 const Json& reference()const noexcept{return description;}
 const fs::path& journalPath()const noexcept{return path;}
 bool publicationPinned()const noexcept{return source&&source->isOpen()&&pin&&pin->isOpen();}
 std::unique_ptr<RecoveryJournal> pinOriginalName()const{if(!publicationPinned())throw std::runtime_error("The original source creator is no longer pinned.");auto current=RecoveryJournal::pinRead(path,*source);if(!current->fingerprint().same(RecoveryFingerprint::parse(description.at("Source"))))throw std::runtime_error("The original source name changed before acceptance publication.");return current;}
 // An enclosing owner may finish metadata/configuration after creation. It
 // must retain the same actual source and parts generation, then prove the
 // complete final row through its own exact containing catalog publication.
 std::string continuationDigest(const Json& generation,const std::function<void()>& checkpoint={})const{
  if(!publicationPinned()||str(generation,"Id")!=str(description,"Job")||str(generation,"RestartAttempt")!=str(description,"Attempt")||!samePath(fs::path(wide(str(generation,"PartsFolder"))),parts))throw std::runtime_error("The containing restart generation changed identity or lost its source guard.");return generationDigest(generation,checkpoint);
 }
 bool follows(const CreatedRestartDraft& parent)const{return str(description,"Job")==str(parent.description,"Job")&&lower(str(description,"Previous"))==str(parent.description,"Attempt")&&samePath(previousParts,parent.parts);}
 bool matchesGeneration(const Json& generation,const std::function<void()>& checkpoint={})const{if(checkpoint)checkpoint();return source&&source->isOpen()&&generationDigest(generation,checkpoint)==str(description,"GenerationSha256");}
 void pinGeneration(const Json& generation,const std::function<void()>& checkpoint={}){
  if(!matchesGeneration(generation,checkpoint))throw std::runtime_error("The restart generation changed before publication. Its old files were preserved.");if(pin)return;
  pin=RecoveryJournal::pinRead(path,*source);if(!pin->fingerprint(checkpoint).same(RecoveryFingerprint::parse(description.at("Source"))))throw std::runtime_error("The created restart source changed before publication.");
 }
 bool rollback()noexcept{pin.reset();if(!source)return false;try{auto claimed=RecoveryJournal::claim(path,*source);claimed->retire();source.reset();return true;}catch(...){return false;}}
 void release()noexcept{pin.reset();source.reset();}
};
}
