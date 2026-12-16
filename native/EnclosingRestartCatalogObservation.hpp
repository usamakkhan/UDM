#pragma once
#include "RestartDraftScope.hpp"
#include "PreparedRestartAcceptance.hpp"
namespace udm {
// A genuine private native file observation of the proposed serializer bytes.
// Delete-on-close is armed by creation, including failure and process exit.
// It is not primary-catalog publication or a containing acknowledgement.
class EnclosingRestartCatalogObservation {
 std::shared_ptr<const EnclosingRestartCatalogImage> image;
 std::unique_ptr<RecoveryJournal> observed;
 Handle directory;const fs::path name;mutable std::set<std::string> preparations;
 EnclosingRestartCatalogObservation(std::shared_ptr<const EnclosingRestartCatalogImage> value,std::unique_ptr<RecoveryJournal> record,Handle&& parent,fs::path path):image(std::move(value)),observed(std::move(record)),directory(std::move(parent)),name(std::move(path)){}
 static RestartDraftScope& scope(Manager& manager,const EnclosingRestartCatalogImage& image){
  image.validate(manager);auto* owner=RestartDraftScope::enclosing(manager);
  if(!owner||owner->closed||owner->capturedImage().get()!=&image)throw std::runtime_error("The file observation lost its original enclosing source owner.");owner->prepare();return *owner;
 }
 // Create/open only the ordinary child of the original pinned physical root.
 Handle acceptanceDirectory()const{
  using Create=NTSTATUS(NTAPI*)(PHANDLE,ACCESS_MASK,POBJECT_ATTRIBUTES,PIO_STATUS_BLOCK,PLARGE_INTEGER,ULONG,ULONG,ULONG,ULONG,PVOID,ULONG);auto create=reinterpret_cast<Create>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"),"NtCreateFile"));
  std::wstring leaf=L"acceptances";UNICODE_STRING text{};text.Buffer=leaf.data();text.Length=static_cast<USHORT>(leaf.size()*sizeof(wchar_t));text.MaximumLength=text.Length;OBJECT_ATTRIBUTES object{};object.Length=sizeof(object);object.RootDirectory=directory.h;object.ObjectName=&text;object.Attributes=0x40;IO_STATUS_BLOCK io{};HANDLE raw=INVALID_HANDLE_VALUE;
  const auto status=create?create(&raw,FILE_LIST_DIRECTORY|FILE_READ_ATTRIBUTES|SYNCHRONIZE,&object,&io,nullptr,FILE_ATTRIBUTE_DIRECTORY,FILE_SHARE_READ|FILE_SHARE_WRITE,3,0x01|0x20|0x200000,nullptr,0):static_cast<NTSTATUS>(-1);Handle result(raw);FILE_ATTRIBUTE_TAG_INFO attributes{};
  if(status<0||!result||!GetFileInformationByHandleEx(result.h,FileAttributeTagInfo,&attributes,sizeof(attributes))||!(attributes.FileAttributes&FILE_ATTRIBUTE_DIRECTORY)||(attributes.FileAttributes&FILE_ATTRIBUTE_REPARSE_POINT))throw std::runtime_error("Cannot pin the original ordinary acceptance namespace.");return result;
 }
public:
 EnclosingRestartCatalogObservation(const EnclosingRestartCatalogObservation&)=delete;
 EnclosingRestartCatalogObservation& operator=(const EnclosingRestartCatalogObservation&)=delete;
 static std::unique_ptr<EnclosingRestartCatalogObservation> capture(Manager& manager,std::shared_ptr<const EnclosingRestartCatalogImage> image,const std::function<void(const char*)>& observe={}){
  if(!image)throw std::runtime_error("A proposed file observation needs its actual native serializer image.");scope(manager,*image);
  if(!image->observationOpen||image->observationTaken)throw std::runtime_error("This enclosing writer has closed or used its observation slot.");image->observationTaken=true;
  try{
   const auto check=[&]{scope(manager,*image);};const auto event=[&](const char* phase){check();if(observe)observe(phase);check();};
   Handle parent(CreateFileW(manager.root.c_str(),READ_CONTROL|FILE_LIST_DIRECTORY|FILE_ADD_FILE|FILE_ADD_SUBDIRECTORY|FILE_READ_ATTRIBUTES,FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,OPEN_EXISTING,FILE_FLAG_BACKUP_SEMANTICS|FILE_FLAG_OPEN_REPARSE_POINT,nullptr));FILE_ATTRIBUTE_TAG_INFO attributes{};
   const auto admitted=CatalogAdmissionRegistry::admittedRestartsOf(manager);
   if(!parent||!admitted||!GetFileInformationByHandleEx(parent.h,FileAttributeTagInfo,&attributes,sizeof(attributes))||!(attributes.FileAttributes&FILE_ATTRIBUTE_DIRECTORY)||(attributes.FileAttributes&FILE_ATTRIBUTE_REPARSE_POINT)||CatalogRootOrigin::physicalIdentity(parent.h)!=admitted->physicalRoot())throw std::runtime_error("The proposed observation needs its original admitted directory.");
   auto record=std::unique_ptr<RecoveryJournal>(new RecoveryJournal(RecoveryFingerprint::maximumBytes));
   const auto leaf=L".udm-catalog-observation-"+wide(guid())+L".tmp";const auto path=manager.root/leaf;
   using Create=NTSTATUS(NTAPI*)(PHANDLE,ACCESS_MASK,POBJECT_ATTRIBUTES,PIO_STATUS_BLOCK,PLARGE_INTEGER,ULONG,ULONG,ULONG,ULONG,PVOID,ULONG);
   auto create=reinterpret_cast<Create>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"),"NtCreateFile"));UNICODE_STRING text{};text.Buffer=const_cast<wchar_t*>(leaf.data());text.Length=static_cast<USHORT>(leaf.size()*sizeof(wchar_t));text.MaximumLength=text.Length;OBJECT_ATTRIBUTES object{};object.Length=sizeof(object);object.RootDirectory=parent.h;object.ObjectName=&text;object.Attributes=0x40;IO_STATUS_BLOCK io{};HANDLE raw=INVALID_HANDLE_VALUE;
   // FILE_CREATE, NON_DIRECTORY, SYNCHRONOUS_IO_NONALERT, DELETE_ON_CLOSE,
   // OPEN_REPARSE_POINT. No pathname reopen or replacement is used.
   const auto status=create?create(&raw,GENERIC_READ|GENERIC_WRITE|DELETE|SYNCHRONIZE,&object,&io,nullptr,FILE_ATTRIBUTE_TEMPORARY,0,2,0x40|0x20|0x1000|0x200000,nullptr,0):static_cast<NTSTATUS>(-1);
   record->file.h=raw;if(status<0||!record->file||io.Information!=2)throw std::runtime_error("Cannot create the private delete-on-close observation.");
   BY_HANDLE_FILE_INFORMATION info{};if(GetFileType(record->file.h)!=FILE_TYPE_DISK||!GetFileInformationByHandle(record->file.h,&info)||(info.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))||!GetFileInformationByHandleEx(record->file.h,FileIdInfo,&record->identity,sizeof(record->identity)))throw std::runtime_error("The observation is not its supported original regular object.");event("catalog-observation-created");
   const auto& bytes=image->bytes();for(size_t offset=0;offset<bytes.size();){DWORD written=0;const auto count=static_cast<DWORD>(std::min<size_t>(bytes.size()-offset,1048576));if(!WriteFile(record->file.h,bytes.data()+offset,count,&written,nullptr)||!written||written>count)throw std::runtime_error("Cannot write the proposed native observation.");offset+=written;event("catalog-observation-written");}
   LARGE_INTEGER size{},begin{};if(!GetFileSizeEx(record->file.h,&size)||size.QuadPart!=static_cast<i64>(bytes.size())||!SetFilePointerEx(record->file.h,begin,nullptr,FILE_BEGIN))throw std::runtime_error("The observation changed its captured length.");record->rawLength=size.QuadPart;record->contents.resize(bytes.size());
   for(size_t offset=0;offset<bytes.size();){DWORD read=0;const auto count=static_cast<DWORD>(std::min<size_t>(bytes.size()-offset,1048576));if(!ReadFile(record->file.h,record->contents.data()+offset,count,&read,nullptr)||!read||read>count||memcmp(record->contents.data()+offset,bytes.data()+offset,read))throw std::runtime_error("The native observation readback differs from the serializer image.");offset+=read;event("catalog-observation-readback");}
   record->payloadAvailable=true;record->utf8Bom=false;const auto& fingerprint=record->fingerprint();if(num(fingerprint.json(),"Bytes")!=size.QuadPart||str(fingerprint.json(),"Sha256")!=RecoveryFingerprint::digestBytes(bytes))throw std::runtime_error("The observation fingerprint changed its actual bytes.");
   auto result=std::unique_ptr<EnclosingRestartCatalogObservation>(new EnclosingRestartCatalogObservation(image,std::move(record),std::move(parent),path));event("catalog-observation-ready");return result;
  }catch(...){image->observationTaken=false;throw;}
 }
 // Preparation retains the same native creators as the enclosing frame. It
 // adds a flushed candidate, never a containing acknowledgement or final file.
 std::unique_ptr<PreparedRestartAcceptance> prepareFor(Manager& manager,const std::string& attempt,const std::function<void(const char*)>& observe={})const{
  auto& owner=scope(manager,*image);const auto decision=decisionFor(manager,attempt);
  if(!image->observationOpen||!preparations.insert(attempt).second)throw std::runtime_error("This enclosing head already prepared or passed its pre-writer window.");
  try{
   std::vector<std::shared_ptr<const CreatedRestartDraft>> originals;std::shared_ptr<const CapturedAcceptedRestartParent> parent;std::set<std::string> seen;auto next=attempt;
   for(;;){if(!seen.insert(next).second||originals.size()>=RestartAcceptanceDescriptor::maximumChain)throw std::runtime_error("Unsupported enclosing native ancestry.");const auto found=std::find_if(owner.sources.begin(),owner.sources.end(),[&](const auto& source){return str(source->reference(),"Attempt")==next;});if(found==owner.sources.end()){
    if(originals.empty())throw std::runtime_error("The enclosing native head is unavailable.");const auto before=std::find_if(owner.befores.begin(),owner.befores.end(),[&](const auto& value){return value->source==originals.back().get();});if(before==owner.befores.end()||!(*before)->acceptedParent||str((*before)->acceptedParent->descriptor().json(),"Attempt")!=next)throw std::runtime_error("The enclosing cohort cannot invent an independent or retired parent.");parent=(*before)->acceptedParent;break;
   }originals.push_back(*found);next=str((*found)->reference(),"Previous");if(next.empty())break;}
   const auto checkpoint=[&]{scope(manager,*image);if(!image->observationOpen)throw std::runtime_error("The enclosing preparation passed its pre-writer window.");};
   checkpoint();auto acceptance=acceptanceDirectory();checkpoint();auto result=PreparedRestartAcceptance::prepareObserved(manager,manager.root/L"acceptances",decision,std::move(originals),observe,checkpoint,std::move(parent));checkpoint();result->requireNamespace(manager.root,acceptance.h);checkpoint();return result;
  }catch(...){preparations.erase(attempt);throw;}
 }
 const RecoveryFingerprint& fingerprint()const{return observed->fingerprint();}
 const fs::path& privateName()const noexcept{return name;}
 RestartDecisionSnapshot decisionFor(Manager& manager,const std::string& attempt)const{
  auto& owner=scope(manager,*image);const auto head=std::find_if(owner.heads.begin(),owner.heads.end(),[&](const auto& row){return str(row,"Attempt")==attempt;});
  if(head==owner.heads.end())throw std::runtime_error("Only the actual final enclosing head has a proposed observation.");
  const auto source=std::find_if(owner.sources.begin(),owner.sources.end(),[&](const auto& value){return str(value->reference(),"Attempt")==attempt;});if(source==owner.sources.end())throw std::runtime_error("The original enclosing head creator is unavailable.");
  const auto admitted=CatalogAdmissionRegistry::admittedRestartsOf(manager);if(!admitted)throw std::runtime_error("The proposed decision lost its admitted root.");return RestartDecisionSnapshot::capture(*observed,**source,admitted->origin());
 }
};
}
