// Exact qualified 11.19 applyAcknowledgement body; only its signature is redirected.
#pragma once
#include "Core.hpp"
#include "CatalogFormat.hpp"
using namespace udm;
struct ReferenceEntry{std::string job;Json original,receipt;};
 static void legacyApply(Json& catalog,const ReferenceEntry& e){
  if(validateCatalogFormat(catalog)!=CatalogFormat::RemovalTransactions||readCatalogFormat(catalog)!=CatalogFormat::RemovalTransactions)throw std::runtime_error("Invalid acknowledgement catalog format.");
  for(const auto& row:catalog.at("Downloads"))if(str(row,"Id")==e.job)throw std::runtime_error("The retired download is live again.");
  auto ledger=catalog.find("DuplicateDecisions");if(ledger==catalog.end()||!ledger->is_object()||!ledger->contains(e.job))throw std::runtime_error("The acknowledged removal outcome is missing.");
  const auto& current=ledger->at(e.job);if(current==e.receipt)return;if(current!=e.original)throw std::runtime_error("The removal changed before acknowledgement.");acknowledgeNativeRemoval(catalog,e.original);
 }
static bool legacyValidate(Manager& m,const ReferenceEntry& e){auto current=m.snapshot();legacyApply(current,e);return true;}
