#pragma once
#include "RecoveryJournal.hpp"
#include "RestartRecord.hpp"
#include "RestartDecisionSnapshot.hpp"
namespace udm {
// In-memory source summary bound to the raw snapshot. No request/inventory body
// is copied into it; the corresponding live journal must still be supplied.
class RestartDraftFingerprint {
 RecoveryFingerprint source;std::string jobValue,attemptValue,previousValue;
 RestartDraftFingerprint(RecoveryFingerprint fp,std::string job,std::string attempt,std::string previous):source(std::move(fp)),jobValue(std::move(job)),attemptValue(std::move(attempt)),previousValue(std::move(previous)){}
public:
 static RestartDraftFingerprint capture(RecoveryJournal& journal,const std::function<void()>& checkpoint={}){
  if(checkpoint)checkpoint();if(!journal.isOpen()||!journal.hasText())throw std::runtime_error("The original restart draft text is unavailable.");const auto record=parseRestartRecord(journal.text());if(checkpoint)checkpoint();
  const auto job=str(record,"Id"),attempt=str(record,"Attempt");std::string previous;const auto& before=record.at("Before");if(before.contains("RestartAttempt")){if(!before.at("RestartAttempt").is_string())throw std::runtime_error("Invalid original restart ancestry.");previous=str(before,"RestartAttempt");}
  if(yes(record,"Committed")||!RecoveryFingerprint::hex(job,32)||!RecoveryFingerprint::hex(attempt,32)||(!previous.empty()&&!RecoveryFingerprint::hex(previous,32)))throw std::runtime_error("An immutable acceptance requires a canonical original uncommitted draft.");
  return RestartDraftFingerprint(journal.fingerprint(checkpoint),job,attempt,previous);
 }
 const RecoveryFingerprint& fingerprint()const noexcept{return source;}
 const std::string& job()const noexcept{return jobValue;}
 const std::string& attempt()const noexcept{return attemptValue;}
 const std::string& previous()const noexcept{return previousValue;}
};

// Prototype schema-one proof data. No catalog format-five route or acceptance
// writer/retirement is enabled. Parsing/matching these types grants no IO right.
class RestartAcceptanceDescriptor {
 Json value;
 explicit RestartAcceptanceDescriptor(Json record):value(std::move(record)){}
 static void fields(const Json& value,std::initializer_list<const char*> names){if(!value.is_object()||value.size()!=names.size())throw std::runtime_error("Unsupported restart acceptance layout.");for(auto name:names)if(!value.contains(name))throw std::runtime_error("Incomplete restart acceptance record.");}
 static bool textHex(const Json& value,const char* key,size_t size){return value.contains(key)&&value.at(key).is_string()&&RecoveryFingerprint::hex(str(value,key),size);}
 static Json decode(const std::string& raw,const std::function<void()>& checkpoint){
  if(raw.size()>maximumBytes)throw std::runtime_error("Restart acceptance exceeds its supported bound.");std::vector<std::set<std::string>> objects;
  return Json::parse(raw,[&](int depth,Json::parse_event_t event,Json& value){if(checkpoint)checkpoint();if(depth>16)throw std::runtime_error("Restart acceptance nesting exceeds its supported bound.");if(event==Json::parse_event_t::object_start)objects.emplace_back();else if(event==Json::parse_event_t::object_end)objects.pop_back();else if(event==Json::parse_event_t::key){if(objects.empty()||!objects.back().insert(value.get<std::string>()).second)throw std::runtime_error("Ambiguous restart acceptance fields.");}return true;});
 }
 static void common(const Json& record){
  if(!record.at("Schema").is_number_integer()||num(record,"Schema")!=1||!textHex(record,"RootOrigin",32)||!textHex(record,"Job",32)||!textHex(record,"Attempt",32))throw std::runtime_error("Unsupported restart acceptance identity.");
  const auto source=RecoveryFingerprint::parse(record.at("Source"));if(num(source.json(),"Bytes")==0)throw std::runtime_error("An original restart draft cannot be empty.");const auto& chain=record.at("Chain");if(!chain.is_array()||chain.empty()||chain.size()>maximumChain)throw std::runtime_error("Unsupported restart acceptance ancestry bound.");std::set<std::string> attempts,objects;
  for(size_t i=0;i<chain.size();++i){const auto& node=chain[i];fields(node,{"Attempt","Previous","Source"});if(!textHex(node,"Attempt",32)||!node.at("Previous").is_string()||!attempts.insert(str(node,"Attempt")).second)throw std::runtime_error("Invalid or repeated restart acceptance ancestor.");const auto fp=RecoveryFingerprint::parse(node.at("Source"));if(num(fp.json(),"Bytes")==0||!objects.insert(fp.json().at("Volume").dump()+":"+str(fp.json(),"FileId")).second)throw std::runtime_error("Restart ancestry repeats a source object.");const auto previous=str(node,"Previous");if(i+1<chain.size()){if(!RecoveryFingerprint::hex(previous,32)||previous!=str(chain.at(i+1),"Attempt"))throw std::runtime_error("Incomplete restart acceptance chain.");}else if(!previous.empty())throw std::runtime_error("Retired/missing ancestry requires a separate durable disposition.");}
  if(str(chain.front(),"Attempt")!=str(record,"Attempt")||!RecoveryFingerprint::parse(chain.front().at("Source")).same(source))throw std::runtime_error("Restart acceptance source disagrees with its chain.");
  const auto& decision=record.at("Decision");fields(decision,{"Catalog","GenerationSha256","RoutingSha256"});if(num(RecoveryFingerprint::parse(decision.at("Catalog")).json(),"Bytes")==0||!textHex(decision,"GenerationSha256",64)||!textHex(decision,"RoutingSha256",64))throw std::runtime_error("Invalid restart catalog disposition proof.");const auto catalogKey=decision.at("Catalog").at("Volume").dump()+":"+str(decision.at("Catalog"),"FileId");if(objects.count(catalogKey))throw std::runtime_error("An original draft cannot alias the decision catalog.");
 }
 static Json shared(const Json& record){Json result=Json::object();for(auto key:{"Schema","RootOrigin","Job","Attempt","Source","Chain","Decision"})result[key]=record.at(key);return result;}
public:
 static constexpr size_t maximumBytes=64*1024,maximumChain=128;
 static RestartAcceptanceDescriptor parse(const std::string& raw,const std::function<void()>& checkpoint={}){
  auto record=decode(raw,checkpoint);fields(record,{"Schema","Kind","RootOrigin","Job","Attempt","Source","Chain","Decision","Acceptance","Stage","Final"});common(record);
  if(!record.at("Kind").is_string()||str(record,"Kind")!="UDM restart acceptance preparation"||!record.at("Stage").is_string()||!record.at("Final").is_string())throw std::runtime_error("Unsupported restart acceptance preparation.");const auto stage=str(record,"Stage"),prefix=std::string(".udm-restart-acceptance-"),suffix=std::string(".stage");if(stage.size()!=prefix.size()+32+suffix.size()||stage.compare(0,prefix.size(),prefix)||stage.compare(stage.size()-suffix.size(),suffix.size(),suffix)||!RecoveryFingerprint::hex(stage.substr(prefix.size(),32),32)||str(record,"Final")!=str(record,"Attempt")+".json")throw std::runtime_error("Invalid restart acceptance names.");const auto acceptance=RecoveryFingerprint::parse(record.at("Acceptance"));if(num(acceptance.json(),"Bytes")==0||num(acceptance.json(),"Bytes")>static_cast<i64>(maximumBytes))throw std::runtime_error("Unsupported acceptance object length.");
  const auto identityKey=[](const Json& fp){return fp.at("Volume").dump()+":"+str(fp,"FileId");};const auto object=identityKey(acceptance.json());if(object==identityKey(record.at("Decision").at("Catalog")))throw std::runtime_error("Acceptance and catalog cannot be the same object.");for(const auto& node:record.at("Chain"))if(object==identityKey(node.at("Source")))throw std::runtime_error("Acceptance cannot alias an original draft.");return RestartAcceptanceDescriptor(std::move(record));
 }
 static Json parsePayload(const std::string& raw,const std::function<void()>& checkpoint={}){
  auto record=decode(raw,checkpoint);fields(record,{"Schema","Kind","RootOrigin","Job","Attempt","Source","Chain","Decision"});common(record);if(!record.at("Kind").is_string()||str(record,"Kind")!="UDM immutable restart acceptance")throw std::runtime_error("Unsupported immutable restart acceptance payload.");return record;
 }
 const Json& json()const noexcept{return value;}
 struct Source {RecoveryJournal* journal=nullptr;const RestartDraftFingerprint* draft=nullptr;};
 enum class DecisionMatch {RecordedSnapshot,ForeignRoot,ForeignGeneration,ForeignSource,ForeignCatalog,ForeignRouting};
 // A native-created generation and routing observed in the original captured
 // catalog. This still proves no containing-writer acknowledgement/retention.
 DecisionMatch matchDecisionSnapshot(const RestartDecisionSnapshot& snapshot)const{
  if(snapshot.origin()!=str(value,"RootOrigin"))return DecisionMatch::ForeignRoot;
  if(snapshot.job()!=str(value,"Job")||snapshot.attempt()!=str(value,"Attempt"))return DecisionMatch::ForeignGeneration;
  if(snapshot.source().dump()!=value.at("Source").dump())return DecisionMatch::ForeignSource;
  const auto& actual=snapshot.decision();const auto& expected=value.at("Decision");
  if(actual.at("Catalog").dump()!=expected.at("Catalog").dump())return DecisionMatch::ForeignCatalog;
  if(actual.at("GenerationSha256")!=expected.at("GenerationSha256"))return DecisionMatch::ForeignGeneration;
  if(actual.at("RoutingSha256")!=expected.at("RoutingSha256"))return DecisionMatch::ForeignRouting;
  return DecisionMatch::RecordedSnapshot;
 }
 enum class Match {RecordedInputs,ForeignRoot,Unavailable,ForeignCatalog,ForeignAcceptance,InvalidPayload,ConflictingPayload,IncompleteChain,ForeignSource,AnchoredInputs,InvalidAnchor,MissingAnchor,ConflictingAnchor,UnsupportedAnchor};
private:
 Match matchArtifacts(RecoveryJournal* acceptance,const std::vector<Source>& sources,const std::function<void()>& checkpoint)const{
  if(!acceptance->fingerprint(checkpoint).same(RecoveryFingerprint::parse(value.at("Acceptance"))))return Match::ForeignAcceptance;
  Json payload;try{payload=parsePayload(acceptance->text(),checkpoint);}catch(const Cancelled&){throw;}catch(const std::exception&){return Match::InvalidPayload;}if(shared(payload)!=shared(value))return Match::ConflictingPayload;if(sources.size()!=value.at("Chain").size())return Match::IncompleteChain;
  for(size_t i=0;i<sources.size();++i){if(checkpoint)checkpoint();const auto& input=sources[i];if(!input.journal||!input.draft||!input.journal->isOpen())return Match::Unavailable;const auto& node=value.at("Chain").at(i);if(input.draft->job()!=str(value,"Job")||input.draft->attempt()!=str(node,"Attempt")||input.draft->previous()!=str(node,"Previous")||!input.journal->fingerprint(checkpoint).same(input.draft->fingerprint())||!input.draft->fingerprint().same(RecoveryFingerprint::parse(node.at("Source"))))return Match::ForeignSource;}
  return Match::RecordedInputs;
 }
public:

