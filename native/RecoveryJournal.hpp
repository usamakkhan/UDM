#pragma once
#include "Core.hpp"
#include "RecoveryFingerprint.hpp"
#include <winternl.h>
#include <type_traits>
namespace udm {
class PreparedRestartAcceptance;
class RecoveredRestartPublication;
// A discovery snapshot denies byte writers but permits namespace replacement.
// Retirement requires a same-object exclusive claim, never a pathname guess.
class RecoveryJournal {
public:
 enum class StagePurpose {RestartDraft,AcceptanceCandidate};
 class Prepared;
 class PinnedPublication;
 class PinnedRetirement;
private:
 friend class RecoveredRestartPublication;
 friend class EnclosingRestartCatalogObservation;
 friend class RestartSourceRetirement;
 enum class StageEvent {Created,Flushed,Published,WriterClosed,Bound};
 static const char* stageEvent(StagePurpose purpose,StageEvent event){
  static constexpr const char* draft[]={"restart-draft-created","restart-draft-flushed","restart-draft-published","restart-draft-writer-closed","restart-draft-bound"};
  static constexpr const char* acceptance[]={"restart-acceptance-stage-created","restart-acceptance-stage-flushed","restart-acceptance-stage-published","restart-acceptance-stage-writer-closed","restart-acceptance-stage-bound"};
  return (purpose==StagePurpose::RestartDraft?draft:acceptance)[static_cast<size_t>(event)];
 }
 enum class Access {Owned,Snapshot,Claim,ReadPin};
 Handle file;std::string contents;LONGLONG rawLength=0;FILE_ID_INFO identity{};size_t bound;bool retirementAllowed=false,claimAllowed=false,payloadAvailable=false,utf8Bom=false;std::optional<RecoveryFingerprint> capturedFingerprint;
 explicit RecoveryJournal(size_t limit):bound(limit){}
 static std::unique_ptr<PinnedRetirement> preparePinnedRetirement(std::unique_ptr<RecoveryJournal>&,fs::path);
 static std::unique_ptr<PinnedPublication> preparePinnedPublication(std::unique_ptr<RecoveryJournal>&,Handle&&,fs::path,fs::path,bool);
 RecoveryJournal(const fs::path& path,size_t limit,Access access,const std::function<void(const char*)>& observation):file(CreateFileW(path.c_str(),GENERIC_READ|((access==Access::Snapshot||access==Access::ReadPin)?0:DELETE),FILE_SHARE_READ|(access==Access::Snapshot?FILE_SHARE_DELETE:0),nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr)),bound(limit),retirementAllowed(access==Access::Owned||access==Access::Claim),claimAllowed(access==Access::Snapshot){
  if(!file){const auto failure=GetLastError();if(access==Access::Snapshot)throw std::system_error(static_cast<int>(failure),std::system_category(),"Cannot read the recovery journal snapshot. Its files were preserved.");throw std::runtime_error("Cannot own the recovery journal. Close programs holding it and retry; its files were preserved.");}
  BY_HANDLE_FILE_INFORMATION information{};
  if(!path.is_absolute()||GetFileType(file.h)!=FILE_TYPE_DISK||!GetFileInformationByHandle(file.h,&information)||
     (information.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))||
     !GetFileInformationByHandleEx(file.h,FileIdInfo,&identity,sizeof(identity))||std::none_of(std::begin(identity.FileId.Identifier),std::end(identity.FileId.Identifier),[](BYTE b){return b!=0;}))
   throw std::runtime_error("The recovery journal is not a supported regular file. Keep its files and recovery record.");
  const auto length=(static_cast<unsigned long long>(information.nFileSizeHigh)<<32)|information.nFileSizeLow;if(length>limit||length>static_cast<unsigned long long>(std::numeric_limits<i64>::max()))throw std::runtime_error("The recovery journal exceeds its supported size. Its files were preserved.");rawLength=static_cast<i64>(length);
  if(observation)observation(access==Access::Snapshot?"recovery-journal-snapshot-opened":access==Access::Claim?"recovery-journal-claim-opened":access==Access::ReadPin?"recovery-journal-read-pin-opened":"recovery-journal-owned-opened");
  if(access==Access::Claim||access==Access::ReadPin)return;
  contents.resize(static_cast<size_t>(rawLength));
  for(size_t offset=0;offset<contents.size();){
   if(observation)observation(access==Access::Snapshot?"recovery-journal-snapshot-read":"recovery-journal-owned-read");
   const auto amount=static_cast<DWORD>(std::min<size_t>(contents.size()-offset,1048576));DWORD count=0;
   if(!ReadFile(file.h,contents.data()+offset,amount,&count,nullptr)||!count||count>amount)
    throw std::runtime_error("Cannot read the held recovery journal. Its files were preserved.");
   offset+=count;
  }
  payloadAvailable=true;utf8Bom=contents.rfind("\xEF\xBB\xBF",0)==0;if(utf8Bom)contents.erase(0,3);
 }
 bool sameObject(const RecoveryJournal& other)const{
  return file&&other.file&&identity.VolumeSerialNumber==other.identity.VolumeSerialNumber&&memcmp(identity.FileId.Identifier,other.identity.FileId.Identifier,16)==0&&rawLength==other.rawLength;
 }
public:
 // Publish only our newly created object. This is a creation receipt, not
 // evidence that any containing catalog transaction accepted its contents.
 static std::unique_ptr<Prepared> prepareNew(const fs::path& path,std::string bytes,const std::function<void(const char*)>& observe={},StagePurpose purpose=StagePurpose::RestartDraft);
 static std::unique_ptr<RecoveryJournal> createNew(const fs::path& path,std::string bytes,const std::function<void(const char*)>& observe={});

