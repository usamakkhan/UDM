#pragma once
// Staged POST bodies. A captured form body above MaxBrowserPostBytes cannot ride inside one
// pipe frame or the 32 MB catalog, so the browser sends it in base64 chunks (post-body-begin,
// post-body-chunk, post-body-finish; each frame stays under BrowserRequestMessageLimit). The
// desktop appends the chunks to <root>/requests/<token>.part, verifies the declared size and
// SHA-256, seals the bytes DPAPI-protected as <token>.bin and hands back a small reference
// {bodyFile, bodySize, bodySha256} that the download record stores in place of the bytes.
// Bytes are never interpreted as text, so binary and non-UTF-8 producers round-trip exactly.
// Body files are pruned when no record references them; abandoned stagings expire.
#include "Core.hpp"
#include "PostBodyReferences.hpp"
#include "CatalogAdmissionRegistry.hpp"
#include <wincrypt.h>
#include <bcrypt.h>
#include <fstream>
#include <regex>
#include <set>
namespace udm {
enum class StagedPostPhase {Receiving,Sealing,Sealed};
struct StagedPostBody{fs::path root;size_t size=0,received=0;std::string sha256,contentType;i64 started=0;StagedPostPhase phase=StagedPostPhase::Receiving;};
inline std::mutex& stagedPostMutex(){static std::mutex value;return value;}
inline std::map<std::string,StagedPostBody>& stagedPostBodies(){static std::map<std::string,StagedPostBody> value;return value;}
inline std::map<fs::path,std::set<std::string>>& adoptedPostBodies(){static std::map<fs::path,std::set<std::string>> value;return value;}
inline Json stagedPostRequest(const std::string& token,const StagedPostBody& row){return {{"method","POST"},{"contentType",row.contentType},{"bodyFile",token},{"bodySize",row.size},{"bodySha256",row.sha256}};}
inline bool postBodyToken(const std::string& value){return std::regex_match(value,std::regex("[0-9a-f]{32}"));}
inline fs::path postBodyPath(const fs::path& root,const std::string& token,const wchar_t* extension){return root/L"requests"/(wide(token)+extension);}
inline std::string sha256Hex(const Bytes& data){
 BCRYPT_ALG_HANDLE algorithm=nullptr;BCRYPT_HASH_HANDLE hash=nullptr;if(BCryptOpenAlgorithmProvider(&algorithm,BCRYPT_SHA256_ALGORITHM,nullptr,0)<0)throw std::runtime_error("Cannot initialize SHA-256.");
 unsigned char digest[32]{};bool ok=BCryptCreateHash(algorithm,&hash,nullptr,0,nullptr,0,0)>=0&&(data.empty()||BCryptHashData(hash,(PUCHAR)data.data(),(ULONG)data.size(),0)>=0)&&BCryptFinishHash(hash,digest,32,0)>=0;
 if(hash)BCryptDestroyHash(hash);BCryptCloseAlgorithmProvider(algorithm,0);if(!ok)throw std::runtime_error("SHA-256 failed.");
 static const char* hex="0123456789abcdef";std::string text;for(auto b:digest){text+=hex[b>>4];text+=hex[b&15];}return text;
}
inline Bytes protectBytes(const Bytes& data){DATA_BLOB in{(DWORD)data.size(),(BYTE*)data.data()},out{};if(!CryptProtectData(&in,L"UDM",nullptr,nullptr,nullptr,CRYPTPROTECT_UI_FORBIDDEN,&out))throw std::runtime_error("Cannot protect the form body.");Bytes result(out.pbData,out.pbData+out.cbData);LocalFree(out.pbData);return result;}
inline Bytes unprotectBytes(const Bytes& data){DATA_BLOB in{(DWORD)data.size(),(BYTE*)data.data()},out{};if(!CryptUnprotectData(&in,nullptr,nullptr,nullptr,nullptr,CRYPTPROTECT_UI_FORBIDDEN,&out))throw std::runtime_error("The stored form body cannot be read by this Windows account.");Bytes result(out.pbData,out.pbData+out.cbData);LocalFree(out.pbData);return result;}
inline std::string newPostBodyToken(){unsigned char raw[16]{};if(BCryptGenRandom(nullptr,raw,sizeof(raw),BCRYPT_USE_SYSTEM_PREFERRED_RNG)<0)throw std::runtime_error("Cannot create a form body token.");static const char* hex="0123456789abcdef";std::string text;for(auto b:raw){text+=hex[b>>4];text+=hex[b&15];}return text;}
inline std::mutex& postBodyProofMutex(){static std::mutex value;return value;}
inline std::map<fs::path,std::set<std::string>>& publishedPostBodyClaims(){static std::map<fs::path,std::set<std::string>> value;return value;}
struct PostBodySignature{size_t size;std::string sha256;};
inline std::map<fs::path,std::map<std::string,PostBodySignature>>& sealedPostBodySignatures(){static std::map<fs::path,std::map<std::string,PostBodySignature>> value;return value;}

// Caller holds stagedPostMutex. No proof writer holds its mutex while waiting
// for staging, so body IO never blocks a catalog publication acknowledgement.
inline void drainPublishedPostBodyClaims(){std::lock_guard proof(postBodyProofMutex());for(auto root=publishedPostBodyClaims().begin();root!=publishedPostBodyClaims().end();){for(auto token=root->second.begin();token!=root->second.end();){auto i=stagedPostBodies().find(*token);if(i!=stagedPostBodies().end()&&i->second.root==root->first&&i->second.phase!=StagedPostPhase::Sealed){++token;continue;}adoptedPostBodies()[root->first].insert(*token);auto signatures=sealedPostBodySignatures().find(root->first);if(signatures!=sealedPostBodySignatures().end()){signatures->second.erase(*token);if(signatures->second.empty())sealedPostBodySignatures().erase(signatures);}if(i!=stagedPostBodies().end()&&i->second.root==root->first)stagedPostBodies().erase(i);token=root->second.erase(token);}if(root->second.empty())root=publishedPostBodyClaims().erase(root);else ++root;}}
// Native-only provenance for cheap exact-snapshot lease handoff. Tokens are
// opaque; proof is protected and bound to this root and exact encrypted owner.
inline Json stagedPostBodyHint(const fs::path& root,const Json& request,const std::string& owner){if(!request.contains("bodyFile"))return Json();const auto token=str(request,"bodyFile");Json proof={{"schema",1},{"role","post-body-reference"},{"root",utf8(root.wstring())},{"token",token},{"size",num(request,"bodySize")},{"sha256",str(request,"bodySha256")},{"binding",sha256Hex(Bytes(owner.begin(),owner.end()))}};return {{"token",token},{"proof",protect(proof.dump())}};}
inline void expireStagedPostBodies(i64 now){ // caller holds stagedPostMutex
 auto& rows=stagedPostBodies();for(auto it=rows.begin();it!=rows.end();){if(it->second.phase!=StagedPostPhase::Sealing&&now-it->second.started>3600LL*1000){ // epoch() is in milliseconds
  std::error_code ec;if(it->second.phase==StagedPostPhase::Sealed){std::lock_guard proof(postBodyProofMutex());auto root=sealedPostBodySignatures().find(it->second.root);if(root!=sealedPostBodySignatures().end()){root->second.erase(it->first);if(root->second.empty())sealedPostBodySignatures().erase(root);}}if(it->second.phase==StagedPostPhase::Receiving)fs::remove(postBodyPath(it->second.root,it->first,L".part"),ec);it=rows.erase(it);}else ++it;}
}
inline Json beginStagedPostBody(Manager& m,const Json& message){
 if(!message.is_object()||!message.contains("size")||!message["size"].is_number_integer())throw std::runtime_error("Invalid staged form body size.");
 const auto size=message["size"].get<i64>();if(size<=(i64)MaxBrowserPostBytes||size>(i64)MaxStagedPostBytes)throw std::runtime_error("Staged form bodies must be larger than the inline limit and at most 64 MiB.");
 const auto sha=str(message,"sha256"),type=str(message,"contentType");
 if(!std::regex_match(sha,std::regex("[0-9a-f]{64}"))||type.empty()||type.size()>256||std::any_of(type.begin(),type.end(),[](unsigned char c){return c<32||c==127;}))throw std::runtime_error("Invalid staged form body description.");
 const auto token=newPostBodyToken();fs::create_directories(m.root/L"requests");
 std::lock_guard<std::mutex> lock(stagedPostMutex());drainPublishedPostBodyClaims();const auto now=epoch();expireStagedPostBodies(now);
 if(stagedPostBodies().size()>=8)throw std::runtime_error("Too many form bodies are being staged.");
 {Handle part(CreateFileW(postBodyPath(m.root,token,L".part").c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr));if(!part)throw std::runtime_error("Cannot stage the form body.");}
 stagedPostBodies()[token]={m.root,(size_t)size,0,sha,type,now};
 return {{"ok",true},{"bodyToken",token},{"chunkBytes",(i64)PostBodyChunkBytes}};
}
inline Json appendStagedPostBody(Manager& m,const Json& message,const std::function<void(const char*)>& observe={}){
 const auto token=str(message,"bodyToken");std::lock_guard<std::mutex> lock(stagedPostMutex());auto& rows=stagedPostBodies();auto it=rows.find(token);
 if(it==rows.end()||it->second.root!=m.root)throw std::runtime_error("Unknown form body token.");auto& row=it->second;
 if(row.phase!=StagedPostPhase::Receiving)throw std::runtime_error("The form body no longer accepts chunks.");
 if(!message.contains("offset")||!message["offset"].is_number_integer()||message["offset"].get<i64>()!=(i64)row.received)throw std::runtime_error("Form body chunks must arrive in order.");
 const auto encoded=str(message,"data");if(encoded.empty()||encoded.size()>((PostBodyChunkBytes+2)/3)*4)throw std::runtime_error("Invalid form body chunk.");
 const auto data=unb64(encoded);if(data.empty()||data.size()>PostBodyChunkBytes||b64(data)!=encoded||row.received+data.size()>row.size)throw std::runtime_error("Invalid form body chunk.");
 std::ofstream part(postBodyPath(row.root,token,L".part"),std::ios::binary|std::ios::app);if(!part||!part.write((const char*)data.data(),(std::streamsize)data.size()))throw std::runtime_error("Cannot stage the form body.");part.close();
 row.received+=data.size();row.started=epoch();if(observe)observe("chunk-written");drainPublishedPostBodyClaims();return {{"ok",true},{"received",(i64)row.received}};
}
// The transient lease survives sealing and the gap before native preparation.
// Publication, not the finish reply, transfers that lease to catalog ownership.
inline Json finishStagedPostBody(Manager& m,const Json& message,const std::function<void(const char*)>& observe={}){
 const auto token=str(message,"bodyToken");StagedPostBody row;
 {std::lock_guard<std::mutex> lock(stagedPostMutex());auto& rows=stagedPostBodies();auto it=rows.find(token);
  if(it==rows.end()||it->second.root!=m.root)throw std::runtime_error("Unknown form body token.");
  if(it->second.phase==StagedPostPhase::Sealed)return {{"ok",true},{"request",stagedPostRequest(token,it->second)}};
  if(it->second.phase==StagedPostPhase::Sealing)throw std::runtime_error("The form body is being finalized. Wait before retrying.");
  if(it->second.received!=it->second.size)throw std::runtime_error("The form body is incomplete.");
  it->second.phase=StagedPostPhase::Sealing;row=it->second;
 }
 const auto part=postBodyPath(row.root,token,L".part"),sealed=postBodyPath(row.root,token,L".bin"),temporary=postBodyPath(row.root,token,L".tmp");
 bool published=false,createdTemporary=false,invalidBody=false;
 const auto markSealed=[&]{std::lock_guard<std::mutex> lock(stagedPostMutex());auto i=stagedPostBodies().find(token);if(i==stagedPostBodies().end()){if(adoptedPostBodies()[row.root].count(token))return;throw std::runtime_error("The form body lease changed during finalization.");}if(i->second.root!=row.root)throw std::runtime_error("The form body lease changed during finalization.");i->second.phase=StagedPostPhase::Sealed;i->second.started=epoch();{std::lock_guard proof(postBodyProofMutex());sealedPostBodySignatures()[row.root].insert_or_assign(token,PostBodySignature{row.size,row.sha256});}drainPublishedPostBodyClaims();};
 try{
  if(observe)observe("seal-started");const auto text=readText(part,MaxStagedPostBytes);Bytes data(text.begin(),text.end());
  if(data.size()!=row.size||sha256Hex(data)!=row.sha256){invalidBody=true;throw std::runtime_error("The form body does not match its checksum.");}
  const auto stored=protectBytes(data);
  {Handle out(CreateFileW(temporary.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr));if(!out)throw std::runtime_error("Cannot reserve the form body temporary file.");createdTemporary=true;DWORD written=0;
   if(!WriteFile(out.h,stored.data(),static_cast<DWORD>(stored.size()),&written,nullptr)||written!=stored.size())throw std::runtime_error("Cannot store the form body.");
   if(observe)observe("seal-written");if(!FlushFileBuffers(out.h))throw std::runtime_error("Cannot flush the form body.");if(observe)observe("seal-flushed");
  }
  if(!MoveFileExW(temporary.c_str(),sealed.c_str(),MOVEFILE_WRITE_THROUGH))throw std::runtime_error("Cannot publish the sealed form body.");published=true;
  if(observe)observe("seal-published");markSealed();std::error_code ec;fs::remove(part,ec);
 }catch(...){
  std::error_code ec;if(published){try{markSealed();}catch(...){}fs::remove(part,ec);}else{
   {std::lock_guard<std::mutex> lock(stagedPostMutex());auto i=stagedPostBodies().find(token);if(i!=stagedPostBodies().end()&&i->second.root==row.root){if(invalidBody)stagedPostBodies().erase(i);else{i->second.phase=StagedPostPhase::Receiving;i->second.started=epoch();}}}
   if(invalidBody)fs::remove(part,ec);
  }
  if(createdTemporary)fs::remove(temporary,ec);throw;
 }
 return {{"ok",true},{"request",stagedPostRequest(token,row)}};
}
// Only a successfully published exact snapshot may retire unclaimed sealed
// leases. This hook is infallible and performs no file IO or Manager locking.
inline void adoptStagedPostBodies(const fs::path& root,const Json& snapshot)noexcept{try{
 std::map<std::string,PostBodySignature> pending;{std::lock_guard proof(postBodyProofMutex());auto i=sealedPostBodySignatures().find(root);if(i==sealedPostBodySignatures().end())return;pending=i->second;}
 if(pending.empty())return;std::set<std::string> accepted;
 const auto inspect=[&](const Json& hint,const std::string& owner){if(!hint.is_object())return;const auto t=str(hint,"token");const auto i=pending.find(t);if(i==pending.end()||owner.empty())return;try{const auto value=Json::parse(reveal(str(hint,"proof")));if(num(value,"schema")==1&&str(value,"role")=="post-body-reference"&&str(value,"root")==utf8(root.wstring())&&str(value,"token")==t&&num(value,"size")==static_cast<i64>(i->second.size)&&str(value,"sha256")==i->second.sha256&&str(value,"binding")==sha256Hex(Bytes(owner.begin(),owner.end())))accepted.insert(t);}catch(...) {}};
 std::vector<const Json*> jobs;if(snapshot.contains("Downloads")&&snapshot.at("Downloads").is_array())for(const auto& row:snapshot.at("Downloads"))jobs.push_back(&row);while(!jobs.empty()){const auto* row=jobs.back();jobs.pop_back();if(!row->is_object())continue;if(row->contains("StagedPostBody"))inspect(row->at("StagedPostBody"),str(*row,"ProtectedRequest"));for(const auto* key:{"Video","Audio"})if(row->contains(key)&&row->at(key).is_object())jobs.push_back(&row->at(key));}
 if(snapshot.contains("BrowserCaptures")&&snapshot.at("BrowserCaptures").is_object())for(const auto& row:snapshot.at("BrowserCaptures"))if((str(row,"status")=="prepared"||str(row,"status")=="review")&&row.contains("stagedBody"))inspect(row.at("stagedBody"),str(row,"request"));
 if(accepted.empty())return;{std::lock_guard proof(postBodyProofMutex());auto& claims=publishedPostBodyClaims()[root];claims.insert(accepted.begin(),accepted.end());}
 std::unique_lock lock(stagedPostMutex(),std::try_to_lock);if(lock.owns_lock())drainPublishedPostBodyClaims();
}catch(...) {/* Retain transient ownership if acknowledgement cannot be recorded. */}}
// Resolves a stored reference to its bytes, verifying size and checksum; a missing or damaged file asks for recapture.
inline Bytes readStagedPostBody(const Manager& m,const Json& request){
 const auto token=str(request,"bodyFile");if(!postBodyToken(token))throw std::runtime_error("Invalid staged form download body.");
 const auto path=postBodyPath(m.root,token,L".bin");if(!fs::exists(path))throw std::runtime_error("The stored form body is missing. Submit the download form again in your browser.");
 const auto stored=readText(path,MaxStagedPostBytes+65536);auto data=unprotectBytes(Bytes(stored.begin(),stored.end()));
 if((i64)data.size()!=num(request,"bodySize")||sha256Hex(data)!=str(request,"bodySha256"))throw std::runtime_error("The stored form body is damaged. Submit the download form again in your browser.");
 return data;
}
// Collection and deletion share the model lock so a new prepared request
// cannot publish between the reference inventory and removal. Moving this IO
// outside an outer caller's lock requires a separate conditional cleanup lease.
inline void pruneStagedPostBodies(Manager& m)noexcept{try{
 Lock model(m.mutex);const auto directory=m.root/L"requests";const auto attributes=GetFileAttributesW(directory.c_str());if(attributes==INVALID_FILE_ATTRIBUTES||!(attributes&FILE_ATTRIBUTE_DIRECTORY)||(attributes&FILE_ATTRIBUTE_REPARSE_POINT))return;
 PostBodyReferences refs;refs.snapshot(m.snapshot());CatalogAdmissionRegistry::retainPostBodyReferences(m,refs);
 std::lock_guard<std::mutex> staging(stagedPostMutex());drainPublishedPostBodyClaims();expireStagedPostBodies(epoch());auto& adopted=adoptedPostBodies()[m.root];adopted.insert(refs.tokens.begin(),refs.tokens.end());std::error_code ec;
 for(const auto& entry:fs::directory_iterator(directory,ec)){
  const auto attributes=GetFileAttributesW(entry.path().c_str());if(attributes==INVALID_FILE_ATTRIBUTES||(attributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT)))continue;
  const auto name=utf8(entry.path().filename().wstring());const auto dot=name.find('.');const auto token=name.substr(0,dot),extension=dot==std::string::npos?std::string():name.substr(dot);if(!postBodyToken(token)||(extension!=".bin"&&extension!=".part"&&extension!=".tmp"))continue;
  auto active=stagedPostBodies().find(token);if(active!=stagedPostBodies().end()&&active->second.root==m.root)continue;
  if(refs.tokens.count(token)||(extension==".bin"&&refs.uncertain))continue;
  const auto stamp=entry.last_write_time(ec);if(ec){ec.clear();continue;}const bool old=fs::file_time_type::clock::now()-stamp>std::chrono::hours(1);
  if(extension==".bin"&&!adopted.count(token)&&!old)continue;
  std::error_code remove;const bool removed=fs::remove(entry.path(),remove);(void)removed;
 }
 for(auto token=adopted.begin();token!=adopted.end();){
  if(refs.tokens.count(*token)||stagedPostBodies().count(*token)){++token;continue;}
  bool remaining=false;for(const auto* suffix:{L".bin",L".part",L".tmp"}){std::error_code inspect;if(fs::exists(postBodyPath(m.root,*token,suffix),inspect)||inspect){remaining=true;break;}}
  if(remaining)++token;else token=adopted.erase(token);
 }
 if(adopted.empty())adoptedPostBodies().erase(m.root);
}catch(...) {/* Best-effort cleanup must not turn a saved removal into a failure. */}}
}
