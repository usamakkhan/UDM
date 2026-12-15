#pragma once
#include "PreparedRestartAcceptance.hpp"
namespace udm {
// Read-only original-record capability, not a cleanup or current-adoption right.
class PublishedRestartAcceptance {
 friend class RetainedRestartPublication;
 std::shared_ptr<const PreparedRestartAcceptance> owner;
 explicit PublishedRestartAcceptance(std::shared_ptr<const PreparedRestartAcceptance> value):owner(std::move(value)){}
public:
 PublishedRestartAcceptance(const PublishedRestartAcceptance&)=delete;
 const fs::path& path()const noexcept{return owner->finalPath();}
 const RestartAcceptanceDescriptor& descriptor()const noexcept{return owner->descriptor();}
 const RecoveryFingerprint& fingerprint()const{return owner->finalPin->fingerprint();}
 bool isPinned()const noexcept{return owner->finalPin&&owner->finalPin->isOpen();}
 size_t sourceCount()const noexcept{return owner->sourceCount();}
};
}
