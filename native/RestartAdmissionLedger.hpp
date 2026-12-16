#pragma once
#include "RestartAcceptanceDescriptor.hpp"
#include "RestartResolutionRecord.hpp"
#include "RestartSourceRecord.hpp"
#include "RestartGroupedResolutionRecord.hpp"
#include "RestartGroupedSourceRecord.hpp"
namespace udm {
class CatalogRootOrigin;
// Constructed only after the sealed physical root and its pinned catalog agree.
// Retained descriptor data is not a creator, artifact pin or cleanup capability.
class RestartAdmissionLedger {
 friend class CatalogRootOrigin;
 const std::string rootOrigin;
 const Json rootIdentity;
 const Json records;
 const Json resolved,retiring,retired,grouped,groupRetiring,groupRetired;
 static std::string object(const Json& fp){return fp.at("Volume").dump()+":"+str(fp,"FileId");}
 static Json validate(const Json& catalog,const FILE_ID_INFO& current){
  auto ledger=catalog.find("RestartAcceptancePreparations");
  if(ledger==catalog.end()||!ledger->is_object()||ledger->size()>128)throw std::runtime_error("Unsupported admitted restart ledger. Original preserved.");
  const char* digits="0123456789abcdef";std::string file;for(auto b:current.FileId.Identifier){file+=digits[b>>4];file+=digits[b&15];}
  const auto currentKey=Json(current.VolumeSerialNumber).dump()+":"+file;
  std::map<std::string,std::pair<std::string,Json>> objects;std::map<std::string,Json> ancestors;std::set<std::string> stages;size_t bytes=0;
  auto bind=[&](const Json& fp,const std::string& role){const auto key=object(fp);if(key==currentKey)throw std::runtime_error("A restart artifact aliases its containing catalog. Original preserved.");auto [where,inserted]=objects.emplace(key,std::make_pair(role,fp));if(!inserted&&(where->second.first!=role||where->second.second.dump()!=fp.dump()))throw std::runtime_error("Conflicting restart artifact identities. Original preserved.");};
  for(auto row=ledger->begin();row!=ledger->end();++row){
   std::vector<const Json*> pending{&row.value()};while(!pending.empty()){const auto& value=*pending.back();pending.pop_back();if(value.is_binary()||value.is_discarded()||(value.is_number_float()&&!std::isfinite(value.get<double>())))throw std::runtime_error("Unsupported admitted restart value.");if(value.is_structured())for(const auto& child:value)pending.push_back(&child);}
   const auto raw=row->dump();if(raw.size()>RestartAcceptanceDescriptor::maximumBytes||raw.size()>8*1024*1024-bytes)throw std::runtime_error("Admitted restart ledger exceeds its supported bound.");bytes+=raw.size();
   const auto parsed=RestartAcceptanceDescriptor::parse(raw);const auto& value=parsed.json();
   if(row.key()!=str(value,"Attempt")||str(value,"RootOrigin")!=str(catalog,"RootOrigin")||!stages.insert(str(value,"Stage")).second)throw std::runtime_error("Foreign or conflicting admitted restart preparation. Original preserved.");
   bind(value.at("Acceptance"),"acceptance:"+row.key());bind(value.at("Decision").at("Catalog"),"catalog");
   for(const auto& node:value.at("Chain")){
    const auto key=str(node,"Attempt");Json proof={{"Job",value.at("Job")},{"Node",node}};auto [where,inserted]=ancestors.emplace(key,proof);if(!inserted&&where->second.dump()!=proof.dump())throw std::runtime_error("Conflicting admitted restart ancestry. Original preserved.");
    bind(node.at("Source"),"source:"+str(value,"Job")+":"+key);
   }
  }
  return *ledger;
 }
 RestartAdmissionLedger(const Json& catalog,const FILE_ID_INFO& current,Json physicalRoot):rootOrigin(str(catalog,"RootOrigin")),rootIdentity(std::move(physicalRoot)),records(validate(catalog,current)),resolved(RestartResolutionRecord::ledger(catalog,records)),retiring(RestartSourceRecord::ledger(catalog,records,resolved,false)),retired(RestartSourceRecord::ledger(catalog,records,resolved,true)),grouped(RestartGroupedResolutionRecord::ledger(catalog,records,resolved)),groupRetiring(RestartGroupedSourceRecord::ledger(catalog,records,grouped,false)),groupRetired(RestartGroupedSourceRecord::ledger(catalog,records,grouped,true)){}
public:
 // Structural validation returns no admission or creator capability.
 static void validateRows(const Json& catalog){FILE_ID_INFO unknown{};auto records=validate(catalog,unknown);auto resolved=RestartResolutionRecord::ledger(catalog,records);RestartSourceRecord::ledger(catalog,records,resolved,false);RestartSourceRecord::ledger(catalog,records,resolved,true);auto grouped=RestartGroupedResolutionRecord::ledger(catalog,records,resolved);RestartGroupedSourceRecord::ledger(catalog,records,grouped,false);RestartGroupedSourceRecord::ledger(catalog,records,grouped,true);}
 RestartAdmissionLedger(const RestartAdmissionLedger&)=delete;
 const std::string& origin()const noexcept{return rootOrigin;}
 const Json& physicalRoot()const noexcept{return rootIdentity;}
 const Json& preparations()const noexcept{return records;}
 const Json& resolutions()const noexcept{return resolved;}
 const Json& groupedResolutions()const noexcept{return grouped;}
 const Json& groupedSourceRetirements()const noexcept{return groupRetiring;}
 const Json& groupedRetiredSources()const noexcept{return groupRetired;}
 const Json& sourceRetirements()const noexcept{return retiring;}
 const Json& retiredSources()const noexcept{return retired;}
 const Json& dispositions(const std::string& key)const{if(key==RestartResolutionRecord::key)return resolved;if(key==RestartGroupedResolutionRecord::key)return grouped;if(key==RestartGroupedSourceRecord::intentsKey)return groupRetiring;if(key==RestartGroupedSourceRecord::outcomesKey)return groupRetired;if(key==RestartSourceRecord::intentsKey)return retiring;if(key==RestartSourceRecord::outcomesKey)return retired;throw std::logic_error("Unknown native disposition ledger.");}
};
}
