#pragma once
#include "ReopenedRestartAcceptance.hpp"
namespace udm {
// A recovered original-object publisher. It is not a creator, current consumer
// adoption, generic catalog acknowledgement or permission to retire inventory.
class RecoveredRestartPublication :public std::enable_shared_from_this<RecoveredRestartPublication> {
public:
 enum class Phase {Prepared,Published,Pinned};
private:
 std::unique_ptr<ReopenedRestartAcceptance> facts;
 std::unique_ptr<RecoveryJournal::PinnedPublication> native;
 std::atomic_bool busy{false};std::atomic<Phase> state{Phase::Prepared};
 RecoveredRestartPublication()=default;
 struct Guard {std::atomic_bool& busy;explicit Guard(std::atomic_bool& value):busy(value){if(busy.exchange(true,std::memory_order_acq_rel))throw std::runtime_error("Recovered acceptance publication is already in progress.");}~Guard(){busy.store(false,std::memory_order_release);}};
public:
 RecoveredRestartPublication(const RecoveredRestartPublication&)=delete;
 static std::shared_ptr<RecoveredRestartPublication> prepare(Manager& manager,std::unique_ptr<ReopenedRestartAcceptance>& original,const std::function<void()>& checkpoint={}){
  Lock model(manager.mutex);if(checkpoint)checkpoint();if(!original||!original->isPinned())throw std::runtime_error("Recovered publication requires its complete actual read cohort.");ReopenedRestartAcceptance::validatePublication(manager,*original);
  const auto expected=original.get();const auto expectedDescriptor=original->description.json().dump();auto result=std::shared_ptr<RecoveredRestartPublication>(new RecoveredRestartPublication());if(checkpoint)checkpoint();
  if(!original||original.get()!=expected||!original->isPinned()||original->description.json().dump()!=expectedDescriptor)throw std::runtime_error("The caller's recovered read cohort changed during preparation.");ReopenedRestartAcceptance::validatePublication(manager,*original);
  const auto& data=original->description.json();const auto root=original->artifactPath.parent_path().parent_path();const auto directory=root/L"acceptances";Handle parent(CreateFileW(directory.c_str(),FILE_LIST_DIRECTORY|FILE_ADD_FILE|FILE_READ_ATTRIBUTES,FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,OPEN_EXISTING,FILE_FLAG_BACKUP_SEMANTICS|FILE_FLAG_OPEN_REPARSE_POINT,nullptr));
  if(!parent||!ReopenedRestartAcceptance::sameDirectory(parent.h,original->acceptanceDirectory.h))throw std::runtime_error("The recovered acceptance parent changed. All files preserved.");const bool published=original->location==ReopenedRestartAcceptance::Placement::PublishedFinal;
  auto pending=RecoveryJournal::preparePinnedPublication(original->acceptance,std::move(parent),directory/wide(str(data,"Stage")),directory/wide(str(data,"Final")),published);
  result->native=std::move(pending);result->facts=std::move(original);if(published)result->state.store(Phase::Pinned,std::memory_order_release);return result;
 }
 void publish(Manager& manager,const std::function<void()>& checkpoint={},const std::function<void(const char*)>& observe={}){
  auto lifetime=shared_from_this();Guard operation(busy);Lock model(manager.mutex);if(checkpoint)checkpoint();ReopenedRestartAcceptance::validatePublication(manager,*facts);if(state.load(std::memory_order_acquire)==Phase::Pinned)return;
  if(!native->published){if(observe)observe("recovered-acceptance-before-publication");if(checkpoint)checkpoint();ReopenedRestartAcceptance::validatePublication(manager,*facts);}
  native->finish([&](const char* phase){if(native->pinned)state.store(Phase::Pinned,std::memory_order_release);else if(native->published)state.store(Phase::Published,std::memory_order_release);if(observe)observe(phase);},[&]{if(checkpoint)checkpoint();ReopenedRestartAcceptance::validatePublication(manager,*facts);});
  state.store(Phase::Pinned,std::memory_order_release);
 }
 Phase phase()const noexcept{return state.load(std::memory_order_acquire);}
 bool isPinned()const noexcept{return phase()==Phase::Pinned;}
 const fs::path& path()const noexcept{return phase()==Phase::Prepared?native->stage:native->final;}
 const RestartAcceptanceDescriptor& descriptor()const noexcept{return facts->description;}
 const RecoveryFingerprint& fingerprint()const noexcept{return native->original;}
 size_t sourceCount()const noexcept{return facts->sources.size();}
};
}
