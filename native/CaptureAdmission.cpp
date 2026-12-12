#include "ControlCatalogSave.hpp"
#include "RestartDraftScope.hpp"
#include <future>
#include "CaptureTransactions.hpp"
#include "OriginalResponsePolicy.hpp"
#include "OriginalResponseResumeSeed.hpp"
#include "../drivers/signed-network/DurableResponseSink.hpp"
#include "MediaAdmission.hpp"
#include "CatalogAdmissionRegistry.hpp"
#include "PublicationOwnership.hpp"
#include "BrowserAdmissionContext.hpp"
#include "FileInfoInitialView.hpp"
#include "MediaStorage.hpp"
#include "MediaSize.hpp"
#include "Scanner.hpp"
#include "FileIdentity.hpp"
namespace udm {
template<class Changed>static void saveRestartCaptureCatalog(Manager& manager,RestartDraftScope& scope,const JobPtr& admitted,const std::vector<JobPtr>& previousJobs,const Json& previousState,const Changed& changed){
 scope.prepare();std::set<std::string> guarded;for(const auto& head:scope.preparedHeads())guarded.insert(str(head,"Job"));std::set<const Job*> prior,live;for(const auto& job:previousJobs)prior.insert(job.get());for(const auto& job:manager.jobs)live.insert(job.get());
 std::vector<Json> identities,records;identities.reserve(manager.jobs.size()+previousJobs.size());records.reserve(manager.jobs.size());std::vector<PublicationCatalogProof::ControlRow> controls;controls.reserve(manager.jobs.size()+previousJobs.size());
 for(const auto& job:manager.jobs)if(job==admitted||!prior.count(job.get())||guarded.count(job->id())||changed(job)){identities.push_back(Json{{"Id",job->id()}});records.push_back(job->snapshot());controls.push_back({identities.back(),records.back(),true,true});}
 for(const auto& job:previousJobs)if(!live.count(job.get())){identities.push_back(Json{{"Id",job->id()}});controls.push_back({identities.back(),identities.back(),false,true});}
 const Json empty=Json::object();const auto& before=previousState.contains("BrowserCaptures")?previousState.at("BrowserCaptures"):empty;const auto& after=captureStoreView(manager);if(!before.is_object())throw std::runtime_error("Invalid enclosing browser capture inventory.");std::vector<PublicationCatalogProof::ReceiptRow> receipts;receipts.reserve(before.size()+after.size());
 for(auto it=after.begin();it!=after.end();++it)if(!before.contains(it.key())||before.at(it.key())!=it.value())receipts.push_back({it.key(),&it.value()});for(auto it=before.begin();it!=before.end();++it)if(!after.contains(it.key()))receipts.push_back({it.key(),nullptr});
 const PublicationCatalogProof::SettingsRow settings{previousState.at("Settings"),manager.state.at("Settings")};saveEnclosingRestartCatalog(manager,scope,controls,{},receipts,&settings);
}
// Only audited entry points with no outer model lock call this helper. Review
// owns a receipt, never the original job, its proposal or a file destination.
static void retainCapturedReview(Manager& manager,CatalogAdmissionRegistry& registry,std::unique_lock<ModelMutex>& lock,const std::string& token,Json prepared,Json review,const std::string& selection,const std::function<void(const char*)>& checkpoint,const std::function<void()>& persist){
 if(!review.contains("fingerprint"))review["fingerprint"]=protect(selection);
 auto lifetime=PublicationOwnership::discovery(manager);
 auto owner=registry.acquire(token,str(review,"fingerprint"),selection);
 auto reservation=std::make_shared<const CatalogAdmissionReservation>(token,Json(),std::move(review),Json::object(),std::move(prepared),CatalogAdmissionDisposition::RetainReview);owner.prepare(reservation);
 lock.unlock();std::exception_ptr failure;
 try{if(checkpoint)checkpoint("review-retain-detached");persist();}catch(...){failure=std::current_exception();}
 const bool durable=owner.resolve();lock.lock();
 if(!durable){if(failure)std::rethrow_exception(failure);throw std::runtime_error("The captured request has not been durably retained for review. Check its saved ownership before retrying.");}
 auto rows=captureStore(manager);reservation->mergeReceipts(rows);manager.state.at("BrowserCaptures").swap(rows);owner.installed();
 if(checkpoint)checkpoint("review-retain-committed");
}
JobPtr Manager::receiveLegacyBrowserCapture(const Json& message,const std::function<void(const char*)>& checkpoint){
 if(!detachedBrowserAdmissionAllowed)throw std::runtime_error("Legacy detached admission requires an owned browser entry point.");
 // Nested callbacks and canonical receive() cannot inherit the opt-in while
 // this method owns the model. Legacy callbacks retain synchronous semantics.
 BrowserAdmissionContext nested(false);
 if(str(message,"action")!="add"||message.contains("mediaToken"))throw std::runtime_error("Legacy capture tokens require an ordinary download.");
 const auto token=str(message,"captureToken");const auto created=captureTime(token);auto request=message;request.erase("captureToken");request.erase("requestId");
 const auto fingerprint=mediaAdmissionDigest(request);std::unique_lock<ModelMutex> lock(mutex);
 if(stopping)throw std::runtime_error("UDM is closing. Check download history.");
 if(const auto& rows=captureStoreView(*this);rows.contains(token)){
  const auto& row=rows.at(token);
  if(num(row,"protocol",1)!=1&&!legacyRefreshTransport(row))throw std::runtime_error("This token belongs to another browser operation.");
  if(str(row,"status")!="accepted")throw std::runtime_error("This browser capture was released or needs reconciliation. Do not resubmit it.");
  if(!(legacyRefreshTransport(row)?reveal(str(row,"legacyFingerprint"))==fingerprint:str(row,"fingerprint").empty()||reveal(str(row,"fingerprint"))==fingerprint))throw std::runtime_error("The accepted legacy browser request changed. Do not reuse its token.");
  for(const auto& job:jobs)if(job->id()==str(row,"id"))return job;
  throw std::runtime_error("UDM already accepted this capture; its history record was later removed.");
 }
 if(pendingMediaAdmission(token))throw std::runtime_error("This browser capture is already being accepted. Check its receipt instead of resubmitting it.");
 if(created<epoch()-600000||created>epoch()+60000)throw std::runtime_error("Browser capture token has expired.");
 if(catalogTransaction)throw std::runtime_error("Another catalog operation is in progress.");
 auto currentRows=captureStore(*this),trimmedRows=currentRows;captureSpace(trimmedRows,epoch());Json retired=Json::object();for(auto it=currentRows.begin();it!=currentRows.end();++it)if(!trimmedRows.contains(it.key()))retired[it.key()]=it.value();
 auto lifetime=PublicationOwnership::discovery(*this);const auto binding=protect(fingerprint);
 Json pending={{"created",created},{"protocol",1},{"status","pending"},{"fingerprint",binding}};
 // An eligible legacy refresh adopts the existing native protocol-2 engine,
 // but preserves its transport identity for old-browser reconciliation/replay.
 auto refreshContext=browserCaptureContext(request);JobPtr retainedTarget;
 if(!refreshContext.empty()&&!yes(refreshContext,"linkChoice"))for(const auto& job:jobs)if(job->id()==str(refreshContext,"refreshId")&&!job->video&&!job->audio&&!job->data.contains("OriginalResponse")&&str(job->data,"DuplicateOf").empty()&&str(job->data,"ReplacementOf").empty()&&str(job->data,"Status")!="Awaiting confirmation"&&(!job->data.contains("ProtectedRefreshOffer")||job->data["ProtectedRefreshOffer"].is_string()))retainedTarget=job;
 if(retainedTarget){
  if(request.dump().size()>BrowserRequestMessageLimit)throw std::runtime_error("The retained replacement request exceeds the size limit.");
  const auto address=str(request,"url");const auto headers=browserHeaders(request);validatePostRequest(request.value("request",Json::object()),address);validateBrowserProxy(request.value("browserProxy",Json::object()),address);browserDownloadSession(request.value("browserSession",Json::object()),address,headers);
  refreshContext["target"]=existingCaptureTarget(*retainedTarget);refreshContext["legacyArm"]=streamRefreshToken;refreshContext["hadProposal"]=retainedTarget->data.contains("ProtectedRefreshOffer");refreshContext["previousProposal"]=retainedTarget->data.value("ProtectedRefreshOffer",Json());
  const Json envelope={{"download",request},{"context",refreshContext}};const auto protectedRequest=protect(envelope.dump());size_t bytes=protectedRequest.size(),count=1;
  for(const auto& row:currentRows)if(num(row,"protocol")==2&&!str(row,"request").empty()){bytes+=str(row,"request").size();++count;}
  if(bytes>16*1024*1024||count>128)throw std::runtime_error("Saved browser requests need recovery before another replacement can be retained.");
  pending={{"created",created},{"protocol",2},{"envelope",1},{"status","prepared"},{"fingerprint",protect(mediaAdmissionDigest(envelope))},{"legacyFingerprint",binding},{"request",protectedRequest}};
 }
 auto barrier=admissionRegistry->acquire(token,str(pending,"fingerprint"));auto pendingReservation=std::make_shared<const CatalogAdmissionReservation>(token,Json(),pending,retired,Json(),retainedTarget?CatalogAdmissionDisposition::LegacyRefreshPrepared:CatalogAdmissionDisposition::LegacyPending);barrier.prepare(pendingReservation);
 std::exception_ptr failure;lock.unlock();
 try{if(checkpoint)checkpoint("legacy-pending-detached");saveCatalog(false,&checkpoint);}catch(...){failure=std::current_exception();}
 const bool durable=barrier.resolve();lock.lock();
 if(!durable){if(failure)std::rethrow_exception(failure);throw std::runtime_error("Legacy browser ownership was not durably reserved.");}
 {auto rows=captureStore(*this);pendingReservation->mergeReceipts(rows);state["BrowserCaptures"].swap(rows);barrier.installed();}
 // Pending durability is not proof of accepted-job durability. Retire every
 // captured first-phase ticket before starting a new proof for the same token.
 lock.unlock();barrier.retireInstalled();lock.lock();
 if(checkpoint)checkpoint("legacy-pending-written");
 if(stopping)throw std::runtime_error("UDM is closing. The legacy capture needs reconciliation.");
 if(captureStoreView(*this).at(token)!=pending)throw std::runtime_error("Legacy capture ownership changed before admission.");
 if(catalogTransaction)throw std::runtime_error("Another catalog operation started before browser admission. Reconcile this capture before retrying.");
 if(retainedTarget){
  lock.unlock();BrowserAdmissionContext retainedAdmission;
  const auto result=commitBrowserCapture(token,checkpoint);
  if(str(result,"status")!="accepted")throw std::runtime_error("The original download changed. The complete replacement request is saved in UDM for review.");
  lock.lock();for(const auto& job:jobs)if(job->id()==str(result,"id")){if(checkpoint)checkpoint("legacy-accepted");return job;}
  throw std::runtime_error("The accepted replacement's history was removed. Check UDM before resuming the browser copy.");
 }
 auto acceptSynchronously=[&]{
  auto job=receive(request);auto rows=captureStore(*this);rows[token]={{"created",created},{"protocol",1},{"status","accepted"},{"fingerprint",binding},{"id",job->id()}};saveCaptureStore(*this,rows);
  try{rememberAutomaticCapture(job,token,str(request,"url"));}catch(...){}return job;
 };
 // Automatic overwrite/restart and an armed refresh retain their existing
 // journals. A proven append or receipt-only reuse can own detached admission.
 if(str(state["Settings"],"DuplicatePolicy")=="Replace"||(!refreshId.empty()&&refreshUntil>=epoch()))return acceptSynchronously();
 auto previousState=state;auto previousJobs=jobs,previousOffers=pendingOffers;auto previousExisting=existingOffers;auto previousCheckpoint=catalogCheckpoint;JobPtr admitted;
 JobPtr reuseTarget;Json reuseKey,reuseRecord;const bool mayReuse=str(state["Settings"],"DuplicatePolicy")=="Existing";
 const KnownExistingCaptureTargetSink observeTarget=[&](const JobPtr& target){if(target&&!target->data.contains("OriginalResponse")&&str(target->data,"Status")!="Awaiting confirmation"&&str(target->data,"DuplicateOf").empty()&&str(target->data,"ReplacementOf").empty()){reuseTarget=target;reuseKey=existingCaptureTarget(*target);reuseRecord=target->snapshot();}};
 bool append=false,reusing=false;Json record;catalogTransaction=true;catalogCheckpoint=checkpoint;
 try{
  ExistingCaptureTargetObservation observation(*this,mayReuse?&observeTarget:nullptr);admitted=receive(request);
  append=state==previousState&&jobs.size()==previousJobs.size()+1&&jobs.back()==admitted&&std::equal(previousJobs.begin(),previousJobs.end(),jobs.begin())&&pendingOffers==previousOffers&&existingOffers==previousExisting&&str(admitted->data,"DuplicateOf").empty()&&str(admitted->data,"Status")=="Awaiting confirmation"&&!yes(admitted->data,"IndividualStart");
  if(mayReuse&&reuseTarget==admitted){auto expectedOffers=previousOffers;expectedOffers.push_back(admitted);auto expectedExisting=previousExisting;expectedExisting.insert(admitted->id());reusing=state==previousState&&jobs==previousJobs&&pendingOffers==expectedOffers&&existingOffers==expectedExisting&&admitted->snapshot()==reuseRecord;}
  if(append)record=admitted->snapshot();
 }catch(...){state.swap(previousState);jobs.swap(previousJobs);pendingOffers.swap(previousOffers);existingOffers.swap(previousExisting);catalogTransaction=false;catalogCheckpoint=std::move(previousCheckpoint);throw;}
 state.swap(previousState);jobs.swap(previousJobs);pendingOffers.swap(previousOffers);existingOffers.swap(previousExisting);catalogTransaction=false;catalogCheckpoint=std::move(previousCheckpoint);
 if(!append&&!reusing)return acceptSynchronously();
 Json accepted={{"created",created},{"protocol",1},{"status","accepted"},{"fingerprint",binding},{"id",admitted->id()},{"presentation",{{"id",admitted->id()},{"kind",reusing?"existing":"download"}}}};
 if(reusing){accepted["owner"]="existing-reuse";accepted["targetBinding"]=protect(mediaAdmissionDigest(reuseKey));}
 auto admission=admissionRegistry->acquire(token,binding);auto reservation=std::make_shared<const CatalogAdmissionReservation>(token,reusing?reuseKey:record,accepted,Json::object(),pending,reusing?CatalogAdmissionDisposition::ExistingReuse:CatalogAdmissionDisposition::AppendOwned);admission.prepare(reservation);
 if(reusing)state["BrowserCaptures"][token]=reservation->stagedPreparation();
 failure={};lock.unlock();
 try{if(checkpoint)checkpoint(reusing?"legacy-existing-detached":"legacy-admission-detached");saveCatalog(false,&checkpoint);}catch(...){failure=std::current_exception();}
 const bool published=admission.resolve();lock.lock();
 if(!published){if(reusing){auto& rows=state.at("BrowserCaptures");const auto found=rows.find(token);if(found!=rows.end()&&*found==reservation->stagedPreparation())*found=pending;}if(failure)std::rethrow_exception(failure);throw std::runtime_error("The legacy browser download was not durably accepted. Reconcile its ownership.");}
 auto rows=captureStore(*this);
 const auto existing=std::find_if(jobs.begin(),jobs.end(),[&](const JobPtr& job){return job->id()==admitted->id();});
 const bool existingPresent=existing!=jobs.end();
 if(reusing){reservation->mergeReuseReceipts(rows,existing==jobs.end()?Json():existingCaptureTarget(**existing));state["BrowserCaptures"].swap(rows);}
 else{reservation->mergeReceipts(rows);if(existing!=jobs.end())throw std::runtime_error("The accepted legacy identity is already in use.");jobs.reserve(jobs.size()+1);state["BrowserCaptures"].swap(rows);jobs.push_back(admitted);}
 admission.installed();
 try{if(!reusing||(existingPresent&&captureStoreView(*this).at(token).contains("presentation")))rememberAutomaticCapture(admitted,token,str(request,"url"));}catch(...){}
 if(checkpoint)checkpoint("legacy-accepted");return admitted;
}
JobPtr Manager::receiveBrowserMedia(const Json& message,const std::function<void(const char*)>& checkpoint){
 auto token=str(message,"mediaToken");auto created=captureTime(token);
 const auto action=str(message,"action");
 const bool directAudio=action=="add"&&yes(message,"youtubeDirectAudio");
 if((action!="adaptive"&&action!="media"&&action!="sabr"&&!directAudio)||message.contains("captureToken"))
  throw std::runtime_error("Media receipts require a video or streaming audio download.");
 if(directAudio){
  validateStream(str(message,"url"));
  validateSource(str(message,"youtubePage"));
  const auto extension=fs::path(wide(lower(str(message,"filename")))).extension();
  if(!message.value("request",Json::object()).empty()||extension!=L".m4a")
   throw std::runtime_error("Direct audio receipts require an M4A download.");
 }
 auto request=message;request.erase("mediaToken");request.erase("requestId");auto fingerprint=mediaAdmissionDigest(request);
 std::unique_lock<ModelMutex> lock(mutex);Json retryPreparation;
 for(;;){
 const auto& savedRows=captureStoreView(*this);
 if(const auto found=savedRows.find(token);found!=savedRows.end()){
  const auto& row=*found;
  if(num(row,"protocol")==3&&str(row,"status")=="prepared"&&str(row,"owner")=="refresh-proposal"){
   const auto envelope=preparedCaptureEnvelope(row);if(mediaAdmissionDigest(envelope.at("download"))!=fingerprint||reveal(str(row,"fingerprint"))!=fingerprint)throw std::runtime_error("The pending media session changed. Its original request was preserved.");
   if(!joinBrowserAdmissionAllowed||!detachedBrowserAdmissionAllowed)throw std::runtime_error("This captured session is not accepted. Retry saving from its UDM dialog or review the retained capture.");
   if(auto observation=admissionRegistry->observe(token,fingerprint)){lock.unlock();observation.wait();lock.lock();continue;}
   const auto& context=envelope.at("context");JobPtr target;for(const auto& job:jobs)if(job->id()==str(context,"refreshId"))target=job;
   const bool original=target&&canRefreshAddress(target)&&context.contains("target")&&existingCaptureTarget(*target)==context.at("target")&&(target->data.contains("ProtectedRefreshOffer")==yes(context,"hadProposal"))&&(!yes(context,"hadProposal")||target->data.at("ProtectedRefreshOffer")==context.at("previousProposal"));
   const bool route=(refreshId.empty()||refreshId==str(context,"refreshId"))&&(!request.contains("streamRefreshToken")||streamRefreshToken==str(context,"streamMarker"));
   if(!original||!route){
    if(stopping)throw std::runtime_error("UDM is closing. The captured session remains saved.");
    auto review=row;review["status"]="review";review["linkChoiceTarget"]=str(context,"refreshId");
    retainCapturedReview(*this,*admissionRegistry,lock,token,row,std::move(review),fingerprint,checkpoint,[&]{saveCatalog(false,&checkpoint);});
    throw std::runtime_error("The original media download changed. Review the retained session before continuing.");
   }
   retryPreparation=row;break;
  }
  if(num(row,"protocol")==3&&str(row,"status")=="review")throw std::runtime_error("This captured session was saved for review because its original download changed. Open captured-link review in UDM.");
  if(num(row,"protocol")!=3||str(row,"status")!="accepted")throw std::runtime_error("This media operation was released or belongs to another request. Check its receipt.");
  if(reveal(str(row,"fingerprint"))!=fingerprint)throw std::runtime_error("The accepted media selection changed. Do not reuse its token.");
  for(auto job:jobs)if(job->id()==str(row,"id"))return job;
  throw std::runtime_error("This media download was already accepted and its history record was later removed.");
 }
 if(!joinBrowserAdmissionAllowed||!detachedBrowserAdmissionAllowed)break;
 if(stopping)throw std::runtime_error("UDM is closing. Check download history before trying again.");
 auto observation=admissionRegistry->observe(token,fingerprint);if(!observation)break;
 // The retry worker owns no outer Manager lock. Do not turn a busy exception
 // into retry permission: observe this exact fingerprint through handoff or
 // terminal failure, then revalidate the durable receipt under Manager's lock.
 lock.unlock();if(checkpoint)checkpoint("join-waiting");const bool published=observation.wait();lock.lock();
 if(published&&!captureStoreView(*this).contains(token))throw std::runtime_error("Media acceptance was published but could not be reconciled. Check download history.");
 }
 const auto now=epoch();const auto& savedRows=captureStoreView(*this);
 if(created<now-600000||created>now+60000)throw std::runtime_error("Media operation token has expired.");
 auto rows=savedRows;
 captureSpace(rows,now);
 if(catalogTransaction)throw std::runtime_error("Another catalog operation is in progress.");
 const auto protectedFingerprint=protect(fingerprint);
 auto admission=admissionRegistry->acquire(token,protectedFingerprint,fingerprint);
 // Ordinary direct-audio admission can resolve a duplicate or retarget receipts.
 // Video and adaptive admission either append a job or update the armed refresh offer.
 auto previousState=directAudio?state:Json();auto previousJobs=jobs;auto previousOffers=pendingOffers;auto previousExisting=existingOffers;RestartDraftScope restartSources(*this);
 const bool hadReceipts=state.contains("BrowserCaptures");
 bool swappedReceipts=false;
 std::vector<std::pair<JobPtr,Json>> before;
 struct DownloadProgress {JobPtr job;std::vector<Worker> workers;double speed;SpeedMeter meter;std::optional<i64> limit;};
 std::vector<DownloadProgress> progress;
 if(directAudio){
  before.reserve(jobs.size());progress.reserve(jobs.size());
  for(auto job:jobs){before.push_back({job,job->data});progress.push_back({job,job->workers,job->speed,job->speedMeter,job->sessionLimit});}
 }else if((!retryPreparation.is_null())||(!refreshId.empty()&&refreshUntil>=now)){
  const auto targetId=retryPreparation.is_null()?refreshId:str(preparedCaptureEnvelope(retryPreparation).at("context"),"refreshId");
  for(auto job:jobs)if(job->id()==targetId){before.push_back({job,job->data});break;}
 }
 auto oldRefresh=refreshId;auto oldRefreshUntil=refreshUntil;auto oldMarker=streamRefreshToken;bool retryRouting=!retryPreparation.is_null();
 const auto restoreRouting=[&]{if(retryRouting){refreshId=oldRefresh;refreshUntil=oldRefreshUntil;streamRefreshToken=oldMarker;retryRouting=false;}};
 struct RestoreRouting{std::function<void()> restore;~RestoreRouting(){restore();}} restoreOnExit{restoreRouting};
 if(retryRouting){refreshId=str(preparedCaptureEnvelope(retryPreparation).at("context"),"refreshId");refreshUntil=now+60000;}
 const auto admissionRefresh=refreshId;const auto admissionUntil=refreshUntil;JobPtr admitted;bool detached=false,proposing=false;Json expectedPreparation,preparedReceipt;std::shared_ptr<const CatalogAdmissionReservation> reservation;
 const auto installDetached=[&]{
  if(proposing){auto liveRows=captureStore(*this);const auto current=std::find_if(jobs.begin(),jobs.end(),[&](const auto& candidate){return candidate->id()==admitted->id();});auto record=current==jobs.end()?Json():(*current)->snapshot();const bool apply=reservation->mergeRefreshProposal(liveRows,current==jobs.end()?nullptr:&record);Json next;if(apply){next=(*current)->data;next["ProtectedRefreshOffer"]=record.at("ProtectedRefreshOffer");}state.at("BrowserCaptures").swap(liveRows);if(apply)(*current)->data.swap(next);admission.installed();detached=false;return;}
  auto liveRows=captureStore(*this);reservation->mergeReceipts(liveRows);
  const auto found=std::find_if(jobs.begin(),jobs.end(),[&](const JobPtr& job){return job->id()==admitted->id();});
  if(found!=jobs.end()&&*found!=admitted)throw std::runtime_error("The accepted media identity is already in use.");
  const bool insert=found==jobs.end();if(insert)jobs.reserve(jobs.size()+1);
  if(!state.contains("BrowserCaptures"))state["BrowserCaptures"]=Json::object();
  state.at("BrowserCaptures").swap(liveRows);if(insert)jobs.push_back(admitted);
  admission.installed();detached=false;
 };
 catalogCheckpoint=checkpoint;catalogTransaction=true;
 try{
  admitted=receive(request);
  if(directAudio&&std::find(previousJobs.begin(),previousJobs.end(),admitted)==previousJobs.end()&&str(admitted->data,"DuplicateOf").empty())
   admitted->data["FormatDescription"]="Browser capture - AAC audio (M4A)";
  if(directAudio){rows=captureStore(*this);captureSpace(rows,now);}
  bool refreshed=false;for(const auto& old:before)if(old.first==admitted)refreshed=str(old.second,"ProtectedRefreshOffer")!=str(admitted->data,"ProtectedRefreshOffer");
  Json receipt={{"created",created},{"protocol",3},{"status","accepted"},{"id",admitted->id()},{"fingerprint",protectedFingerprint}};
  const auto status=str(admitted->data,"Status");
  if(!directAudio&&jobs.size()>previousJobs.size()&&jobs.back()==admitted&&status=="Awaiting confirmation"&&
     yes(state["Settings"],"PrefetchFileInfo")&&!yes(admitted->data,"LiveRecording")){
   // Bind the staging folder in the same write as the new offer and its receipt.
   // If folder selection fails, preserve the accepted offer for the normal File Info path.
   try{mediaWorkingDirectory(*this,admitted);}catch(const std::runtime_error&){}
  }
  const bool offered=directAudio&&std::find(pendingOffers.begin(),pendingOffers.end(),admitted)!=pendingOffers.end();
  if(refreshed||status=="Awaiting confirmation"||status=="Awaiting duplicate choice"||offered){
   const char* kind=refreshed?"refresh":offered&&existingOffers.count(admitted->id())?"existing":"download";
   receipt["presentation"]={{"id",admitted->id()},{"kind",kind}};
   if(offered)pendingOffers.erase(std::remove(pendingOffers.begin(),pendingOffers.end(),admitted),pendingOffers.end());
  }
  rows[token]=std::move(receipt);
  if(directAudio)state["BrowserCaptures"]=std::move(rows);
  else{state["BrowserCaptures"].swap(rows);swappedReceipts=true;}
  if(PublicationOwnership::reserved(*this,admitted->target()))throw std::runtime_error("A file publication owns this browser download destination. Try again after it finishes.");
  Json retiredReceipts=Json::object();
  if(!directAudio)for(auto it=rows.begin();it!=rows.end();++it)if(!state.at("BrowserCaptures").contains(it.key()))retiredReceipts[it.key()]=it.value();
  // A matched media recovery owns a proposal field, never a new output tree.
  const auto oldTarget=before.size()==1?before.front().first:JobPtr{};
  const auto oldRecord=oldTarget?before.front().second:Json();
  const auto unchangedOriginal=[&]{if(!oldTarget||admitted!=oldTarget||jobs!=previousJobs||pendingOffers!=previousOffers||existingOffers!=previousExisting||refreshId!=admissionRefresh||refreshUntil!=admissionUntil)return false;auto original=oldRecord,current=admitted->data;original.erase("ProtectedRefreshOffer");current.erase("ProtectedRefreshOffer");return original==current&&!oldRecord.contains("OriginalResponse");};
  const auto& currentRows=captureStoreView(*this);const auto& priorRows=swappedReceipts?rows:previousState.value("BrowserCaptures",Json::object());
  const auto unchangedReceipts=[&]{if(currentRows.size()!=priorRows.size()+(retryPreparation.is_null()?1:0))return false;for(auto it=priorRows.begin();it!=priorRows.end();++it){if(it.key()==token&&!retryPreparation.is_null()){if(it.value()!=retryPreparation)return false;continue;}auto found=currentRows.find(it.key());if(found==currentRows.end()||*found!=it.value())return false;}return true;};
  proposing=detachedBrowserAdmissionAllowed&&!directAudio&&refreshed&&unchangedOriginal()&&unchangedReceipts();
  if(!retryPreparation.is_null()&&!proposing)throw std::runtime_error("The pending session no longer permits an exact media refresh. Its capture was preserved.");
  if(proposing){
   const auto key=existingCaptureTarget(*admitted);auto& accepted=state["BrowserCaptures"][token];accepted["owner"]="refresh-proposal";accepted["targetBinding"]=protect(mediaAdmissionDigest(key));accepted["proposalBinding"]=protect(mediaAdmissionDigest(Json(str(admitted->data,"ProtectedRefreshOffer"))));
   expectedPreparation=retryPreparation.is_null()?Json{{"created",created},{"protocol",3},{"envelope",1},{"status","prepared"},{"owner","refresh-proposal"},{"fingerprint",protectedFingerprint},{"request",protect(Json{{"download",request},{"context",{{"refreshId",admitted->id()},{"url",str(oldRecord,"SourceUrl",str(oldRecord,"Url"))},{"filename",str(oldRecord,"FileName")},{"target",key},{"hadProposal",oldRecord.contains("ProtectedRefreshOffer")},{"previousProposal",oldRecord.value("ProtectedRefreshOffer",Json())},{"streamMarker",streamRefreshToken}}}}.dump())}}:retryPreparation;
   Json proposal={{"Id",admitted->id()},{"Destination",key.at("Destination")},{"Target",key},{"HadProposal",oldRecord.contains("ProtectedRefreshOffer")},{"PreviousProposal",oldRecord.value("ProtectedRefreshOffer",Json())},{"Proposal",admitted->data.at("ProtectedRefreshOffer")},{"PriorPresentations",Json::object()}};
   for(auto it=priorRows.begin();it!=priorRows.end();++it)if(str(it.value(),"status")=="accepted"&&str(it.value().value("presentation",Json::object()),"id")==admitted->id()&&str(it.value().value("presentation",Json::object()),"kind")=="refresh")proposal["PriorPresentations"][it.key()]=it.value();
   const auto source=str(oldRecord,"SourceUrl").empty()?str(oldRecord,"Url"):str(oldRecord,"SourceUrl");proposal["Display"]={{"fingerprint",fingerprint},{"name",str(oldRecord,"FileName")},{"address",source},{"page",source},{"received",num(oldRecord,"Received")},{"media",{{"format",str(oldRecord,"FormatDescription")},{"output",str(oldRecord,"MediaOutput")},{"sabr",!str(oldRecord,"ProtectedSabr").empty()},{"retained",num(oldRecord,"SabrRetainedBytes")},{"completed",num(oldRecord,"StreamCompletedMs")}}}};
   reservation=std::make_shared<const CatalogAdmissionReservation>(token,std::move(proposal),accepted,Json::object(),expectedPreparation,CatalogAdmissionDisposition::RefreshProposal);
  }else reservation=std::make_shared<const CatalogAdmissionReservation>(token,admitted->snapshot(),state.at("BrowserCaptures").at(token),std::move(retiredReceipts));
  admission.prepare(reservation);
  // Ordinary M4A uses the direct admission/duplicate path. Detach only a pure
  // append: no existing job or non-receipt state may have changed along with it.
  const auto unchangedDirectAudio=[&]{
   const auto originalRows=previousState.find("BrowserCaptures");const auto count=originalRows==previousState.end()?size_t{0}:originalRows->size();const auto& currentRows=captureStoreView(*this);
   if(currentRows.size()!=count+1)return false;
   if(originalRows!=previousState.end())for(auto it=originalRows->begin();it!=originalRows->end();++it){const auto found=currentRows.find(it.key());if(found==currentRows.end()||*found!=it.value())return false;}
   for(auto it=previousState.begin();it!=previousState.end();++it)if(it.key()!="BrowserCaptures"){const auto found=state.find(it.key());if(found==state.end()||*found!=it.value())return false;}
   for(auto it=state.begin();it!=state.end();++it)if(it.key()!="BrowserCaptures"&&!previousState.contains(it.key()))return false;
   return std::all_of(before.begin(),before.end(),[](const auto& old){return old.first->data==old.second;});
  };
  const bool newOnly=detachedBrowserAdmissionAllowed&&!refreshed&&(directAudio?unchangedDirectAudio():before.empty())&&jobs.size()==previousJobs.size()+1&&jobs.back()==admitted&&
   std::equal(previousJobs.begin(),previousJobs.end(),jobs.begin())&&pendingOffers==previousOffers&&existingOffers==previousExisting&&
   refreshId==oldRefresh&&refreshUntil==oldRefreshUntil&&str(admitted->data,"DuplicateOf").empty();
  if(newOnly||proposing){
   if(!restartSources.empty())throw std::runtime_error("A guarded restart requires its synchronous containing save.");
   const auto initialView=!proposing&&preparedBrowserFileInfo&&str(state.at("BrowserCaptures").at(token).value("presentation",Json::object()),"kind")=="download"?captureFileInfoInitialView(*this,*admitted,fingerprint):nullptr;
   preparedReceipt=state.at("BrowserCaptures").at(token);if(!proposing)jobs.pop_back();
   if(directAudio)state.swap(previousState);
   else if(hadReceipts)state.at("BrowserCaptures").swap(rows);else state.erase("BrowserCaptures");
   if(proposing){admitted->data=oldRecord;state["BrowserCaptures"][token]=reservation->stagedPreparation();}
   swappedReceipts=false;catalogTransaction=false;catalogCheckpoint={};detached=true;
   if(checkpoint)checkpoint("before-commit");
   auto refreshNotify=proposing?pendingRefreshReady:std::function<void()>{};restoreRouting();lock.unlock();std::exception_ptr failure;
   try{if(refreshNotify)try{refreshNotify();}catch(...){}if(initialView)(*preparedBrowserFileInfo)(initialView);if(checkpoint)checkpoint("detached-ready");saveCatalog(false,&checkpoint);}catch(...){failure=std::current_exception();}
   const bool accepted=admission.resolve();lock.lock();
   if(!accepted){if(failure)std::rethrow_exception(failure);throw std::runtime_error("The media operation has not been durably accepted.");}
   // Another containing write may have succeeded even if this writer failed.
   installDetached();
  }else{
   if(checkpoint)checkpoint("before-commit");
   catalogTransaction=false;if(restartSources.empty())saveCatalog(false);else saveRestartCaptureCatalog(*this,restartSources,admitted,previousJobs,previousState,[&](const JobPtr& job){return std::any_of(before.begin(),before.end(),[&](const auto& old){return old.first==job&&old.second!=job->data;});});
   if(!admission.committed())throw std::runtime_error("The media operation has not been durably accepted.");
   admission.installed();
  }
 }catch(...){
  if(detached){
   const auto failure=std::current_exception();if(lock.owns_lock())lock.unlock();const bool accepted=admission.resolve();
   if(!accepted&&!proposing)notifyRejectedBrowserFileInfo(admitted->id());
   lock.lock();
   catalogTransaction=false;catalogCheckpoint={};if(accepted)installDetached();else if(proposing){auto& liveRows=state.at("BrowserCaptures");auto found=liveRows.find(token);if(found!=liveRows.end()&&*found==reservation->stagedPreparation())*found=expectedPreparation;}
   // The tentative live state was already restored before unlocking. Preserve
   // unrelated edits/jobs that arrived while the detached write was running.
   std::rethrow_exception(failure);
  }
  catalogTransaction=false;catalogCheckpoint={};
  // A successful containing snapshot wins over a later failed acknowledgement
  // or obsolete write. Never undo an acceptance proven by published bytes.
  if(admission.committed()){restartSources.release();admission.installed();throw;}
  if(directAudio)state.swap(previousState);
  else if(swappedReceipts){
   if(hadReceipts)state.at("BrowserCaptures").swap(rows);
   else state.erase("BrowserCaptures");
  }
  jobs.swap(previousJobs);pendingOffers.swap(previousOffers);existingOffers.swap(previousExisting);
  for(auto& old:before)old.first->data.swap(old.second);
  for(auto& old:progress){old.job->workers.swap(old.workers);old.job->speed=old.speed;std::swap(old.job->speedMeter,old.meter);old.job->sessionLimit=old.limit;}
  refreshId=oldRefresh;refreshUntil=oldRefreshUntil;
  restartSources.release();if(directAudio)recoverRestarts();
  throw;
 }
 restartSources.release();catalogCheckpoint={};
 // Failure here models a lost acknowledgement; the committed job must survive.
 if(checkpoint)checkpoint("committed");
 if(directAudio)recoverRestarts();
 if(proposing&&str(captureStoreView(*this).at(token),"status")=="review")throw std::runtime_error("The original download changed. The captured session was saved for review.");
 return admitted;
}

void Manager::cancelBrowserMediaPresentation(const std::string& token,const std::string& fingerprint,const std::function<void(const char*)>& checkpoint){
 cancelPendingBrowserPresentation(token,fingerprint,3,checkpoint);
}
void Manager::cancelPendingBrowserPresentation(const std::string& token,const std::string& fingerprint,int protocol,const std::function<void(const char*)>& checkpoint){
 const auto created=captureTime(token);
 if(protocol!=2&&protocol!=3)throw std::runtime_error("Invalid pending browser protocol.");
 if(fingerprint.size()!=64||fingerprint.find_first_not_of("0123456789abcdef")!=std::string::npos)throw std::runtime_error("Missing or invalid media cancellation identity.");
 std::unique_lock<ModelMutex> lock(mutex);JobPtr job;
 for(;;){
  const auto& rows=captureStoreView(*this);auto found=rows.find(token);
  if(found!=rows.end()){
   const auto& row=*found;if(num(row,"protocol")!=protocol)throw std::runtime_error("This cancellation belongs to another browser operation.");
   const auto status=str(row,"status");if(status=="released")return;
   if(protocol==2&&status=="prepared"){
    const auto envelope=preparedCaptureEnvelope(row);
    if(!envelope.at("context").empty()||mediaAdmissionDigest(envelope)!=fingerprint)throw std::runtime_error("The prepared browser cancellation changed. Its request was preserved.");
    auto observation=admissionRegistry->observe(token,fingerprint);
    if(observation){lock.unlock();if(checkpoint)checkpoint("cancel-owner-waiting");observation.wait();lock.lock();continue;}
    auto released=captureStore(*this);released[token]={{"created",created},{"protocol",2},{"status","released"},{"cancelled",true}};
    if(checkpoint)checkpoint("before-cancel-barrier");saveCaptureStore(*this,released);return;
   }
   if(status!="accepted"||str(row,"id").empty()||reveal(str(row,"fingerprint"))!=fingerprint)throw std::runtime_error("The accepted media selection differs from this cancellation. Download history was preserved.");
   if((protocol==2&&str(row,"owner")=="existing-reuse")||str(row,"owner")=="refresh-proposal"){finishBrowserPresentation(Json{{"tokens",Json::array({token})}});return;}
   for(const auto& candidate:jobs)if(candidate->id()==str(row,"id"))job=candidate;
   if(!job){finishBrowserPresentation(Json{{"tokens",Json::array({token})}});return;}
   if(PublicationOwnership::treeOwned(*this,job))throw std::runtime_error("Wait for the pending file publication before cancelling this download.");
   if(str(job->data,"Status")!="Awaiting confirmation"||yes(job->data,"IndividualStart")){finishBrowserPresentation(Json{{"tokens",Json::array({token})}});return;}
   break;
  }
  auto observation=admissionRegistry->observe(token,fingerprint);
  if(observation){lock.unlock();if(checkpoint)checkpoint("cancel-owner-waiting");const bool published=observation.wait();lock.lock();if(published&&!captureStoreView(*this).contains(token))throw std::runtime_error("Published media cancellation could not be reconciled. Check download history.");continue;}
  if(catalogTransaction)throw std::runtime_error("Another catalog operation is in progress. Cancellation has not been saved.");
  const auto now=epoch();if(created>now+60000)throw std::runtime_error("Invalid browser cancellation time.");auto released=captureStore(*this);captureSpace(released,now);released[token]={{"created",created},{"protocol",protocol},{"status","released"},{"cancelled",true}};
  if(checkpoint)checkpoint("before-cancel-barrier");saveCaptureStore(*this,released);return;
 }
 // End prefetch outside Manager's lock, then recheck the live job. A user's
 // Start/Later or removal wins over a stale pending-window cancellation.
 lock.unlock();endPrefetch(job,false);lock.lock();
 if(PublicationOwnership::treeOwned(*this,job))throw std::runtime_error("Wait for the pending file publication before cancelling this download.");
 if(std::find(jobs.begin(),jobs.end(),job)==jobs.end()||str(job->data,"Status")!="Awaiting confirmation"||yes(job->data,"IndividualStart")){finishBrowserPresentation(Json{{"tokens",Json::array({token})}});return;}
 lock.unlock();const bool removed=cancelUnconfirmedOffer(job,OfferCancellation::AwaitingOnly,[&]{
  const auto& rows=captureStoreView(*this);auto found=rows.find(token);
  if(found==rows.end()||num(*found,"protocol")!=protocol||str(*found,"status")!="accepted"||str(*found,"id")!=job->id()||reveal(str(*found,"fingerprint"))!=fingerprint)throw std::runtime_error("The browser cancellation changed. Download history was preserved.");
  if(PublicationOwnership::treeOwned(*this,job))throw std::runtime_error("Wait for the pending file publication before cancelling this download.");
  return true;
 });lock.lock();if(!removed&&std::find(jobs.begin(),jobs.end(),job)!=jobs.end()&&str(job->data,"Status")=="Awaiting confirmation"&&!yes(job->data,"IndividualStart"))throw std::runtime_error("The pending download is still busy. Retry cancellation after it stops.");finishBrowserPresentation(Json{{"tokens",Json::array({token})}});
}

static Json browserPresentationOffers(const Json& rows,const std::string* onlyId=nullptr){
 Json offers=Json::array();std::map<std::string,size_t> groups;
 for(auto it=rows.begin();it!=rows.end();++it){
  const auto& row=it.value();if(str(row,"status")!="accepted"||!row.contains("presentation"))continue;
  const auto& presentation=row.at("presentation");auto id=str(presentation,"id"),kind=str(presentation,"kind");
  if(kind!="download"&&kind!="existing"&&kind!="refresh")throw std::runtime_error("Invalid saved browser presentation. The download history was preserved.");
  if(onlyId&&id!=*onlyId)continue;
  auto inserted=groups.emplace(id,offers.size());if(inserted.second)offers.push_back({{"id",id},{"kind",kind},{"tokens",Json::array()}});
  auto combined=&offers.at(inserted.first->second);
  combined->at("tokens").push_back(it.key());
  if(kind=="refresh"||(kind=="existing"&&str(*combined,"kind")!="refresh"))(*combined)["kind"]=kind;
 }
 return offers;
}
Json Manager::pendingBrowserPresentations(const JobPtr& only)const{
 Lock lock(mutex);
 const auto id=only?only->id():std::string{};
 auto offers=browserPresentationOffers(captureStoreView(*this),only?&id:nullptr);
 if(offers.empty())return offers;
 if(only){
  if(std::find(jobs.rbegin(),jobs.rend(),only)==jobs.rend())offers.clear();
  return offers;
 }
 std::set<std::string> missing;for(const auto& offer:offers)missing.insert(str(offer,"id"));
 // Recent captures normally sit at the end of the history.
 for(auto it=jobs.rbegin();it!=jobs.rend()&&!missing.empty();++it)missing.erase((*it)->id());
 if(!missing.empty())offers.erase(std::remove_if(offers.begin(),offers.end(),[&](const Json& offer){return missing.count(str(offer,"id"))!=0;}),offers.end());
 return offers;
}
bool Manager::hasBrowserPresentation(JobPtr job)const{
 Lock lock(mutex);const auto id=job->id();
 for(const auto& row:captureStoreView(*this))if(row.contains("presentation")&&str(row,"status")=="accepted"&&str(row.at("presentation"),"id")==id)return true;
 return false;
}
JobPtr Manager::restoreBrowserPresentation(const Json& requested){
 Lock lock(mutex);const auto id=str(requested,"id");
 const auto current=browserPresentationOffers(captureStoreView(*this),&id);
 if(current.empty()||current.front()!=requested)return {};
 for(auto it=jobs.rbegin();it!=jobs.rend();++it)if((*it)->id()==id){
  for(const auto& token:requested.at("tokens")){const auto& row=captureStoreView(*this).at(token.get<std::string>());const auto owner=str(row,"owner");if((owner=="existing-reuse"||owner=="refresh-proposal")&&reveal(str(row,"targetBinding"))!=mediaAdmissionDigest(existingCaptureTarget(**it)))throw std::runtime_error("The existing download request changed. Review it from download history.");if(owner=="refresh-proposal"&&reveal(str(row,"proposalBinding"))!=mediaAdmissionDigest(Json(str((*it)->data,"ProtectedRefreshOffer"))))throw std::runtime_error("A newer replacement address was captured. Review it from download history.");}
  if(str(requested,"kind")=="existing")existingOffers.insert(id);
  return *it;
 }
 return {};
}
void Manager::finishBrowserPresentation(const Json& offer){
 Lock lock(mutex);auto rows=captureStore(*this);bool changed=false;
 for(const auto& token:offer.at("tokens"))if(token.is_string()&&rows.contains(token.get<std::string>())){
  auto& row=rows[token.get<std::string>()];if(str(row,"status")=="accepted"&&row.contains("presentation")){row.erase("presentation");changed=true;}
 }
 if(changed)saveCaptureStore(*this,rows);
}
Json Manager::browserCaptureContext(const Json& request)const{
 Lock lock(mutex);if(refreshId.empty()||refreshUntil<epoch()||!request.value("request",Json::object()).empty())return Json::object();
 JobPtr target;for(auto job:jobs)if(job->id()==refreshId)target=job;
 if(!canRefreshAddress(target)||!str(target->data,"SourceUrl").empty()||!str(target->data,"ProtectedAdaptive").empty())return Json::object();
 Url original(str(target->data,"Url")),next(str(request,"url"));
 if(original.scheme=="ftp")return Json::object();
 const auto match=browserAddressRefreshMatch(target->data,original,next,request);
 if(match==AddressRefreshMatch::None)return Json::object();
 Json context={{"refreshId",refreshId},{"url",original.full},{"filename",str(target->data,"FileName")}};
 if(match==AddressRefreshMatch::Page)context["linkChoice"]=true;
 return context;
}
std::optional<std::vector<std::shared_ptr<const PreparedRefreshView>>> Manager::tryPendingRefreshViews()const{
 // Immutable advisory metadata only. A containing writer can hold the model
 // while awaiting disk IO; displaying this preview must not wait for it. The
 // recovery worker rechecks the actual receipt/target before enabling Apply.
 return admissionRegistry->tryPendingRefreshViews();
}
void Manager::cancelPendingRefreshPresentation(const std::string& token,const std::string& fingerprint,const std::string& jobId,bool discardReview){
 captureTime(token);std::unique_lock<ModelMutex> lock(mutex);bool observedPublication=false;
 for(;;){const auto& rows=captureStoreView(*this);const auto found=rows.find(token);if(found==rows.end())return;const auto status=str(*found,"status");
  const auto protocol=num(*found,"protocol");if(protocol!=2&&protocol!=3)return;
  if(status=="accepted"){
   if(str(*found,"owner")=="refresh-proposal"&&str(*found,"id")==jobId&&reveal(str(*found,"fingerprint"))==fingerprint)finishBrowserPresentation(Json{{"tokens",Json::array({token})}});
   return;
  }
  if(status!="prepared"&&status!="review")return;
  const auto envelope=preparedCaptureEnvelope(*found);if(mediaAdmissionDigest(protocol==3?envelope.at("download"):envelope)!=fingerprint||str(envelope.at("context"),"refreshId")!=jobId)return;
  if(status=="prepared"){
   if(observedPublication)return; // Preserve a published-but-unreconciled owner; never spin or discard its proof.
   if(auto observation=admissionRegistry->observe(token,fingerprint)){lock.unlock();observedPublication=observation.wait();lock.lock();continue;}
  }
  if(status=="review"&&!discardReview)return;
  auto next=rows;next[token]={{"created",num(*found,"created")},{"protocol",protocol},{"status","discarded"},{"cancelled",true}};inheritLegacyRefreshTransport(next[token],*found);saveCaptureStore(*this,next);return;
 }
}
Json Manager::commitBrowserCapture(const std::string& token,const std::function<void(const char*)>& checkpoint,const std::string& expectedFingerprint){
 std::unique_lock<ModelMutex> lock(mutex);
 for(;;){
  const auto& rows=captureStoreView(*this);const auto found=rows.find(token);
  if(!detachedBrowserAdmissionAllowed||!joinBrowserAdmissionAllowed||found==rows.end()||num(*found,"protocol")!=2||str(*found,"status")!="prepared")break;
  auto observation=admissionRegistry->observe(token,mediaAdmissionDigest(preparedCaptureEnvelope(*found)));if(!observation)break;
  lock.unlock();if(checkpoint)checkpoint("join-waiting");observation.wait();lock.lock();
 }
 auto status=captureTransactionStatus(*this,token);
 if(str(status,"status")!="prepared"){
  if(!expectedFingerprint.empty()){const auto& row=captureStoreView(*this).at(token);const auto current=str(row,"status");if((current=="accepted"&&reveal(str(row,"fingerprint"))!=expectedFingerprint)||(current=="review"&&mediaAdmissionDigest(preparedCaptureEnvelope(row))!=expectedFingerprint))throw std::runtime_error("The saved captured address changed. Its current request was preserved.");}
  return status;
 }
 if(catalogTransaction)throw std::runtime_error("Another catalog operation is in progress.");
 const auto& receipt=captureStoreView(*this).at(token);
 const auto expectedReceipt=receipt;
 const auto created=num(receipt,"created");
 auto envelope=preparedCaptureEnvelope(receipt);
 const auto fingerprint=mediaAdmissionDigest(envelope);
 if(!expectedFingerprint.empty()&&fingerprint!=expectedFingerprint)throw std::runtime_error("The saved captured address changed. Its current request was preserved.");
 auto request=std::move(envelope.at("download")),context=std::move(envelope.at("context"));
 const auto savedRefreshId=refreshId;const auto savedRefreshUntil=refreshUntil;
 JobPtr refreshTarget;
 if(!context.empty()){
  const auto targetId=str(context,"refreshId");
  for(const auto& job:jobs)if(job->id()==targetId){refreshTarget=job;break;}
  const auto& target=refreshTarget;
  const bool linkChoice=yes(context,"linkChoice");
  if((legacyRefreshTransport(receipt)&&(!target||!context.contains("target")||existingCaptureTarget(*target)!=context.at("target")||target->data.contains("ProtectedRefreshOffer")!=yes(context,"hadProposal")||(yes(context,"hadProposal")&&target->data.at("ProtectedRefreshOffer")!=context.value("previousProposal",Json()))||str(context,"legacyArm").empty()||refreshId!=targetId||refreshUntil<epoch()||streamRefreshToken!=str(context,"legacyArm")))||linkChoice||!canRefreshAddress(target)||Url(str(target->data,"Url")).scheme=="ftp"||!str(target->data,"SourceUrl").empty()||!str(target->data,"ProtectedAdaptive").empty()||str(target->data,"Url")!=str(context,"url")||str(target->data,"FileName")!=str(context,"filename")||
     browserAddressRefreshMatch(target->data,Url(str(context,"url")),Url(str(request,"url")),request)!=AddressRefreshMatch::Name){
   // Modern transport commits after browser cancellation; an adopted legacy
   // transport keeps its own acceptance-before-cancellation ordering. Neither
   // may replay a request or replace the original when its target changed.
   auto review=receipt;review["status"]="review";
   if(linkChoice)review["linkChoiceTarget"]=str(context,"refreshId");
   if(detachedBrowserAdmissionAllowed){
    if(stopping)throw std::runtime_error("UDM is closing. The captured request remains saved.");
    retainCapturedReview(*this,*admissionRegistry,lock,token,receipt,std::move(review),fingerprint,checkpoint,[&]{saveCatalog(false,&checkpoint);});
   }else{auto rows=captureStore(*this);rows[token]=std::move(review);saveCaptureStore(*this,rows);}
   return captureTransactionStatus(*this,token);
  }
 }
 auto previousState=state;auto previousJobs=jobs,previousOffers=pendingOffers;auto previousExisting=existingOffers;RestartDraftScope restartSources(*this);
 // A refresh can change only its bound target. Ordinary offers append a new
 // record or return an existing one. Automatic Replace can also restart a
 // previous job and clear its in-memory progress before the catalog write.
 Json previousRefresh=refreshTarget?refreshTarget->data:Json();
 struct Before {JobPtr job;Json data;std::vector<Worker> workers;double speed;SpeedMeter meter;std::optional<i64> limit;};
 std::vector<Before> before;
 if(!refreshTarget&&str(state["Settings"],"DuplicatePolicy")=="Replace"){
  before.reserve(jobs.size());
  for(const auto& job:jobs)before.push_back({job,job->data,job->workers,job->speed,job->speedMeter,job->sessionLimit});
 }
 const bool mayDetach=detachedBrowserAdmissionAllowed&&context.empty()&&str(request,"action")=="add";
 const bool mayPropose=detachedBrowserAdmissionAllowed&&refreshTarget&&str(request,"action")=="add"&&request.value("request",Json::object()).empty()&&!refreshTarget->video&&!refreshTarget->audio&&!previousRefresh.contains("OriginalResponse")&&(!previousRefresh.contains("ProtectedRefreshOffer")||previousRefresh["ProtectedRefreshOffer"].is_string());
 const auto refreshKey=mayPropose?existingCaptureTarget(*refreshTarget):Json();
 JobPtr reuseTarget;Json reuseKey;
 const bool mayReuse=mayDetach&&str(state["Settings"],"DuplicatePolicy")=="Existing";
 const KnownExistingCaptureTargetSink observeTarget=[&](const JobPtr& prior){if(prior&&!prior->data.contains("OriginalResponse")&&str(prior->data,"Status")!="Awaiting confirmation"&&str(prior->data,"DuplicateOf").empty()&&str(prior->data,"ReplacementOf").empty()){reuseTarget=prior;reuseKey=existingCaptureTarget(*prior);}};
 const auto protectedFingerprint=mayDetach||mayPropose?protect(fingerprint):std::string{};
 CatalogAdmissionRegistry::Lease admission;if(mayDetach||mayPropose)admission=admissionRegistry->acquire(token,protectedFingerprint,fingerprint);
 JobPtr admitted;bool detached=false,wasDetached=false,reusing=false,proposing=false;std::shared_ptr<const CatalogAdmissionReservation> reservation;std::function<void()> refreshNotify;
 const auto installDetached=[&]{
  auto rows=captureStore(*this);
  if(proposing){
   const auto current=std::find_if(jobs.begin(),jobs.end(),[&](const auto& candidate){return candidate->id()==admitted->id();});
   auto record=current==jobs.end()?Json():(*current)->snapshot();const bool apply=reservation->mergeRefreshProposal(rows,current==jobs.end()?nullptr:&record);
   Json next;if(apply){next=(*current)->data;next["ProtectedRefreshOffer"]=record.at("ProtectedRefreshOffer");}
   state.at("BrowserCaptures").swap(rows);if(apply)(*current)->data.swap(next);admission.installed();detached=false;return;
  }
  if(reusing){const auto current=std::find_if(jobs.begin(),jobs.end(),[&](const auto& candidate){return candidate->id()==admitted->id();});reservation->mergeReuseReceipts(rows,current==jobs.end()?Json():existingCaptureTarget(**current));state.at("BrowserCaptures").swap(rows);admission.installed();detached=false;return;}
  reservation->mergeReceipts(rows);
  const auto found=std::find_if(jobs.begin(),jobs.end(),[&](const JobPtr& job){return job->id()==admitted->id();});
  if(found!=jobs.end()&&*found!=admitted)throw std::runtime_error("The accepted browser identity is already in use.");
  const bool insert=found==jobs.end();if(insert)jobs.reserve(jobs.size()+1);
  state.at("BrowserCaptures").swap(rows);if(insert)jobs.push_back(admitted);admission.installed();detached=false;
 };
 // Only the intent saved during preparation may route a captured link to a
 // refresh target. An unrelated, newly armed UI refresh cannot hijack it.
 refreshId=str(context,"refreshId");refreshUntil=refreshId.empty()?0:epoch()+60000;
 catalogCheckpoint=checkpoint;catalogTransaction=true;
 try{
  {ExistingCaptureTargetObservation observation(*this,mayReuse?&observeTarget:nullptr);admitted=receive(request);}
  if(!context.empty()&&admitted->id()!=str(context,"refreshId"))throw std::runtime_error("The prepared replacement address no longer matches its download.");
  state["BrowserCaptures"][token]={{"created",created},{"protocol",2},{"status","accepted"},{"id",admitted->id()}};inheritLegacyRefreshTransport(state["BrowserCaptures"][token],expectedReceipt);
  const bool offered=std::find(pendingOffers.begin(),pendingOffers.end(),admitted)!=pendingOffers.end();
  const auto jobStatus=str(admitted->data,"Status");
  if(!context.empty()||offered||jobStatus=="Awaiting confirmation"||jobStatus=="Awaiting duplicate choice"){
   const char* kind=!context.empty()?"refresh":existingOffers.count(admitted->id())?"existing":"download";
   state["BrowserCaptures"][token]["presentation"]={{"id",admitted->id()},{"kind",kind}};
   pendingOffers.erase(std::remove(pendingOffers.begin(),pendingOffers.end(),admitted),pendingOffers.end());
  }
  const auto pureAppend=[&]{
   if(!mayDetach||!context.empty()||jobs.size()!=previousJobs.size()+1||jobs.back()!=admitted||!std::equal(previousJobs.begin(),previousJobs.end(),jobs.begin())||pendingOffers!=previousOffers||existingOffers!=previousExisting||!str(admitted->data,"DuplicateOf").empty()||str(admitted->data,"Status")!="Awaiting confirmation"||yes(admitted->data,"IndividualStart"))return false;
   const auto& oldRows=previousState.at("BrowserCaptures");const auto& nextRows=captureStoreView(*this);if(oldRows.size()!=nextRows.size())return false;
   for(auto it=oldRows.begin();it!=oldRows.end();++it)if(it.key()!=token){const auto found=nextRows.find(it.key());if(found==nextRows.end()||*found!=it.value())return false;}
   for(auto it=previousState.begin();it!=previousState.end();++it)if(it.key()!="BrowserCaptures"){const auto found=state.find(it.key());if(found==state.end()||*found!=it.value())return false;}
   for(auto it=state.begin();it!=state.end();++it)if(it.key()!="BrowserCaptures"&&!previousState.contains(it.key()))return false;
   return std::all_of(before.begin(),before.end(),[](const auto& old){return old.job->data==old.data;});
  };
  const auto pureReuse=[&]{
   if(!reuseTarget||admitted!=reuseTarget||jobs!=previousJobs||pendingOffers!=previousOffers||existingCaptureTarget(*admitted)!=reuseKey||expectedReceipt.contains("presentation")||str(state["BrowserCaptures"][token].value("presentation",Json::object()),"kind")!="existing")return false;
   auto expectedExisting=previousExisting;expectedExisting.insert(admitted->id());if(existingOffers!=expectedExisting)return false;
   const auto& oldRows=previousState.at("BrowserCaptures");const auto& nextRows=captureStoreView(*this);if(oldRows.size()!=nextRows.size())return false;
   for(auto it=oldRows.begin();it!=oldRows.end();++it)if(it.key()!=token){const auto found=nextRows.find(it.key());if(found==nextRows.end()||*found!=it.value())return false;}
   for(auto it=previousState.begin();it!=previousState.end();++it)if(it.key()!="BrowserCaptures"){const auto found=state.find(it.key());if(found==state.end()||*found!=it.value())return false;}
   for(auto it=state.begin();it!=state.end();++it)if(it.key()!="BrowserCaptures"&&!previousState.contains(it.key()))return false;
   return true;
  };
  const auto pureRefresh=[&]{
   if(!mayPropose||admitted!=refreshTarget||jobs!=previousJobs||pendingOffers!=previousOffers||existingOffers!=previousExisting||existingCaptureTarget(*admitted)!=refreshKey||str(admitted->data,"ProtectedRefreshOffer").empty()||str(state["BrowserCaptures"][token].value("presentation",Json::object()),"kind")!="refresh")return false;
   auto old=previousRefresh,next=admitted->data;old.erase("ProtectedRefreshOffer");next.erase("ProtectedRefreshOffer");if(old!=next)return false;
   const auto& oldRows=previousState.at("BrowserCaptures");const auto& nextRows=captureStoreView(*this);if(oldRows.size()!=nextRows.size())return false;
   for(auto it=oldRows.begin();it!=oldRows.end();++it)if(it.key()!=token){const auto found=nextRows.find(it.key());if(found==nextRows.end()||*found!=it.value())return false;}
   for(auto it=previousState.begin();it!=previousState.end();++it)if(it.key()!="BrowserCaptures"){const auto found=state.find(it.key());if(found==state.end()||*found!=it.value())return false;}
   for(auto it=state.begin();it!=state.end();++it)if(it.key()!="BrowserCaptures"&&!previousState.contains(it.key()))return false;
   return true;
  };
  reusing=pureReuse();
  proposing=pureRefresh();
  if(reusing||proposing||pureAppend()){
   if(!restartSources.empty())throw std::runtime_error("A guarded restart requires its synchronous containing save.");
   state["BrowserCaptures"][token]["fingerprint"]=protectedFingerprint;
   if(reusing){state["BrowserCaptures"][token]["owner"]="existing-reuse";state["BrowserCaptures"][token]["targetBinding"]=protect(mediaAdmissionDigest(reuseKey));}
   Json proposal;
   if(proposing){
    auto& accepted=state["BrowserCaptures"][token];accepted["owner"]="refresh-proposal";accepted["targetBinding"]=protect(mediaAdmissionDigest(refreshKey));accepted["proposalBinding"]=protect(mediaAdmissionDigest(Json(str(admitted->data,"ProtectedRefreshOffer"))));
    proposal={{"Id",admitted->id()},{"Destination",refreshKey.at("Destination")},{"Target",refreshKey},{"HadProposal",previousRefresh.contains("ProtectedRefreshOffer")},{"PreviousProposal",previousRefresh.value("ProtectedRefreshOffer",Json())},{"Proposal",admitted->data.at("ProtectedRefreshOffer")}};
    proposal["PriorPresentations"]=Json::object();for(auto it=previousState.at("BrowserCaptures").begin();it!=previousState.at("BrowserCaptures").end();++it)if(it.key()!=token&&str(it.value(),"status")=="accepted"&&str(it.value().value("presentation",Json::object()),"id")==admitted->id()&&str(it.value().value("presentation",Json::object()),"kind")=="refresh")proposal["PriorPresentations"][it.key()]=it.value();
    const auto candidate=addressRefreshCandidate(admitted);proposal["Display"]={{"fingerprint",fingerprint},{"name",str(previousRefresh,"FileName")},{"address",str(candidate,"url")},{"page",str(candidate,"page")},{"received",num(previousRefresh,"Received")}};refreshNotify=pendingRefreshReady;
   }
   reservation=std::make_shared<const CatalogAdmissionReservation>(token,proposing?proposal:reusing?reuseKey:admitted->snapshot(),state["BrowserCaptures"][token],Json::object(),expectedReceipt,proposing?CatalogAdmissionDisposition::RefreshProposal:reusing?CatalogAdmissionDisposition::ExistingReuse:CatalogAdmissionDisposition::AppendOwned);admission.prepare(reservation);
   const auto view=!reusing&&!proposing&&preparedBrowserFileInfo?captureFileInfoInitialView(*this,*admitted,fingerprint,2):nullptr;
   state.swap(previousState);jobs.swap(previousJobs);pendingOffers.swap(previousOffers);existingOffers.swap(previousExisting);
   if(proposing)admitted->data.swap(previousRefresh);
   if(reusing||proposing)state["BrowserCaptures"][token]=reservation->stagedPreparation();
   refreshId=savedRefreshId;refreshUntil=savedRefreshUntil;catalogTransaction=false;catalogCheckpoint={};detached=true;wasDetached=true;
   if(checkpoint)checkpoint("before-commit");lock.unlock();std::exception_ptr failure;
   try{if(view)(*preparedBrowserFileInfo)(view);if(refreshNotify)try{refreshNotify();}catch(...){}if(checkpoint)checkpoint("detached-ready");saveCatalog(false,&checkpoint);}catch(...){failure=std::current_exception();}
   const bool accepted=admission.resolve();lock.lock();
   if(!accepted){if(failure)std::rethrow_exception(failure);throw std::runtime_error("The browser operation has not been durably accepted.");}
   installDetached();
  }else{
   if(catalogCheckpoint)catalogCheckpoint("before-commit");catalogTransaction=false;
   // Publish the final job and accepted receipt together. Refresh,
   // duplicates and legacy outer-lock callers retain this synchronous path.
   if(restartSources.empty())save();else saveRestartCaptureCatalog(*this,restartSources,admitted,previousJobs,previousState,[&](const JobPtr& job){return std::any_of(before.begin(),before.end(),[&](const auto& old){return old.job==job&&old.data!=job->data;});});
  }
 }catch(...){
  if(detached){
   const auto failure=std::current_exception();if(lock.owns_lock())lock.unlock();const bool accepted=admission.resolve();
   if(!accepted&&!reusing&&!proposing)notifyRejectedBrowserFileInfo(admitted->id());lock.lock();catalogTransaction=false;catalogCheckpoint={};if(accepted)installDetached();else if(reusing||proposing){auto& row=state.at("BrowserCaptures").at(token);if(row==reservation->stagedPreparation())row=expectedReceipt;}std::rethrow_exception(failure);
  }
  catalogTransaction=false;catalogCheckpoint={};
  refreshId=savedRefreshId;refreshUntil=savedRefreshUntil;
  state.swap(previousState);jobs.swap(previousJobs);pendingOffers.swap(previousOffers);existingOffers.swap(previousExisting);
  if(refreshTarget)refreshTarget->data.swap(previousRefresh);
  for(auto& old:before){old.job->data.swap(old.data);old.job->workers.swap(old.workers);old.job->speed=old.speed;std::swap(old.job->speedMeter,old.meter);old.job->sessionLimit=old.limit;}
  // A restart journal written during staging has no matching committed attempt.
  // Recovery removes that journal without retiring the previous partial files.
  restartSources.release();recoverRestarts();throw;
 }
 restartSources.release();catalogCheckpoint={};
 if(!wasDetached){refreshId=savedRefreshId;refreshUntil=savedRefreshUntil;}
 // This observation point is deliberately outside the rollback path: the catalog
 // is durable even if a caller fails or the process exits before its reply.
 if(checkpoint)checkpoint("committed");
 if(!proposing)recoverRestarts();
 try{if((!proposing||str(captureStoreView(*this).at(token),"status")=="accepted")&&(!reusing||captureStoreView(*this).at(token).contains("presentation"))&&(!(reusing||proposing)||std::find(jobs.begin(),jobs.end(),admitted)!=jobs.end()))rememberAutomaticCapture(admitted,token,str(request,"url"));}catch(...){}
 if(proposing)return captureTransactionStatus(*this,token);
 return {{"ok",true},{"status","accepted"},{"id",admitted->id()}};
}
Json Manager::pendingBrowserCaptureReviews(const JobPtr& linkChoiceFor,bool readyOnly)const{
 Lock lock(mutex);Json result=Json::array();const auto& rows=captureStoreView(*this);
 const auto id=linkChoiceFor?linkChoiceFor->id():std::string{};
 const bool waiting=readyOnly&&!refreshId.empty()&&refreshUntil>=epoch();
 for(auto it=rows.begin();it!=rows.end();++it){
  if((num(it.value(),"protocol")!=2&&num(it.value(),"protocol")!=3)||(str(it.value(),"status")!="review"&&!((num(it.value(),"protocol")==3||legacyRefreshTransport(it.value()))&&str(it.value(),"status")=="prepared"&&!pendingMediaAdmission(it.key()))))continue;
  const auto target=str(it.value(),"linkChoiceTarget");
  if((linkChoiceFor&&target!=id)||(waiting&&target==refreshId))continue;
  result.push_back(it.key());
 }
 return result;
}
Json Manager::browserCaptureReview(const std::string& token)const{
 Lock lock(mutex);captureTime(token);auto rows=captureStore(*this);
 if(!rows.contains(token)||(num(rows[token],"protocol")!=2&&num(rows[token],"protocol")!=3)||(str(rows[token],"status")!="review"&&!((num(rows[token],"protocol")==3||legacyRefreshTransport(rows[token]))&&str(rows[token],"status")=="prepared"&&!pendingMediaAdmission(token))))return Json();
 const auto& receipt=rows[token];auto envelope=preparedCaptureEnvelope(receipt);const auto& request=envelope.at("download");const auto& context=envelope.at("context");
 JobPtr target;for(auto job:jobs)if(job->id()==str(context,"refreshId"))target=job;
 const bool media=num(receipt,"protocol")==3;
 bool eligible=canRefreshAddress(target)&&Url(str(target->data,"Url")).scheme!="ftp"&&request.value("request",Json::object()).empty()&&(media?(!str(target->data,"SourceUrl").empty()||!str(target->data,"ProtectedAdaptive").empty()):(str(target->data,"SourceUrl").empty()&&str(target->data,"ProtectedAdaptive").empty()));
 // These revisions stay inside the native UI. Request headers are never shown.
 return {{"token",token},{"receiptRevision",receipt},{"targetRevision",target?target->snapshot():Json()},{"linkChoice",yes(context,"linkChoice")},
  {"media",media},{"originalId",str(context,"refreshId")},{"originalName",str(context,"filename")},{"previousUrl",str(context,"url")},
  {"newUrl",str(request,"url")},{"filename",str(request,"filename")},{"canRefresh",eligible},
  {"targetPresent",bool(target)},{"targetName",target?str(target->data,"FileName"):""},{"targetUrl",target?str(target->data,"Url"):""},
  {"targetStatus",target?str(target->data,"Status"):"Removed"},{"received",target?num(target->data,"Received"):0}};
}
// Canonical fallback owns its exact job tree and all changed capture notices.
// Borrow row keys/values until synchronous proof preparation copies predicates.
static void saveBrowserReviewCatalog(Manager& manager,const JobPtr& admitted,const Json& previousTarget,bool newJob,const Json& previousState){
 const auto after=admitted->snapshot();const Json identity={{"Id",admitted->id()}};const auto& before=newJob?identity:previousTarget;
 const Json empty=Json::object();const auto& prior=previousState.contains("BrowserCaptures")?previousState.at("BrowserCaptures"):empty;const auto& current=captureStoreView(manager);
 if(!prior.is_object())throw std::runtime_error("Invalid prior capture inventory.");
 std::vector<PublicationCatalogProof::ReceiptRow> receipts;receipts.reserve(prior.size()+current.size());
 for(auto it=current.begin();it!=current.end();++it){auto old=prior.find(it.key());if(old==prior.end()||*old!=it.value())receipts.push_back({it.key(),&it.value()});}
 for(auto it=prior.begin();it!=prior.end();++it)if(!current.contains(it.key()))receipts.push_back({it.key(),nullptr});
 saveControlCatalog(manager,{{before,after,true}},{},nullptr,receipts);
}
Json Manager::resolveBrowserCaptureReview(const Json& displayed,const std::string& choice){
 std::unique_lock<ModelMutex> lock(mutex);const auto token=str(displayed,"token");
 if(detachedBrowserAdmissionAllowed)while(fileInfoDecisionPending){const auto ticket=fileInfoDecisionPending.waitTicket();lock.unlock();if(fileInfoDecisionPending)fileInfoDecisionPending.waitForChange(ticket,[]{return false;});lock.lock();}
 if(pendingMediaAdmission(token))throw std::runtime_error("This captured download already has a choice being saved. Wait for it to finish.");
 auto latest=browserCaptureReview(token);
 if(latest.is_null()||latest!=displayed)throw std::runtime_error("The original download changed again. Review the updated details before choosing.");
 if(choice!="new"&&choice!="refresh"&&choice!="discard")throw std::runtime_error("Choose a new download, review the replacement address, or discard the link.");
 if(catalogTransaction)throw std::runtime_error("Another catalog operation is in progress.");
 if(choice=="refresh"&&!yes(latest,"canRefresh"))throw std::runtime_error("Pause an eligible unfinished download before using this replacement address.");
 const auto receipt=captureStore(*this).at(token);auto request=preparedCaptureEnvelope(receipt).at("download");
 if(choice=="discard"){
  if(detachedBrowserAdmissionAllowed){
   // Bind the explicit choice and exact protected revision, not a browser retry
   // identity. The reservation owns only this receipt, never a job or path.
   const auto selection=mediaAdmissionDigest(Json{{"choice",choice},{"receipt",receipt}}),binding=protect(selection);
   auto admission=admissionRegistry->acquire(token,binding,selection);
   Json discarded={{"created",num(receipt,"created")},{"protocol",num(receipt,"protocol")},{"status","discarded"},{"fingerprint",binding}};inheritLegacyRefreshTransport(discarded,receipt);
   auto reservation=std::make_shared<const CatalogAdmissionReservation>(token,Json(),discarded,Json::object(),receipt,CatalogAdmissionDisposition::ReviewDiscard);
   admission.prepare(reservation);const auto checkpoint=catalogCheckpoint;lock.unlock();std::exception_ptr failure;
   try{if(checkpoint)checkpoint("review-discard-detached");saveCatalog(false,&checkpoint);}catch(...){failure=std::current_exception();}
   // Another containing writer may have published this choice even when this
   // caller failed. Resolve outside the model before installing live state.
   const bool saved=admission.resolve();lock.lock();
   if(!saved){if(failure)std::rethrow_exception(failure);throw std::runtime_error("The discard has not been saved. Review the retained capture before trying again.");}
   auto rows=captureStore(*this);reservation->mergeDiscardReceipt(rows);state.at("BrowserCaptures").swap(rows);admission.installed();
   return {{"ok",true},{"status","discarded"}};
  }
  auto rows=captureStore(*this);rows[token]={{"created",num(receipt,"created")},{"protocol",num(receipt,"protocol")},{"status","discarded"}};inheritLegacyRefreshTransport(rows[token],receipt);
  saveCaptureStore(*this,rows);return {{"ok",true},{"status","discarded"}};
 }
 if(choice=="new"&&detachedBrowserAdmissionAllowed){
  const auto protocol=num(receipt,"protocol");const auto envelope=preparedCaptureEnvelope(receipt);
  const auto fingerprint=mediaAdmissionDigest(protocol==3?envelope.at("download"):envelope);
  const auto binding=protocol==3?str(receipt,"fingerprint"):protect(fingerprint);
  const auto selection=mediaAdmissionDigest(Json{{"choice","new"},{"token",token},{"fingerprint",fingerprint}});
  if(protocol==3&&reveal(binding)!=fingerprint)throw std::runtime_error("The retained media request changed. Capture that selection again.");
  auto admission=admissionRegistry->acquire(token,binding,selection);
  auto previousState=state;auto previousJobs=jobs,previousOffers=pendingOffers;auto previousExisting=existingOffers;
  const auto oldRefresh=refreshId,oldMarker=streamRefreshToken;const auto oldUntil=refreshUntil;
  const auto restoreRouting=[&]{refreshId=oldRefresh;refreshUntil=oldUntil;streamRefreshToken=oldMarker;};
  JobPtr admitted;std::shared_ptr<const CatalogAdmissionReservation> reservation;
  catalogTransaction=true;
  try{
   // The retained decision, not a newly armed refresh or duplicate preference,
   // owns this request. Explicit New never restarts or overwrites an old job.
   refreshId.clear();refreshUntil=0;streamRefreshToken.clear();request.erase("streamRefreshToken");
   const auto action=str(request,"action");
   if(action=="add"){
    const auto address=str(request,"url");const auto headers=udm::browserHeaders(request);const auto post=validatePostRequest(request.value("request",Json::object()),address);
    const auto proxy=validateBrowserProxy(request.value("browserProxy",Json::object()),address);const auto session=browserDownloadSession(request.value("browserSession",Json::object()),address,headers);
    admitted=add(address,"",str(request,"filename"),"Main queue",true,headers,"",post,proxy,session);
    if(post.empty()){
     if(const auto reported=request.find("reportedDirectSize");reported!=request.end()){const auto size=positiveMediaSize(*reported);if(size>0)admitted->data["BrowserReportedDirectSize"]=size;}
     const auto serverName=str(request,"reportedServerName");if(!serverName.empty()&&serverName.size()<=1024&&serverName.find('\0')==std::string::npos)admitted->data["BrowserReportedFileName"]=safeName(serverName);
    }
    const auto page=browserDownloadPage(request);if(!page.empty()){Url url(page);if(url.scheme=="http"||url.scheme=="https")admitted->data["DownloadPage"]=url.full;}
    if(protocol==3&&yes(request,"youtubeDirectAudio"))admitted->data["FormatDescription"]="Browser capture - AAC audio (M4A)";
   }else if(protocol==3&&(action=="adaptive"||action=="media"||action=="sabr"))admitted=receive(request);
   else throw std::runtime_error("The retained request is not a supported new download.");
   if(jobs.size()!=previousJobs.size()+1||jobs.back()!=admitted||!std::equal(previousJobs.begin(),previousJobs.end(),jobs.begin())||pendingOffers!=previousOffers||existingOffers!=previousExisting||state!=previousState)
    throw std::runtime_error("That selection already has a download or changed another catalog record. Review its history before creating another copy.");
   admitted->data["Status"]="Awaiting confirmation";admitted->data["QueueMember"]=false;
   Json accepted={{"created",num(receipt,"created")},{"protocol",protocol},{"status","accepted"},{"id",admitted->id()},{"fingerprint",binding},{"owner","review-new"},{"choiceBinding",protect(selection)},{"presentation",{{"id",admitted->id()},{"kind","download"}}}};
   if(PublicationOwnership::reserved(*this,admitted->target()))throw std::runtime_error("A file publication owns this destination. Try again after it finishes.");
   inheritLegacyRefreshTransport(accepted,receipt);
   reservation=std::make_shared<const CatalogAdmissionReservation>(token,admitted->snapshot(),std::move(accepted),Json::object(),receipt,CatalogAdmissionDisposition::ReviewNew);admission.prepare(reservation);
   // Restore staging before exposing the model. Never roll back these snapshots
   // after detachment, where newer writers may change unrelated jobs.
   jobs.pop_back();restoreRouting();catalogTransaction=false;
  }catch(...){catalogTransaction=false;state.swap(previousState);jobs.swap(previousJobs);pendingOffers.swap(previousOffers);existingOffers.swap(previousExisting);restoreRouting();throw;}
  const auto checkpoint=catalogCheckpoint;lock.unlock();std::exception_ptr failure;
  try{if(checkpoint)checkpoint("review-new-detached");saveCatalog(false,&checkpoint);}catch(...){failure=std::current_exception();}
  const bool saved=admission.resolve();lock.lock();
  if(!saved){if(failure)std::rethrow_exception(failure);throw std::runtime_error("The new download has not been saved. Review the retained capture before choosing again.");}
  auto rows=captureStore(*this);reservation->mergeReceipts(rows);
  const auto found=std::find_if(jobs.begin(),jobs.end(),[&](const JobPtr& job){return job->id()==admitted->id();});
  if(found!=jobs.end())throw std::runtime_error("The saved new download identity is already in use. Check download history.");
  jobs.reserve(jobs.size()+1);state.at("BrowserCaptures").swap(rows);jobs.push_back(admitted);admission.installed();
  return {{"ok",true},{"status","accepted"},{"id",admitted->id()}};
 }
 JobPtr reviewTarget;if(choice=="refresh")for(const auto& candidate:jobs)if(candidate->id()==str(latest,"originalId"))reviewTarget=candidate;
 if(choice=="refresh"&&detachedBrowserAdmissionAllowed&&reviewTarget&&!reviewTarget->data.contains("OriginalResponse")&&(num(receipt,"protocol")==3||(!reviewTarget->video&&!reviewTarget->audio))){
  const auto protocol=num(receipt,"protocol");const auto envelope=preparedCaptureEnvelope(receipt);const auto fingerprint=mediaAdmissionDigest(protocol==3?envelope.at("download"):envelope);
  const auto binding=protocol==3?str(receipt,"fingerprint"):protect(fingerprint);if(protocol==3&&reveal(binding)!=fingerprint)throw std::runtime_error("The retained media session changed. Capture that selection again.");
  const auto selection=mediaAdmissionDigest(Json{{"choice","refresh"},{"token",token},{"fingerprint",fingerprint}});auto admission=admissionRegistry->acquire(token,binding,selection);
  auto previousState=state;auto previousJobs=jobs,previousOffers=pendingOffers;auto previousExisting=existingOffers;auto previousTarget=reviewTarget->data;const auto key=existingCaptureTarget(*reviewTarget);
  const auto oldRefresh=refreshId,oldMarker=streamRefreshToken;const auto oldUntil=refreshUntil;const auto restoreRouting=[&]{refreshId=oldRefresh;refreshUntil=oldUntil;streamRefreshToken=oldMarker;};
  std::shared_ptr<const CatalogAdmissionReservation> reservation;bool targetRestored=false;catalogTransaction=true;
  try{
   refreshId=reviewTarget->id();refreshUntil=epoch()+60000;
   if(protocol==3){if(captureMediaRefresh(request)!=reviewTarget)throw std::runtime_error("The captured session no longer matches the original quality. Capture that selection again.");}
   else{
    const auto address=str(request,"url");const auto headers=udm::browserHeaders(request);if(!validatePostRequest(request.value("request",Json::object()),address).empty())throw std::runtime_error("A captured form cannot replace the original request.");
    const auto proxy=validateBrowserProxy(request.value("browserProxy",Json::object()),address);const auto session=browserDownloadSession(request.value("browserSession",Json::object()),address,headers);
    Json offer={{"url",address},{"headers",Json(headers)},{"page",browserDownloadPage(request)},{"received",epoch()},{"browserSession",session}};if(request.contains("browserProxy"))offer["browserProxy"]=proxy;reviewTarget->data["ProtectedRefreshOffer"]=protect(offer.dump());
   }
   auto old=previousTarget,next=reviewTarget->data;old.erase("ProtectedRefreshOffer");next.erase("ProtectedRefreshOffer");
   if(old!=next||existingCaptureTarget(*reviewTarget)!=key||str(reviewTarget->data,"ProtectedRefreshOffer").empty()||jobs!=previousJobs||pendingOffers!=previousOffers||existingOffers!=previousExisting||state!=previousState)throw std::runtime_error("The captured address changed more than its proposal. The original request was preserved.");
   Json accepted={{"created",num(receipt,"created")},{"protocol",protocol},{"status","accepted"},{"id",reviewTarget->id()},{"fingerprint",binding},{"owner","refresh-proposal"},{"choiceBinding",protect(selection)},{"targetBinding",protect(mediaAdmissionDigest(key))},{"proposalBinding",protect(mediaAdmissionDigest(Json(str(reviewTarget->data,"ProtectedRefreshOffer"))))},{"presentation",{{"id",reviewTarget->id()},{"kind","refresh"}}}};
   inheritLegacyRefreshTransport(accepted,receipt);
   Json plan={{"Id",reviewTarget->id()},{"Destination",key.at("Destination")},{"Target",key},{"HadProposal",previousTarget.contains("ProtectedRefreshOffer")},{"PreviousProposal",previousTarget.value("ProtectedRefreshOffer",Json())},{"Proposal",reviewTarget->data.at("ProtectedRefreshOffer")},{"PriorPresentations",Json::object()},{"ReviewStatus",str(previousTarget,"Status")},{"ReviewIndividual",previousTarget.value("IndividualStart",Json())}};
   for(auto it=previousState.at("BrowserCaptures").begin();it!=previousState.at("BrowserCaptures").end();++it)if(it.key()!=token&&str(it.value(),"status")=="accepted"&&str(it.value().value("presentation",Json::object()),"id")==reviewTarget->id()&&str(it.value().value("presentation",Json::object()),"kind")=="refresh")plan["PriorPresentations"][it.key()]=it.value();
   reservation=std::make_shared<const CatalogAdmissionReservation>(token,std::move(plan),std::move(accepted),Json::object(),receipt,CatalogAdmissionDisposition::ReviewRefresh);admission.prepare(reservation);
   reviewTarget->data.swap(previousTarget);targetRestored=true;restoreRouting();state["BrowserCaptures"][token]=reservation->stagedPreparation();catalogTransaction=false;
  }catch(...){catalogTransaction=false;state.swap(previousState);jobs.swap(previousJobs);pendingOffers.swap(previousOffers);existingOffers.swap(previousExisting);if(!targetRestored)reviewTarget->data.swap(previousTarget);restoreRouting();throw;}
  const auto checkpoint=catalogCheckpoint;lock.unlock();std::exception_ptr failure;
  try{if(checkpoint)checkpoint("review-refresh-detached");saveCatalog(false,&checkpoint);}catch(...){failure=std::current_exception();}
  const bool saved=admission.resolve();lock.lock();
  if(!saved){auto& rows=state.at("BrowserCaptures");const auto found=rows.find(token);if(found!=rows.end()&&*found==reservation->stagedPreparation())*found=receipt;if(failure)std::rethrow_exception(failure);throw std::runtime_error("The replacement has not been saved. Review the retained capture before trying again.");}
  auto rows=captureStore(*this);const auto found=std::find_if(jobs.begin(),jobs.end(),[&](const JobPtr& job){return job->id()==reviewTarget->id();});auto record=found==jobs.end()?Json():(*found)->snapshot();const bool apply=reservation->mergeRefreshProposal(rows,found==jobs.end()?nullptr:&record);Json next;if(apply){next=(*found)->data;next["ProtectedRefreshOffer"]=record.at("ProtectedRefreshOffer");}
  state.at("BrowserCaptures").swap(rows);if(apply)(*found)->data.swap(next);admission.installed();return {{"ok",true},{"status",str(state.at("BrowserCaptures").at(token),"status")},{"id",reviewTarget->id()}};
 }
 if(num(receipt,"protocol")==3){
  const auto previousState=state;const auto previousJobs=jobs,previousOffers=pendingOffers;const auto previousExisting=existingOffers;const auto oldRefresh=refreshId,oldMarker=streamRefreshToken;const auto oldUntil=refreshUntil;JobPtr target;for(auto candidate:jobs)if(candidate->id()==str(latest,"originalId"))target=candidate;const auto previousTarget=target?target->data:Json();JobPtr admitted;
  catalogTransaction=true;
  try{
   refreshId=choice=="refresh"?target->id():"";refreshUntil=refreshId.empty()?0:epoch()+60000;if(choice=="new"){streamRefreshToken.clear();request.erase("streamRefreshToken");}
   admitted=receive(request);
   if(choice=="refresh"&&(admitted!=target||str(admitted->data,"ProtectedRefreshOffer").empty()))throw std::runtime_error("The captured session no longer matches the original quality. Capture that selection again.");
   if(choice=="new"){if(std::find(previousJobs.begin(),previousJobs.end(),admitted)!=previousJobs.end())throw std::runtime_error("That video selection already has a download. Review its history before creating another copy.");admitted->data["Status"]="Awaiting confirmation";admitted->data["QueueMember"]=false;}
   Json accepted={{"created",num(receipt,"created")},{"protocol",3},{"status","accepted"},{"id",admitted->id()},{"fingerprint",receipt.at("fingerprint")},{"presentation",{{"id",admitted->id()},{"kind",choice=="new"?"download":"refresh"}}}};
   if(choice=="refresh"){accepted["owner"]="refresh-proposal";accepted["targetBinding"]=protect(mediaAdmissionDigest(existingCaptureTarget(*admitted)));accepted["proposalBinding"]=protect(mediaAdmissionDigest(Json(str(admitted->data,"ProtectedRefreshOffer"))));}
   if(choice=="refresh"){
    const auto prior=previousState.value("BrowserCaptures",Json::object());auto& current=captureStoreView(*this);
    for(auto it=prior.begin();it!=prior.end();++it)if(it.key()!=token&&str(it.value(),"status")=="accepted"&&str(it.value().value("presentation",Json::object()),"id")==admitted->id()&&str(it.value().value("presentation",Json::object()),"kind")=="refresh"){const auto found=current.find(it.key());if(found!=current.end()&&*found==it.value())state["BrowserCaptures"][it.key()].erase("presentation");}
   }
   state["BrowserCaptures"][token]=std::move(accepted);refreshId=oldRefresh;refreshUntil=oldUntil;streamRefreshToken=oldMarker;catalogTransaction=false;saveBrowserReviewCatalog(*this,admitted,previousTarget,choice=="new",previousState);
  }catch(...){catalogTransaction=false;state=previousState;jobs=previousJobs;pendingOffers=previousOffers;existingOffers=previousExisting;refreshId=oldRefresh;refreshUntil=oldUntil;streamRefreshToken=oldMarker;if(target)target->data=previousTarget;throw;}
  return {{"ok",true},{"status","accepted"},{"id",admitted->id()}};
 }
 auto headers=udm::browserHeaders(request);auto address=str(request,"url");auto post=validatePostRequest(request.value("request",Json::object()),address);
 auto proxy=validateBrowserProxy(request.value("browserProxy",Json::object()),address);auto session=browserDownloadSession(request.value("browserSession",Json::object()),address,headers);
 const auto previousState=state;const auto previousJobs=jobs;JobPtr target;Json previousTarget;
 for(auto job:jobs)if(job->id()==str(latest,"originalId"))target=job;
 if(target)previousTarget=target->data;
 catalogTransaction=true;JobPtr admitted;
 try{
  if(choice=="new"){
   // Explicitly requesting a new file never reuses an existing/active duplicate
   // and never inherits Skip File Info or automatic queue-start preferences.
   admitted=add(address,"",str(request,"filename"),"Main queue",true,headers,"",post,proxy,session);
   admitted->data["Status"]="Awaiting confirmation";admitted->data["QueueMember"]=false;
   const auto sourcePage=browserDownloadPage(request);
   if(!sourcePage.empty()){Url page(sourcePage);if(page.scheme=="http"||page.scheme=="https")admitted->data["DownloadPage"]=page.full;}
  }else{
   admitted=target;
   Json offer={{"url",address},{"headers",Json(headers)},{"page",browserDownloadPage(request)},{"received",epoch()},{"browserSession",session}};
   if(request.contains("browserProxy"))offer["browserProxy"]=proxy;
   admitted->data["ProtectedRefreshOffer"]=protect(offer.dump());
  }
  state["BrowserCaptures"][token]={{"created",num(receipt,"created")},{"protocol",2},{"status","accepted"},{"id",admitted->id()},
   {"presentation",{{"id",admitted->id()},{"kind",choice=="new"?"download":"refresh"}}}};inheritLegacyRefreshTransport(state["BrowserCaptures"][token],receipt);
  catalogTransaction=false;saveBrowserReviewCatalog(*this,admitted,previousTarget,choice=="new",previousState);
 }catch(...){catalogTransaction=false;state=previousState;jobs=previousJobs;if(target)target->data=previousTarget;throw;}
 return {{"ok",true},{"status","accepted"},{"id",admitted->id()}};
}
OriginalResponseReservation Manager::reserveOriginalResponse(const Json& capture,const Json& offer,const std::function<void(const char*)>& checkpoint){
 Lock lock(mutex);
 if(catalogTransaction)throw std::runtime_error("Another catalog operation is in progress.");
 auto session=str(capture,"Session");
 if(!std::regex_match(session,std::regex("[a-fA-F0-9]{32}"))||!capture.contains("Generation")||!capture["Generation"].is_number_unsigned()||!capture["Generation"].get<uint64_t>()||!offer.contains("Id")||!offer["Id"].is_number_unsigned()||!offer["Id"].get<uint64_t>())throw std::runtime_error("Invalid original response identity.");
 if(!yes(capture,"ResponseAdmissionEnabled")||!capture.contains("PendingResponses")||!capture["PendingResponses"].is_array()||std::find(capture["PendingResponses"].begin(),capture["PendingResponses"].end(),offer)==capture["PendingResponses"].end())throw std::runtime_error("The response is not a pending browser offer.");
 if(!yes(offer,"WasInterceptable")||str(offer,"Method")!="GET"||num(offer,"Status")!=200||yes(offer,"RequestBodyFramed")||!str(offer,"Range").empty())throw std::runtime_error("This response cannot be adopted as a complete file.");
 auto host=str(offer,"Host"),target=str(offer,"Target");
 if(host.empty()||host.find_first_of("/\\?#@ \r\n\t")!=std::string::npos||target.empty()||target[0]!='/')throw std::runtime_error("Invalid original HTTP response address.");
 auto address="http://"+host+target;Url parsed(address);
 if(parsed.scheme!="http")throw std::runtime_error("Original response capture requires HTTP.");
 i64 length=-1;if(offer.contains("Length")&&!offer["Length"].is_null()){if(!offer["Length"].is_number_unsigned()||offer["Length"].get<uint64_t>()>static_cast<uint64_t>(INT64_MAX))throw std::runtime_error("Invalid original response length.");length=offer["Length"].get<i64>();}
 for(auto job:jobs)if(job->data.contains("OriginalResponse")){const auto& previous=job->data["OriginalResponse"];if(str(previous,"Session")==session&&previous.value("Generation",Json())==capture["Generation"]&&previous.value("OfferId",Json())==offer["Id"])throw std::runtime_error("This response already has a saved job. Recover its receipt instead of creating another download.");}
 // Keep the original representation identity before admitting its body. A weak
 // tag cannot authorize byte-range continuation; invalid fields cannot become
 // headers on a later request.
 auto tag=str(offer,"ETag"),modified=str(offer,"LastModified");
 for(const auto& value:{tag,modified}){if(value.size()>8192||std::any_of(value.begin(),value.end(),[](unsigned char c){return c<32||c==127;}))throw std::runtime_error("Invalid original response validator.");}
 bool strong=tag.size()>=2&&tag.front()=='"'&&tag.back()=='"'&&tag.substr(1,tag.size()-2).find('"')==std::string::npos;
 SYSTEMTIME modifiedTime{};bool validDate=!modified.empty()&&WinHttpTimeToSystemTime(wide(modified).c_str(),&modifiedTime);
 Headers replayHeaders;
 if(offer.contains("ProtectedRequestHeaders"))try{
  // Allow JSON escaping, DPAPI framing and base64 expansion of the bounded
  // 48 KiB capture metadata; decoded header limits remain enforced below.
  if(!offer["ProtectedRequestHeaders"].is_string()||str(offer,"ProtectedRequestHeaders").empty()||str(offer,"ProtectedRequestHeaders").size()>192*1024)throw std::runtime_error("Invalid envelope");
  auto envelope=Json::parse(reveal(str(offer,"ProtectedRequestHeaders")));
  if(str(envelope,"Host")!=host||str(envelope,"Target")!=target||!envelope.contains("Headers")||!envelope["Headers"].is_object()||envelope["Headers"].size()>7)throw std::runtime_error("Wrong request binding");
  size_t bytes=0;for(auto it=envelope["Headers"].begin();it!=envelope["Headers"].end();++it){if(!it.value().is_string())throw std::runtime_error("Invalid field");auto value=it.value().get<std::string>();bytes+=it.key().size()+value.size();if(bytes>48*1024)throw std::runtime_error("Header limit");replayHeaders.emplace(it.key(),std::move(value));}
  validateHeaders(replayHeaders);
 }catch(...){throw std::runtime_error("Invalid protected request headers for this captured response.");}
 auto oldState=state;auto oldJobs=jobs;JobPtr job;Handle body,receipt;fs::path folder;bool created=false;
 catalogCheckpoint=checkpoint;catalogTransaction=true;
 try{
  job=add(address,"",originalResponseName(offer),"Main queue",false,replayHeaders);job->data["QueueMember"]=false;job->data["Connections"]=1;job->data["Size"]=length;
  job->data["ETag"]=strong?Json(tag):Json();job->data["Modified"]=validDate?Json(modified):Json();
  job->data["OriginalResponse"]={{"Session",session},{"Generation",capture["Generation"]},{"OfferId",offer["Id"]},{"State","Reserved"}};
  folder=root/L"responses"/wide(job->id());fs::create_directories(folder.parent_path());created=fs::create_directory(folder);if(!created)throw std::runtime_error("The response reservation folder already exists.");
  body.h=CreateFileW((folder/L"body").c_str(),GENERIC_READ|GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,CREATE_NEW,0,nullptr);
  receipt.h=CreateFileW((folder/L"receipt").c_str(),GENERIC_READ|GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,CREATE_NEW,0,nullptr);
  if(!body||!receipt)throw std::runtime_error("Cannot reserve original response files.");
  if(checkpoint)checkpoint("before-commit");
  // Both newly created handles deny deletion while this canonical save owns
  // the exact reserved row. A lost reply after publication must retain them.
  const Json identity={{"Id",job->id()}};catalogTransaction=false;
  saveControlCatalog(*this,{{identity,job->data,true}});
 }catch(...){catalogTransaction=false;catalogCheckpoint={};state=oldState;jobs=oldJobs;if(body){CloseHandle(body.h);body.h=INVALID_HANDLE_VALUE;}if(receipt){CloseHandle(receipt.h);receipt.h=INVALID_HANDLE_VALUE;}if(created){std::error_code ec;fs::remove(folder/L"body",ec);fs::remove(folder/L"receipt",ec);fs::remove(folder,ec);}throw;}
 catalogCheckpoint={};if(checkpoint)checkpoint("committed");return {job,std::move(body),std::move(receipt)};
}
void Manager::requestOriginalResponsePause(JobPtr job,bool deferCompletedSave){
 auto before=job->data;
 auto& response=job->data.at("OriginalResponse");
 response["PauseRequested"]=true;
 if(deferCompletedSave)response["DeferCompletedSave"]=true;
 job->data["Status"]="Pausing";
 try{if(catalogTransaction)save();else saveControlCatalog(*this,{{before,job->data,true}});}catch(...){job->data.swap(before);throw;}
}
void Manager::stopOriginalResponses(Monitor& monitor){
 Lock lock(mutex);
 // Cancel owned responses while the redirect path still exists, allowing the
 // relay to close the browser side before removing its network filters.
 Json snapshot=Json::object();
 // Snapshot may reconnect an existing helper, but never starts a new one.
 // If it has exited, recover the receipt after its file handles close.
 try{snapshot=monitor.snapshot();}catch(...){if(monitor.running())throw;}
 auto capture=snapshot.value("Capture",Json::object());
 for(auto job:jobs)if(job->data.contains("OriginalResponse")){
  auto& record=job->data["OriginalResponse"];
  if((str(record,"State")=="Receiving"||str(record,"State")=="Reserved")&&record.value("Session",Json())==capture.value("Session",Json())&&record.value("Generation",Json())==capture.value("Generation",Json())){
   for(const auto& row:capture.value("Responses",Json::array()))if(row.value("Id",Json())==record.at("OfferId")){
    auto seconds=real(row,"TransferSeconds");if(std::isfinite(seconds)&&seconds>0){job->data["TransferSeconds"]=seconds;job->data["ElapsedSeconds"]=seconds;}
    if(row.contains("Received")&&row["Received"].is_number_unsigned()&&row["Received"].get<uint64_t>()<=static_cast<uint64_t>(INT64_MAX))job->data["TransferredBytes"]=row["Received"];
   }
   requestOriginalResponsePause(job,false);monitor.cancelResponse(capture,record.at("OfferId").get<uint64_t>());
  }
 }
 auto deadline=GetTickCount64()+3000;
 for(;;){recoverOriginalResponses();bool receiving=false;for(auto job:jobs)receiving|=job->data.contains("OriginalResponse")&&(str(job->data["OriginalResponse"],"State")=="Receiving"||str(job->data["OriginalResponse"],"State")=="Reserved");
  if(!receiving||GetTickCount64()>=deadline)break;Sleep(10);
 }
 monitor.watch({});
 recoverOriginalResponses();
 for(auto job:jobs)if(job->data.contains("OriginalResponse"))job->speed=0;
 save();
}
Json Manager::processOriginalResponses(Monitor& monitor,const Json& capture){
 Lock lock(mutex);
 return processOriginalResponsesImpl(monitor,capture,[&](const Json& offer){auto browser=originalResponseProcess(offer);return originalResponseBrowser(browser)&&originalResponseAllowed(state["Settings"],browser,offer);},true);
}
Json Manager::processOriginalResponses(Monitor& monitor,const Json& capture,const std::string& browser){
 Lock lock(mutex);
 return processOriginalResponses(monitor,capture,[&](const Json& offer){return originalResponseAllowed(state["Settings"],browser,offer);});
}
Json Manager::processOriginalResponses(Monitor& monitor,const Json& capture,const std::function<bool(const Json&)>& policy){
 return processOriginalResponsesImpl(monitor,capture,policy,false);
}
Json Manager::processOriginalResponsesImpl(Monitor& monitor,const Json& capture,const std::function<bool(const Json&)>& policy,bool background){
 Lock lock(mutex);Json result={{"Accepted",0},{"Rejected",0},{"Published",0},{"Errors",Json::array()}};
 if(!policy||!capture.is_object()||!capture.contains("PendingResponses")||!capture["PendingResponses"].is_array()||capture["PendingResponses"].size()>16)throw std::runtime_error("Invalid original-response controller input.");
 for(const auto& offer:capture["PendingResponses"]){JobPtr job;
  try{
   if(!offer.contains("Id")||!offer["Id"].is_number_unsigned())throw std::runtime_error("Invalid pending response identifier.");
   auto id=offer["Id"].get<uint64_t>();bool known=false;
   for(const auto& saved:jobs)if(saved->data.contains("OriginalResponse")){const auto& record=saved->data["OriginalResponse"];if(record.value("Session",Json())==capture.value("Session",Json())&&record.value("Generation",Json())==capture.value("Generation",Json())&&record.value("OfferId",Json())==offer["Id"]){known=true;break;}}
   if(known)continue;
   if(stopping||!policy(offer)){monitor.rejectResponse(capture,id);result["Rejected"]=result["Rejected"].get<unsigned>()+1;continue;}
   const bool controlled=num(state["Settings"],"QuotaMb")>0||num(state["Settings"],"LimitKbps")>0;
   if(controlled&&!yes(capture,"ResponseCreditsSupported")){monitor.rejectResponse(capture,id);throw std::runtime_error("Update the network helper before capturing downloads with a quota or speed limit.");}
   auto reservation=reserveOriginalResponse(capture,offer);job=reservation.job;
   if(controlled){job->data["OriginalResponse"]["FlowControlled"]=true;job->data["OriginalResponse"]["GrantedBytes"]=0;save();}
   const bool accepted=monitor.admitResponse(capture,id,reservation.body.h,reservation.receipt.h,controlled);
   job->data["OriginalResponse"]["State"]=accepted?"Receiving":"Unaccepted";
   job->data["Status"]=accepted?"Downloading":"Paused";job->speedMeter.reset(0);
   job->data["Error"]=accepted?"Receiving the original browser response.":"The response offer expired; the browser retained ownership.";save();
   const char* count=accepted?"Accepted":"Rejected";result[count]=result[count].get<unsigned>()+1;
   if(accepted&&event)event(job,false);
  }catch(const std::exception& e){result["Errors"].push_back({{"Id",job?job->id():""},{"Message",e.what()}});}
 }
 // Progress is accepted only for the exact persisted session, generation and offer.
 // A pause intent is durable before the irreversible broker cancellation.
 for(auto job:jobs){
  if(!job->data.contains("OriginalResponse"))continue;
  auto& record=job->data["OriginalResponse"];
  if((str(record,"State")!="Receiving"&&str(record,"State")!="Reserved")||record.value("Session",Json())!=capture.value("Session",Json())||record.value("Generation",Json())!=capture.value("Generation",Json()))continue;
  try{
   // A lost admission reply leaves the durable reservation intact. A fresh,
   // authenticated progress row can prove that the same helper accepted it.
   if(str(record,"State")=="Reserved"){
    const auto rows=capture.value("Responses",Json::array());if(!rows.is_array()||rows.size()>64)throw std::runtime_error("Invalid response progress snapshot.");
    const Json* owned=nullptr;for(const auto& row:rows)if(row.value("Id",Json())==record.at("OfferId")){if(owned)throw std::runtime_error("Ambiguous response ownership snapshot.");owned=&row;}
    if(!owned)continue;const auto phase=str(*owned,"State");if(phase!="Receiving"&&phase!="Finalizing"&&phase!="Complete")continue;
    if(!owned->contains("Received")||!(*owned)["Received"].is_number_unsigned()||(*owned)["Received"].get<uint64_t>()>static_cast<uint64_t>(INT64_MAX))throw std::runtime_error("Invalid response byte count.");
    const auto received=(*owned)["Received"].get<i64>();if(received<num(job->data,"Received")||(num(job->data,"Size",-1)>=0&&received>num(job->data,"Size")))throw std::runtime_error("Inconsistent response byte count.");
    if(!owned->contains("FlowControlled")||!(*owned)["FlowControlled"].is_boolean()||yes(*owned,"FlowControlled")!=yes(record,"FlowControlled"))throw std::runtime_error("Response ownership credit mode changed.");
    auto before=job->data;record["State"]="Receiving";job->data["Status"]=yes(record,"PauseRequested")?"Paused":"Downloading";job->data["Error"]="Receiving the original browser response.";job->speedMeter.reset(0);
    try{save();}catch(...){job->data=before;throw;}result["Accepted"]=result["Accepted"].get<unsigned>()+1;if(event)event(job,false);
   }
   if(yes(record,"PauseRequested"))monitor.cancelResponse(capture,record.at("OfferId").get<uint64_t>());
   auto rows=capture.value("Responses",Json::array());
   if(!rows.is_array()||rows.size()>64)throw std::runtime_error("Invalid response progress snapshot.");
   for(const auto& row:rows)if(row.value("Id",Json())==record.at("OfferId")){
    if(!row.contains("Received")||!row["Received"].is_number_unsigned()||row["Received"].get<uint64_t>()>static_cast<uint64_t>(INT64_MAX))throw std::runtime_error("Invalid response byte count.");
    auto received=row["Received"].get<i64>();
    if(received<num(job->data,"Received")||(num(job->data,"Size",-1)>=0&&received>num(job->data,"Size")))throw std::runtime_error("Inconsistent response byte count.");
    accountOriginalResponseBytes(job,received);job->data["Received"]=received;job->data["TransferredBytes"]=received;
    auto seconds=real(row,"TransferSeconds");if(std::isfinite(seconds)&&seconds>=0){job->data["TransferSeconds"]=seconds;job->data["ElapsedSeconds"]=seconds;}
    if(str(row,"State")=="Receiving"&&!yes(record,"PauseRequested")){
     if(yes(record,"FlowControlled")){auto total=scheduledOriginalResponseCredits(job,64*1024*1024);monitor.grantResponse(capture,record.at("OfferId").get<uint64_t>(),total);}
     else if(num(state["Settings"],"QuotaMb")>0||num(state["Settings"],"LimitKbps")>0||job->sessionLimit.value_or(num(job->data,"LimitKbps"))>0){pause(job);monitor.cancelResponse(capture,record.at("OfferId").get<uint64_t>());}
    }
   }
  }catch(const std::exception& e){result["Errors"].push_back({{"Id",job->id()},{"Message",e.what()}});}
 }
 // Handles above have closed. Recovery ignores a still-active broker writer.
 recoverOriginalResponses(background);
 for(auto job:jobs)if(!active.count(job->id())&&job->data.contains("OriginalResponse")&&
     str(job->data["OriginalResponse"],"State")=="Ready"&&!yes(job->data,"ResponseSaveDeferred")){
  try{
   // A short response can finish between the caller's snapshot and receipt recovery.
   // Fetch terminal timing before the completion event opens the average-rate dialog.
   auto terminal=monitor.snapshot().value("Capture",Json::object());const auto& ownership=job->data["OriginalResponse"];
   if(terminal.value("Session",Json())==ownership.value("Session",Json())&&terminal.value("Generation",Json())==ownership.value("Generation",Json()))
    for(const auto& row:terminal.value("Responses",Json::array()))if(row.value("Id",Json())==ownership.value("OfferId",Json())&&str(row,"State")=="Complete"){
     auto seconds=real(row,"TransferSeconds");if(std::isfinite(seconds)&&seconds>0){job->data["TransferSeconds"]=seconds;job->data["ElapsedSeconds"]=seconds;job->data["TransferredBytes"]=num(job->data,"Received");}
    }
   if(background)startOriginalResponseSave(job);
   else{publishOriginalResponse(job);result["Published"]=result["Published"].get<unsigned>()+1;}}
  catch(const std::exception& e){result["Errors"].push_back({{"Id",job->id()},{"Message",e.what()}});}
 }
 return result;
}
void Manager::publishOriginalResponse(JobPtr job,const std::function<void(const char*)>& checkpoint){
 publishOriginalResponseImpl(job,checkpoint,nullptr);
}
void Manager::publishOriginalResponseImpl(JobPtr job,const std::function<void(const char*)>& checkpoint,const Cancel* cancel){
 std::unique_lock lock(mutex);
 if(!job||std::find(jobs.begin(),jobs.end(),job)==jobs.end()||!job->data.contains("OriginalResponse"))throw std::runtime_error("Select a received original response.");
 // Reserved ownership may have finished before its acknowledgement arrived.
 // File locks and the complete durable receipt below must still prove publication.
 const auto owner=active.find(job->id());
 if((owner==active.end()?cancel!=nullptr:owner->second.get()!=cancel)||
    str(job->data["OriginalResponse"],"State")=="Receiving")throw std::runtime_error("Select a received original response.");
 auto initialOwnership=job->data["OriginalResponse"];if(str(initialOwnership,"State")=="Published")return;
 const bool recovering=str(initialOwnership,"State")=="Publishing";
 auto folder=root/L"responses"/wide(job->id());auto target=job->target();auto staging=target.parent_path()/(L".udm-response-"+wide(job->id())+L".part");
 const auto savedStage=fs::path(wide(str(initialOwnership,"StagePath")));
 if(!savedStage.empty()&&(!savedStage.is_absolute()||
    !std::regex_match(savedStage.filename().wstring(),std::wregex(L"\\.udm-response-"+wide(job->id())+L"-[0-9a-f]{32}\\.part"))||
    (recovering&&savedStage.parent_path()!=target.parent_path())))
  throw std::runtime_error("The saved response staging path is invalid.");
 if(!savedStage.empty())staging=savedStage;
 const auto expected=lower(str(job->data,"ExpectedSha256"));
 if(cancel)lock.unlock();
 if(!recovering&&fs::exists(target))throw std::runtime_error("The destination already exists. Choose another location in File Properties, then resume the saved response.");
 Handle body(CreateFileW((folder/L"body").c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr));
 Handle receipt(CreateFileW((folder/L"receipt").c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr));
 if(!body||!receipt)throw std::runtime_error("The original response is unavailable or still being written.");
 auto recovered=udmnet::DurableResponseSink::recover(body.h,receipt.h);if(!recovered.complete)throw std::runtime_error("The original response is incomplete.");
 auto checkCancel=[&]{if(cancel)cancel->check();};
 const auto total=static_cast<i64>(recovered.received);
 auto reportSave=[&](ResponseSaveProgress::Phase phase,i64 copied=0){
  if(cancel){Lock progressLock(mutex);job->responseSaveProgress=ResponseSaveProgress{phase,copied,total};}
 };
 reportSave(ResponseSaveProgress::Phase::VerifyingResponse);
 auto hash=fileHash(body.h,checkCancel);if(!expected.empty()&&expected!=hash)throw std::runtime_error("SHA-256 mismatch. Original response was not published.");
 auto verify=[&](const fs::path& path){
  Handle file(CreateFileW(path.c_str(),GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_DELETE,nullptr,
                          OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT|FILE_FLAG_SEQUENTIAL_SCAN,nullptr));
  BY_HANDLE_FILE_INFORMATION info{};
  if(!file||!GetFileInformationByHandle(file.h,&info)||(info.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))||
     fileHash(file.h,checkCancel)!=hash)throw std::runtime_error("Original response publication file is missing or changed.");
  return file;
 };
 auto stagingIdentity=[](HANDLE file){
  auto identity=stableFileIdentity(file);
  if(identity.is_object()){identity.erase("Size");identity.erase("Written");}
  return identity;
 };
 auto openVerifiedStaging=[&](const Handle& verified,DWORD access){
  Handle current(CreateFileW(staging.c_str(),access,FILE_SHARE_READ|FILE_SHARE_DELETE,nullptr,
                             OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr));
  BY_HANDLE_FILE_INFORMATION before{},now{};
  if(!current||!GetFileInformationByHandle(verified.h,&before)||!GetFileInformationByHandle(current.h,&now)||
     before.dwVolumeSerialNumber!=now.dwVolumeSerialNumber||before.nFileIndexHigh!=now.nFileIndexHigh||
     before.nFileIndexLow!=now.nFileIndexLow)return Handle{};
  return current;
 };
 auto releaseConflictingDestination=[&](const Handle& verified){
  // The verified staging file is still present, so this intent has not
  // consumed it. Keep the private response body as the source for Resume.
  if(!openVerifiedStaging(verified,FILE_READ_ATTRIBUTES))throw std::runtime_error("The saved response needs publication recovery before changing its destination.");
  const char* message="The destination is occupied. Choose another location in File Properties, then resume the saved response.";
  auto before=job->data;
  auto& ownership=job->data["OriginalResponse"];
  ownership["State"]="Ready";ownership.erase("Hash");ownership.erase("Target");
  ownership.erase("StagePath");ownership.erase("StageFile");
  job->data["ResponseSaveDeferred"]=true;job->data["Status"]="Failed";job->data["Error"]=message;
  try{save();}catch(...){job->data.swap(before);throw;}
  auto cleanup=openVerifiedStaging(verified,FILE_READ_ATTRIBUTES|DELETE);
  if(cleanup){FILE_DISPOSITION_INFO disposition{TRUE};SetFileInformationByHandle(cleanup.h,FileDispositionInfo,&disposition,sizeof(disposition));}
  throw std::runtime_error(message);
 };
 auto publishStaging=[&](const Handle& verified){
  if(!openVerifiedStaging(verified,FILE_READ_ATTRIBUTES))throw std::runtime_error("The staged response changed before the final save.");
  if(MoveFileExW(staging.c_str(),target.c_str(),MOVEFILE_WRITE_THROUGH))return;
  std::error_code error;
  if(fs::exists(target,error))releaseConflictingDestination(verified);
  throw std::runtime_error("Cannot publish original response; no destination was overwritten.");
 };
 if(!recovering){
  fs::create_directories(target.parent_path());
  bool created=false;
  bool reserved=false;
  std::optional<Handle> verified;
  try{
   checkCancel();
   {
    Handle staged;
    const auto savedIdentity=initialOwnership.value("StageFile",Json());
    if(!savedStage.empty()&&savedStage.parent_path()==target.parent_path()&&savedIdentity.is_object()){
     staged.h=CreateFileW(savedStage.c_str(),GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_EXISTING,
                          FILE_FLAG_OPEN_REPARSE_POINT|FILE_FLAG_SEQUENTIAL_SCAN,nullptr);
     if(staged&&stagingIdentity(staged.h)!=savedIdentity){CloseHandle(staged.h);staged.h=INVALID_HANDLE_VALUE;}
     reserved=bool(staged);
    }
    if(!staged){
     staging=target.parent_path()/(L".udm-response-"+wide(job->id())+L"-"+wide(guid())+L".part");
     staged.h=CreateFileW(staging.c_str(),GENERIC_READ|GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_FLAG_SEQUENTIAL_SCAN,nullptr);
     if(!staged)throw std::runtime_error("Cannot stage the received original response.");
     created=true;
     const auto identity=stagingIdentity(staged.h);
     if(identity.is_object()){
      if(cancel)lock.lock();
      checkCancel();
      if(job->target()!=target||job->data.at("OriginalResponse")!=initialOwnership)throw std::runtime_error("Original response publication changed before saving.");
      auto before=job->data;
      auto& ownership=job->data["OriginalResponse"];
      ownership["StagePath"]=utf8(staging.wstring());ownership["StageFile"]=identity;
      try{save();}catch(...){job->data.swap(before);throw;}
      reserved=true;
      initialOwnership=ownership;
      if(cancel)lock.unlock();
      if(!savedStage.empty()&&savedStage!=staging&&savedIdentity.is_object()){
       Handle oldStage(CreateFileW(savedStage.c_str(),FILE_READ_ATTRIBUTES|DELETE,FILE_SHARE_READ|FILE_SHARE_DELETE,
                                   nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr));
       if(oldStage&&stagingIdentity(oldStage.h)==savedIdentity){
        FILE_DISPOSITION_INFO disposition{TRUE};
        SetFileInformationByHandle(oldStage.h,FileDispositionInfo,&disposition,sizeof(disposition));
       }
      }
     }
    }
    LARGE_INTEGER start{};
    if(!SetFilePointerEx(body.h,start,nullptr,FILE_BEGIN)||!SetFilePointerEx(staged.h,start,nullptr,FILE_BEGIN)||!SetEndOfFile(staged.h))
     throw std::runtime_error("Cannot reset the original response staging file.");
    reportSave(ResponseSaveProgress::Phase::Copying);
    auto lastUpdate=GetTickCount64();
    i64 copied=0;
    std::vector<BYTE> buffer(1024*1024);
    for(;;){
     checkCancel();
     DWORD count=0,written=0;
     if(!ReadFile(body.h,buffer.data(),static_cast<DWORD>(buffer.size()),&count,nullptr))throw std::runtime_error("Cannot read the received original response.");
     if(!count)break;
     if(!WriteFile(staged.h,buffer.data(),count,&written,nullptr)||written!=count)throw std::runtime_error("Cannot write the staged response.");
     copied+=written;
     const auto now=GetTickCount64();
     if(now-lastUpdate>=100){reportSave(ResponseSaveProgress::Phase::Copying,copied);lastUpdate=now;}
    }
    reportSave(ResponseSaveProgress::Phase::Copying,copied);
    if(!FlushFileBuffers(staged.h))throw std::runtime_error("Cannot flush the staged response.");
   }
   reportSave(ResponseSaveProgress::Phase::VerifyingCopy);
   verified.emplace(verify(staging));
   if(cancel)lock.lock();
   checkCancel();
   if(job->target()!=target||job->data.at("OriginalResponse")!=initialOwnership)throw std::runtime_error("Original response publication changed before saving.");
   auto before=job->data;
   auto& ownership=job->data["OriginalResponse"];ownership["State"]="Publishing";ownership["Hash"]=hash;ownership["Target"]=utf8(target.wstring());
   ownership["StagePath"]=utf8(staging.wstring());
   if(!reserved)ownership.erase("StageFile");
   try{save();}catch(...){job->data=before;throw;}
  }catch(...){verified.reset();if(created&&!reserved){std::error_code ec;fs::remove(staging,ec);}throw;}
  if(checkpoint)checkpoint("publication-prepared");
  reportSave(ResponseSaveProgress::Phase::Publishing);
  publishStaging(*verified);
 }else{
  if(str(initialOwnership,"Hash")!=hash||str(initialOwnership,"Target")!=utf8(target.wstring()))throw std::runtime_error("Original response publication identity changed; recovery files were preserved.");
  const bool published=fs::exists(target);
  const bool staged=fs::exists(staging);
  reportSave(ResponseSaveProgress::Phase::VerifyingCopy);
  auto verified=verify(staged?staging:target);
  if(cancel)lock.lock();
  checkCancel();
  if(job->target()!=target||job->data.at("OriginalResponse")!=initialOwnership)throw std::runtime_error("Original response publication changed before recovery.");
  if(checkpoint)checkpoint("publication-prepared");
  reportSave(ResponseSaveProgress::Phase::Publishing);
  if(staged&&published)releaseConflictingDestination(verified);
  if(staged)publishStaging(verified);
 }
 if(checkpoint)checkpoint("file-published");markZone(target);
 auto before=job->data;auto& ownership=job->data["OriginalResponse"];ownership["State"]="Published";ownership.erase("StagePath");ownership.erase("StageFile");job->data.erase("ResponseSaveDeferred");job->data["Sha256"]=hash;job->data["Size"]=recovered.received;job->data["Received"]=recovered.received;job->data["Status"]="Complete";job->data["Finished"]=date();job->data["Error"]="";job->data["QueueMember"]=false;
 prepareCompletionScan(job->data,state["Settings"]);
 if(recovering)job->data["CompletionActionArmed"]=false;
 try{save();}catch(...){job->data=before;throw;}
 job->speed=0;
 // Completion is durable and the destination has been verified. Release only
 // this job's duplicate body; retain the receipt and all failed/partial bodies.
 // A sharing/permission failure is harmless and must not fail the download.
 CloseHandle(body.h);body.h=INVALID_HANDLE_VALUE;
 DeleteFileW((folder/L"body").c_str());
 if(recovering||cancel)return;
 if(job->data.contains("ScanResult")){
  try{launchCompletedScan(job,ScanLaunch::CapturedDownload);}
  catch(const std::system_error&){/* The saved pending check can run on a later tick. */}
 }
 else if(event)event(job,true);
}
// Prepare a verified range seed while the manager lock protects the record.
void Manager::stageOriginalResponseResume(const JobPtr& job,Json& next){
 if(std::find(jobs.begin(),jobs.end(),job)==jobs.end()||isActive(job))throw std::runtime_error("Wait for the captured response to stop before resuming.");
 originalResponseResume::stage(root,job->id(),next);
}
void Manager::startOriginalResponseSave(JobPtr job,bool startupRecovery,bool persistStart){
 const auto id=job->id();
 if(stopping||active.count(id)){
  if(persistStart)throw std::runtime_error("Wait until this download can start, then retry.");
  return;
 }
 const bool recovering=startupRecovery||str(job->data.at("OriginalResponse"),"State")=="Publishing";
 const bool deferred=yes(job->data,"ResponseSaveDeferred");
 auto cancel=std::make_shared<Cancel>();
 auto before=job->data;
 std::promise<bool> admission;
 auto admitted=admission.get_future();
 bool launched=false;
 active.emplace(id,cancel);
 try{
  if(deferred){
   job->data.erase("ResponseSaveDeferred");
   job->data["OriginalResponse"].erase("DeferCompletedSave");
  }
  job->data["Status"]="Verifying";job->data["Error"]="";
  if(recovering)job->data["CompletionActionArmed"]=false;
  threads.emplace_back([this,job,cancel,recovering,admitted=std::move(admitted)]() mutable{
   // Wait outside the manager lock so a rejected start can join this worker.
   if(!admitted.get())return;
   bool published=false;
   try{
    publishOriginalResponseImpl(job,{},cancel.get());
    published=true;
    if(!recovering)scanCompleted(job,*cancel);
   }catch(const std::exception& error){
    Lock lock(mutex);
    if(!published){
     if(!cancel->cancelled())job->data["ResponseSaveDeferred"]=true;
     job->data["Status"]=cancel->cancelled()?"Paused":"Failed";
     job->data["Error"]=cancel->cancelled()?"":error.what();
    }else{
     job->data["ScanResult"]={{"Status","Failed"},{"Message",error.what()}};
     job->data["CompletionActionArmed"]=false;
    }
   }
   std::function<void(JobPtr,bool)> notify;
   {Lock lock(mutex);active.erase(job->id());schedulePaused.erase(job->id());job->speed=0;job->responseSaveProgress.reset();
    if(published&&!recovering&&!stopping)notify=event;
    try{save();}catch(...) {}
   }
   if(notify)notify(job,true);
  });
  launched=true;
  if(deferred||persistStart)save();
 }catch(...){
  active.erase(id);job->data.swap(before);
  if(launched){
   admission.set_value(false);
   threads.back().join();
   threads.pop_back();
  }
  throw;
 }
 admission.set_value(true);
}
void Manager::recoverDesktopOriginalResponses(){
 if(!startupResponseRecoveryPending||catalogTransaction)return;
 recoverOriginalResponses(true);
 for(const auto& job:jobs){
  const auto response=job->data.find("OriginalResponse");
  if(response==job->data.end()||yes(job->data,"ResponseSaveDeferred")||active.count(job->id()))continue;
  const auto phase=str(*response,"State");
  if(phase=="Ready"||phase=="Publishing")startOriginalResponseSave(job,true);
 }
 startupResponseRecoveryPending=false;
}
void Manager::recoverOriginalResponses(bool background){
 Lock lock(mutex);bool changed=false;
 for(auto job:jobs){if(active.count(job->id())||!job->data.contains("OriginalResponse")||
     str(job->data["OriginalResponse"],"State")=="Published"||yes(job->data,"ResponseSaveDeferred"))continue;
  if(str(job->data["OriginalResponse"],"State")=="Publishing"){
   try{if(background)startOriginalResponseSave(job);else publishOriginalResponse(job);}catch(const std::exception& e){job->speed=0;job->data["Status"]="Paused";job->data["QueueMember"]=false;job->data["Error"]=e.what();changed=true;}continue;
  }
  auto folder=root/L"responses"/wide(job->id());
  auto before=job->data;
  Handle body(CreateFileW((folder/L"body").c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr));auto bodyError=GetLastError();
  Handle receipt(CreateFileW((folder/L"receipt").c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr));
  // An active writer owns these files. Do not read or reposition its handles.
  auto receiptError=GetLastError();
  if(!body||!receipt){
   if((!body&&bodyError==ERROR_SHARING_VIOLATION)||(!receipt&&receiptError==ERROR_SHARING_VIOLATION))continue;
   LARGE_INTEGER received{};if(body&&GetFileSizeEx(body.h,&received))job->data["Received"]=received.QuadPart;
   job->data["OriginalResponse"]["State"]="Recovery required";job->data["Error"]="Original response body or receipt is unavailable; saved history was preserved.";
   job->speed=0;job->data["Status"]="Paused";job->data["QueueMember"]=false;changed|=before!=job->data;continue;
  }
  try{LARGE_INTEGER received{};if(!GetFileSizeEx(body.h,&received))throw std::runtime_error("Cannot inspect the received body.");job->data["Received"]=received.QuadPart;LARGE_INTEGER size{};if(!GetFileSizeEx(receipt.h,&size))throw std::runtime_error("Cannot inspect the response receipt.");
   if(size.QuadPart==0){if(received.QuadPart)throw std::runtime_error("Received bytes have no ownership receipt; files were preserved.");job->data["OriginalResponse"]["State"]="Unaccepted";job->data["Received"]=0;job->data["Error"]="The browser response was not accepted; its reserved files were preserved.";}
   else{
    auto recovered=udmnet::DurableResponseSink::recover(body.h,receipt.h);
    job->data["Received"]=recovered.received;job->data["OriginalResponse"]["State"]=recovered.complete?"Ready":"Interrupted";
    const bool deferred=recovered.complete&&yes(job->data["OriginalResponse"],"DeferCompletedSave");
    if(deferred)job->data["ResponseSaveDeferred"]=true;
    job->data["Error"]=deferred?"Save paused. Resume to save the received response.":
                       recovered.complete?"Original response received and ready for publication.":"Original response interrupted; received bytes were preserved.";
    accountOriginalResponseBytes(job,static_cast<i64>(recovered.received));
   }
  }catch(const std::exception& e){job->data["OriginalResponse"]["State"]="Recovery required";job->data["Error"]=e.what();}
  job->speed=0;job->data["Status"]="Paused";job->data["QueueMember"]=false;changed|=before!=job->data;
 }
 if(changed)save();
}

}
