#pragma once
#include "CatalogRootOrigin.hpp"
#include "CatalogAdmissionRegistry.hpp"
#include "PinnedCatalogRead.hpp"
#include "RetainedMediaPath.hpp"
namespace udm {
std::string retainedYouTubeOutputBinding(const Job&);
// Fresh creation only. Never adopt, upgrade or repair an existing destination.
// Protects against ordinary file IO, not owner/admin security-policy tampering.
class FreshCatalogRoot {
 using Origin=CatalogRootOrigin;
 struct Parent {
  fs::path path;std::vector<Handle> ancestry;HANDLE handle()const{return ancestry.front().h;}
  explicit Parent(const fs::path& value,bool publishing=true):path(value){
   for(auto current=path;;current=current.parent_path()){
    Handle h(CreateFileW(current.c_str(),FILE_LIST_DIRECTORY|FILE_READ_ATTRIBUTES|READ_CONTROL|(publishing&&current==path?FILE_ADD_SUBDIRECTORY:0),FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,OPEN_EXISTING,FILE_FLAG_BACKUP_SEMANTICS|FILE_FLAG_OPEN_REPARSE_POINT,nullptr));
    FILE_BASIC_INFO info{};if(!h||!GetFileInformationByHandleEx(h.h,FileBasicInfo,&info,sizeof(info))||!(info.FileAttributes&FILE_ATTRIBUTE_DIRECTORY)||(info.FileAttributes&FILE_ATTRIBUTE_REPARSE_POINT))throw std::runtime_error("Fresh root requires existing, unlinked local ancestry. Nothing was replaced.");
    ancestry.push_back(std::move(h));if(current==current.root_path())break;if(ancestry.size()>128)throw std::runtime_error("Fresh-root ancestry exceeds its supported bound.");
   }
   Origin::physicalIdentity(handle());Handle named(CreateFileW(path.c_str(),FILE_LIST_DIRECTORY|FILE_READ_ATTRIBUTES,FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,OPEN_EXISTING,FILE_FLAG_BACKUP_SEMANTICS|FILE_FLAG_OPEN_REPARSE_POINT,nullptr));if(!named||!Origin::same(id(handle()),id(named.h)))throw std::runtime_error("Fresh-root parent changed while pinning ancestry. Nothing was created.");wchar_t system[64]{};if(!GetVolumeInformationByHandleW(handle(),nullptr,0,nullptr,nullptr,nullptr,system,64)||_wcsicmp(system,L"NTFS")!=0)throw std::runtime_error("Fresh-root creation currently requires local NTFS.");
  }
 };
 struct Child {std::wstring name;Handle file;FILE_ID_INFO id{};std::string bytes;bool folder=false;std::vector<Child> nested;};
 static void name(const std::wstring& text){
  if(text.empty()||text.size()>120||text==L"."||text==L".."||text.back()==L'.'||text.back()==L' '||text.find_first_of(L"<>:\"/\\|?*")!=std::wstring::npos||std::any_of(text.begin(),text.end(),[](wchar_t c){return c<32;}))throw std::runtime_error("Use an ordinary new folder name.");
  auto base=text.substr(0,text.find(L'.'));for(auto& c:base)c=static_cast<wchar_t>(towupper(c));
  if(base==L"CON"||base==L"PRN"||base==L"AUX"||base==L"NUL"||base==L"CLOCK$"||base==L"CONIN$"||base==L"CONOUT$"||(base.size()==4&&(base.rfind(L"COM",0)==0||base.rfind(L"LPT",0)==0)&&((base[3]>=L'0'&&base[3]<=L'9')||base[3]==0xb9||base[3]==0xb2||base[3]==0xb3)))throw std::runtime_error("Reserved Windows folder name.");
 }
 static fs::path targetPath(const fs::path& input){
  const auto text=input.wstring();if(text.size()<4||text.size()>240||!((text[0]>=L'A'&&text[0]<=L'Z')||(text[0]>=L'a'&&text[0]<=L'z'))||text[1]!=L':'||text[2]!=L'\\'||text.find(L'/')!=std::wstring::npos||!input.is_absolute()||input==input.root_path())throw std::runtime_error("Use a new absolute local drive path without aliases or device syntax.");
  for(const auto& part:input.relative_path())name(part.wstring());return input;
 }
 static FILE_ID_INFO id(HANDLE h){FILE_ID_INFO result{};if(!GetFileInformationByHandleEx(h,FileIdInfo,&result,sizeof(result)))throw std::runtime_error("Cannot bind the newly created root object.");return result;}
 static Handle createDirectory(HANDLE parent,const std::wstring& leaf,const std::string& owner){
  using Create=NTSTATUS(NTAPI*)(PHANDLE,ACCESS_MASK,POBJECT_ATTRIBUTES,PIO_STATUS_BLOCK,PLARGE_INTEGER,ULONG,ULONG,ULONG,ULONG,PVOID,ULONG);
  auto api=reinterpret_cast<Create>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"),"NtCreateFile"));if(!api)throw std::runtime_error("Native directory creation is unavailable.");
  Origin::LocalMemory sd{reinterpret_cast<HLOCAL>(Origin::descriptor("O:"+owner+Origin::securityPolicy(owner,true)))};
  UNICODE_STRING text{};text.Buffer=const_cast<wchar_t*>(leaf.data());text.Length=static_cast<USHORT>(leaf.size()*sizeof(wchar_t));text.MaximumLength=text.Length;OBJECT_ATTRIBUTES attributes{};attributes.Length=sizeof(attributes);attributes.RootDirectory=parent;attributes.ObjectName=&text;attributes.Attributes=0x40;attributes.SecurityDescriptor=sd.value;IO_STATUS_BLOCK io{};HANDLE raw=INVALID_HANDLE_VALUE;
  const auto status=api(&raw,GENERIC_READ|GENERIC_WRITE|DELETE|WRITE_DAC|SYNCHRONIZE,&attributes,&io,nullptr,FILE_ATTRIBUTE_DIRECTORY,FILE_SHARE_READ|FILE_SHARE_WRITE,2,1|0x20|0x200000,nullptr,0);Handle result(raw);if(status<0||io.Information!=2)throw std::runtime_error("Cannot create a private new root stage. Existing objects were preserved.");return result;
 }
 static Child child(HANDLE directory,const std::wstring& leaf,const std::string& bytes,const std::string& owner){
  Child result;result.name=leaf;result.bytes=bytes;auto file=Origin::nativeOpen(directory,leaf,GENERIC_READ|GENERIC_WRITE|WRITE_DAC,false,2);std::swap(result.file.h,file.h);result.id=id(result.file.h);DWORD count=0;
  if(bytes.size()>(leaf==L"state.json"?32u:1u)*1024*1024||!WriteFile(result.file.h,bytes.data(),static_cast<DWORD>(bytes.size()),&count,nullptr)||count!=bytes.size()||!FlushFileBuffers(result.file.h))throw std::runtime_error("Fresh root bytes did not flush. Private stage preserved.");Origin::setAcl(result.file.h,Origin::filePolicy(owner));return result;
 }
 static void exactChildren(HANDLE directory,const std::vector<Child>& children){
  std::map<std::wstring,FILE_ID_128> found;std::vector<BYTE> buffer(65536);bool first=true;
  for(;;){if(!GetFileInformationByHandleEx(directory,first?FileIdExtdDirectoryRestartInfo:FileIdExtdDirectoryInfo,buffer.data(),static_cast<DWORD>(buffer.size()))){if(GetLastError()==ERROR_NO_MORE_FILES)break;throw std::runtime_error("Cannot enumerate sealed root contents.");}first=false;size_t offset=0;
   for(;;){if(offset+offsetof(FILE_ID_EXTD_DIR_INFO,FileName)>buffer.size())throw std::runtime_error("Invalid root directory inventory.");auto* e=reinterpret_cast<FILE_ID_EXTD_DIR_INFO*>(buffer.data()+offset);if(e->FileNameLength%2||offset+offsetof(FILE_ID_EXTD_DIR_INFO,FileName)+e->FileNameLength>buffer.size())throw std::runtime_error("Invalid root child name.");std::wstring leaf(e->FileName,e->FileNameLength/sizeof(wchar_t));if(leaf!=L"."&&leaf!=L".."){if((e->FileAttributes&FILE_ATTRIBUTE_REPARSE_POINT)||
     ((e->FileAttributes&FILE_ATTRIBUTE_DIRECTORY)&&std::none_of(children.begin(),children.end(),[&](const Child& c){return c.folder&&c.name==leaf;}))||!found.emplace(leaf,e->FileId).second)throw std::runtime_error("Unexpected or linked root child. Private stage preserved.");}if(!e->NextEntryOffset)break;if(e->NextEntryOffset<offsetof(FILE_ID_EXTD_DIR_INFO,FileName)||e->NextEntryOffset>buffer.size()-offset)throw std::runtime_error("Invalid root inventory offset.");offset+=e->NextEntryOffset;}
  }
  if(found.size()!=children.size())throw std::runtime_error("Unexpected root contents. Private stage preserved.");for(const auto& c:children){auto it=found.find(c.name);if(it==found.end()||memcmp(it->second.Identifier,c.id.FileId.Identifier,16))throw std::runtime_error("Root child identity changed before publication.");}
 }
 // Only migrate ordinary, catalog-accounted payloads. Pin every source
 // until publication, and create independent files under the new root.
 static Child pinPartial(const fs::path& path,bool folder,i64 low=0,i64 high=0){
  Child c;c.name=path.filename().wstring();c.folder=folder;
  c.file.h=CreateFileW(path.c_str(),GENERIC_READ,FILE_SHARE_READ|(folder?FILE_SHARE_WRITE:0),nullptr,
    OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT|(folder?FILE_FLAG_BACKUP_SEMANTICS:0),nullptr);
  BY_HANDLE_FILE_INFORMATION info{};
  if(!c.file||!GetFileInformationByHandle(c.file.h,&info)||(info.dwFileAttributes&FILE_ATTRIBUTE_REPARSE_POINT)||
     bool(info.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY)!=folder||(!folder&&info.nNumberOfLinks!=1))
   throw std::runtime_error("Close all writers and check for missing or linked partial storage.");
  c.id=id(c.file.h);
  LARGE_INTEGER length{};
  if(!folder&&(!GetFileSizeEx(c.file.h,&length)||length.QuadPart<low||length.QuadPart>high))
   throw std::runtime_error("Partial file length disagrees with saved progress.");
  return c;
 }
 static void planPartial(Child& parts,const fs::path& storage,const fs::path& to,Json& row,bool external=false){
  const auto job=wide(str(row,"Id"));
  const auto folder=storage/job;
  const auto size=num(row,"Size",-1),received=num(row,"Received",-1);
  if((!external&&!parts.file)||size<=0||received<=0||received>size||!row.contains("Segments")||!row.at("Segments").is_array()||
     (!str(row,"PartsFolder").empty()&&str(row,"PartsFolder")!=utf8(folder.wstring())))
   throw std::runtime_error("Use a paused download with a complete segment map and local profile storage.");
  auto directory=pinPartial(folder,true);
  if(external&&str(Origin::physicalIdentity(directory.file.h),"OwnerSid")!=Origin::currentOwner())
   throw std::runtime_error("External partial storage belongs to a different Windows owner.");
  const auto data=folder/(job+L".data");
  const bool single=fs::exists(data);
  std::map<i64,i64> ranges;
  i64 total=0,needed=0,index=0;
  for(const auto& segment:row.at("Segments")){
   const auto start=num(segment,"Start",-1),end=num(segment,"End",-1),done=num(segment,"Done",-1);
   if(num(segment,"Index",-1)!=index||index>100000||start<0||end<start||end>=size||
      done<0||done>end-start+1||done>received-total||!ranges.emplace(start,end+1).second)
    throw std::runtime_error("Invalid partial download segment.");
   total+=done;
   if(done)needed=std::max(needed,start+done);
   if(!single){
    wchar_t leaf[32];swprintf_s(leaf,L"%04lld.part",index);
    if(done||fs::exists(folder/leaf))directory.nested.push_back(pinPartial(folder/leaf,false,done,done));
   }
   ++index;
  }
  i64 position=0;
  for(const auto& range:ranges){
   if(range.first!=position)throw std::runtime_error("Overlapping or missing download ranges.");
   position=range.second;
  }
  if(total!=received||position!=size)throw std::runtime_error("Saved progress does not match the partial download.");
  if(single)directory.nested.push_back(pinPartial(data,false,needed,size));
  exactChildren(directory.file.h,directory.nested);
  parts.nested.push_back(std::move(directory));
  if(!str(row,"PartsFolder").empty())row["PartsFolder"]=utf8((to/L"parts"/job).wstring());
 }
 static Child copyPartial(HANDLE parent,const Child& source,const std::string& owner,const Child* external=nullptr){
  Child out;out.name=source.name;out.folder=source.folder;
  if(source.folder){
   auto folder=createDirectory(parent,out.name,owner);out.id=id(folder.h);
   for(const auto& entry:source.nested)out.nested.push_back(copyPartial(folder.h,entry,owner));
   if(external)for(const auto& entry:external->nested)out.nested.push_back(copyPartial(folder.h,entry,owner));
   if(source.file)exactChildren(source.file.h,source.nested);
   exactChildren(folder.h,out.nested);
  }else{
   auto file=Origin::nativeOpen(parent,out.name,GENERIC_READ|GENERIC_WRITE|WRITE_DAC,false,2);
   out.id=id(file.h);
   LARGE_INTEGER zero{};
   if(!SetFilePointerEx(source.file.h,zero,nullptr,FILE_BEGIN))throw std::runtime_error("Cannot rewind verified input.");
   Bytes buffer(1024*1024);
   for(;;){
    DWORD count=0,written=0;
    if(!ReadFile(source.file.h,buffer.data(),static_cast<DWORD>(buffer.size()),&count,nullptr))
     throw std::runtime_error("Cannot read the original partial file.");
    if(!count)break;
    if(!WriteFile(file.h,buffer.data(),count,&written,nullptr)||written!=count)
     throw std::runtime_error("Cannot copy partial data. Check free disk space.");
   }
   if(!FlushFileBuffers(file.h))throw std::runtime_error("Cannot flush copied partial data.");
   out.bytes=fileHash(source.file.h);
   if(fileHash(file.h)!=out.bytes)throw std::runtime_error("Copied partial data failed verification.");
  }
  return out;
 }
 static void verifyPartial(HANDLE parent,const Child& entry){
  auto pin=Origin::nativeOpen(parent,entry.name,GENERIC_READ,entry.folder,1);
  if(!Origin::same(id(pin.h),entry.id))throw std::runtime_error("Partial storage identity changed.");
  if(entry.folder){
   exactChildren(pin.h,entry.nested);
   for(const auto& item:entry.nested)verifyPartial(pin.h,item);
  }else if(fileHash(pin.h)!=entry.bytes)throw std::runtime_error("Partial data changed during publication.");
 }
 static void publish(HANDLE directory,HANDLE parent,const std::wstring& leaf,const fs::path& target,const std::function<void()>& busy){
  std::vector<BYTE> buffer(offsetof(FILE_RENAME_INFO,FileName)+leaf.size()*sizeof(wchar_t));auto* info=reinterpret_cast<FILE_RENAME_INFO*>(buffer.data());info->ReplaceIfExists=FALSE;info->RootDirectory=parent;info->FileNameLength=static_cast<DWORD>(leaf.size()*sizeof(wchar_t));memcpy(info->FileName,leaf.data(),info->FileNameLength);
  using Set=NTSTATUS(NTAPI*)(HANDLE,PIO_STATUS_BLOCK,PVOID,ULONG,FILE_INFORMATION_CLASS);auto api=reinterpret_cast<Set>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"),"NtSetInformationFile"));if(!api)throw std::runtime_error("Fresh-root publication is unavailable. Nothing was replaced.");const auto deadline=GetTickCount64()+100;unsigned retries=0;
  for(;;){IO_STATUS_BLOCK io{};const auto status=api(directory,&io,info,static_cast<ULONG>(buffer.size()),static_cast<FILE_INFORMATION_CLASS>(10));if(status>=0)return;
   const auto fail=[&]{using Error=ULONG(NTAPI*)(NTSTATUS);auto convert=reinterpret_cast<Error>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"),"RtlNtStatusToDosError"));throw std::runtime_error("Fresh-root publication refused an occupied or unavailable destination (Windows error "+std::to_string(convert?convert(status):0)+", native status "+std::to_string(static_cast<unsigned long>(status))+"). Nothing was replaced.");};
   if((status!=static_cast<NTSTATUS>(0xC0000022L)&&status!=static_cast<NTSTATUS>(0xC0000043L))||GetTickCount64()>=deadline)fail();
   // Never retry an occupied/unknown target, adopt a stage by path or replace
   // a foreign directory. Only the original held publisher can continue.
   if(GetFileAttributesW(target.c_str())!=INVALID_FILE_ATTRIBUTES||GetLastError()!=ERROR_FILE_NOT_FOUND)fail();
   if(busy)busy();if(GetTickCount64()>=deadline)fail();
   if(retries++)Sleep(static_cast<DWORD>(std::min<ULONGLONG>(5,deadline-GetTickCount64())));
  }
 }
public:
 // Pending roots deny writes, including creation of the directory lease file.
 // Use the same physical owner, pinned catalog and compatibility checks as Manager.
 // Never run normal recovery or save a profile before obtaining the desktop lease.
 static void initializeDesktop(const fs::path& root){
  prepareDesktop(root);
  if(!fs::exists(root/L".udm-root-origin.json")||fs::exists(root/L".udm-root-ready.json")||
     fs::exists(root/L".udm-restore-pending"))return;
  CatalogAdmissionRegistry admission;
  admission.claimRoot(root);
  Handle input(CreateFileW((root/L"state.json").c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,
                           OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr));
  if(!input)throw std::runtime_error("Cannot pin the pending desktop catalog.");
  const auto state=parseCatalogDocument(readPinnedCatalogText(input.h,32*1024*1024));
  const auto format=validateCatalogFormat(state);
  auto compatibility=admission.checkCompatibility(root,static_cast<int>(format));
  admission.establishRootOrigin(root,state,input.h);
 }
 // Run after instance selection but before the directory lease creates a folder.
 // Existing folders (including empty or interrupted ones) stay on normal admission.
 static bool prepareDesktop(const fs::path& input){
  if(GetFileAttributesW(input.c_str())!=INVALID_FILE_ATTRIBUTES)return false;
  const auto error=GetLastError();
  if(error!=ERROR_FILE_NOT_FOUND&&error!=ERROR_PATH_NOT_FOUND)
   throw std::system_error(error,std::system_category(),"Cannot inspect the desktop data folder");
  const auto drive=input.root_path();
  if(!input.is_absolute()||GetDriveTypeW(drive.c_str())!=DRIVE_FIXED)return false;
  const auto target=targetPath(input);
  if(error==ERROR_PATH_NOT_FOUND)fs::create_directories(target.parent_path());
  wchar_t volume[MAX_PATH]{},system[64]{};
  if(!GetVolumePathNameW(target.parent_path().c_str(),volume,MAX_PATH)||
     !GetVolumeInformationW(volume,nullptr,0,nullptr,nullptr,nullptr,system,64))
   throw std::system_error(GetLastError(),std::system_category(),"Cannot identify desktop storage");
  if(_wcsicmp(system,L"NTFS")!=0)return false;
  // A competing creator or publication failure must never trigger a classic retry.
  create(target,{},CatalogFormat::GroupedSourceRetirement);
  return true;
 }
 // Returns a fully published, pending-initialization root. Manager performs the
 // existing origin-bound initialization. A retry never adopts an existing root.
 static Json create(const fs::path& input,const std::function<void(const char*,const fs::path&)>& observe={},CatalogFormat format=CatalogFormat::OriginBound){
  return publishCatalog(input,observe,format,nullptr);
 }
 // Explicit copy only. Pin the source under the same physical writer guard used
 // by Manager, without starting recovery, normalizing rows or saving the source.
 static Json migrateClassic(const fs::path& source,const fs::path& destination){
  return migrateClassicImpl(source,destination,nullptr);
 }
private:
 friend class RecoveryDataLease;
 static Json migrateClassicImpl(const fs::path& source,const fs::path& destination,HANDLE heldDirectory){
  const auto from=targetPath(source),to=targetPath(destination);
  if(from.parent_path()!=to.parent_path()||from==to)
   throw std::runtime_error("Choose a new sibling folder for the recovery profile.");
  Parent parent(from.parent_path());
  if(GetFileAttributesW(to.c_str())!=INVALID_FILE_ATTRIBUTES||GetLastError()!=ERROR_FILE_NOT_FOUND)
   throw std::runtime_error("Choose an unused destination for the migrated profile.");
  CatalogRootLease exclusion(from);
  Handle directory(CreateFileW(from.c_str(),FILE_LIST_DIRECTORY|FILE_READ_ATTRIBUTES|READ_CONTROL,
   FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,OPEN_EXISTING,FILE_FLAG_BACKUP_SEMANTICS|FILE_FLAG_OPEN_REPARSE_POINT,nullptr));
  if(!directory||str(Origin::physicalIdentity(directory.h),"OwnerSid")!=Origin::currentOwner())
   throw std::runtime_error("Open the original profile under its owning Windows account.");
  if(heldDirectory&&Origin::physicalIdentity(heldDirectory)!=Origin::physicalIdentity(directory.h))
   throw std::runtime_error("The open profile folder changed. Reopen Recovery Center.");
  Handle lease;std::unique_ptr<Child> parts,media;
  for(const auto& entry:fs::directory_iterator(from)){
   const auto name=entry.path().filename();
   const auto attributes=GetFileAttributesW(entry.path().c_str());
   if(name==L"media"){
    media=std::make_unique<Child>(pinPartial(entry.path(),true));continue;
   }
   if(name==L"parts"){
    parts=std::make_unique<Child>(pinPartial(entry.path(),true));continue;
   }
   if(attributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))
    throw std::runtime_error("This profile has additional storage or links. Keep the original profile.");
   if(name==L".udm-data-owner.lock"){
    if(heldDirectory)continue;
    lease.h=CreateFileW(entry.path().c_str(),GENERIC_READ,0,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
    if(!lease)throw std::runtime_error("Close UDM and Recovery Center before migration.");
   }else if(name!=L"state.json"&&name!=L"state.json.bak"&&name!=L"state.before-native.json")
    throw std::runtime_error("Additional profile files require separate recovery before migration.");
  }
  Handle input(CreateFileW((from/L"state.json").c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,
                           OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr));
  if(!input)throw std::runtime_error("Cannot pin the original catalog.");
  auto state=parseCatalogDocument(readPinnedCatalogText(input.h,32*1024*1024));
  if(validateCatalogFormat(state)!=CatalogFormat::Classic||readCatalogFormat(state)!=CatalogFormat::Classic)
   throw std::runtime_error("This operation requires a classic catalog.");
  Origin::inspect(from,state);
  for(auto it=state.begin();it!=state.end();++it)
   if(it.key().rfind("Root",0)==0||it.key().rfind("Restart",0)==0||
      ((it.key()=="HistoryRemovals"||it.key()=="DuplicateDecisions")&&!it.value().empty()))
    throw std::runtime_error("The source has recovery records. Keep the original profile.");
  const std::regex validId("[0-9a-f]{32}");
  std::set<std::string> ids;
  const auto temporary=str(state.at("Settings"),"TemporaryFolder");
  std::unique_ptr<Parent> externalParent;
  Child external;external.folder=true;external.name=L"parts";
  auto planJobParts=[&](Json& row){
    const auto id=str(row,"Id");
    const auto path=str(row,"PartsFolder");
    if(!path.empty()&&path!=utf8((from/L"parts"/wide(id)).wstring())){
     // UDM shares the configured temporary area among profiles. Only the
     // matching job is ours to inspect. Never enumerate unrelated siblings.
     if(temporary.empty())throw std::runtime_error("Missing temporary folder setting for saved partial files.");
     const auto storage=targetPath(fs::path(wide(temporary))/L"UDM-parts");
     if(path!=utf8((storage/wide(id)).wstring()))
      throw std::runtime_error("Saved parts do not match this job in the configured temporary folder.");
     if(!externalParent)externalParent=std::make_unique<Parent>(storage,false);
     planPartial(external,storage,to,row,true);
     return;
    }
    if(!parts)throw std::runtime_error("Missing partial download storage.");
    planPartial(*parts,from/L"parts",to,row);
  };
  Child remoteMedia;remoteMedia.folder=true;remoteMedia.name=L"media";
  std::unique_ptr<Parent> mediaParent;
  std::vector<Child> prepared;
  auto present=[](const Json& value,const char* key){return value.contains(key)&&!value.at(key).is_null();};
  for(auto& row:state.at("Downloads")){
   const auto id=str(row,"Id"),status=str(row,"Status");
   if(!row.is_object()||str(row,"FileName").empty()||safeName(str(row,"FileName"))!=str(row,"FileName")||
      !fs::path(wide(str(row,"Folder"))).is_absolute()||!std::regex_match(id,validId)||!ids.insert(id).second||
      (status!="Complete"&&status!="Paused")||(status=="Paused"&&num(row,"Received")<0)||
      !str(row,"RestartAttempt").empty()||(!(status=="Paused"&&num(row,"Received")>0)&&!str(row,"PartsFolder").empty())||
      !str(row,"ProtectedRequest").empty()||!str(row,"ReplacementOf").empty()||!str(row,"DuplicateOf").empty())
    throw std::runtime_error("Stop downloads and resolve pending recovery records before migration.");
   const bool retained=present(row,"RetainedMediaOutput");
   if(present(row,"Video")||present(row,"Audio")){
    const bool audioOnly=str(row,"MediaOutput")=="audio";
    if(status!="Paused"||yes(row,"LiveRecording")||yes(row,"ConfirmationPending")||!str(row,"PartsFolder").empty()||
       (audioOnly?(!present(row,"Audio")||present(row,"Video")):!present(row,"Video")))
     throw std::runtime_error("Only paused, confirmed browser media jobs can be copied.");
    validateSource(str(row,"SourceUrl"));
    const auto job=wide(id);
    const auto folder=targetPath(fs::path(wide(str(row,"MediaFolder"))));
    const auto destination=to/L"media"/job;
    const bool remote=folder!=from/L"media"/job;
    if(remote){
     if(temporary.empty()||folder!=fs::path(wide(temporary))/L"UDM-media"/job)
      throw std::runtime_error("The media workspace does not match the configured temporary folder.");
     if(!mediaParent)mediaParent=std::make_unique<Parent>(folder.parent_path(),false);
    }else if(!media)throw std::runtime_error("Missing media storage.");
    auto workspace=pinPartial(folder,true);
    if(remote&&str(Origin::physicalIdentity(workspace.file.h),"OwnerSid")!=Origin::currentOwner())
     throw std::runtime_error("External media workspace has a different owner.");
    const auto originalBinding=retained?retainedYouTubeOutputBinding(Job(row)):std::string{};
    const auto originalReceiptPath=retained?retainedMediaOutputPath(row):fs::path{};
    for(const char* kind:{"Video","Audio"})if(present(row,kind)){
     auto& track=row.at(kind);
     const auto trackId=str(track,"Id"),trackStatus=str(track,"Status");
     const auto leaf=kind[0]=='V'?"video.mp4":"audio.mp4";
     if(!std::regex_match(trackId,validId)||!ids.insert(trackId).second||str(track,"FileName")!=leaf||
        str(track,"Folder")!=utf8(folder.wstring())||present(track,"Video")||present(track,"Audio")||
        present(track,"RetainedMediaOutput")||!str(track,"MediaFolder").empty()||!str(track,"RestartAttempt").empty()||
        !str(track,"ProtectedRequest").empty()||num(track,"Received")<0)
      throw std::runtime_error("Invalid saved media track.");
     validateStream(str(track,"Url"));
     if(trackStatus=="Complete"){
      const auto size=num(track,"Size",-1);
      if(size<=0||!str(track,"PartsFolder").empty())throw std::runtime_error("Invalid completed track storage.");
      auto inputTrack=pinPartial(folder/wide(leaf),false,size,size);
      const auto digest=lower(str(track,"Sha256"));
      const auto observed=fileHash(inputTrack.file.h);
      if(!digest.empty()&&observed!=digest)throw std::runtime_error("Saved track hash mismatch.");
      track["Sha256"]=observed;
      workspace.nested.push_back(std::move(inputTrack));
     }else if(trackStatus=="Paused"||trackStatus=="Queued"){
      if(num(track,"Received")>0){
       const auto trackParts=folder/L"parts"/wide(trackId);
       if(str(track,"PartsFolder")!=utf8(trackParts.wstring()))
        throw std::runtime_error("The media track parts do not match its workspace.");
       Child tracks;tracks.folder=true;tracks.name=L"parts";
       auto pinnedParts=pinPartial(folder/L"parts",true);
       std::swap(tracks.file.h,pinnedParts.file.h);
       tracks.id=pinnedParts.id;
       planPartial(tracks,folder/L"parts",destination/L"parts",track);
       track["PartsFolder"]=utf8((destination/L"parts"/wide(trackId)).wstring());
       workspace.nested.push_back(std::move(tracks));
      }
      else if(!str(track,"PartsFolder").empty())throw std::runtime_error("Unexpected empty track storage.");
     }else throw std::runtime_error("Stop active media tracks before copying.");
     track["Folder"]=utf8(destination.wstring());
    }
    const auto partsPath=folder/L"parts";
    if(fs::exists(partsPath)){
     auto emptyParts=pinPartial(partsPath,true);
     const bool planned=std::any_of(workspace.nested.begin(),workspace.nested.end(),
       [](const Child& child){return child.folder&&child.name==L"parts";});
     if(!planned){exactChildren(emptyParts.file.h,{});workspace.nested.push_back(std::move(emptyParts));}
    }
    exactChildren(workspace.file.h,workspace.nested);
    if(retained){
     const auto& saved=row.at("RetainedMediaOutput");
     const auto path=originalReceiptPath;
     const auto size=num(saved,"Size",-1);
     const auto digest=lower(str(saved,"Sha256"));
     const auto expected=lower(str(row,"ExpectedSha256"));
     if(path.empty())throw std::runtime_error("Prepared media path is invalid.");
     if(path.parent_path()!=fs::path(wide(str(row,"Folder"))))throw std::runtime_error("Prepared media folder is invalid.");
     if(!str(saved,"Kind").empty()||!str(saved,"Container").empty())throw std::runtime_error("Prepared media kind is unsupported.");
     if(size<=0||digest.size()!=64||(!expected.empty()&&expected!=digest))throw std::runtime_error("Prepared media size or digest is invalid.");
     if(str(saved,"Binding")!=originalBinding)throw std::runtime_error("Prepared media selection changed.");
     Parent outputParent(targetPath(path).parent_path(),false);
     auto pinned=pinPartial(path,false,size,size);
     if(fileHash(pinned.file.h)!=digest)throw std::runtime_error("Prepared media hash mismatch.");
     prepared.push_back(std::move(pinned));
     row["RetainedMediaOutput"]["Path"]=utf8((to/L"prepared"/path.filename()).wstring());
    }
    row["MediaFolder"]=utf8(destination.wstring());
    (remote?remoteMedia:*media).nested.push_back(std::move(workspace));
    continue;
   }
   if(retained||!str(row,"MediaFolder").empty())throw std::runtime_error("Unsupported media storage.");
   if(status=="Paused"&&num(row,"Received")>0)planJobParts(row);
  }
  if(media){
   if(media->nested.empty())throw std::runtime_error("Unaccounted media storage.");
   exactChildren(media->file.h,media->nested);
  }
  if(state.contains("Projects")&&!state.at("Projects").is_array())
   throw std::runtime_error("The project list is not valid.");
  for(const auto& queue:state.at("Queues"))if(!queue.is_object()||str(queue,"Name").empty()||yes(queue,"Running"))
   throw std::runtime_error("Stop all queues before migrating the profile.");
  if(parts){
   if(parts->nested.empty())throw std::runtime_error("Unaccounted partial storage.");
   exactChildren(parts->file.h,parts->nested);
  }
  // Reusing the same ids under a shared TemporaryFolder would let a later
  // retry or a newly started paused job touch the original profile's files.
  if(!temporary.empty())state["Settings"]["TemporaryFolder"]="";
  auto result=publishCatalog(to,{},CatalogFormat::GroupedSourceRetirement,&state,parts.get(),
                             external.nested.empty()?nullptr:&external,media.get(),remoteMedia.nested.empty()?nullptr:&remoteMedia,
                             prepared.empty()?nullptr:&prepared);
  result["mediaDownloads"]=(media?media->nested.size():0)+remoteMedia.nested.size();
  result["preparedOutputs"]=prepared.size();
  result["externalPartialDownloads"]=external.nested.size();
  result["partialDownloads"]=(parts?parts->nested.size():0)+external.nested.size();
  result["downloads"]=state.at("Downloads").size();
  return result;
 }
private:
 static Json publishCatalog(const fs::path& input,const std::function<void(const char*,const fs::path&)>& observe,
                            CatalogFormat format,const Json* classic,const Child* parts=nullptr,const Child* external=nullptr,
                            const Child* media=nullptr,const Child* remoteMedia=nullptr,
                            const std::vector<Child>* prepared=nullptr){
  if(format!=CatalogFormat::OriginBound&&format!=CatalogFormat::ImmutableRestart&&format!=CatalogFormat::ResolvedRestart&&format!=CatalogFormat::RetiredRestart&&format!=CatalogFormat::GroupedRestart&&format!=CatalogFormat::GroupedSourceRetirement)throw std::runtime_error("Fresh root creation requires an explicitly supported physical-root protocol.");
  const auto target=targetPath(input);Parent parent(target.parent_path());const auto owner=Origin::currentOwner();const auto stage=parent.path/(L".udm-new-root-"+wide(guid())+L".stage");auto directory=createDirectory(parent.handle(),stage.filename().wstring(),owner);const auto identity=Origin::physicalIdentity(directory.h);if(str(identity,"OwnerSid")!=owner)throw std::runtime_error("The created stage has a different owner. Stage preserved.");
  auto notify=[&](const char* phase,const fs::path& location){if(observe)observe(phase,location);};notify("fresh-stage-created",stage);
  const auto nonce=guid();auto settings=defaultSettings();settings["IdmCategoryDefaults"]=true;settings["Parallel"]=4;
  Json state={{"Schema",static_cast<int>(format)},{"RootProtocol",1},{"RootOrigin",nonce},{"Settings",settings},{"Downloads",Json::array()},{"Queues",Json::array({defaultQueue()})},{"Projects",Json::array()},{"QuotaStart",date()},{"QuotaBytes",0}};
  if(classic){
   state=*classic;state["Schema"]=static_cast<int>(format);state["RootProtocol"]=1;state["RootOrigin"]=nonce;
  }
  if(format>=CatalogFormat::ImmutableRestart){state["RestartProtocol"]=format>=CatalogFormat::ResolvedRestart?static_cast<int>(format)-4:1;state["RestartAcceptancePreparations"]=Json::object();}if(format>=CatalogFormat::ResolvedRestart)state["RestartInventoryResolutions"]=Json::object();if(format>=CatalogFormat::RetiredRestart){state["RestartSourceRetirements"]=Json::object();state["RestartRetiredSources"]=Json::object();}
  if(format>=CatalogFormat::GroupedRestart)state["RestartGroupedInventoryResolutions"]=Json::object();if(format==CatalogFormat::GroupedSourceRetirement){state["RestartGroupedSourceRetirements"]=Json::object();state["RestartGroupedRetiredSources"]=Json::object();}
  const auto serialized=state.dump();
  if(serialized.size()>32*1024*1024)throw std::runtime_error("The new profile exceeds the supported catalog size.");
  std::vector<Child> children;children.push_back(child(directory.h,L"state.json",serialized,owner));notify("fresh-catalog-flushed",stage);
  Json origin=identity;origin["Schema"]=1;origin["Kind"]=classic?"UDM classic migration":"UDM origin-bound root";origin["Nonce"]=nonce;origin["SecurityPolicy"]=1;origin["InitialCatalogSha256"]=fileHash(children.front().file.h);
  if(format>=CatalogFormat::ImmutableRestart){origin["CatalogSchema"]=static_cast<int>(format);origin["RestartProtocol"]=format>=CatalogFormat::ResolvedRestart?static_cast<int>(format)-4:1;}
  children.push_back(child(directory.h,L".udm-root-origin.json",origin.dump(),owner));notify("fresh-origin-flushed",stage);
  Json features=Json::array({"origin-bound-root-v1"});if(format>=CatalogFormat::ImmutableRestart)features.push_back("immutable-restart-acceptance-v1");if(format>=CatalogFormat::ResolvedRestart)features.push_back("restart-inventory-resolution-v1");if(format>=CatalogFormat::RetiredRestart)features.push_back("restart-source-retirement-v1");if(format>=CatalogFormat::GroupedRestart)features.push_back("restart-grouped-inventory-resolution-v1");if(format==CatalogFormat::GroupedSourceRetirement)features.push_back("restart-grouped-source-retirement-v1");children.push_back(child(directory.h,L".udm-catalog-compatibility.json",Json{{"Schema",1},{"MinimumCatalogSchema",static_cast<int>(format)},{"RequiredFeatures",features}}.dump(),owner));notify("fresh-compatibility-flushed",stage);
  if(parts)children.push_back(copyPartial(directory.h,*parts,owner,external));
  else if(external)children.push_back(copyPartial(directory.h,*external,owner));
  if(media)children.push_back(copyPartial(directory.h,*media,owner,remoteMedia));
  else if(remoteMedia)children.push_back(copyPartial(directory.h,*remoteMedia,owner));
  if(prepared){
   Child output;output.folder=true;output.name=L"prepared";
   auto folder=createDirectory(directory.h,output.name,owner);output.id=id(folder.h);
   for(const auto& source:*prepared)output.nested.push_back(copyPartial(folder.h,source,owner));
   exactChildren(folder.h,output.nested);
   children.push_back(std::move(output));
  }
  Origin::setAcl(directory.h,Origin::securityPolicy(owner,false));notify("fresh-stage-sealed",stage);exactChildren(directory.h,children);
  for(auto& c:children){if(c.folder)continue;if(!CloseHandle(c.file.h))throw std::runtime_error("Cannot retire a fresh-root writer. Stage preserved.");c.file.h=INVALID_HANDLE_VALUE;}notify("fresh-writers-retired",stage);exactChildren(directory.h,children);
  publish(directory.h,parent.handle(),target.filename().wstring(),target,[&]{notify("fresh-root-publication-busy",stage);exactChildren(directory.h,children);if(Origin::physicalIdentity(directory.h)!=identity||!Origin::aclMatches(directory.h,Origin::securityPolicy(owner,false)))throw std::runtime_error("The original sealed root changed while publication was busy. Stage preserved.");});notify("fresh-root-published",target);
  // Original directory handle still excludes namespace retirement. Reopen each
  // child via that capability, then validate both object identity and raw bytes.
  std::vector<Handle> pins;for(const auto& c:children){if(c.folder){verifyPartial(directory.h,c);continue;}auto pin=Origin::nativeOpen(directory.h,c.name,GENERIC_READ,false,1);if(!Origin::same(id(pin.h),c.id)||readPinnedCatalogText(pin.h,c.bytes.size())!=c.bytes)throw std::runtime_error("Published root contents changed. Root preserved for inspection.");pins.push_back(std::move(pin));}
  if(Origin::physicalIdentity(directory.h)!=identity)throw std::runtime_error("Published physical root identity changed.");notify("fresh-root-verified",target);
  return {{"path",utf8(target.wstring())},{"RootOrigin",nonce},{"DirectoryId",str(identity,"DirectoryId")},{"published",true},{"initialized",false}};
 }
};
}
