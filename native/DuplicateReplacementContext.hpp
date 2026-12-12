#pragma once
#include <functional>
#include <utility>
namespace udm {
using DuplicateReplacementObserver=std::function<void(const char*)>;
struct DuplicateReplacementPermit {std::function<void()> validate;DuplicateReplacementObserver observe;};
inline thread_local const DuplicateReplacementPermit* duplicateReplacementPermit=nullptr;
class DuplicateReplacementContext {
 DuplicateReplacementPermit permit;const DuplicateReplacementPermit* previous;
public:
 DuplicateReplacementContext(std::function<void()> validate,DuplicateReplacementObserver observe):permit{std::move(validate),std::move(observe)},previous(duplicateReplacementPermit){duplicateReplacementPermit=&permit;}
 ~DuplicateReplacementContext(){duplicateReplacementPermit=previous;}
 DuplicateReplacementContext(const DuplicateReplacementContext&)=delete;
};
class ConsumeDuplicateReplacementContext {
 const DuplicateReplacementPermit* previous;
public:
 ConsumeDuplicateReplacementContext()noexcept:previous(std::exchange(duplicateReplacementPermit,nullptr)){}
 ~ConsumeDuplicateReplacementContext(){duplicateReplacementPermit=previous;}
 const DuplicateReplacementPermit* get()const noexcept{return previous;}
};
// Observation grants no model-unlocking authority to nested callbacks.
inline thread_local const DuplicateReplacementObserver* duplicateReplacementHashObserver=nullptr;
class ScopedDuplicateHashObserver {
 DuplicateReplacementObserver observe;const DuplicateReplacementObserver* previous;
public:
 explicit ScopedDuplicateHashObserver(DuplicateReplacementObserver value):observe(std::move(value)),previous(duplicateReplacementHashObserver){duplicateReplacementHashObserver=&observe;}
 ~ScopedDuplicateHashObserver(){duplicateReplacementHashObserver=previous;}
 ScopedDuplicateHashObserver(const ScopedDuplicateHashObserver&)=delete;
};
}
