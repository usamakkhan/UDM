// Diagnostic-only import observer for this process's unchanged MFC application.
// Calls the original function with identical arguments and preserves its result
// and LastError. No other process, installation, or system policy is modified.
#include "Core.hpp"
#include "Version.hpp"
#include <shlobj.h>
#include <shlwapi.h>
#include <cstdio>
#include <fstream>
#include <atomic>
#include <mutex>
#include <cstring>
extern "C" int WINAPI wWinMain(HINSTANCE,HINSTANCE,PWSTR,int);
using namespace udm;
namespace {
using Flush = BOOL (WINAPI*)(HANDLE);
struct Probe {
 Flush original=nullptr;
 void** slot=nullptr;
 std::wstring token;
 std::mutex mutex;
 Json records=Json::array();
 std::atomic_uint active{0},dropped{0};
 uintptr_t imageBase=0;size_t imageBytes=0;
 bool installed=false,restored=false;
};
// Deliberately lives until process destruction, including an already-entered
// original call finishing while the final diagnostic gate is being released.
Probe* probe=nullptr;
BOOL WINAPI observedFlush(HANDLE file) noexcept {
 const auto incoming=GetLastError();
 auto* state=probe;
 wchar_t path[32768]{};
 const auto size=GetFinalPathNameByHandleW(file,path,32768,FILE_NAME_NORMALIZED);
 const bool owned=size>0&&size<32768&&std::wstring_view(path,size).find(state->token)!=std::wstring_view::npos;
 if(!owned){SetLastError(incoming);return state->original(file);}
 BY_HANDLE_FILE_INFORMATION identity{};const bool identified=GetFileInformationByHandle(file,&identity)!=FALSE;
 void* frames[20]{};const auto frameCount=CaptureStackBackTrace(0,20,frames,nullptr);
 ++state->active;
 LARGE_INTEGER begin{},end{};
 QueryPerformanceCounter(&begin);
 SetLastError(incoming);
 const auto result=state->original(file);
 const auto error=GetLastError();
 QueryPerformanceCounter(&end);
 try {
  Json row={{"api","FlushFileBuffers"},{"begin",begin.QuadPart},{"end",end.QuadPart},
   {"tid",GetCurrentThreadId()},{"path",fs::path(path).u8string()},
   {"handle",reinterpret_cast<uintptr_t>(file)},{"ok",result!=FALSE},
   {"error",result?0:error},{"preservedLastError",error},{"identityKnown",identified}};
  if(identified)row["fileIdentity"]={{"volumeSerial",identity.dwVolumeSerialNumber},{"indexHigh",identity.nFileIndexHigh},{"indexLow",identity.nFileIndexLow}};
  row["ownStackRvas"]=Json::array();for(USHORT i=0;i<frameCount;++i){const auto pc=reinterpret_cast<uintptr_t>(frames[i]);if(pc>=state->imageBase&&pc-state->imageBase<state->imageBytes)row["ownStackRvas"].push_back(pc-state->imageBase);}
  std::lock_guard lock(state->mutex);
  if(state->records.size()<256)state->records.push_back(std::move(row));else ++state->dropped;
 }catch(...){++state->dropped;}
 --state->active;
 SetLastError(error);
 return result;
}
void changeSlot(Probe& state,void* expected,void* replacement){
 DWORD old=0;
 if(!VirtualProtect(state.slot,sizeof(void*),PAGE_READWRITE,&old))throw std::runtime_error("Cannot write own import slot");
 const auto previous=InterlockedCompareExchangePointer(state.slot,replacement,expected);
 DWORD ignored=0;
 const auto restored=VirtualProtect(state.slot,sizeof(void*),old,&ignored)!=FALSE;
 if(previous!=expected||!restored)throw std::runtime_error("Own import slot identity/protection changed");
}
void install(Probe& state){
 auto* base=reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr));
 auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(base);
 if(dos->e_magic!=IMAGE_DOS_SIGNATURE)throw std::runtime_error("Own image header");
 auto* nt=reinterpret_cast<IMAGE_NT_HEADERS64*>(base+dos->e_lfanew);
 if(nt->Signature!=IMAGE_NT_SIGNATURE||nt->OptionalHeader.Magic!=IMAGE_NT_OPTIONAL_HDR64_MAGIC)throw std::runtime_error("Own image architecture");
 state.imageBase=reinterpret_cast<uintptr_t>(base);state.imageBytes=nt->OptionalHeader.SizeOfImage;
 const auto imports=nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
 if(!imports.VirtualAddress||imports.VirtualAddress+imports.Size>nt->OptionalHeader.SizeOfImage)throw std::runtime_error("Own import directory");
 auto* entries=reinterpret_cast<IMAGE_IMPORT_DESCRIPTOR*>(base+imports.VirtualAddress);
 for(size_t n=0;n<imports.Size/sizeof(IMAGE_IMPORT_DESCRIPTOR)&&entries[n].Name;++n){
  if(!entries[n].OriginalFirstThunk)continue;
  auto* names=reinterpret_cast<IMAGE_THUNK_DATA64*>(base+entries[n].OriginalFirstThunk);
  auto* addresses=reinterpret_cast<IMAGE_THUNK_DATA64*>(base+entries[n].FirstThunk);
  for(size_t i=0;names[i].u1.AddressOfData;++i){
   if(IMAGE_SNAP_BY_ORDINAL64(names[i].u1.Ordinal))continue;
   auto* name=reinterpret_cast<IMAGE_IMPORT_BY_NAME*>(base+names[i].u1.AddressOfData);
   if(std::strcmp(reinterpret_cast<const char*>(name->Name),"FlushFileBuffers"))continue;
   if(state.slot)throw std::runtime_error("Duplicate own flush import");
   state.slot=reinterpret_cast<void**>(&addresses[i].u1.Function);
  }
 }
 const auto original=GetProcAddress(GetModuleHandleW(L"kernel32.dll"),"FlushFileBuffers");
 if(!state.slot||*state.slot!=reinterpret_cast<void*>(original))throw std::runtime_error("Own flush import does not match Windows");
 state.original=reinterpret_cast<Flush>(original);
 changeSlot(state,reinterpret_cast<void*>(original),reinterpret_cast<void*>(&observedFlush));
 state.installed=true;
}
}
int wmain(){try{
 if(IsUserAnAdmin())return 2;
 wchar_t value[32768]{},token[80]{};
 const auto length=GetEnvironmentVariableW(L"UDM_IO_OBSERVER_REPORT",value,32768);
 const auto tokenLength=GetEnvironmentVariableW(L"UDM_IO_OBSERVER_TOKEN",token,80);
 if(!length||length>=32768||tokenLength!=32)return 3;
 for(unsigned i=0;i<tokenLength;++i)if(!((token[i]>=L'0'&&token[i]<=L'9')||(token[i]>=L'a'&&token[i]<=L'f')))return 3;
 const auto report=fs::absolute(value),root=report.parent_path();
 if(report.filename()!=L"app-return.json"||!fs::exists(root/L".udm-app-observer")||fs::exists(report))return 4;
 probe=new Probe;probe->token=std::wstring(token,tokenLength);install(*probe);
 puts("READY");fflush(stdout);
 if(getchar()!='\n'){changeSlot(*probe,reinterpret_cast<void*>(&observedFlush),reinterpret_cast<void*>(probe->original));return 5;}
 LARGE_INTEGER begin{},end{};QueryPerformanceCounter(&begin);
 const auto code=wWinMain(GetModuleHandleW(nullptr),nullptr,PathGetArgsW(GetCommandLineW()),SW_HIDE);
 QueryPerformanceCounter(&end);
 changeSlot(*probe,reinterpret_cast<void*>(&observedFlush),reinterpret_cast<void*>(probe->original));probe->restored=true;
 Json observations;
 {std::lock_guard lock(probe->mutex);observations={{"records",probe->records},{"dropped",probe->dropped.load()},
  {"activeCalls",probe->active.load()},{"hookInstalled",probe->installed},{"hookRestored",probe->restored},
  {"scope","Owned nonce-tagged FlushFileBuffers imports during MFC entry; no NtFlush hook or CRT teardown call coverage"}};}
 {std::ofstream output(report,std::ios::binary);if(!output)return 7;
  output<<Json{{"passed",code==0},{"exitCode",code},{"compiledVersion",UDM_VERSION_STRING},
   {"appEntryCounter",begin.QuadPart},{"appReturnedCounter",end.QuadPart},
   {"nativeObservations",observations},{"scope","MFC entry and ExitInstance; full process exit independently observed by controller"}}.dump(2);
 }
 puts("DONE");fflush(stdout);if(getchar()!='\n')return 6;
 return code;
}catch(const std::exception& e){fprintf(stderr,"Observer: %s\n",e.what());return 8;}}
