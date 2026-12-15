#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef _WINDOWS_
#include <winsock2.h>
#include <windows.h>
#endif
#include <winhttp.h>
#include <algorithm>
#include <filesystem>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <thread>
#include <functional>
#include <memory>
#include <chrono>
#include <stdexcept>
#include <regex>
#include "third_party/json.hpp"
#include "SpeedMeter.hpp"
#include "PeriodicCheckpoint.hpp"
#include "ModelMutex.hpp"
namespace udm {
class PropertiesHeaderPatch;
class ManagedModelWork;
struct PreparedRefreshView;
using Json=nlohmann::json;
namespace fs=std::filesystem;
using i64=long long;
using Bytes=std::vector<unsigned char>;
inline constexpr size_t MaxBrowserPostBytes=4*1024*1024;
inline constexpr DWORD BrowserRequestMessageLimit=8*1024*1024;
inline constexpr DWORD BrowserReplyMessageLimit=256*1024;
inline constexpr size_t MaxStagedPostBytes=64*1024*1024; // bodies above MaxBrowserPostBytes travel in chunks over the pipe and live outside the catalog (PostBodyStore.hpp)
inline constexpr size_t PostBodyChunkBytes=4*1024*1024; // raw bytes per chunk; base64 keeps the frame under BrowserRequestMessageLimit
using Headers=std::map<std::string,std::string>;
std::wstring wide(const std::string&);
std::string utf8(const std::wstring&);
std::string lower(std::string);
std::string trim(std::string);
std::string str(const Json&,const char*,std::string fallback="");
inline bool hasNonemptyString(const Json& data,const char* key){
 const auto value=data.find(key);
 return value!=data.end()&&value->is_string()&&!value->get_ref<const std::string&>().empty();
}
i64 num(const Json&,const char*,i64 fallback=0);
inline constexpr int defaultServerResponseSeconds=30,maximumServerResponseSeconds=300;
inline int serverResponseSeconds(const Json& prefs){
 const auto value=num(prefs,"ServerResponseTimeoutSeconds",defaultServerResponseSeconds);
 return value>=1&&value<=maximumServerResponseSeconds?(int)value:defaultServerResponseSeconds;
}
bool yes(const Json&,const char*,bool fallback=false);
double real(const Json&,const char*,double fallback=0);
std::string guid(),safeName(std::string),category(const std::string&),bytes(double);
template<class T,std::enable_if_t<std::is_integral_v<T>,int> =0>std::string bytes(T n){return bytes(static_cast<double>(n));}
std::vector<std::string> words(const std::string&);
std::vector<std::string> expand(const std::string&);
std::string b64(const Bytes&);
Bytes unb64(const std::string&);
std::string protect(const std::string&),reveal(const std::string&);
Json dictionary(const Json&),legacyDictionary(const Json&);
Headers readHeaders(const Json&);
void validateHeaders(const Headers&);
Json validatePostRequest(const Json&,const std::string&);
Json readPostRequest(const Json&);
std::string date(i64 ms=0); i64 epoch(),parseDate(const Json&);
std::string readText(const fs::path&,size_t limit=32*1024*1024);
void atomicText(const fs::path&,const std::string&,bool backup=true,const std::function<void(const char*)>& checkpoint={});
void writeBytes(const fs::path&,const Bytes&);
fs::path appDir(),defaultData();
fs::path configuredData(const fs::path& installation,const fs::path& fallback);
std::wstring quote(const std::wstring&);
std::string fileHash(const fs::path&,const std::function<void()>& checkpoint={},
                     const std::function<void(i64)>& onRead={});
// Hash the held file itself from offset zero; caller owns its sharing/lifetime.
std::string fileHash(HANDLE,const std::function<void()>& checkpoint={});
bool partialFileName(const std::string&);
void markZone(const fs::path&);
struct Handle {HANDLE h=INVALID_HANDLE_VALUE;Handle()=default;explicit Handle(HANDLE v):h(v){}~Handle(){if(h&&h!=INVALID_HANDLE_VALUE)CloseHandle(h);}Handle(const Handle&)=delete;Handle& operator=(const Handle&)=delete;Handle(Handle&& x)noexcept:h(x.h){x.h=INVALID_HANDLE_VALUE;}explicit operator bool()const{return h&&h!=INVALID_HANDLE_VALUE;}};
struct Cancelled:std::runtime_error{Cancelled():runtime_error("Download paused.") {}};
struct Changed:std::runtime_error{using runtime_error::runtime_error;};
struct SabrSessionRefreshRequired:std::runtime_error{
 explicit SabrSessionRefreshRequired(bool renewal=false):runtime_error(renewal?
  "The streaming server requested a fresh browser session. Use Refresh download address and choose the same quality from the video panel.":
  "The streaming server requires browser attestation. Use Refresh download address and choose the same quality from the video panel."){}
};
// -1 = absent/malformed; -2 = beyond the automatic five-minute wait budget.
int retryAfterDelay(const std::string&,i64 now);
struct HttpRejected:std::runtime_error{
 DWORD status;int retryAfterMs;i64 retryAfterUntilUtc;
 explicit HttpRejected(DWORD,const std::string& retryAfter="");
 bool transientStatus()const;bool retryable()const;int delay(int attempt)const;
protected:
 HttpRejected(const std::string& message,DWORD);
private:
 HttpRejected(DWORD,const std::string&,i64 receivedAt);
};
struct BrowserVerificationRequired final:HttpRejected {
 explicit BrowserVerificationRequired(DWORD);
};
struct AuthenticationRequired:HttpRejected {
 std::string origin,scheme;
 AuthenticationRequired(const std::string& site,const std::string& method):HttpRejected(401),origin(site),scheme(method){}
};
struct FtpAuthenticationRequired:std::runtime_error {
 std::string origin;explicit FtpAuthenticationRequired(const std::string& site):std::runtime_error("FTP login rejected (530). Enter the server user name and password."),origin(site){}
};
// The server sent a web page or text where a file format was expected.
struct WebPageReceived:std::runtime_error{using runtime_error::runtime_error;};
// Web page text precedes the real file; the user chooses to strip or keep it.
struct ContentPrefixDetected:std::runtime_error{using runtime_error::runtime_error;};
// Human-readable scheme for a WinHTTP scheme mask (strongest wins) or a challenge keyword.
inline std::string authSchemeName(DWORD supported){return supported&WINHTTP_AUTH_SCHEME_NEGOTIATE?"Negotiate":supported&WINHTTP_AUTH_SCHEME_NTLM?"NTLM":supported&WINHTTP_AUTH_SCHEME_DIGEST?"Digest":"Basic";}
inline DWORD authSchemeMask(const std::string& keyword){auto k=lower(keyword);return k=="negotiate"?WINHTTP_AUTH_SCHEME_NEGOTIATE:k=="ntlm"?WINHTTP_AUTH_SCHEME_NTLM:k=="digest"?WINHTTP_AUTH_SCHEME_DIGEST:k=="basic"?WINHTTP_AUTH_SCHEME_BASIC:0;}
// Scheme mask from WWW-Authenticate / Proxy-Authenticate header values.
inline DWORD challengeSchemes(const std::vector<std::string>& challenges){DWORD mask=0;static const std::regex keyword("(^|,)\\s*(Digest|Basic|Negotiate|NTLM)(\\s|$|,)",std::regex::icase);for(const auto& challenge:challenges){std::smatch m;std::string rest=challenge;while(std::regex_search(rest,m,keyword)){mask|=authSchemeMask(m[2].str());rest=m.suffix().str();}}return mask;}
inline std::string authSchemeName(const std::string& keyword){auto k=lower(keyword);return k=="negotiate"?"Negotiate":k=="ntlm"?"NTLM":k=="digest"?"Digest":"Basic";}
std::string recoveryPage(const Json&);
bool addressRefreshCandidateCurrent(const Json&,i64 now);
struct Cancel {std::atomic_bool stop{false};ULONGLONG deadline=0;std::shared_ptr<Cancel> parent;void check()const{if(cancelled())throw Cancelled();}bool cancelled()const{return stop||(deadline&&GetTickCount64()>=deadline)||(parent&&parent->cancelled());}void wait(int ms)const;};
enum class RelocationPhase {Preparing,VerifyingSource,Moving,VerifyingOriginal,VerifyingDestination,SavingHistory,RestoringOriginal,Complete};
struct RelocationProgress {RelocationPhase phase; i64 completed=0,total=0;bool cancellable=false;};
// Observers run on the calling/Windows copy thread. Keep them nonblocking and
// do not re-enter Manager. Exceptions from observers do not abort a file move.
using RelocationObserver=std::function<void(const RelocationProgress&)>;
struct RelocationCancelled:std::runtime_error {RelocationCancelled():runtime_error("File move cancelled.") {}};
struct Url {std::string full,scheme,host,path,origin,query;INTERNET_PORT port=0;explicit Url(const std::string&);};
enum class AddressRefreshMatch { None, Name, Page };
AddressRefreshMatch addressRefreshMatch(const Json&,const Url& original,const Url& next,const std::string& name,
 const std::string& reportedName,const std::string& sourcePage,bool explicitPage);
std::string combineUrl(const std::string&,const std::string&);
bool hostIs(const std::string&,const std::string&);
std::map<std::string,std::string> query(const std::string&);
std::string unescape(const std::string&);
struct Rate {std::mutex mutex;std::chrono::steady_clock::time_point next{};void wait(size_t,i64,const Cancel&);};
struct Worker{int number=0;i64 start=0,end=0,position=0,received=0;std::string state="Waiting";i64 receiveStart=-1;};
struct ResponseSaveProgress {
 enum class Phase { VerifyingResponse, Copying, VerifyingCopy, Publishing };
 Phase phase=Phase::VerifyingResponse;
 i64 copied=0,total=0;
};
struct SavedDataCheckProgress {i64 checked=0,total=0;};
struct AdaptiveRangeProgress {i64 start=0,length=0,received=0;};
struct Job {std::shared_ptr<Cancel> liveCapture;Json data;Json preparedMedia;std::shared_ptr<Job> video,audio;std::vector<Worker> workers;double speed=0;SpeedMeter speedMeter;
 std::vector<AdaptiveRangeProgress> adaptiveRanges;
 std::optional<std::chrono::steady_clock::time_point> prefetchSampleTime;
 std::optional<std::chrono::steady_clock::time_point> prefetchConfirmedAt,prefetchPeakDisplayUntil;
 i64 prefetchSampleBytes=0,prefetchPeakRate=0;
 i64 assembledPrefetchSize=-1; // In-memory File Info display while the held output is verified.
 std::optional<i64> sessionLimit;std::optional<ResponseSaveProgress> responseSaveProgress;SavedDataCheckProgress savedDataCheck;bool httpFailureNoticePending=false,prefetchDeferring=false;explicit Job(Json j);Json snapshot()const;void syncTrackProgress();
 // Call under the manager lock with the current aggregate transfer counter.
 void samplePrefetchRate(std::chrono::steady_clock::time_point now,bool finished=false);
 fs::path target()const;std::string id()const{return str(data,"Id");}};
using JobPtr=std::shared_ptr<Job>;
struct ScheduledDownloadWindow {
 i64 startUtc=0,stopUtc=0;
 bool wakeComputer=false;
 std::optional<int> retries;
 std::optional<int> fileRetries;
 int retryDelaySeconds=30;
 bool unlimitedFileRetries=false;
};
struct DownloadQueueChoice {
 std::string name;
 bool start=false,dontAsk=false,create=false;
 std::optional<ScheduledDownloadWindow> window;
};
struct BatchDownloadEntry {
 std::string address,folder,name,description;Headers headers;
 Json browserProxy=Json::object(),browserSession=Json::object();
 std::string downloadPage;
 Json media;
};
struct BrowserBatchRow {
 std::string address,linkText,downloadPage;Headers headers;
 Json proxy=Json::object(),session=Json::object();
 bool imageOnPage=false;
 i64 observedSize=-1;
 std::string observedType,observedName,suggestedName;
 Json media;
};
struct FileInfoFolderChoice {std::optional<fs::path> rememberedCategoryFolder;};
struct FileInfoLogin {std::string user,password;bool remember,enabled;};
struct LivePublicationDetails {double mergeSeconds,elapsedSeconds;std::optional<i64> subtitleCues;};
struct QueueCommandState {std::string name;bool canStop=false,canStart=false;};
struct OriginalResponseReservation {JobPtr job;Handle body,receipt;};
enum class OfferPresentation { Information, Progress, Complete };
enum class PrefetchAdmission { Unavailable, AtCapacity, Started };
inline constexpr char SavingPrefetchReceipt[]="Saving completed prefetch";
std::string quotaWaitText(const Json&);
Json defaultSettings(),defaultQueue(std::string name,int parallel=1);
inline Json defaultQueue(){return defaultQueue("Main queue",4);}
bool inWindow(const Json&,i64 now=0,bool manual=false);
class QueueWakeTimer;
class Monitor;
class CatalogAdmissionRegistry;
class Manager {
 // Short leases protect callbacks retained by independently closing previews.
 // The lease mutex is never held while taking the catalog lock or doing IO.
 struct CallbackState {
  std::mutex mutex;std::condition_variable finished;Manager* owner;size_t active=0;
  ModelWakeSignal prefetchReadChanged;
  bool modelWorkClosing=false;std::vector<std::shared_ptr<ManagedModelWork>> modelWork;
  explicit CallbackState(Manager* value):owner(value){}
 };
 std::shared_ptr<CallbackState> callbackState=std::make_shared<CallbackState>(this);
 void drainModelWork();
 friend struct CapturedResponseTestAccess;
 friend struct RenderedGrabberTestAccess;
 friend class HistoryRemovalPersistence;
 friend class PendingHistoryRemovalTask;
 friend class RetainedRestartPublication;
 friend class ReopenedRestartAcceptance;
 friend class RestartInventoryResolution;
 friend class RestartSourceRetirement;
 friend struct CatalogCheckpointTestAccess;
 friend void saveRenderedGrabberState(Manager&,const Json&);
 friend void saveCaptureStore(Manager&,const Json&);
 std::map<std::string,std::shared_ptr<Cancel>> active;
 std::string relocationId;
 fs::path relocationDestination;
 std::condition_variable_any relocationFinished;
 std::condition_variable_any prefetchConfirmed;
 size_t activeTransferCount()const{Lock lock(mutex);return active.size()-(relocationId.empty()?0:active.count(relocationId));}
 std::vector<std::thread> threads;
 std::set<std::string> schedulePaused,manualQueues,cyclingQueues,openWindows;
 std::set<std::string> audibleQueues;
 void queueActivity(const std::string&,bool);
 std::map<std::string,bool> cycleFailed;
 std::vector<Json> finishedQueues;
 std::map<JobPtr,int> quotaWaiters;
 std::string quotaNoticeToken;
 std::set<std::string> existingOffers;
 std::map<std::string,Json> automaticCaptureOffers,activeCaptureDecisions;
 std::string lastCancelledCaptureHost;
 unsigned captureCancellationCount=0;
 void prepareQueue(const std::string&);
 void ensureConnection(JobPtr,const Cancel&);
 friend void transfer(Manager&,JobPtr,const std::shared_ptr<Cancel>&,JobPtr,std::shared_ptr<Rate>);
 friend void mediaTransfer(Manager&,JobPtr,const std::shared_ptr<Cancel>&);
 friend void adaptiveTransfer(Manager&,JobPtr,const std::shared_ptr<Cancel>&);
 void startSynchronization(JobPtr);
 void recoverSynchronizationWork(const std::vector<JobPtr>& interruptedTransfers);
 void scanCompleted(JobPtr,const Cancel&);
 enum class ScanLaunch { Manual, Recovery, CapturedDownload };
 void launchCompletedScan(JobPtr,ScanLaunch);
 Json processOriginalResponsesImpl(Monitor&,const Json&,const std::function<bool(const Json&)>&,bool background);
 void startOriginalResponseSave(JobPtr,bool startupRecovery=false,bool persistStart=false);
 void stageOriginalResponseResume(const JobPtr&,Json&);
 void requestOriginalResponsePause(JobPtr,bool deferCompletedSave);
 void recoverDesktopOriginalResponses();
 bool startupResponseRecoveryPending=false;
 void publishOriginalResponseImpl(JobPtr,const std::function<void(const char*)>&,const Cancel*);
 bool pendingScanRunning=false;
 void queueTick(i64);
 bool takeScheduledPause(const JobPtr&,bool requireEnabled=false);
 void projectLinksTick();
 std::set<std::string> convertingProjects;
 void updateWakeTimer(i64);
 void discardCancelledPrefetch(const JobPtr&) noexcept;
 bool queueIsRunning(const Json&)const;
 std::unique_ptr<QueueWakeTimer> wakeTimer;
 std::chrono::steady_clock::time_point lastTick=std::chrono::steady_clock::now();
 unsigned long long checkpointSequence=0;
 Json checkpointState;
 // Exact serialization retained only with its accepted durable snapshot and
 // sequence. Runtime-only; never a substitute for reading the pinned file.
 std::string checkpointText;
 // Detached snapshots are serialized outside mutex; file writes use this mutex
 // in sequence order, so an earlier snapshot cannot overwrite a later one.
 std::mutex catalogWriteMutex;unsigned long long catalogSequence=0,catalogWritten=0;
 std::unique_ptr<CatalogAdmissionRegistry> admissionRegistry;
 static bool jobMatchesCheckpoint(const Job&,const Json&);
 const Json* latestDownloadCheckpoint(const Job&)const;
 bool prefetchCheckpointMatches(const Job&)const;
 bool checkpointChanged()const;
 void saveCatalog(bool changedOnly,const std::function<void(const char*)>* observation=nullptr);
 void checkpointPeriodic();
 void checkpointMediaStart(const JobPtr&);
 int ticks=0;
 bool stopping=false;
 bool startupQueuesApplied=false;
 // Catalog operations hold mutex while deferring intermediate state writes.
 bool catalogTransaction=false;
 // Optional in-process observation only; no browser/IPC setting enables it.
 std::function<void(const char*)> catalogCheckpoint;
 std::string refreshId,streamRefreshToken; i64 refreshUntil=0;
 void start(JobPtr);
 void recoverBeforeConfigure(JobPtr,bool beforeStart=false);
 void queueIndividualResume(JobPtr);
 void resumeAfterRecovery(JobPtr);
 void removeAfterRecovery(JobPtr,std::optional<bool>,bool);
 void recoverReplacementsWithContinuation(JobPtr,bool,const std::function<bool()>&,const std::function<void()>&);
 Json configuredDownload(JobPtr,const Json&,bool prefetchedTransfer);
 bool finishPrefetchDecision(JobPtr,const Json&,const FileInfoFolderChoice*,bool startNow,const Json& rememberedLogin,const DownloadQueueChoice* queueChoice=nullptr);
 std::optional<Json> queuesWithDownloadDraft(const std::string& queue,const DownloadQueueChoice* queueChoice);
 const Json* idleDownloadScheduleQueue(const JobPtr&)const; // Caller holds mutex.
 struct ReplacementVerification {
  JobPtr job;fs::path target;Handle file;std::string hash;
  ReplacementVerification(JobPtr,const fs::path&,const Cancel&);
 };
 JobPtr resolveDuplicateChoice(JobPtr,const std::string&,const ReplacementVerification* prepared=nullptr);
 JobPtr restartDuplicate(JobPtr,JobPtr);
public:
 mutable ModelMutex mutex;
 // Catalog publication/rollback and transfer retirement can change a held
 // prefetch receipt. A notification is advisory; readers revalidate its bytes.
 ModelWakeSignal& prefetchReadSignal()noexcept{return callbackState->prefetchReadChanged;}
 void retainModelWork(const std::shared_ptr<ManagedModelWork>&);
 void releaseModelWork(const std::shared_ptr<ManagedModelWork>&);
 size_t pendingModelWork()const;
 fs::path root;
 Json state;
 std::vector<JobPtr> jobs;
 // CLI completion intent belongs to this process, never a saved catalog.
 std::vector<JobPtr> cliHangups;
 Rate globalRate;
 struct CaptureCreditSchedule {
  uint64_t scheduled=0,released=0;
  std::chrono::steady_clock::time_point ready{},globalReady{},localNext{};
 };
 std::map<std::string,CaptureCreditSchedule> captureCreditSchedules;
 std::string storageError;
 std::atomic_bool browserSettingsRequested{false};
 std::atomic_bool browserQualityHelpRequested{false};
 std::atomic_bool browserRecoveryRequested{false};
 ModelDecisionFlag fileInfoDecisionPending;
 std::function<void(JobPtr,bool)> event;
 std::function<void(JobPtr)> filePublished;
 std::function<void(bool)> queueSound;
 std::function<void(JobPtr)> showCompletedDownload;
 // Installed before browser workers start; the desktop supplies a weak wake.
 std::function<void()> pendingRefreshReady;
 enum class StartupRecovery { Immediate, Desktop };
 explicit Manager(fs::path,StartupRecovery=StartupRecovery::Immediate);
 ~Manager();
 void save();Json snapshot()const;bool completionSaved(JobPtr)const;
 bool pendingMediaAdmission(const std::string&)const;
 bool pendingMediaDestination(const fs::path&,const JobPtr& owner={})const;
 std::function<void(const Json&)> browserSessionPersistence(JobPtr,Json expected,std::shared_ptr<const Cancel> cancel={});
 void tick();void stop();
 bool canStopQueue(const std::string& name)const;
 void startQueuesOnStartup();
 std::vector<QueueCommandState> queueCommandStates(bool includeStop=true)const;
 void setFindQuery(const Json&);
 Json queueWakeStatus()const;
 JobPtr add(std::string url,std::string folder="",std::string name="",std::string queue="Main queue",bool paused=true,Headers headers={},std::string expected="",const Json& request=Json::object(),const Json& browserProxy=Json::object(),const Json& browserSession=Json::object());
 JobPtr receive(const Json&);
 OriginalResponseReservation reserveOriginalResponse(const Json& capture,const Json& offer,const std::function<void(const char*)>& checkpoint={});
 void recoverOriginalResponses(bool background=false);
 void accountOriginalResponseBytes(JobPtr,i64 received);
 i64 capturedQuotaReserved()const;
 uint64_t reserveOriginalResponseCredits(JobPtr,size_t windowBytes);
 uint64_t scheduledOriginalResponseCredits(JobPtr,size_t windowBytes);
 void stopOriginalResponses(Monitor&);
 Json processOriginalResponses(Monitor&,const Json& capture,const std::function<bool(const Json&)>& policy);
 Json processOriginalResponses(Monitor&,const Json& capture,const std::string& browser);
 Json processOriginalResponses(Monitor&,const Json& capture);
 void publishOriginalResponse(JobPtr,const std::function<void(const char*)>& checkpoint={});
 Json commitBrowserCapture(const std::string&,const std::function<void(const char*)>& checkpoint={},const std::string& expectedFingerprint={});
 JobPtr receiveBrowserMedia(const Json&,const std::function<void(const char*)>& checkpoint={});
 JobPtr receiveLegacyBrowserCapture(const Json&,const std::function<void(const char*)>& checkpoint={});
 void cancelBrowserMediaPresentation(const std::string& token,const std::string& fingerprint,const std::function<void(const char*)>& checkpoint={});
 void cancelPendingBrowserPresentation(const std::string& token,const std::string& fingerprint,int protocol,const std::function<void(const char*)>& checkpoint={});
 Json browserCaptureContext(const Json&)const;
 void scanAgain(JobPtr);
 // The predicate runs under the model lease before and after recovery; it must not perform IO.
 bool resumeIf(JobPtr,const std::function<bool()>&);
 enum class OfferCancellation {AwaitingOnly,FileInfo};
 bool cancelUnconfirmedOffer(JobPtr,OfferCancellation,const std::function<bool()>& allowed={});
 void resume(JobPtr);void pause(JobPtr);void remove(JobPtr,std::optional<bool> expectedComplete={},bool cleanupPrefetch=false);bool isActive(JobPtr)const;
 std::optional<bool> queueRunning(const std::string&)const;
 bool changeQueueRunState(const std::string&,bool start);
 void queueRun(const std::string&,bool);
 void dispatchQueueWork();
 void startQueueForDownloads(const std::string&,const std::vector<JobPtr>&);
 void move(JobPtr,int);
 void reorder(JobPtr,const std::string&,JobPtr before={});
 std::vector<Json> takeQueueCompletions();
 bool completionReady(const std::string&)const;
 bool completionEventReady(const Json&)const;
 void setQueues(const Json&);
 std::optional<Json> editableDownloadSchedule(const JobPtr&)const;
 bool canScheduleExistingDownload(const JobPtr&)const;
 void scheduleExistingDownload(JobPtr,const Json& original,const DownloadQueueChoice&,const Json& edit,const FileInfoFolderChoice&);
 JobPtr addScheduledDownload(const std::string& address,const fs::path& target,const std::string& category,
                             const std::string& description,const Headers&,const DownloadQueueChoice&,const FileInfoFolderChoice&,
                             std::optional<i64> connections,i64 speedLimit);
 void reviseDownloadSchedule(JobPtr,const Json& originalQueue,const Json& originalDownload,
                             const ScheduledDownloadWindow&,const Json& edit,const FileInfoFolderChoice&);
 void configure(JobPtr,const Json&);
 void configureProperties(JobPtr,const Json&,const PropertiesHeaderPatch&);
 void configureCompletedProperties(JobPtr,const Json&,const PropertiesHeaderPatch&);
 bool confirmPrefetchedDownload(JobPtr,const Json&,const FileInfoFolderChoice* folderChoice=nullptr,const Json& rememberedLogin=Json());
 bool deferPrefetchedDownload(JobPtr,const Json&,const FileInfoFolderChoice&,const Json& rememberedLogin=Json(),const DownloadQueueChoice* queueChoice=nullptr);
 void waitForPrefetchConfirmation(const JobPtr&,const Cancel&,std::optional<i64> verifiedSize={},const Json& preparedMedia={});
 bool confirmPrefetchedMedia(JobPtr job,const Json& edit){return confirmPrefetchedDownload(job,edit);}
 void relocate(JobPtr,const fs::path&,const Cancel* cancellation=nullptr,const RelocationObserver& observer={});
 bool relocationReserves(const fs::path&)const;
 bool downloadDestinationReserved(const fs::path&,const JobPtr& owner={})const;
 bool isRelocating(JobPtr job)const{Lock lock(mutex);return job&&job->id()==relocationId;}
 void recycleCompleted(JobPtr,HWND owner=nullptr,bool allowMissingForRemoval=false);
 void updateCompleted(JobPtr,const Json&);
 void finishStoppedFileInfo(JobPtr,const Json&,const FileInfoFolderChoice&,const std::optional<FileInfoLogin>&,bool defer,const DownloadQueueChoice* queueChoice=nullptr);
 void setDownloadLogin(JobPtr,const std::string& user,const std::string& password,bool remember=false,bool enabled=true);
 void editCategory(const std::string& original,const std::string& name,const std::string& extensions,const std::string& hosts,const std::string& folder);
 void deleteCategory(const std::string&);
 JobPtr redownload(JobPtr);
 void setMembership(JobPtr,bool,const std::string& queue="");
 void setCompletionAction(JobPtr,const std::string&,int delay=30,bool wait=true);
 void setCompletionPlan(JobPtr,const std::vector<std::string>&,bool force=false,int delay=30,bool wait=true);
 Json takeDownloadCompletion(JobPtr);
 PrefetchAdmission beginPrefetch(JobPtr);void endPrefetch(JobPtr,bool keepPreparedOutput=false,const Json* expectedSelection=nullptr);
 void recoverFileOperation(JobPtr scope={});
 void recoverLinkConversions();
 bool convertProjectLinks(const std::string&,bool force=false);
 JobPtr findDuplicate(const std::string&,const Headers&,JobPtr ignore={},const Json& request=Json::object())const;
 std::vector<JobPtr> offerDownloadBatch(const std::vector<BatchDownloadEntry>&,const std::string& queue,bool paused,const std::string& category,const DownloadQueueChoice* choice);
 JobPtr offerDownload(const std::string&,const std::string& folder="",const std::string& name="",const std::string& queue="Main queue",bool paused=true,const Headers& headers={},const Json& request=Json::object(),const Json& browserProxy=Json::object(),const Json& browserSession=Json::object());
 JobPtr resolveDuplicate(JobPtr,const std::string& choice,bool remember=false);
 void recoverRestarts();
 OfferPresentation presentOffer(JobPtr);
 void rememberAutomaticCapture(JobPtr,const std::string& token,const std::string& address);
 Json takeAutomaticCapture(JobPtr);
 Json finishAutomaticCapture(const Json&,bool cancelled);
 void applyCaptureExclusions(const Json&,bool site,bool address,bool suppress);
 // Call without an outer manager lock: replacement verification performs disk I/O.
 void publishFile(JobPtr,const fs::path& staging,const std::string& hash,const Cancel* cancel=nullptr,const LivePublicationDetails* live=nullptr);
 // Call without an outer model lease for detached recovery checkpoints.
 // Verification/discovery IO and legacy outer UI scopes are migrated separately.
 void recoverReplacements(JobPtr scope={},bool requireCatalogMember=false);
 std::vector<JobPtr> pendingOffers;
 std::vector<std::vector<BrowserBatchRow>> pendingBrowserBatches;
 Json pendingBrowserPresentations(const JobPtr& only={})const;
 Json pendingBrowserCaptureReviews(const JobPtr& linkChoiceFor={},bool readyOnly=false)const;
 Json browserCaptureReview(const std::string&)const;
 Json resolveBrowserCaptureReview(const Json&,const std::string&);
 bool hasBrowserPresentation(JobPtr)const;
 JobPtr restoreBrowserPresentation(const Json&);
 std::optional<std::vector<std::shared_ptr<const PreparedRefreshView>>> tryPendingRefreshViews()const;
 void cancelPendingRefreshPresentation(const std::string& token,const std::string& fingerprint,const std::string& jobId,bool discardReview=false);
 void finishBrowserPresentation(const Json&);
 bool canRefreshAddress(JobPtr)const;
 void beginAddressRefresh(JobPtr,bool preserveCaptured=false);void cancelAddressRefresh(JobPtr);
 std::string streamingRefreshMarker(const JobPtr&)const;
 std::string mediaRefreshPage(const JobPtr&)const;
 JobPtr captureAddressRefresh(const std::string&,const Headers&,const std::string&,const std::string&,
  const std::string& reportedName={},bool explicitPage=false);
 Json addressRefreshCandidate(JobPtr)const;
 JobPtr captureMediaRefresh(const Json&);
 void applyMediaRefresh(JobPtr);
 void refreshAddress(JobPtr,const std::string&,std::optional<Headers> headers=std::nullopt,const std::string& sourcePage="");
 void setSettings(const Json&);void setQueue(const Json&);void deleteQueue(const std::string&);
 std::string queueDeletionError(const std::string&)const;
 JobPtr addOfflineProject(const Json&,const std::string&,bool);
 void saveProject(const Json&);int addProject(const Json&,const std::string&,bool,bool immediate=false,bool resumeExisting=true);
 std::vector<std::string> categories()const;
 int retries(const std::string&)const;
 void charge(size_t,const Cancel&,Rate&,JobPtr);
 // The speed limit a download is charged against, in KiB/s; 0 when unlimited.
 i64 effectiveLimitKbps(JobPtr)const;
 Json quotaStatus(JobPtr job={})const;
 std::set<JobPtr> quotaWaitingJobs()const;
 Json takeQuotaWarning();
 void progress(JobPtr,size_t,size_t segment,Worker*,bool accountNetwork=true);
private:
 // Caller holds the manager lock. A supplied lookup can contain an empty match.
 JobPtr offerDownload(const std::string& address,const std::string& folder,const std::string& name,
  const std::string& queue,bool paused,const Headers& headers,const Json& request,const Json& browserProxy,
  const Json& browserSession,const JobPtr* knownDuplicate);
 // Last member: join before any callback-visible Manager state is destroyed,
 // including when stop's final synchronous save fails during destruction.
 PeriodicCheckpoint periodicCheckpoint;
};
// Only the active worker owns this phase. It is never stored in the catalog.
class ScopedSavedDataCheck {
 Manager& manager;
 Job& job;
 const bool active;
 void reset(SavedDataCheckProgress progress){
  Lock lock(manager.mutex);
  if(progress.total>0)job.workers.clear();
  job.savedDataCheck=progress;
  job.speed=0;
  job.speedMeter.reset(num(job.data,"TransferredBytes"));
 }
public:
 ScopedSavedDataCheck(Manager& m,Job& j,i64 total):manager(m),job(j),active(total>0){if(active)reset({0,total});}
 ScopedSavedDataCheck(const ScopedSavedDataCheck&)=delete;
 ScopedSavedDataCheck& operator=(const ScopedSavedDataCheck&)=delete;
 ~ScopedSavedDataCheck(){if(active)reset({});}
 void advance(i64 bytes){
  if(!active||bytes<=0)return;
  Lock lock(manager.mutex);
  auto& progress=job.savedDataCheck;
  progress.checked+=std::min(bytes,progress.total-progress.checked);
 }
};
// A transfer owns its pool; request headers and authentication stay request-local.
class SocksProxy;
class BrowserCookieJar;
class CurlSession;
class HttpSession {
 std::unique_ptr<BrowserCookieJar> browserCookies;
 std::unique_ptr<SocksProxy> socks;
 std::shared_ptr<CurlSession> curl;
 Json preferences;
 std::map<std::string,std::shared_ptr<HttpSession>> routes;
 HINTERNET session=nullptr;
 std::mutex mutex;
 std::map<std::string,HINTERNET> connections;
public:
 explicit HttpSession(const Json&,std::function<void(const Json&)> saveBrowserSession={});
 ~HttpSession();
 HttpSession(const HttpSession&)=delete;HttpSession& operator=(const HttpSession&)=delete;
 HINTERNET handle()const{return session;}
 HINTERNET connect(const Url&);
 std::shared_ptr<CurlSession> curlSession();
 bool proxyConnectionFailed(HINTERNET) const;
 void proxyCredentials(HINTERNET) const;
 std::shared_ptr<HttpSession> forUrl(const Url&);
 std::vector<std::shared_ptr<HttpSession>> pacRoutes(const Url&,const Cancel&);
 const Json& settings()const{return preferences;}
 Headers browserHeaders(const std::string&,Headers)const;
 void receiveBrowserCookies(const std::string&,const std::vector<std::string>&);
 Json browserSessionSnapshot()const;
};
struct HttpAsyncState;
class CurlHttp;
struct Http {
private:
 std::unique_ptr<HttpAsyncState> async;
 std::unique_ptr<CurlHttp> explicitProxy;
 void closeRequest() noexcept;
 void prepareOperation();
 DWORD awaitOperation(BOOL,const Cancel&,const char*);
 void* pendingBuffer=nullptr;size_t pendingCount=0;BOOL pendingStarted=FALSE;DWORD pendingError=0;bool reading=false;
public:
 std::shared_ptr<HttpSession> pool;
 HINTERNET session=nullptr,connection=nullptr,request=nullptr;
 DWORD status=0;std::string finalUrl;
 Http(const std::string&,const Headers&,const Json&,const Cancel&,std::optional<i64> start={},std::optional<i64> end={},std::string validator="",const Bytes* body=nullptr,bool redirects=true,std::shared_ptr<HttpSession> pool={},bool head=false);
 ~Http();Http(const Http&)=delete;Http& operator=(const Http&)=delete;
 std::string protocol()const;
 std::string header(const wchar_t*)const;
 std::vector<std::string> headers(const wchar_t*)const;
 size_t read(void*,size_t,const Cancel&);
 // A read in two steps: beginRead issues it, finishRead waits for it, so the caller can write
 // the previous buffer to disk while the next one fills (one read may be outstanding at a time).
 void beginRead(void*,size_t,const Cancel&);size_t finishRead(const Cancel&);
 Bytes all(size_t,const Cancel&);
};
void transfer(Manager&,JobPtr,const std::shared_ptr<Cancel>&,JobPtr limitOwner={},std::shared_ptr<Rate> rate={});
void mediaTransfer(Manager&,JobPtr,const std::shared_ptr<Cancel>&);
void validateAdaptive(const Json&);
void requestLiveHlsFinish(Manager&,JobPtr,const std::function<bool()>& allowed={});
JobPtr receiveAdaptive(Manager&,const Json&);
void adaptiveTransfer(Manager&,JobPtr,const std::shared_ptr<Cancel>&);
void validateSource(const std::string&);void validateStream(const std::string&);
void setStreams(Manager&,JobPtr,const std::string&,const std::string&);
void validateSabr(const Json&,const std::string&,bool audioOnly=false);
void validateYouTubeVideoCapture(const Json&);
std::string youTubeVideoCaptureName(std::string);
void applyYouTubeVideoCapture(Manager&,const JobPtr&,const Json&);
using StreamRead=std::function<size_t(void*,size_t,const Cancel&)>;
using StreamTransport=std::function<StreamRead(const std::string&,const Bytes&)>;
void sabrTransfer(Manager&,JobPtr,const std::shared_ptr<Cancel>&,StreamTransport transport={},std::function<void()> connect={});
std::string execute(const fs::path&,const std::vector<std::wstring>&,int,const Cancel&);
Json explore(const Json&,const Json&,const Cancel&,std::function<void(std::string)> report={});
std::string pipeName();Json send(const Json&,int timeout=1500);
class PendingFileInfoInbox;
class PipeServer {
 Manager& manager;std::thread thread;std::atomic_bool stopping{false};HANDLE stopEvent=nullptr;std::function<void()> show,present,dispatchQueue;
 std::shared_ptr<PendingFileInfoInbox> preparedInbox;std::function<bool(uint64_t)> preparedNotify;
 void listen();
public:PipeServer(Manager&,std::function<void()>,std::function<void()> present={},std::function<void()> dispatchQueue={},std::shared_ptr<PendingFileInfoInbox> inbox={},std::function<bool(uint64_t)> notify={});~PipeServer();
};
int nativeHost();
Json diagnostics(),endpoints();
class Monitor {
 friend struct MonitorReconnectFixture;
 struct Impl;std::unique_ptr<Impl> impl;
 void watchImpl(const std::vector<DWORD>&,bool);
public:Monitor();~Monitor();void watch(const std::vector<DWORD>&);void watchExisting(const std::vector<DWORD>&);bool running()const noexcept;bool reconnectExisting();void capture(const std::vector<unsigned>&);void capture(const std::vector<unsigned>&,bool responseAdmission);
 bool admitResponse(const Json& capture,uint64_t id,HANDLE body,HANDLE receipt);
 bool admitResponse(const Json& capture,uint64_t id,HANDLE body,HANDLE receipt,bool flowControlled);
 bool grantResponse(const Json& capture,uint64_t id,uint64_t totalBytes);
 bool rejectResponse(const Json& capture,uint64_t id);bool cancelResponse(const Json& capture,uint64_t id);Json snapshot();
};
}
