#pragma once
#include "Core.hpp"
#include "RetainedMediaPath.hpp"
#include "WindowsPath.hpp"
#include <string_view>
#include <unordered_set>
namespace udm {
// Read-only decision. Caller retains the model lock through handle deletion;
// unreadable, malformed or ambiguous live ownership must retain the inventory.
class RestartLiveProtection {
 static bool same(const fs::path& a,const fs::path& b){if(!a.is_absolute()||!b.is_absolute())throw std::runtime_error("Invalid live cleanup path.");if(windowsPath::equal(windowsPath::key(a),windowsPath::key(b)))return true;std::error_code error;const bool equal=fs::equivalent(a,b,error);if(error&&error!=std::errc::no_such_file_or_directory)throw std::runtime_error("Cannot inspect live cleanup identity.");return equal;}
 static bool owns(const fs::path& folder,const fs::path& leaf){if(same(folder,leaf)||windowsPath::descendant(windowsPath::key(leaf),windowsPath::key(folder)))return true;unsigned depth=0;for(auto parent=leaf.parent_path();!parent.empty();parent=parent.parent_path()){if(same(folder,parent))return true;if(parent==parent.root_path())break;if(++depth>256)throw std::runtime_error("Cannot inspect live cleanup ancestry.");}return false;}
public:
 // Comparison key only. Preserve the original serialized/job identity.
 static std::optional<std::string> jobIdentityKey(std::string_view id){
  if(id.size()!=32)return std::nullopt;std::string key(id);for(auto& byte:key){if(byte>='A'&&byte<='F')byte=static_cast<char>(byte+('a'-'A'));else if(!((byte>='a'&&byte<='f')||(byte>='0'&&byte<='9')))return std::nullopt;}return key;
 }
 class Image {
  friend class RestartLiveProtection;
  struct Node {
   JobPtr owner,video,audio;std::string id;fs::path target,previous,retained,parts,media;
   bool operator==(const Node& b)const{return owner==b.owner&&video==b.video&&audio==b.audio&&id==b.id&&target==b.target&&previous==b.previous&&retained==b.retained&&parts==b.parts&&media==b.media;}
  };
  fs::path root;std::vector<Node> nodes;bool inspectable=false;
  Image()noexcept=default;
  Image(fs::path base,std::vector<Node> input):root(std::move(base)),nodes(std::move(input)),inspectable(true){}
 public:
  Image(const Image&)=default;Image(Image&&)noexcept=default;
  bool valid()const noexcept{return inspectable;}
  size_t size()const noexcept{return nodes.size();}
  bool protects(const fs::path& candidate)const noexcept{try{
   if(!inspectable)return true;
   for(const auto& node:nodes){if(same(node.target,candidate)||(!node.previous.empty()&&same(node.previous,candidate))||(!node.retained.empty()&&same(node.retained,candidate))||owns(node.parts,candidate)||owns(node.media,candidate))return true;}return false;
  }catch(...){return true;}}
  // This compares normalized input metadata and retained graph identities only.
  // It is not receipt ancestry, a filesystem identity pin or mutation authority.
  bool matches(const fs::path& base,const std::vector<JobPtr>& jobs)const noexcept;
 };
 // No filesystem probes or whole-JSON copies. All later decisions use stored
 // paths, never mutable Job data; retained pointers prevent identity reuse.
 static Image capture(const fs::path& root,const std::vector<JobPtr>& jobs)noexcept{try{
  std::vector<Image::Node> nodes;
  auto pending=jobs;std::set<const Job*> seen;std::unordered_set<std::string> identities;
  while(!pending.empty()){auto job=pending.back();pending.pop_back();if(!job)return Image();if(!seen.insert(job.get()).second)continue;auto identity=jobIdentityKey(job->id());if(!identity||!identities.insert(std::move(*identity)).second)return Image();const auto& row=job->data;
   const auto name=str(row,"FileName");if(name.empty()||safeName(name)!=name)return Image();
   Image::Node node;node.owner=job;node.video=job->video;node.audio=job->audio;node.id=job->id();node.target=job->target();if(!node.target.is_absolute())return Image();
   for(const char* field:{"PreviousPath","PartsFolder","MediaFolder"}){const auto value=row.find(field);if(value!=row.end()&&!value->is_string())return Image();}
   const auto previous=str(row,"PreviousPath");if(!previous.empty()){node.previous=fs::path(wide(previous));if(!node.previous.is_absolute())return Image();}
   if(row.contains("RetainedMediaOutput")){node.retained=retainedMediaOutputPath(row,false);if(node.retained.empty())return Image();}
   const auto parts=str(row,"PartsFolder"),media=str(row,"MediaFolder");node.parts=parts.empty()?root/L"parts"/wide(node.id):fs::path(wide(parts));node.media=media.empty()?root/L"media"/wide(node.id):fs::path(wide(media));if(!node.parts.is_absolute()||!node.media.is_absolute())return Image();
   for(const fs::path* path:{&node.target,&node.previous,&node.retained,&node.parts,&node.media})if(!path->empty())windowsPath::key(*path);
   nodes.push_back(std::move(node));
   if(job->video)pending.push_back(job->video);if(job->audio)pending.push_back(job->audio);
  }return Image(root,std::move(nodes));
 }catch(...){return Image();}}
 static bool protects(const fs::path& root,const std::vector<JobPtr>& jobs,const fs::path& candidate)noexcept{return capture(root,jobs).protects(candidate);}
};
inline bool RestartLiveProtection::Image::matches(const fs::path& base,const std::vector<JobPtr>& jobs)const noexcept{try{if(!inspectable)return false;auto current=RestartLiveProtection::capture(base,jobs);return current.inspectable&&root==current.root&&nodes==current.nodes;}catch(...){return false;}}
}
