#pragma once
#include "Core.hpp"
namespace udm {
inline constexpr const char* DuplicateContextFields[]={"Id","Url","Status","Folder","FileName","DuplicateOf","DuplicateQueue","Queue","QueueMember","QueueOrigin","ReplacementOf","ReplacementHash","PreviousPath","Sha256","Size","LastAttempt","RestartAttempt","ProtectedHeaders","ProtectedRequest","ProtectedBrowserSession","ProtectedProxy","ProtectedBrowserProxy","OriginalResponse","ProtectedAdaptive","SourceUrl"};
inline Json duplicateContextKey(const Json& data){Json key=Json::object();for(const auto* field:DuplicateContextFields){const auto found=data.find(field);if(found!=data.end())key[field]=*found;}return key;}
inline bool duplicateContextMatches(const Json& data,const Json& key,bool activeProgress=false){
 if(!key.is_object())return false;size_t count=0;
 for(const auto* field:DuplicateContextFields){if(activeProgress&&(std::string_view(field)=="Size"||std::string_view(field)=="Sha256"))continue;const auto left=data.find(field),right=key.find(field);if(left==data.end()){if(right!=key.end())return false;}else{++count;if(right==key.end()||*left!=*right)return false;}}
 return count==key.size();
}
}
