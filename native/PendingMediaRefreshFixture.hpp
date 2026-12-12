#pragma once
#include "Streaming.hpp"
namespace udm {
inline Json pendingMediaRequest(const std::string& kind,const char* revision){const std::string page="https://www.youtube.com/watch?v=abcdefghijk";if(kind=="adaptive")return {{"action","adaptive"},{"url",page},{"filename","owned adaptive.mp4"},{"plan",{{"type","hls"},{"height",360},{"audioExpected",false},{"container","mp4"},{"tracks",Json::array({{{"kind","video"},{"segments",Json::array({{{"url",std::string("https://cdn.example.test/segment.ts?revision=")+revision}}})}}})}}}};Json m={{"action",kind=="direct"?"media":"sabr"},{"url",page},{"filename","owned media.mp4"},{"height",720},{"pixelHeight",720},{"formatId","137"},{"exactQuality",true}};
 if(kind=="direct"){const auto url=[&](int format){return "https://rr1.googlevideo.com/videoplayback?itag="+std::to_string(format)+"&lmt=12345&expire=4102444800&id="+revision;};m["videoUrl"]=url(137);m["audioUrl"]=url(140);}
 else{m["sabr"]={{"url",std::string("https://r1.googlevideo.com/videoplayback?sabr=1&session=")+revision},{"body",b64(Proto().set(5,Bytes{1}).set(19,Proto().set(3,Bytes{2}).encode()).encode())},{"videoId","abcdefghijk"},{"capturedAt",epoch()},{"durationMs",120000},{"video",{{"id","137"},{"lastModified","12345"},{"mime","video/mp4"}}},{"audio",{{"id","140"},{"lastModified","67890"},{"xtags","lang=en"},{"mime","audio/mp4; codecs=\"mp4a.40.2\""}}}};
  if(kind=="audio"){m["sabr"].erase("video");m["output"]="audio";m["height"]=0;m["pixelHeight"]=0;m["formatId"]="140";m["filename"]="owned audio.m4a";}
 }return m;
}
}