 explicit RecoveryJournal(const fs::path& path,size_t limit=32*1024*1024,const std::function<void(const char*)>& observation={}):RecoveryJournal(path,limit,Access::Owned,observation){}
 static std::unique_ptr<RecoveryJournal> snapshot(const fs::path& path,size_t limit=32*1024*1024,const std::function<void(const char*)>& observation={}){return std::unique_ptr<RecoveryJournal>(new RecoveryJournal(path,limit,Access::Snapshot,observation));}
 // The held snapshot already excludes byte writers. Inspect the current name
 // without reading/hashing its body again; the short read pin is released
 // before a containing writer may replace the primary catalog.
 bool snapshotStillNamed(const fs::path& path)const{
  if(!claimAllowed||retirementAllowed||!file)throw std::logic_error("Named snapshot validation requires the actual unconsumed snapshot.");
  RecoveryJournal named(path,bound,Access::ReadPin,{});return sameObject(named);
 }
 // Deny namespace/byte writers without requesting DELETE. Ordinary readers
 // may coexist. This grants no retirement right and consumes no original body.
 static std::unique_ptr<RecoveryJournal> pinRead(const fs::path& path,RecoveryJournal& snapshot,const std::function<void(const char*)>& observation={}){
  if(!snapshot.claimAllowed||snapshot.retirementAllowed||!snapshot.file)throw std::runtime_error("A stable read pin needs its unconsumed original snapshot.");const auto fingerprint=snapshot.fingerprint();
  auto pin=std::unique_ptr<RecoveryJournal>(new RecoveryJournal(path,snapshot.bound,Access::ReadPin,observation));if(!pin->sameObject(snapshot))throw std::runtime_error("The recovery source changed before its stable read pin. Both objects were preserved.");pin->capturedFingerprint=fingerprint;return pin;
 }
 static std::unique_ptr<RecoveryJournal> claim(const fs::path& path,RecoveryJournal& snapshot,const std::function<void(const char*)>& observation={}){
  if(!snapshot.claimAllowed||snapshot.retirementAllowed||!snapshot.file)throw std::runtime_error("The recovery journal snapshot cannot be claimed again.");
  auto owned=std::unique_ptr<RecoveryJournal>(new RecoveryJournal(path,snapshot.bound,Access::Claim,observation));
  if(!owned->sameObject(snapshot))throw std::runtime_error("The recovery journal changed during discovery. Its bytes and successor record were preserved.");
  // The live snapshot denies writes to this file object. Identity, raw length
  // and exclusive claim prove these exact held bytes without a second read.
  // Copy the small optional proof before consuming the original body, so an
  // allocation failure leaves the read snapshot retryable and intact.
  owned->capturedFingerprint=snapshot.capturedFingerprint;owned->payloadAvailable=snapshot.payloadAvailable;owned->utf8Bom=snapshot.utf8Bom;owned->contents=std::move(snapshot.contents);snapshot.payloadAvailable=false;snapshot.claimAllowed=false;
  if(observation)observation("recovery-journal-claimed");return owned;
 }
 // After parsing, callers that need identity/retirement only can release the
 // raw body without closing the snapshot or weakening byte-write exclusion.
 // A later claim keeps the original identity/length, but intentionally no text.
 void discardSnapshotText(){if(!claimAllowed||retirementAllowed||!file)throw std::logic_error("Only an unconsumed read-only snapshot can discard its text.");std::string{}.swap(contents);payloadAvailable=false;}
 const RecoveryFingerprint& fingerprint(const std::function<void()>& checkpoint={}){
  if(checkpoint)checkpoint();if(!file)throw std::logic_error("A recovery fingerprint requires its live held object.");if(capturedFingerprint)return *capturedFingerprint;if(!payloadAvailable)throw std::logic_error("Capture the recovery fingerprint before discarding its text.");capturedFingerprint=RecoveryFingerprint::captured(identity,rawLength,contents,utf8Bom,checkpoint);return *capturedFingerprint;
 }
 bool isOpen()const noexcept{return static_cast<bool>(file);}
 bool hasText()const noexcept{return payloadAvailable;}
 const std::string& text()const noexcept{return contents;}
 void retire(const std::function<void(const char*)>& observation={}){
  if(!file||!retirementAllowed)throw std::runtime_error("The recovery journal is not owned for retirement.");
  if(observation)observation("recovery-journal-retire");
  FILE_DISPOSITION_INFO_EX disposition{FILE_DISPOSITION_FLAG_DELETE|FILE_DISPOSITION_FLAG_POSIX_SEMANTICS};
  if(!SetFileInformationByHandle(file.h,FileDispositionInfoEx,&disposition,sizeof(disposition))){
   const auto error=GetLastError();
   if(error!=ERROR_INVALID_PARAMETER&&error!=ERROR_INVALID_FUNCTION&&error!=ERROR_NOT_SUPPORTED)
    throw std::runtime_error("Cannot retire the owned recovery journal (Windows error "+std::to_string(error)+"). Keep its file and recovery record.");
   FILE_DISPOSITION_INFO fallback{TRUE};
   if(!SetFileInformationByHandle(file.h,FileDispositionInfo,&fallback,sizeof(fallback)))
    throw std::runtime_error("Cannot retire the owned recovery journal. Keep its file and recovery record.");
  }
  if(!CloseHandle(file.h))throw std::runtime_error("Cannot close the retired recovery journal handle.");file.h=INVALID_HANDLE_VALUE;
  if(observation)observation("recovery-journal-retired");
 }
};
// A private original-object bridge. It never reopens a creator from metadata.
class RecoveryJournal::PinnedRetirement {
 friend class RecoveryJournal;
 friend class RestartSourceRetirement;
 std::unique_ptr<RecoveryJournal> bridge,stable;
 Handle claim;
 const fs::path name;
 std::string outcome;
 static void release(Handle& value){Handle prior;std::swap(prior.h,value.h);}
 bool disposed=false;
 PinnedRetirement(std::unique_ptr<RecoveryJournal> source,fs::path path):bridge(std::move(source)),name(std::move(path)){}
 void acquire(){
  if(!outcome.empty()||disposed)return;stable.reset();
  claim.h=ReOpenFile(bridge->file.h,GENERIC_READ|DELETE,FILE_SHARE_READ,0);if(!claim)throw std::runtime_error("Another source reader or writer prevents original retirement.");
  Handle named(CreateFileW(name.c_str(),FILE_READ_ATTRIBUTES,7,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr));if(!named){const auto error=GetLastError();if(error==ERROR_FILE_NOT_FOUND||error==ERROR_PATH_NOT_FOUND){outcome="Missing";release(claim);return;}throw std::system_error(static_cast<int>(error),std::system_category(),"Cannot inspect the claimed original source name.");}FILE_ID_INFO id{};FILE_ATTRIBUTE_TAG_INFO attributes{};LARGE_INTEGER bytes{};
  if(!GetFileInformationByHandleEx(named.h,FileIdInfo,&id,sizeof(id))||!GetFileInformationByHandleEx(named.h,FileAttributeTagInfo,&attributes,sizeof(attributes))||!GetFileSizeEx(named.h,&bytes))throw std::runtime_error("Cannot inspect original source identity.");
  if((attributes.FileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))||id.VolumeSerialNumber!=bridge->identity.VolumeSerialNumber||memcmp(id.FileId.Identifier,bridge->identity.FileId.Identifier,16)||bytes.QuadPart!=bridge->rawLength){outcome="Foreign";release(claim);}
 }
 void finish(){
  if(!outcome.empty()){release(claim);bridge.reset();stable.reset();return;}if(!claim)throw std::logic_error("The original source was not claimed.");
  if(!disposed){FILE_DISPOSITION_INFO disposition{TRUE};if(!SetFileInformationByHandle(claim.h,FileDispositionInfo,&disposition,sizeof(disposition)))throw std::runtime_error("Cannot retire the claimed original source.");disposed=true;}
  if(!CloseHandle(claim.h))throw std::runtime_error("Cannot close the retiring original source claim.");claim.h=INVALID_HANDLE_VALUE;bridge.reset();outcome="Deleted";
 }
};
// Private continuation of an independently qualified original read pin. This
// never manufactures a CreatedRestartDraft or exposes a retirement capability.
class RecoveryJournal::PinnedPublication {
 friend class RecoveryJournal;
 friend class RecoveredRestartPublication;
 friend class RestartSourceRetirement;
 Handle parent,rename;
 std::unique_ptr<RecoveryJournal> bridge,stable;
 const fs::path stage,final;
 const RecoveryFingerprint original;
 bool published=false,pinned=false;
 PinnedPublication(Handle&& directory,std::unique_ptr<RecoveryJournal>&& held,fs::path&& from,fs::path&& to,RecoveryFingerprint&& fingerprint,bool wasPublished)noexcept
  :parent(std::move(directory)),bridge(std::move(held)),stage(std::move(from)),final(std::move(to)),original(std::move(fingerprint)),published(wasPublished),pinned(wasPublished){}
 void finish(const std::function<void(const char*)>& observe,const std::function<void()>& authorize){
  if(pinned)return;
  try{
   if(!published){
    stable.reset();if(observe)observe("recovered-acceptance-read-pin-retired");if(authorize)authorize();
    rename.h=ReOpenFile(bridge->file.h,GENERIC_READ|DELETE,FILE_SHARE_READ,0);if(!rename)throw std::runtime_error("The original acceptance has another reader or unavailable rename rights. It was preserved.");
    // The DELETE handle excludes other namespace claims before verifying the
    // original stage name. The bridge keeps the original object alive throughout.
    Handle named(CreateFileW(stage.c_str(),FILE_READ_ATTRIBUTES,7,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr));FILE_ID_INFO id{};FILE_ATTRIBUTE_TAG_INFO attributes{};LARGE_INTEGER size{};
    if(!named||!GetFileInformationByHandleEx(named.h,FileAttributeTagInfo,&attributes,sizeof(attributes))||(attributes.FileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))||!GetFileInformationByHandleEx(named.h,FileIdInfo,&id,sizeof(id))||!GetFileSizeEx(named.h,&size)||id.VolumeSerialNumber!=bridge->identity.VolumeSerialNumber||memcmp(id.FileId.Identifier,bridge->identity.FileId.Identifier,16)||size.QuadPart!=bridge->rawLength)throw std::runtime_error("The original acceptance stage name changed. Both objects were preserved.");
    const auto leaf=final.filename().wstring();std::vector<BYTE> bytes(offsetof(FILE_RENAME_INFO,FileName)+leaf.size()*sizeof(wchar_t));auto* info=reinterpret_cast<FILE_RENAME_INFO*>(bytes.data());info->ReplaceIfExists=FALSE;info->RootDirectory=parent.h;info->FileNameLength=static_cast<DWORD>(leaf.size()*sizeof(wchar_t));memcpy(info->FileName,leaf.data(),info->FileNameLength);
    using Set=NTSTATUS(NTAPI*)(HANDLE,PIO_STATUS_BLOCK,PVOID,ULONG,FILE_INFORMATION_CLASS);auto set=reinterpret_cast<Set>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"),"NtSetInformationFile"));IO_STATUS_BLOCK io{};
    if(authorize)authorize();if(!set||set(rename.h,&io,info,static_cast<ULONG>(bytes.size()),static_cast<FILE_INFORMATION_CLASS>(10))<0)throw std::runtime_error("A competing acceptance prevented recovered publication. Both objects were preserved.");published=true;if(observe)observe("recovered-acceptance-published");
   }
   if(rename){if(!CloseHandle(rename.h))throw std::runtime_error("Cannot retire the original acceptance rename handle.");rename.h=INVALID_HANDLE_VALUE;if(observe)observe("recovered-acceptance-rename-handle-closed");}
   if(observe)observe("recovered-acceptance-before-final-pin");stable=RecoveryJournal::pinRead(final,*bridge);pinned=true;if(observe)observe("recovered-acceptance-pinned");
  }catch(...){if(!published){Handle released;std::swap(released.h,rename.h);}throw;}
 }
};
inline std::unique_ptr<RecoveryJournal::PinnedPublication> RecoveryJournal::preparePinnedPublication(std::unique_ptr<RecoveryJournal>& pin,Handle&& parent,fs::path stage,fs::path final,bool published){
 if(!pin||!pin->file||pin->retirementAllowed||pin->claimAllowed||pin->payloadAvailable||!pin->capturedFingerprint)throw std::runtime_error("Recovered publication requires its actual qualified body-free read pin.");
 auto fingerprint=*pin->capturedFingerprint;auto bridge=std::unique_ptr<RecoveryJournal>(new RecoveryJournal(pin->bound));bridge->identity=pin->identity;bridge->rawLength=pin->rawLength;bridge->capturedFingerprint=fingerprint;bridge->claimAllowed=true;
 bridge->file.h=ReOpenFile(pin->file.h,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_DELETE,0);if(!bridge->file||!bridge->sameObject(*pin))throw std::runtime_error("Cannot retain the original acceptance bridge. Read ownership was preserved.");
 static_assert(std::is_nothrow_move_constructible_v<RecoveryFingerprint>&&std::is_nothrow_move_constructible_v<fs::path>,"Original pin transfer must not throw.");
 auto result=std::unique_ptr<PinnedPublication>(new PinnedPublication(std::move(parent),std::move(bridge),std::move(stage),std::move(final),std::move(fingerprint),published));result->stable=std::move(pin);return result;
}
inline std::unique_ptr<RecoveryJournal::PinnedRetirement> RecoveryJournal::preparePinnedRetirement(std::unique_ptr<RecoveryJournal>& pin,fs::path name){
 if(!pin||!pin->file||pin->retirementAllowed||pin->claimAllowed||pin->payloadAvailable||!pin->capturedFingerprint)throw std::runtime_error("Source retirement requires its actual qualified original read pin.");
 auto bridge=std::unique_ptr<RecoveryJournal>(new RecoveryJournal(pin->bound));bridge->identity=pin->identity;bridge->rawLength=pin->rawLength;bridge->capturedFingerprint=pin->capturedFingerprint;
 bridge->file.h=ReOpenFile(pin->file.h,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_DELETE,0);if(!bridge->file||!bridge->sameObject(*pin))throw std::runtime_error("Cannot retain the actual original source before pin transfer.");
 auto result=std::unique_ptr<PinnedRetirement>(new PinnedRetirement(std::move(bridge),std::move(name)));result->stable=std::move(pin);return result;
}
// A live original-writer capability. Its fingerprint is descriptive data;
// neither preparation nor publication proves catalog/root acceptance.
class RecoveryJournal::Prepared {
 friend class RecoveryJournal;
 friend class PreparedRestartAcceptance;
 Handle parent,writer,publicationBridge;const fs::path destination,stage;std::string bytes;std::unique_ptr<RecoveryJournal> reader;const RecoveryFingerprint created;const StagePurpose purpose;bool published=false,bound=false;
 Prepared(Handle&& directory,Handle&& source,fs::path finalPath,fs::path stagePath,std::string contents,std::unique_ptr<RecoveryJournal> result,RecoveryFingerprint fingerprint,StagePurpose kind)
  :parent(std::move(directory)),writer(std::move(source)),destination(std::move(finalPath)),stage(std::move(stagePath)),bytes(std::move(contents)),reader(std::move(result)),created(std::move(fingerprint)),purpose(kind){}
public:
 Prepared(const Prepared&)=delete;Prepared& operator=(const Prepared&)=delete;
 const fs::path& stagePath()const noexcept{return stage;}const fs::path& finalPath()const noexcept{return destination;}
 const RecoveryFingerprint& fingerprint()const noexcept{return created;}
 bool isPrepared()const noexcept{return writer&&!published;}bool isPublished()const noexcept{return published;}
 // Preserve abandoned/failed stages. No destructor or prefix cleanup grants
 // permission to remove an unpublished or catalog-bound object.
 std::unique_ptr<RecoveryJournal> publish(const std::function<void(const char*)>& observe={}){
  if(!writer||published||!reader)throw std::runtime_error("The prepared recovery writer cannot publish again.");return finishOriginalPublication(observe);
 }
private:
 bool sameParent(HANDLE directory)const{FILE_ID_INFO expected{},actual{};return parent&&directory&&GetFileInformationByHandleEx(parent.h,FileIdInfo,&expected,sizeof(expected))&&GetFileInformationByHandleEx(directory,FileIdInfo,&actual,sizeof(actual))&&expected.VolumeSerialNumber==actual.VolumeSerialNumber&&!memcmp(expected.FileId.Identifier,actual.FileId.Identifier,16);}
 // A separate original-owner continuation. The public generic API deliberately
 // remains one-shot. Never reopen an arbitrary path to reconstruct its writer.
 std::unique_ptr<RecoveryJournal> finishOriginalPublication(const std::function<void(const char*)>& observe){
  if(!reader)throw std::runtime_error("The original recovery reader has already transferred.");
  if(!published){
   if(!writer)throw std::runtime_error("The original recovery writer is unavailable.");const auto final=destination.filename().wstring();std::vector<BYTE> buffer(offsetof(FILE_RENAME_INFO,FileName)+final.size()*sizeof(wchar_t));auto* rename=reinterpret_cast<FILE_RENAME_INFO*>(buffer.data());rename->ReplaceIfExists=FALSE;rename->RootDirectory=parent.h;rename->FileNameLength=static_cast<DWORD>(final.size()*sizeof(wchar_t));memcpy(rename->FileName,final.data(),rename->FileNameLength);
   using Set=NTSTATUS(NTAPI*)(HANDLE,PIO_STATUS_BLOCK,PVOID,ULONG,FILE_INFORMATION_CLASS);auto set=reinterpret_cast<Set>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"),"NtSetInformationFile"));IO_STATUS_BLOCK io{};
   if(!set||set(writer.h,&io,rename,static_cast<ULONG>(buffer.size()),static_cast<FILE_INFORMATION_CLASS>(10))<0)throw std::runtime_error("A competing recovery record prevented publication. Both records were preserved.");published=true;if(observe)observe(stageEvent(purpose,StageEvent::Published));
  }
  if(writer){
   if(!publicationBridge){Handle createdBridge(ReOpenFile(writer.h,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,0));if(!createdBridge)throw std::runtime_error("Cannot retain the created recovery object.");std::swap(publicationBridge.h,createdBridge.h);}
   if(!CloseHandle(writer.h))throw std::runtime_error("Cannot close the recovery writer.");writer.h=INVALID_HANDLE_VALUE;if(observe)observe(stageEvent(purpose,StageEvent::WriterClosed));
  }
  if(!bound){
   if(!publicationBridge)throw std::runtime_error("The original publication bridge is unavailable.");Handle pin(ReOpenFile(publicationBridge.h,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_DELETE,0));FILE_ID_INFO held{};if(!pin||!GetFileInformationByHandleEx(pin.h,FileIdInfo,&held,sizeof(held))||held.VolumeSerialNumber!=reader->identity.VolumeSerialNumber||memcmp(held.FileId.Identifier,reader->identity.FileId.Identifier,16))throw std::runtime_error("Cannot bind the new recovery reader to its writer.");
   LARGE_INTEGER length{};if(!GetFileSizeEx(pin.h,&length)||length.QuadPart!=static_cast<LONGLONG>(bytes.size()))throw std::runtime_error("The created recovery record changed during rebinding.");LARGE_INTEGER begin{};if(!SetFilePointerEx(pin.h,begin,nullptr,FILE_BEGIN))throw std::runtime_error("Cannot rewind the original publication reader.");std::vector<char> chunk(std::min<size_t>(bytes.size(),1048576));for(size_t offset=0;offset<bytes.size();){DWORD count=0;const auto amount=static_cast<DWORD>(std::min<size_t>(bytes.size()-offset,chunk.size()));if(!ReadFile(pin.h,chunk.data(),amount,&count,nullptr)||!count||count>amount||memcmp(chunk.data(),bytes.data()+offset,count))throw std::runtime_error("The created recovery bytes changed during rebinding. They were preserved.");offset+=count;}
   static_assert(std::is_nothrow_move_constructible_v<RecoveryFingerprint>,"Verified fingerprint installation must not throw after transferring original bytes.");auto fingerprint=created;
   std::swap(reader->file.h,pin.h);reader->rawLength=static_cast<i64>(bytes.size());reader->utf8Bom=bytes.rfind("\xEF\xBB\xBF",0)==0;if(reader->utf8Bom)bytes.erase(0,3);reader->contents=std::move(bytes);reader->payloadAvailable=true;reader->claimAllowed=true;reader->capturedFingerprint.emplace(std::move(fingerprint));bound=true;
   {Handle retired;std::swap(publicationBridge.h,retired.h);}if(observe)observe(stageEvent(purpose,StageEvent::Bound));
  }
  return std::move(reader);
 }

};
inline std::unique_ptr<RecoveryJournal::Prepared> RecoveryJournal::prepareNew(const fs::path& path,std::string bytes,const std::function<void(const char*)>& observe,StagePurpose purpose){
 if(!path.is_absolute()||path.filename().empty()||path.filename()==L"."||path.filename()==L".."||path.filename().wstring().find(L':')!=std::wstring::npos||bytes.size()>RecoveryFingerprint::maximumBytes||(purpose!=StagePurpose::RestartDraft&&purpose!=StagePurpose::AcceptanceCandidate))throw std::runtime_error("Unsupported new recovery record path or size.");
 Handle parent(CreateFileW(path.parent_path().c_str(),FILE_LIST_DIRECTORY|FILE_ADD_FILE|FILE_READ_ATTRIBUTES,FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,OPEN_EXISTING,FILE_FLAG_BACKUP_SEMANTICS|FILE_FLAG_OPEN_REPARSE_POINT,nullptr));FILE_ATTRIBUTE_TAG_INFO attributes{};
 if(!parent||!GetFileInformationByHandleEx(parent.h,FileAttributeTagInfo,&attributes,sizeof(attributes))||!(attributes.FileAttributes&FILE_ATTRIBUTE_DIRECTORY)||(attributes.FileAttributes&FILE_ATTRIBUTE_REPARSE_POINT))throw std::runtime_error("Cannot pin the recovery directory. Its records were preserved.");
 using Create=NTSTATUS(NTAPI*)(PHANDLE,ACCESS_MASK,POBJECT_ATTRIBUTES,PIO_STATUS_BLOCK,PLARGE_INTEGER,ULONG,ULONG,ULONG,ULONG,PVOID,ULONG);auto create=reinterpret_cast<Create>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"),"NtCreateFile"));
 auto name=(purpose==StagePurpose::RestartDraft?L".udm-restart-":L".udm-restart-acceptance-")+wide(guid())+L".stage";UNICODE_STRING text{};text.Buffer=name.data();text.Length=static_cast<USHORT>(name.size()*sizeof(wchar_t));text.MaximumLength=text.Length;OBJECT_ATTRIBUTES object{};object.Length=sizeof(object);object.RootDirectory=parent.h;object.ObjectName=&text;object.Attributes=0x40;IO_STATUS_BLOCK io{};HANDLE raw=INVALID_HANDLE_VALUE;
 const auto status=create?create(&raw,GENERIC_READ|GENERIC_WRITE|DELETE|SYNCHRONIZE,&object,&io,nullptr,FILE_ATTRIBUTE_NORMAL,FILE_SHARE_READ,2,0x40|0x20|0x200000,nullptr,0):static_cast<NTSTATUS>(-1);Handle writer(raw);
 if(status<0||!writer||io.Information!=2)throw std::runtime_error("Cannot create a new recovery stage. Existing records were preserved.");auto result=std::unique_ptr<RecoveryJournal>(new RecoveryJournal(RecoveryFingerprint::maximumBytes));
 if(!GetFileInformationByHandleEx(writer.h,FileIdInfo,&result->identity,sizeof(result->identity)))throw std::runtime_error("Cannot identify the new recovery stage.");if(observe)observe(stageEvent(purpose,StageEvent::Created));
 for(size_t offset=0;offset<bytes.size();){DWORD written=0;const auto count=static_cast<DWORD>(std::min<size_t>(bytes.size()-offset,1048576));if(!WriteFile(writer.h,bytes.data()+offset,count,&written,nullptr)||!written||written>count)throw std::runtime_error("Cannot write the new recovery stage. It was preserved.");offset+=written;}
 if(!FlushFileBuffers(writer.h))throw std::runtime_error("Cannot flush the new recovery stage. It was preserved.");if(observe)observe(stageEvent(purpose,StageEvent::Flushed));
 LARGE_INTEGER length{};if(!GetFileSizeEx(writer.h,&length)||length.QuadPart!=static_cast<LONGLONG>(bytes.size()))throw std::runtime_error("The prepared recovery stage has an unexpected length.");const bool bom=bytes.rfind("\xEF\xBB\xBF",0)==0;std::string_view body(bytes);if(bom)body.remove_prefix(3);auto fingerprint=RecoveryFingerprint::captured(result->identity,static_cast<i64>(bytes.size()),body,bom,{});
 return std::unique_ptr<Prepared>(new Prepared(std::move(parent),std::move(writer),path,path.parent_path()/name,std::move(bytes),std::move(result),std::move(fingerprint),purpose));
}
inline std::unique_ptr<RecoveryJournal> RecoveryJournal::createNew(const fs::path& path,std::string bytes,const std::function<void(const char*)>& observe){auto prepared=prepareNew(path,std::move(bytes),observe);return prepared->publish(observe);}

}
