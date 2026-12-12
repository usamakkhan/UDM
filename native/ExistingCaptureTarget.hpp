#pragma once
#include "Core.hpp"
#include "WindowsPath.hpp"
namespace udm {
using KnownExistingCaptureTargetSink=std::function<void(const JobPtr&)>;
struct KnownExistingCaptureContext {const Manager* owner;const KnownExistingCaptureTargetSink* sink;};
inline thread_local const KnownExistingCaptureContext* knownExistingCaptureContext=nullptr;
class ExistingCaptureTargetObservation {
 KnownExistingCaptureContext context;const KnownExistingCaptureContext* previous;
public:
 ExistingCaptureTargetObservation(const Manager& owner,const KnownExistingCaptureTargetSink* sink)noexcept:context{&owner,sink},previous(knownExistingCaptureContext){knownExistingCaptureContext=&context;}
 ExistingCaptureTargetObservation(const ExistingCaptureTargetObservation&)=delete;ExistingCaptureTargetObservation& operator=(const ExistingCaptureTargetObservation&)=delete;
 ~ExistingCaptureTargetObservation(){knownExistingCaptureContext=previous;}
};
inline void observeKnownExistingCaptureTarget(const Manager& owner,const JobPtr& target){if(const auto context=knownExistingCaptureContext;context&&context->owner==&owner&&context->sink)(*context->sink)(target);}
// A reuse receipt binds request/destination identity, never mutable transfer
// progress. Protected values stay private; only a protected digest is persisted.
inline void existingCaptureFields(Json& key,const Json& record,const std::string& prefix){
 for(const auto* name:{"Id","Url","SourceUrl","ProtectedHeaders","ProtectedRequest","ProtectedBrowserSession","ProtectedProxy","ProtectedBrowserProxy","ProtectedAdaptive","ProtectedSabr","MediaOutput","MediaHeight","MediaPixelHeight","MediaFormatId","ExactMediaQuality","RestartAttempt","ReplacementOf","ReplacementHash","PreviousPath","OfflineProject","LiveRecording"})
  if(auto found=record.find(name);found!=record.end())key[prefix+name]=*found;
}
inline Json existingCaptureBase(const Json& record){
 const auto folder=str(record,"Folder"),name=str(record,"FileName"),id=str(record,"Id");
 if(id.empty()||folder.empty()||name.empty()||!fs::path(wide(folder)).is_absolute()||safeName(name)!=name)throw std::runtime_error("Invalid existing-download capture target.");
 Json key={{"Id",id},{"Destination",utf8(windowsPath::key(fs::path(wide(folder))/wide(name)))}};existingCaptureFields(key,record,"request.");return key;
}
inline Json existingCaptureTarget(const Json& record){
 auto key=existingCaptureBase(record);for(const auto* name:{"Video","Audio"})if(auto child=record.find(name);child!=record.end()&&child->is_object()){key[name]=true;existingCaptureFields(key,*child,std::string(name)+".");}return key;
}
inline Json existingCaptureTarget(const Job& job){
 auto key=existingCaptureBase(job.data);if(job.video){key["Video"]=true;existingCaptureFields(key,job.video->data,"Video.");}if(job.audio){key["Audio"]=true;existingCaptureFields(key,job.audio->data,"Audio.");}return key;
}
}
