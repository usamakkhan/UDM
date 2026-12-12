#pragma once
#include "FileInfoDecision.hpp"
#include "DuplicateReplacementContext.hpp"
#include "DuplicateChoiceBinding.hpp"
#include "DuplicateChoicePersistence.hpp"
#include "DuplicateRemovalPlan.hpp"
#include "ExistingOfferIntent.hpp"
#include "DuplicateRemovalCoordinator.hpp"
namespace udm {
// Only a proven, quiescent orphan can re-enter its exact owned decision.
inline bool duplicateDecisionActive(Manager& manager,const JobPtr& job){return manager.isActive(job)&&!DuplicateChoicePersistence::reconcilable(manager,job);}
struct DuplicatePromptView {JobPtr candidate,original;Json candidateKey,originalKey,removalCaptures;std::string address;bool canReplace=false,originalActive=false;};
using DuplicatePromptViewPtr=std::shared_ptr<const DuplicatePromptView>;
inline JobPtr duplicateOriginalLocked(Manager& manager,const JobPtr& candidate){const auto id=str(candidate->data,"DuplicateOf");for(const auto& job:manager.jobs)if(job->id()==id)return job;return {};}
inline DuplicatePromptViewPtr captureDuplicatePrompt(Manager& manager,const JobPtr& candidate){
 Lock lock(manager.mutex);if(!candidate||std::find(manager.jobs.begin(),manager.jobs.end(),candidate)==manager.jobs.end())throw std::runtime_error("This duplicate download was removed.");
 if(str(candidate->data,"DuplicateOf").empty())return {};
 auto view=std::make_shared<DuplicatePromptView>();view->candidate=candidate;view->candidateKey=duplicateContextKey(candidate->data);view->address=str(view->candidateKey,"Url");view->original=duplicateOriginalLocked(manager,candidate);
 if(view->original){view->originalKey=duplicateContextKey(view->original->data);view->originalActive=duplicateDecisionActive(manager,view->original);if(view->originalActive){view->originalKey.erase("Size");view->originalKey.erase("Sha256");}const auto status=str(view->originalKey,"Status");view->canReplace=!view->originalActive&&(status=="Complete"||status=="Paused"||status=="Failed")&&str(view->originalKey,"ReplacementOf").empty();}
 view->removalCaptures=DuplicateRemovalPlan::captureOwnership(manager.state,candidate->id());return view;
}
inline bool duplicateCandidateMatchesLocked(Manager& manager,const DuplicatePromptView& view){return view.candidate&&std::find(manager.jobs.begin(),manager.jobs.end(),view.candidate)!=manager.jobs.end()&&!duplicateDecisionActive(manager,view.candidate)&&duplicateContextMatches(view.candidate->data,view.candidateKey)&&!str(view.candidateKey,"DuplicateOf").empty();}
inline bool duplicateOriginalIdentityMatchesLocked(Manager& manager,const DuplicatePromptView& view){
 const auto current=duplicateOriginalLocked(manager,view.candidate);if(!current||current!=view.original)return false;
 for(const auto* field:{"Id","Url","Folder","FileName","RestartAttempt","ProtectedHeaders","ProtectedRequest","ProtectedBrowserSession","ProtectedProxy","ProtectedBrowserProxy","OriginalResponse","ProtectedAdaptive","SourceUrl"}){const auto left=current->data.find(field);const auto right=view.originalKey.find(field);if(left==current->data.end()){if(right!=view.originalKey.end())return false;}else if(right==view.originalKey.end()||*left!=*right)return false;}return true;
}
inline bool duplicatePromptMatchesLocked(Manager& manager,const DuplicatePromptView& view){
 if(!duplicateCandidateMatchesLocked(manager,view))return false;
 const auto original=duplicateOriginalLocked(manager,view.candidate);return original==view.original&&(!original||(duplicateContextMatches(original->data,view.originalKey,view.originalActive)&&duplicateDecisionActive(manager,original)==view.originalActive));
}
enum class DuplicateViewReadiness {Busy,Ready,Obsolete};
inline DuplicateViewReadiness tryDuplicatePromptCurrent(Manager& manager,const DuplicatePromptView& view){
 std::unique_lock lock(manager.mutex,std::try_to_lock);if(!lock.owns_lock()||manager.fileInfoDecisionPending)return DuplicateViewReadiness::Busy;
 return duplicatePromptMatchesLocked(manager,view)?DuplicateViewReadiness::Ready:DuplicateViewReadiness::Obsolete;
}
struct DuplicateChoiceResult {JobPtr job;bool chosen=false;std::optional<OfferPresentation> presentation;std::string warning;};
using DuplicateDecisionObserver=std::function<void(const char*)>;
inline DuplicateChoiceResult applyDuplicateDecision(Manager& manager,const DuplicatePromptView& view,const std::string& mode,bool remember,const DuplicateDecisionObserver& observe={},bool ownedWorker=false){
 DuplicateChoiceResult result;std::optional<ExistingOfferIntent> existingIntent;bool detachedRemoval=false,presentationReady=true;
 {std::unique_lock lock(manager.mutex);
  if(!duplicateCandidateMatchesLocked(manager,view)){
   if(mode=="Cancel"){result.chosen=true;return result;}
   throw std::runtime_error("The duplicate or existing download changed. Close this dialog and review the current request.");
  }
  if(mode!="Cancel"&&mode!="Existing"&&mode!="Numbered"&&mode!="Replace")throw std::runtime_error("Choose an existing download, numbered copy or replacement.");
  if((mode=="Cancel"||mode=="Existing")&&DuplicateRemovalPlan::captureOwnership(manager.state,view.candidate->id())!=view.removalCaptures)throw std::runtime_error("A newer browser capture changed this duplicate. Close this dialog and review the current request before removing it.");
  if(mode=="Existing"&&!duplicateOriginalIdentityMatchesLocked(manager,view))throw std::runtime_error("The existing download changed. Choose a numbered copy or review the current request.");
  if(mode=="Replace"&&(!view.canReplace||!duplicatePromptMatchesLocked(manager,view)))throw std::runtime_error("Pause the existing download before overwriting it.");
  if(mode=="Existing")existingIntent.emplace(manager,view.original);
  if(observe)observe("before-resolve");
  bool detachedEligible=ownedWorker&&(mode=="Existing"||mode=="Cancel")&&!view.candidate->data.contains("OriginalResponse")&&(mode!="Existing"||!view.original->data.contains("OriginalResponse"));
  if(detachedEligible&&mode=="Existing")for(const auto& row:view.removalCaptures)if(!str(row,"owner").empty())detachedEligible=false;
  if(detachedEligible){
   lock.unlock();auto completion=coordinateDuplicateRemoval(manager,view.candidate,view.original,mode=="Existing",mode=="Existing"&&remember,[&]{
    if(!view.candidate||std::find(manager.jobs.begin(),manager.jobs.end(),view.candidate)==manager.jobs.end()||!duplicateContextMatches(view.candidate->data,view.candidateKey)||DuplicateRemovalPlan::captureOwnership(manager.state,view.candidate->id())!=view.removalCaptures||(mode=="Existing"&&!duplicateOriginalIdentityMatchesLocked(manager,view)))throw std::runtime_error("The duplicate or browser ownership changed. Review the current request.");
   },observe);result.job=std::move(completion.job);result.warning=std::move(completion.warning);presentationReady=completion.presentationReady;detachedRemoval=true;
  }else if(ownedWorker&&(mode=="Replace"||mode=="Numbered")){
   lock.unlock();DuplicateReplacementContext preparation([&]{if(mode=="Numbered"?!duplicateCandidateMatchesLocked(manager,view):(!view.canReplace||!duplicatePromptMatchesLocked(manager,view)))throw std::runtime_error("The duplicate or existing download changed. Review the current choice before continuing.");},observe);
   result.job=manager.resolveDuplicate(view.candidate,mode,remember);
  }else result.job=manager.resolveDuplicate(view.candidate,mode,mode!="Cancel"&&remember);
  result.chosen=true;
 }
 if(!result.job||!presentationReady)return result;
 try{
  if(observe)observe("choice-saved");if(existingIntent){ExistingOfferPresentationContext presentation([&]{return existingIntent->current(manager,result.job)&&duplicateOriginalIdentityMatchesLocked(manager,view);},observe,detachedRemoval);result.presentation=manager.presentOffer(result.job);}else result.presentation=manager.presentOffer(result.job);
  if(*result.presentation==OfferPresentation::Progress)try{manager.dispatchQueueWork();}catch(const std::exception& e){result.warning="The duplicate choice was saved and retry was queued, but immediate scheduling failed. "+std::string(e.what());}
 }catch(const std::exception& e){result.warning="The duplicate choice was saved, but its next action could not start. "+std::string(e.what());}
 return result;
}
class DuplicateDecisionTask {
 FileInfoDecisionTask task;std::shared_ptr<DuplicateChoiceResult> outcome;
public:
 bool active()const noexcept{return task.valid();}
 bool ready(){return task.valid()&&task.ready();}
 void start(Manager& manager,DuplicatePromptViewPtr view,std::string mode,bool remember,std::function<void()> notify={},DuplicateDecisionObserver observe={}){
  if(active())throw std::runtime_error("The duplicate choice is already being saved.");if(!view)throw std::runtime_error("Missing duplicate request view.");auto next=std::make_shared<DuplicateChoiceResult>();
  task.startAction(manager,[&manager,view=std::move(view),mode=std::move(mode),remember,next,observe=std::move(observe)]{*next=applyDuplicateDecision(manager,*view,mode,remember,observe,true);return FileInfoDecisionResult{};},std::move(notify));outcome=std::move(next);
 }
 DuplicateChoiceResult take(){if(!ready())throw std::runtime_error("The duplicate choice has not finished.");try{task.get();task.release();auto value=std::move(*outcome);outcome.reset();return value;}catch(...){task.release();outcome.reset();throw;}}
 void finish()noexcept{task.release();outcome.reset();}
};
inline std::atomic_uint duplicateDialogOwners=0;
inline bool duplicateDialogShowing()noexcept{return duplicateDialogOwners.load()!=0;}
struct DuplicateDialogOwner {DuplicateDialogOwner(){++duplicateDialogOwners;}~DuplicateDialogOwner(){--duplicateDialogOwners;}DuplicateDialogOwner(const DuplicateDialogOwner&)=delete;};
}
