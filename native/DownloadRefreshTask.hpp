#pragma once
#include "FileInfoInitialView.hpp"
#include "PreparedRefreshView.hpp"
#include "CaptureTransactions.hpp"
#include "MediaAdmission.hpp"
#include "ExistingCaptureTarget.hpp"
#include "BrowserAdmissionContext.hpp"
#include <future>
#include <condition_variable>
namespace udm {
enum class DownloadRefreshAction {Begin,Read,Apply,Page,Close,RetryCapture};
struct DownloadRefreshView {
 Json record=Json::object(),presentations=Json::array();std::shared_ptr<const Json> candidate;uint64_t offerRevision=0;
 const Json& offer()const{static const Json empty;return candidate?*candidate:empty;}
 bool media=false,ftp=false,sabr=false,newReview=false;
 std::string page;
 PreparedRefreshViewPtr pendingCapture;bool pendingFailed=false;
};
using DownloadRefreshViewPtr=std::shared_ptr<const DownloadRefreshView>;
struct DownloadRefreshCommand {
 DownloadRefreshAction action=DownloadRefreshAction::Read;DownloadRefreshViewPtr shown;
 std::string address,page;bool resume=false,discardReview=false;
};
struct DownloadRefreshResult {
 DownloadRefreshAction action=DownloadRefreshAction::Read;DownloadRefreshViewPtr view;
 bool cancelled=false,stale=false,applied=false,closed=false,pendingAdmission=false,rejectedAdmission=false,reviewAdmission=false,bound=false;std::string page,error;Json appliedSelection=Json::object();
};
using DownloadRefreshObserver=std::function<void(const char*)>;
// One lazy, joined worker serializes this modal session. Advisory waits may be
// cancelled; accepted saves and exact displayed-token cleanup must settle.
class DownloadRefreshTask {
 struct Work {DownloadRefreshCommand command;std::promise<DownloadRefreshResult> result;std::function<void()> notify;DownloadRefreshObserver observe;};
 Manager& manager;JobPtr job;bool preserveCaptured,fileInfoMode;bool begun=false,applied=false;
 PreparedRefreshViewPtr initialCapture,observedCapture;
 Json selection,previousChoices=Json::array();std::string encryptedOffer;std::shared_ptr<const Json> cachedOffer;uint64_t offerRevision=0;
 std::mutex mutex;std::condition_variable wake;std::thread worker;std::optional<Work> queued;
 std::future<DownloadRefreshResult> future;std::atomic_bool cancelWaiting=false;bool stopping=false;
 std::unique_lock<ModelMutex> acquire(bool cancellable,const DownloadRefreshObserver& observe){
  for(;;){
   if(cancellable&&cancelWaiting)return {};
   const auto stopping=[&]{return cancellable&&cancelWaiting.load();};
   std::unique_lock lock(manager.mutex,std::try_to_lock);
   if(!lock.owns_lock()){
    if(observe)observe("waiting-model");
    if(cancellable){if(!manager.mutex.lockUnless(stopping))return {};}
    else manager.mutex.lock();
    lock=std::unique_lock<ModelMutex>(manager.mutex,std::adopt_lock);
   }
   if(stopping())return {};
   if(!manager.fileInfoDecisionPending)return lock;
   lock.unlock();if(observe)observe("waiting-model");
   const auto ticket=manager.fileInfoDecisionPending.waitTicket();
   if(manager.fileInfoDecisionPending&&!manager.fileInfoDecisionPending.waitForChange(ticket,stopping))return {};
  }
 }
 void current()const{if(!job||std::find(manager.jobs.begin(),manager.jobs.end(),job)==manager.jobs.end())throw std::runtime_error("This download is no longer in the list.");}
 void selected()const{current();if(!fileInfoSelectionUnchanged(*job,selection))throw std::runtime_error("The download request changed. Close recovery and open it again.");}
 Json presentations()const{auto result=manager.pendingBrowserPresentations(job);if(!result.empty()&&str(result.front(),"kind")!="refresh")result.clear();return result;}
 static bool matches(const Json& row,const PreparedRefreshView& capture){
  if(num(row,"protocol")!=capture.protocol)return false;const auto status=str(row,"status");
  if(status=="accepted")return str(row,"owner")=="refresh-proposal"&&str(row,"id")==capture.jobId&&reveal(str(row,"fingerprint"))==capture.fingerprint;
  if(status=="prepared"||status=="review"){const auto envelope=preparedCaptureEnvelope(row);return str(envelope.at("context"),"refreshId")==capture.jobId&&mediaAdmissionDigest(capture.protocol==3?envelope.at("download"):envelope)==capture.fingerprint;}
  return false;
 }
 bool bindInitial(DownloadRefreshResult& result){
  if(!initialCapture||begun)return true;const auto& rows=captureStoreView(manager);const auto found=rows.find(initialCapture->token);
  if(found==rows.end()||!matches(*found,*initialCapture))throw std::runtime_error("The captured address changed or was already reviewed. Its current request was preserved.");
  const auto status=str(*found,"status");
  if(status=="prepared"){result.pendingAdmission=true;result.rejectedAdmission=!manager.pendingMediaAdmission(initialCapture->token);if(result.rejectedAdmission)result.error="The captured address has not been saved. Retry saving or Cancel.";return false;}
  if(status=="review"){result.reviewAdmission=true;result.error="The download changed while saving this capture. Close this dialog to review the retained link.";return false;}
  job={};for(const auto& candidate:manager.jobs)if(candidate->id()==initialCapture->jobId){job=candidate;break;}
  if(!job||reveal(str(*found,"targetBinding"))!=mediaAdmissionDigest(existingCaptureTarget(*job)))throw std::runtime_error("The original download changed. Review the captured address from download history.");
  const auto offers=presentations();if(offers.empty())throw std::runtime_error("This captured address was already reviewed.");
  const auto& offer=offers.front();const auto& tokens=offer.at("tokens");const bool original=std::find(tokens.begin(),tokens.end(),Json(initialCapture->token))!=tokens.end();
  // A superseding accepted capture may replace the early preview, but only
  // after validating its actual current cohort and rendering that new view.
  job=manager.restoreBrowserPresentation(offer);if(!job)throw std::runtime_error("The current captured-address selection changed. Retry details.");result.stale=!original;return true;
 }
 DownloadRefreshViewPtr snapshot(){
  selected();auto view=std::make_shared<DownloadRefreshView>();const auto& data=job->data;
  for(const char* key:{"FileName","Url","SourceUrl","MediaOutput","FormatDescription","Received","SabrRetainedBytes","StreamCompletedMs","DownloadPage","ProtectedHeaders"})if(auto found=data.find(key);found!=data.end())view->record[key]=*found;
  view->media=hasNonemptyString(data,"SourceUrl")||hasNonemptyString(data,"ProtectedAdaptive");view->ftp=Url(str(data,"Url")).scheme=="ftp";view->sabr=hasNonemptyString(data,"ProtectedSabr");
  const std::string empty;const auto stored=data.find("ProtectedRefreshOffer");const auto& encrypted=stored!=data.end()&&stored->is_string()?stored->get_ref<const std::string&>():empty;
  if(!cachedOffer||encrypted!=encryptedOffer||(cachedOffer->is_object()&&!addressRefreshCandidateCurrent(*cachedOffer,epoch()))){
   if(offerRevision==std::numeric_limits<uint64_t>::max())throw std::runtime_error("Recovery identities exhausted. Close and reopen recovery.");
   auto next=std::make_shared<const Json>(manager.addressRefreshCandidate(job));encryptedOffer=encrypted;cachedOffer=std::move(next);++offerRevision;
  }
  view->candidate=cachedOffer;view->offerRevision=offerRevision;view->presentations=presentations();if(!view->media&&!cachedOffer->is_object())view->presentations=Json::array();const auto reviews=manager.pendingBrowserCaptureReviews(job);
  view->newReview=std::any_of(reviews.begin(),reviews.end(),[&](const auto& value){return std::find(previousChoices.begin(),previousChoices.end(),value)==previousChoices.end();});
  view->page=view->media?str(data,"SourceUrl",str(data,"Url")):recoveryPage(view->record);
  {
   if(auto captures=manager.tryPendingRefreshViews())for(const auto& capture:*captures)if(capture->jobId==job->id())observedCapture=capture;
   if(observedCapture){const auto& rows=captureStoreView(manager);const auto found=rows.find(observedCapture->token);
    if(found!=rows.end()&&str(*found,"status")=="prepared"&&matches(*found,*observedCapture)){view->pendingCapture=observedCapture;view->pendingFailed=!manager.pendingMediaAdmission(observedCapture->token);}else observedCapture.reset();
   }
  }return view;
 }
 DownloadRefreshResult execute(const DownloadRefreshCommand& command,const DownloadRefreshObserver& observe){
  DownloadRefreshResult result;result.action=command.action;
  try{
   auto action=command.action;
   if(action==DownloadRefreshAction::RetryCapture){
    const auto capture=command.shown&&command.shown->pendingCapture?command.shown->pendingCapture:initialCapture;if(!capture)throw std::runtime_error("No captured address is waiting for a save retry.");
    BrowserAdmissionContext context(true,nullptr,nullptr,true);
    if(capture->protocol==3){Json message;{
     Lock lock(manager.mutex);const auto& rows=captureStoreView(manager);const auto found=rows.find(capture->token);if(found==rows.end()||!matches(*found,*capture))throw std::runtime_error("The pending media session changed. Its current request was preserved.");
     if(str(*found,"status")=="review"){result.reviewAdmission=true;throw std::runtime_error("The original download changed. Close this dialog to review the retained session.");}
     if(str(*found,"status")=="prepared"){message=preparedCaptureEnvelope(*found).at("download");message["mediaToken"]=capture->token;}
    }
    if(message.is_object())try{manager.receiveBrowserMedia(message);}catch(...){Lock lock(manager.mutex);const auto& rows=captureStoreView(manager);const auto found=rows.find(capture->token);if(found!=rows.end()&&str(*found,"status")=="review"&&matches(*found,*capture))result.reviewAdmission=true;throw;}
    }else manager.commitBrowserCapture(capture->token,{},capture->fingerprint);
    action=begun?DownloadRefreshAction::Read:DownloadRefreshAction::Begin;
   }
   if(action==DownloadRefreshAction::Close){const auto capture=command.shown&&command.shown->pendingCapture?command.shown->pendingCapture:!begun?initialCapture:PreparedRefreshViewPtr{};if(capture)manager.cancelPendingRefreshPresentation(capture->token,capture->fingerprint,capture->jobId,command.discardReview);}
   if(action==DownloadRefreshAction::Close&&!begun){result.closed=true;return result;}
   const bool cancellable=action==DownloadRefreshAction::Begin||action==DownloadRefreshAction::Read||action==DownloadRefreshAction::Page;
   auto lock=acquire(cancellable,observe);if(!lock.owns_lock()){result.cancelled=true;return result;}
   if(action==DownloadRefreshAction::Close){
    if(observe)observe("before-close");manager.cancelAddressRefresh(job);
    // Never replace the submitted, actually displayed cohort with a fresh read.
    if(command.shown)for(const auto& offer:command.shown->presentations)manager.finishBrowserPresentation(offer);
    begun=false;result.closed=true;if(observe)observe("closed");return result;
   }
   if(action==DownloadRefreshAction::Begin&&!bindInitial(result))return result;
   current();
   if(action==DownloadRefreshAction::Begin){
    if(!begun){if(observe)observe("before-begin");previousChoices=manager.pendingBrowserCaptureReviews(job);manager.beginAddressRefresh(job,preserveCaptured);begun=true;selection=fileInfoSelection(*job);if(observe)observe("begun");}
    result.view=snapshot();result.bound=true;return result;
   }
   if(!begun)throw std::runtime_error("Open download recovery again before using this command.");selected();
   if(action==DownloadRefreshAction::Read){if(observe)observe("before-read");result.view=snapshot();result.bound=true;return result;}
   if(action==DownloadRefreshAction::Page){if(observe)observe("before-page");result.page=manager.mediaRefreshPage(job);return result;}
   if(applied)throw std::runtime_error("This address was already saved. Close recovery to continue.");
   if(fileInfoMode&&command.resume)throw std::runtime_error("Save the address and start it from Download File Info.");
   if(!command.shown)throw std::runtime_error("Wait for the recovery details before saving.");
   if(command.shown->pendingCapture){result.stale=true;result.view=snapshot();return result;}
   if(observe)observe("before-apply");const auto latest=manager.addressRefreshCandidate(job);const auto pending=presentations();
   if(latest!=command.shown->offer()||pending!=command.shown->presentations){result.stale=true;result.view=snapshot();return result;}
   if(command.shown->media)manager.applyMediaRefresh(job);
   else{std::optional<Headers> headers;if(latest.is_object()&&command.address==str(latest,"url"))headers=latest.at("headers").get<Headers>();manager.refreshAddress(job,trim(command.address),headers,trim(command.page));}
   applied=result.applied=true;selection=fileInfoSelection(*job);result.appliedSelection=selection;if(observe)observe("saved");if(command.resume)manager.resume(job);
  }catch(const std::exception& failure){result.error=failure.what();}
  catch(...){result.error="Download recovery could not finish. Retry or close this window.";}
  return result;
 }
 void run()noexcept{
  for(;;){std::optional<Work> work;
   {std::unique_lock lock(mutex);wake.wait(lock,[&]{return stopping||queued.has_value();});if(!queued)return;work=std::move(queued);queued.reset();}
   try{work->result.set_value(execute(work->command,work->observe));}catch(...){work->result.set_exception(std::current_exception());}
   if(work->notify)try{work->notify();}catch(...) {}
  }
 }
public:
 DownloadRefreshTask(Manager& owner,JobPtr value,bool preserve,bool fileInfo=false,PreparedRefreshViewPtr prepared={}):manager(owner),job(std::move(value)),preserveCaptured(preserve),fileInfoMode(fileInfo),initialCapture(std::move(prepared)){}
 DownloadRefreshTask(const DownloadRefreshTask&)=delete;DownloadRefreshTask& operator=(const DownloadRefreshTask&)=delete;
 ~DownloadRefreshTask(){finish();}
 bool valid()const noexcept{return future.valid();}
 bool ready()const{return future.valid()&&future.wait_for(std::chrono::seconds(0))==std::future_status::ready;}
 bool start(DownloadRefreshCommand command,std::function<void()> notify={},DownloadRefreshObserver observe={}){
  if(valid())return false;std::lock_guard lock(mutex);if(stopping)return false;cancelWaiting=false;std::promise<DownloadRefreshResult> result;future=result.get_future();
  try{if(!worker.joinable())worker=std::thread([this]{run();});queued.emplace(Work{std::move(command),std::move(result),std::move(notify),std::move(observe)});}catch(...){future={};throw;}wake.notify_one();return true;
 }
 void cancelRead()noexcept{cancelWaiting=true;manager.mutex.wakeWaiters();manager.fileInfoDecisionPending.wakeWaiters();wake.notify_all();}
 DownloadRefreshResult take(){if(!ready())throw std::runtime_error("Download recovery is still working.");return future.get();}
 void finish()noexcept{
  cancelRead();{std::lock_guard lock(mutex);stopping=true;}wake.notify_all();if(worker.joinable())worker.join();future={};
  if(begun)try{manager.cancelAddressRefresh(job);begun=false;}catch(...) {}
 }
};
#ifdef UDM_TOOLBAR_COMPONENT_TEST
inline DownloadRefreshObserver downloadRefreshTestObserver;
#endif
}
