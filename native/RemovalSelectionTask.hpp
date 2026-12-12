#pragma once
#include "FileInfoDecision.hpp"
#include "HistoryRemovalPersistence.hpp"
#include "RemovalPreferencesPersistence.hpp"
#include <string_view>
namespace udm {
struct RemovalSelectionDraft {std::vector<std::pair<JobPtr,bool>> targets;bool rememberCompleted=false,rememberIncomplete=false;};
struct RemovalSelectionResult {size_t removed=0;bool preferencesSaved=false;std::string error,warning;};
inline RemovalSelectionResult applyRemovalSelection(Manager& manager,const RemovalSelectionDraft& draft,const std::function<void(const char*)>& observer={}){
 RemovalSelectionResult result;
 try{
  std::set<const Job*> seen;
  for(const auto& [job,complete]:draft.targets)if(!job||!seen.insert(job.get()).second)throw std::runtime_error("A removal selection contains an invalid or repeated download.");
  for(const auto& [job,complete]:draft.targets){std::string warning;if(!HistoryRemovalPersistence::removeDetached(manager,job,complete,false,observer,&warning))manager.remove(job,complete);++result.removed;if(!warning.empty()){if(!result.warning.empty())result.warning+='\n';result.warning+=warning;}}
  if(!draft.targets.empty()&&(draft.rememberCompleted||draft.rememberIncomplete)){if(observer)observer("history-selection-before-preferences");std::string warning;RemovalPreferencesPersistence::save(manager,draft.rememberCompleted,draft.rememberIncomplete,observer,&warning);result.preferencesSaved=true;if(!warning.empty()){if(!result.warning.empty())result.warning+='\n';result.warning+=warning;}}
 }catch(const std::exception& e){result.error=std::string_view(e.what()).substr(0,4096);}catch(...){result.error="The selected downloads could not all be removed.";}
 return result;
}
// Window-owned command. Only value data/job owners cross the boundary; the
// decision task joins before Manager shutdown and defers competing decisions.
class RemovalSelectionTask {
 FileInfoDecisionTask task;std::shared_ptr<RemovalSelectionResult> result;
public:
 ~RemovalSelectionTask(){finish();}
 bool active()const noexcept{return task.valid();}bool ready(){return task.valid()&&task.ready();}
 void start(Manager& manager,RemovalSelectionDraft draft,std::function<void()> notify={},std::function<void(const char*)> observer={}){if(active())throw std::runtime_error("A removal command is already running.");auto next=std::make_shared<RemovalSelectionResult>();task.startAction(manager,[&manager,draft=std::move(draft),observer=std::move(observer),next]{*next=applyRemovalSelection(manager,draft,observer);return FileInfoDecisionResult{};},std::move(notify));result=std::move(next);}
 RemovalSelectionResult take(){if(!ready())throw std::runtime_error("The removal command has not finished.");try{task.get();task.release();auto value=std::move(*result);result.reset();return value;}catch(...){task.release();result.reset();throw;}}
 void finish()noexcept{task.release();result.reset();}
};
}
