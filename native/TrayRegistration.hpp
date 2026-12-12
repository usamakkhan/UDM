#pragma once
namespace udm {
enum class TrayOperation { Add, Modify, Remove };

// UI-thread state only. A successful cached registration never substitutes for
// a fresh Shell result: Explorer may have restarted since the previous call.
class TrayRegistration {
 enum class State { Absent, Present, Unknown };
 State state=State::Absent;
public:
 void shellRestarted() noexcept {state=State::Unknown;}
 template<class Notify> bool show(Notify&& notify){
  const auto first=state==State::Present?TrayOperation::Modify:TrayOperation::Add;
  const auto second=first==TrayOperation::Add?TrayOperation::Modify:TrayOperation::Add;
  state=State::Unknown;
  if(notify(first)||notify(second)){state=State::Present;return true;}
  return false;
 }
 template<class Notify> bool hide(Notify&& notify){
  if(state==State::Absent)return true;
  state=State::Unknown;
  if(!notify(TrayOperation::Remove))return false;
  state=State::Absent;return true;
 }
};
}
