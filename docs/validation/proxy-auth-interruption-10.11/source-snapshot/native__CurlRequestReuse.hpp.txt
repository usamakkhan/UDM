#pragma once
#include "Core.hpp"
#include <sstream>
namespace udm {
// Reuse a completed GET's easy handle without curl_easy_reset: reset discards
// the negotiated proxy authentication state. Bind all non-resource identity
// inputs; conditional/range headers are replaced on every request.
inline std::string curlRequestReuseIdentity(const std::string& address,const std::wstring& rawHeaders,const Json& prefs,bool direct,bool body,bool head,bool originDigest){
 if(direct||body||head||originDigest||str(prefs,"ProxyMode")!="Use a proxy server"||str(prefs,"ProxyUser").empty()||str(prefs,"ProxyAuthMode","Automatic")!="Automatic")return {};
 const Url url(address);Json headers=Json::array();std::istringstream input(utf8(rawHeaders));std::string line;
 while(std::getline(input,line)){
  if(!line.empty()&&line.back()=='\r')line.pop_back();if(line.empty())continue;
  auto colon=line.find(':');if(colon==std::string::npos)return {};
  auto name=lower(trim(line.substr(0,colon)));
  if(name=="range"||name=="if-match"||name=="if-none-match"||name=="if-modified-since"||name=="if-unmodified-since"||name=="if-range")continue;
  headers.push_back({name,trim(line.substr(colon+1))});
 }
 auto key=Json{{"origin",url.origin},{"preferences",prefs},{"headers",headers}}.dump();
 return key.size()<=1024*1024?key:std::string{};
}
}
