#pragma once
#include <functional>
namespace udm {
using OriginalResponseResumeObserver=std::function<void(const char*)>;
struct OriginalResponseResumePermit {bool allowed=false;const OriginalResponseResumeObserver* observer=nullptr;};
inline thread_local OriginalResponseResumePermit originalResponseResumePermit;
// Opt in only at audited entry points with no outer Manager lock. Legacy and
// nested callers keep their canonical synchronous behavior.
class OriginalResponseResumeContext {
 OriginalResponseResumePermit previous;
public:
 explicit OriginalResponseResumeContext(const OriginalResponseResumeObserver* observer=nullptr)noexcept:previous(originalResponseResumePermit){originalResponseResumePermit={true,observer};}
 ~OriginalResponseResumeContext(){originalResponseResumePermit=previous;}
 OriginalResponseResumeContext(const OriginalResponseResumeContext&)=delete;
 OriginalResponseResumeContext& operator=(const OriginalResponseResumeContext&)=delete;
};
// A callback/nested resume cannot accidentally inherit the outer opt-in.
class ConsumeOriginalResponseResumeContext {
 OriginalResponseResumePermit previous;
public:
 ConsumeOriginalResponseResumeContext()noexcept:previous(originalResponseResumePermit){originalResponseResumePermit={};}
 ~ConsumeOriginalResponseResumeContext(){originalResponseResumePermit=previous;}
 const OriginalResponseResumePermit& permit()const noexcept{return previous;}
};
}
