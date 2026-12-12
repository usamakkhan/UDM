#pragma once
#include "Core.hpp"
namespace udm {
class HistoryRemovalPersistence;
struct PreparedHistoryRemovalPermit {const Manager* manager;const Job* selected;const Json* snapshot;const Json* receipt;bool cleanup;};
inline thread_local const PreparedHistoryRemovalPermit* preparedHistoryRemovalPermit=nullptr;
// Borrowed only across the exact synchronous canonical mutation, after the
// detached capturer has reacquired and revalidated the selected graph lease.
class PreparedHistoryRemovalContext {
 friend class HistoryRemovalPersistence;
 PreparedHistoryRemovalPermit permit;const PreparedHistoryRemovalPermit* previous;
 PreparedHistoryRemovalContext(const Manager& manager,const JobPtr& selected,const Json& snapshot,const Json& receipt,bool cleanup):permit{&manager,selected.get(),&snapshot,&receipt,cleanup},previous(preparedHistoryRemovalPermit){preparedHistoryRemovalPermit=&permit;}
public:
 ~PreparedHistoryRemovalContext(){preparedHistoryRemovalPermit=previous;}
 PreparedHistoryRemovalContext(const PreparedHistoryRemovalContext&)=delete;PreparedHistoryRemovalContext& operator=(const PreparedHistoryRemovalContext&)=delete;
};
}
