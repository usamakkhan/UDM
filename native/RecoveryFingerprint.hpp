#pragma once
#include "Core.hpp"
#include <bcrypt.h>
#include <limits>
#include <string_view>
namespace udm {
class RecoveryJournal;
// A bounded description, never a file handle or a deletion capability.
class RecoveryFingerprint {
 friend class RecoveryJournal;
 Json value;
 explicit RecoveryFingerprint(Json record):value(std::move(record)){}
 static std::string hash(std::string_view bytes,bool bom,const std::function<void()>& checkpoint){
  struct Hash {BCRYPT_ALG_HANDLE algorithm=nullptr;BCRYPT_HASH_HANDLE state=nullptr;~Hash(){if(state)BCryptDestroyHash(state);if(algorithm)BCryptCloseAlgorithmProvider(algorithm,0);}} h;
  if(BCryptOpenAlgorithmProvider(&h.algorithm,BCRYPT_SHA256_ALGORITHM,nullptr,0)<0||BCryptCreateHash(h.algorithm,&h.state,nullptr,0,nullptr,0,0)<0)throw std::runtime_error("Cannot fingerprint the held recovery record.");
  const auto feed=[&](const void* data,size_t size){for(size_t offset=0;offset<size;){if(checkpoint)checkpoint();const auto count=static_cast<ULONG>(std::min<size_t>(size-offset,1024*1024));if(BCryptHashData(h.state,reinterpret_cast<PUCHAR>(const_cast<void*>(data))+offset,count,0)<0)throw std::runtime_error("Recovery fingerprint failed.");offset+=count;}};
  if(bom)feed("\xEF\xBB\xBF",3);feed(bytes.data(),bytes.size());if(checkpoint)checkpoint();BYTE digest[32]{};if(BCryptFinishHash(h.state,digest,sizeof(digest),0)<0)throw std::runtime_error("Recovery fingerprint failed.");std::string result;result.reserve(64);const char* digits="0123456789abcdef";for(auto byte:digest){result+=digits[byte>>4];result+=digits[byte&15];}return result;
 }
 static RecoveryFingerprint captured(const FILE_ID_INFO& id,i64 length,std::string_view contents,bool bom,const std::function<void()>& checkpoint){
  if(length!=static_cast<i64>(contents.size()+(bom?3:0)))throw std::logic_error("Recovery fingerprint no longer has its captured raw bytes.");
  std::string file;file.reserve(32);const char* digits="0123456789abcdef";for(auto byte:id.FileId.Identifier){file+=digits[byte>>4];file+=digits[byte&15];}
  return parse(Json{{"Schema",1},{"Volume",id.VolumeSerialNumber},{"FileId",file},{"Bytes",length},{"Sha256",hash(contents,bom,checkpoint)}});
 }
public:
 static constexpr i64 maximumBytes=32*1024*1024;
 // A bounded memory digest only; it conveys no object or catalog authority.
 static std::string digestBytes(std::string_view bytes,const std::function<void()>& checkpoint={}){if(bytes.size()>static_cast<size_t>(maximumBytes))throw std::runtime_error("Recovery generation exceeds its supported bound.");return hash(bytes,false,checkpoint);}
 static bool hex(const std::string& text,size_t size){return text.size()==size&&std::all_of(text.begin(),text.end(),[](char c){return(c>='0'&&c<='9')||(c>='a'&&c<='f');});}
 static RecoveryFingerprint parse(const Json& record){
  if(!record.is_object()||record.size()!=5)throw std::runtime_error("Unsupported recovery fingerprint layout.");for(auto key:{"Schema","Volume","FileId","Bytes","Sha256"})if(!record.contains(key))throw std::runtime_error("Incomplete recovery fingerprint.");
  const auto nonnegative=[](const Json& n){return n.is_number_integer()&&(n.is_number_unsigned()||n.get<i64>()>=0);};
  const auto bounded=[&](const Json& n){if(!nonnegative(n))return false;return n.is_number_unsigned()?n.get<unsigned long long>()<=static_cast<unsigned long long>(maximumBytes):n.get<i64>()<=maximumBytes;};
  if(!record.at("Schema").is_number_integer()||num(record,"Schema")!=1||!nonnegative(record.at("Volume"))||!bounded(record.at("Bytes"))||!record.at("FileId").is_string()||!hex(str(record,"FileId"),32)||str(record,"FileId")==std::string(32,'0')||!record.at("Sha256").is_string()||!hex(str(record,"Sha256"),64))throw std::runtime_error("Invalid recovery fingerprint fields.");return RecoveryFingerprint(record);
 }
 const Json& json()const noexcept{return value;}
 bool same(const RecoveryFingerprint& other)const noexcept{return value==other.value;}
};
}
