#pragma once
#include "Core.hpp"
#include "CatalogFormat.hpp"
#include "HistoryRemovalReceipt.hpp"
#include "WindowsPath.hpp"
namespace udm {
// Immutable metadata delta only. This plan never deletes or acknowledges a
// file and never infers ownership from an ID or a missing row alone.
class HistoryRemovalPlan {
 Json selected,receipt,beforePresentations,afterPresentations;std::string identity;std::set<std::string> presentationTokens,ids;windowsPath::Keys paths;
 static void graph(const Json& row,const std::function<void(const Json&)>& visit,unsigned depth=0){if(!row.is_object()||depth>64)throw std::runtime_error("Uninspectable history-removal graph.");visit(row);for(const char* key:{"Video","Audio"})if(row.contains(key)&&!row.at(key).is_null())graph(row.at(key),visit,depth+1);}
 static Json binding(const Json& row){Json result=Json::object();for(const char* key:{"created","protocol","status","id","owner","fingerprint","legacyFingerprint","choiceBinding","targetBinding","proposalBinding","presentation"})if(row.contains(key))result[key]=row.at(key);return result;}
 Json presentations(const Json& catalog)const{
  Json result=Json::object();auto captures=catalog.find("BrowserCaptures");if(captures==catalog.end())return result;if(!captures->is_object())throw std::runtime_error("Invalid browser capture inventory.");for(auto i=captures->begin();i!=captures->end();++i){if(!i.value().is_object())throw std::runtime_error("Invalid browser capture record.");auto p=i.value().find("presentation");if(p!=i.value().end()&&!p->is_null()&&(!p->is_object()||!p->contains("id")||!p->at("id").is_string()||str(*p,"id").empty()||str(*p,"kind").empty()))throw std::runtime_error("Invalid browser presentation.");if(presentationTokens.count(i.key())||(p!=i.value().end()&&str(*p,"id")==id()))result[i.key()]=binding(i.value());}return result;
 }
 size_t count(const Json& catalog)const{auto rows=catalog.find("Downloads");if(rows==catalog.end()||!rows->is_array())throw std::runtime_error("Invalid history-removal inventory.");size_t matches=0;for(const auto& row:*rows)graph(row,[&](const Json& value){if(str(value,"Id")==id())++matches;});return matches;}
 bool savedReceipt(const Json& catalog)const{auto history=catalog.find("HistoryRemovals");return history!=catalog.end()&&history->is_object()&&history->contains(id())&&history->at(id())==receipt;}
 void validateBefore(const Json& catalog,size_t matches)const{if(matches!=1)throw std::runtime_error("Ambiguous selected history identity.");const Json* row=nullptr;for(const auto& value:catalog.at("Downloads"))if(str(value,"Id")==id())row=&value;if(!row||*row!=selected)throw std::runtime_error("The selected history changed before removal publication.");if(presentations(catalog)!=beforePresentations)throw std::runtime_error("A newer browser presentation owns this history change.");auto history=catalog.find("HistoryRemovals");if(history!=catalog.end()&&(!history->is_object()||history->contains(id())))throw std::runtime_error("Another history cleanup owns this identifier.");}
public:
 HistoryRemovalPlan(const Json& catalog,Json row,Json outcome,const std::vector<fs::path>& ownedPaths):selected(std::move(row)),receipt(std::move(outcome)){
  identity=str(selected,"Id");readCatalogFormat(catalog);if(!nativeHistoryRemovalReceipt(receipt,id())||num(receipt,"Version")!=2||str(selected,"Id")!=str(receipt,"Id"))throw std::runtime_error("Invalid native history removal plan.");
  graph(selected,[&](const Json& value){const auto identity=str(value,"Id");if(!nativeDuplicateOperation(identity)||!ids.insert(identity).second)throw std::runtime_error("Ambiguous history-removal graph identity.");});
  for(const auto& path:ownedPaths){if(!path.is_absolute())throw std::runtime_error("History removal requires absolute owned paths.");paths.insert(windowsPath::key(path));}
  beforePresentations=presentations(catalog);for(auto i=beforePresentations.begin();i!=beforePresentations.end();++i)presentationTokens.insert(i.key());afterPresentations=beforePresentations;for(auto& value:afterPresentations)value.erase("presentation");
  validateBefore(catalog,count(catalog));
 }
 const std::string& id()const noexcept{return identity;}const Json& source()const noexcept{return selected;}const Json& outcome()const noexcept{return receipt;}const std::set<std::string>& identities()const noexcept{return ids;}const windowsPath::Keys& destinations()const noexcept{return paths;}
 bool applied(const Json& catalog)const{try{return readCatalogFormat(catalog)>=CatalogFormat::HistoryRetirements&&count(catalog)==0&&savedReceipt(catalog)&&presentations(catalog)==afterPresentations;}catch(...){return false;}}
 Json apply(const Json& catalog)const{
  readCatalogFormat(catalog);const auto matches=count(catalog);if(!matches){if(applied(catalog))return catalog;throw std::runtime_error("Missing history does not prove this native removal.");}validateBefore(catalog,matches);
  Json next=catalog;next["Schema"]=std::max(num(catalog,"Schema"),static_cast<i64>(CatalogFormat::HistoryRetirements));auto& rows=next.at("Downloads");rows.erase(std::remove_if(rows.begin(),rows.end(),[&](const Json& value){return str(value,"Id")==id();}),rows.end());for(const auto& token:presentationTokens)next.at("BrowserCaptures").at(token).erase("presentation");auto& ledger=next["HistoryRemovals"];if(ledger.is_null())ledger=Json::object();if(!ledger.is_object())throw std::runtime_error("Invalid history cleanup ledger.");ledger[id()]=receipt;return next;
 }
};
}
