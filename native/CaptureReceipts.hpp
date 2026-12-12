#pragma once
#include "Core.hpp"
#include "ControlCatalogSave.hpp"
#include "BrowserAdmissionContext.hpp"
#include "LegacyRefreshTransport.hpp"
#include <regex>
namespace udm {
// Persist only opaque handoff identity and the saved job ID, never request credentials.
inline i64 captureTime(const std::string& token){
 if(!std::regex_match(token,std::regex("[0-9]{13}-[a-f0-9]{8}-[a-f0-9]{4}-[a-f0-9]{4}-[a-f0-9]{4}-[a-f0-9]{12}")))
  throw std::runtime_error("Invalid browser capture token.");
 return std::stoll(token.substr(0,13));
}
// The caller holds the manager lock for the lifetime of the view.
inline const Json& captureStoreView(const Manager& m){
 static const Json empty=Json::object();
 const auto found=m.state.find("BrowserCaptures");
 if(found==m.state.end())return empty;
 const auto& rows=*found;
 if(!rows.is_object()||rows.size()>2048)throw std::runtime_error("Invalid browser capture journal.");
 return rows;
}
inline Json captureStore(const Manager& m){return captureStoreView(m);}
inline void saveCaptureStore(Manager& m,const Json& rows){
 Lock lock(m.mutex);
 if(!rows.is_object()||rows.size()>2048)throw std::runtime_error("Invalid browser capture journal.");
 const bool existed=m.state.contains("BrowserCaptures");auto previous=m.state.value("BrowserCaptures",Json());
 if(existed&&!previous.is_object())throw std::runtime_error("Invalid previous browser capture journal.");
 m.state["BrowserCaptures"]=rows;
 try{
  // Nested admissions retain outer commit/rollback authority. A deferred save
  // is staging, never a publication witness for the current caller.
  if(m.catalogTransaction){m.save();return;}
  const Json empty=Json::object();const auto& before=existed?previous:empty;const auto& current=m.state.at("BrowserCaptures");
  std::vector<PublicationCatalogProof::ReceiptRow> changed;changed.reserve(before.size()+current.size());
  for(auto it=current.begin();it!=current.end();++it){auto old=before.find(it.key());if(old==before.end()||*old!=it.value())changed.push_back({it.key(),&it.value()});}
  for(auto it=before.begin();it!=before.end();++it)if(!current.contains(it.key()))changed.push_back({it.key(),nullptr});
  if(changed.empty())m.save();else saveControlCatalog(m,{}, {},nullptr,changed);
 }catch(...){if(existed)m.state["BrowserCaptures"]=previous;else m.state.erase("BrowserCaptures");throw;}
}
inline void captureSpace(Json& rows,i64 now){
 for(auto it=rows.begin();it!=rows.end();)if(num(it.value(),"created")<now-86400000&&!it.value().contains("presentation")&&!((num(it.value(),"protocol")==2||num(it.value(),"protocol")==3)&&(str(it.value(),"status")=="prepared"||str(it.value(),"status")=="pending"||str(it.value(),"status")=="review")))it=rows.erase(it);else ++it;
 if(rows.size()>=2048)throw std::runtime_error("Browser capture journal is full. Leave this download in the browser.");
}
inline Json reconcileCapture(Manager& m,const std::string& token){
 Lock lock(m.mutex);auto created=captureTime(token),now=epoch();auto rows=captureStore(m);
 if(rows.contains(token)){
  auto row=rows[token];auto status=str(row,"status");
  if(status=="accepted"&&!str(row,"id").empty())return {{"ok",true},{"status","accepted"},{"id",str(row,"id")}};
  if(status=="released")return {{"ok",true},{"status","released"}};
  return {{"ok",true},{"status","uncertain"}};
 }
 if(m.pendingMediaAdmission(token))return {{"ok",true},{"status","uncertain"}};
 // A missing, old receipt cannot prove that no job was saved.
 if(created<now-600000||created>now+60000)return {{"ok",true},{"status","uncertain"}};
 // This durable barrier also rejects an Add that arrives after reconciliation.
 captureSpace(rows,now);rows[token]={{"created",created},{"status","released"}};saveCaptureStore(m,rows);
 return {{"ok",true},{"status","released"}};
}
// An explicit legacy recovery decision closes the old Add path before the
// browser copy can resume. This never deletes or changes a possible saved job.
inline Json releaseLegacyCapture(Manager& m,const Json& message){
 if(!yes(message,"confirmed"))throw std::runtime_error("Review the interrupted download before choosing its owner.");
 Lock lock(m.mutex);auto token=str(message,"captureToken");auto created=captureTime(token),now=epoch();
 if(created>now+60000)throw std::runtime_error("Invalid browser capture time.");
 if(m.pendingMediaAdmission(token))return {{"ok",true},{"status","uncertain"}};
 auto rows=captureStore(m);
 if(rows.contains(token)){
  const auto row=rows[token];auto status=str(row,"status");
  if(legacyRefreshTransport(row)&&status=="discarded"){
   Json released={{"created",created},{"protocol",2},{"status","released"},{"manualReview",true}};inheritLegacyRefreshTransport(released,row);rows[token]=std::move(released);saveCaptureStore(m,rows);return {{"ok",true},{"status","released"}};
  }
  if(num(row,"protocol")==2&&!legacyRefreshTransport(row))throw std::runtime_error("Use the saved captured-link review for this download.");
  if(status=="accepted"&&!str(row,"id").empty())return {{"ok",true},{"status","accepted"},{"id",str(row,"id")}};
  if(status=="released")return {{"ok",true},{"status","released"}};
  if(legacyRefreshTransport(row))throw std::runtime_error("The replacement request is retained in UDM. Review or discard it there before choosing the browser copy.");
  if(status!="pending")throw std::runtime_error("This capture cannot be resolved through legacy recovery.");
 }else captureSpace(rows,now);
 rows[token]={{"created",created},{"status","released"},{"manualReview",true}};
 saveCaptureStore(m,rows);return {{"ok",true},{"status","released"}};
}
inline JobPtr receiveCapture(Manager& m,const Json& message){
 if(detachedBrowserAdmissionAllowed)return m.receiveLegacyBrowserCapture(message);
 Lock lock(m.mutex);auto token=str(message,"captureToken");auto created=captureTime(token),now=epoch();auto rows=captureStore(m);
 if(m.pendingMediaAdmission(token))throw std::runtime_error("This browser capture is already being accepted. Check its receipt instead of resubmitting it.");
 if(rows.contains(token)){
  const auto row=rows[token];if(str(row,"status")=="accepted"){
   for(auto job:m.jobs)if(job->id()==str(row,"id"))return job;
   throw std::runtime_error("UDM already accepted this capture; its history record was later removed.");
  }
  throw std::runtime_error("This browser capture was released or needs reconciliation. Do not resubmit it.");
 }
 if(created<now-600000||created>now+60000)throw std::runtime_error("Browser capture token has expired.");
 captureSpace(rows,now);rows[token]={{"created",created},{"status","pending"}};saveCaptureStore(m,rows);
 auto request=message;request.erase("captureToken");
 // A process or disk failure after reservation stays uncertain, never a guessed replay.
 auto job=m.receive(request);
 rows=captureStore(m);rows[token]={{"created",created},{"status","accepted"},{"id",job->id()}};saveCaptureStore(m,rows);
 try{m.rememberAutomaticCapture(job,token,str(request,"url"));}catch(...){} // Receipt is already accepted.
 return job;
}
}
