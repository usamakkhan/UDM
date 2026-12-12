#pragma once
#include "Core.hpp"
namespace udm {
// Borrow only for this synchronous, model-locked selected removal. Recovery or
// nested removal of another record cannot inherit this caller's save witness.
struct RemovalPublicationPermit {
 const Manager* manager;const Job* selected;
 std::function<void(Manager&,const Json&)> save;
};
inline thread_local const RemovalPublicationPermit* removalPublicationPermit=nullptr;
class RemovalPublicationContext {
 RemovalPublicationPermit permit;const RemovalPublicationPermit* previous;
public:
 RemovalPublicationContext(const Manager& manager,const JobPtr& selected,std::function<void(Manager&,const Json&)> save):permit{&manager,selected.get(),std::move(save)},previous(removalPublicationPermit){removalPublicationPermit=&permit;}
 ~RemovalPublicationContext(){removalPublicationPermit=previous;}
 RemovalPublicationContext(const RemovalPublicationContext&)=delete;RemovalPublicationContext& operator=(const RemovalPublicationContext&)=delete;
};
}