 // An observational tuple match only. Decision generation/routing hashes must
 // still be proved by the containing owner, as must root/name/retirement rights.
 Match matchCapturedInputs(const std::string& expectedOrigin,RecoveryJournal* catalog,RecoveryJournal* acceptance,const std::vector<Source>& sources,const std::function<void()>& checkpoint={})const{
  if(checkpoint)checkpoint();if(expectedOrigin!=str(value,"RootOrigin"))return Match::ForeignRoot;if(!catalog||!acceptance||!catalog->isOpen()||!acceptance->isOpen()||!acceptance->hasText())return Match::Unavailable;
  try{
  if(!catalog->fingerprint(checkpoint).same(RecoveryFingerprint::parse(value.at("Decision").at("Catalog"))))return Match::ForeignCatalog;
  return matchArtifacts(acceptance,sources,checkpoint);
  }catch(const Cancelled&){throw;}catch(const std::exception&){return Match::Unavailable;}
 }
 // Observe a retained preparation in a captured current catalog. Unlike the
 // prototype tuple matcher, this does not require reopening the replaced old
 // Decision.Catalog object. It proves neither accepted rows/routing nor trust
 // in the supplied root; callers still need independent root/retention proof.
 Match matchAnchoredInputs(const std::string& expectedOrigin,RecoveryJournal* currentCatalog,RecoveryJournal* acceptance,const std::vector<Source>& sources,const std::function<void()>& checkpoint={})const{
  if(checkpoint)checkpoint();if(expectedOrigin!=str(value,"RootOrigin"))return Match::ForeignRoot;
  if(!currentCatalog||!acceptance||!currentCatalog->isOpen()||!currentCatalog->hasText()||!acceptance->isOpen()||!acceptance->hasText())return Match::Unavailable;
  try{
   Json anchor;std::vector<std::set<std::string>> objects;
   try{anchor=Json::parse(currentCatalog->text(),[&](int depth,Json::parse_event_t event,Json& field){if(checkpoint)checkpoint();if(depth>256)throw std::runtime_error("Restart anchor nesting exceeds its supported bound.");if(event==Json::parse_event_t::object_start)objects.emplace_back();else if(event==Json::parse_event_t::object_end)objects.pop_back();else if(event==Json::parse_event_t::key){if(objects.empty()||!objects.back().insert(field.get<std::string>()).second)throw std::runtime_error("Ambiguous restart anchor fields.");}return true;});}catch(const Cancelled&){throw;}catch(const std::exception&){return Match::InvalidAnchor;}
   if(!anchor.is_object())return Match::InvalidAnchor;
   const auto integer=[&](const char* key,i64 expected){const auto found=anchor.find(key);return found!=anchor.end()&&found->is_number_integer()&&num(anchor,key)==expected;};
   // Observational matching alone grants no admitted-root, retention or IO authority.
   if((!integer("Schema",5)&&!integer("Schema",6)&&!integer("Schema",7)&&!integer("Schema",8)&&!integer("Schema",9))||!integer("RootProtocol",1)||!integer("RestartProtocol",integer("Schema",9)?5:integer("Schema",8)?4:integer("Schema",7)?3:integer("Schema",6)?2:1))return Match::UnsupportedAnchor;
   const auto origin=anchor.find("RootOrigin");if(origin==anchor.end()||!origin->is_string()||str(anchor,"RootOrigin")!=expectedOrigin)return Match::ForeignRoot;
   const auto preparations=anchor.find("RestartAcceptancePreparations");if(preparations==anchor.end())return Match::MissingAnchor;if(!preparations->is_object())return Match::InvalidAnchor;
   const auto retained=preparations->find(str(value,"Attempt"));if(retained==preparations->end())return Match::MissingAnchor;
   // Normalized JSON bytes preserve numeric types (1 differs from 1.0).
   if(retained->dump()!=value.dump())return Match::ConflictingAnchor;
   // Reject same-object aliases even when the retained JSON happens to match.
   const auto current=currentCatalog->fingerprint(checkpoint).json();const auto aliases=[&](const Json& other){return current.at("Volume")==other.at("Volume")&&current.at("FileId")==other.at("FileId");};
   if(aliases(value.at("Acceptance")))return Match::ForeignAcceptance;for(const auto& node:value.at("Chain"))if(aliases(node.at("Source")))return Match::ForeignSource;
   const auto match=matchArtifacts(acceptance,sources,checkpoint);return match==Match::RecordedInputs?Match::AnchoredInputs:match;
  }catch(const Cancelled&){throw;}catch(const std::exception&){return Match::Unavailable;}
 }

};
}
