#pragma once
#include "ProgressStatusText.hpp"
#include "GuiModels.hpp"
#include "Scanner.hpp"
#include <iomanip>
#include <sstream>
namespace udm {
inline std::string progressBytes(double value,UiLocale locale=activeUiLocale()){
 if(value<0)return progressStatusText("progress.value.unknown","Unknown",locale);const char* units[]={"Bytes","KB","MB","GB","TB"};int i=0;while(value>=1024&&i<4){value/=1024;++i;}std::ostringstream out;out<<std::fixed<<std::setprecision(i?3:0)<<value<<" "<<units[i];return out.str();
}
inline std::string connectionDownloadedText(i64 received,UiLocale locale=activeUiLocale()){
 if(received<1024)return progressBytes((double)received,locale);auto kilobytes=std::to_string(received/1024);for(size_t position=kilobytes.size();position>3;){position-=3;kilobytes.insert(position,1,',');}return kilobytes+" KB";
}
inline std::string progressTime(i64 seconds,UiLocale locale=activeUiLocale()){
 if(seconds<0)return "--";return (seconds>=3600?std::to_string(seconds/3600)+" "+progressStatusText("progress.value.hours","hr",locale)+" ":"")+(seconds>=60?std::to_string((seconds/60)%60)+" min ":"")+std::to_string(seconds%60)+" "+progressStatusText("progress.value.seconds","sec",locale);
}
inline std::string progressResumeText(const std::string& capability,UiLocale locale=activeUiLocale()){
 if(locale==UiLocale::English)return capability;struct Entry{const char* value;const char* key;};static constexpr Entry entries[]={{"Unknown","unknown"},{"Yes","yes"},{"No","no"},{"Response saved","response"},{"Saved output","output"},{"Streams saved","streams"},{"Yes (saved ranges)","ranges"},{"Yes (saved segments)","segments"}};
 for(const auto& entry:entries)if(capability==entry.value)return progressStatusText(std::string("progress.resume.")+entry.key,entry.value,locale);return capability;
}
inline std::string progressWorkerText(const std::string& state,UiLocale locale=activeUiLocale()){
 if(locale==UiLocale::English)return state;struct Entry{const char* value;const char* key;};static constexpr Entry entries[]={{"Connecting","connecting"},{"Receiving data","receiving"},{"Finished","finished"},{"Receiving form download","form"},{"Reconnecting","reconnecting"},{"Restarting FTP range","ftp-restart"},{"Retrying","retrying"},{"Retrying connection","retry-connection"},{"Retrying with HTTP/1.1","http1"},{"Retrying with HTTP/2","http2"},{"Saved prefix verified","prefix"},{"Saved segment verified","segment"},{"Segment complete","segment-complete"},{"Verifying saved track","track"},{"Waiting","waiting"},{"Waiting for a free connection","free-connection"},{"Waiting for server connection","server-connection"},{"Waiting to retry","retry-wait"}};
 for(const auto& entry:entries)if(state==entry.value)return progressStatusText(std::string("progress.worker.")+entry.key,entry.value,locale);return state;
}
inline std::string progressStreamText(const Json& data,UiLocale locale=activeUiLocale()){
 if(locale==UiLocale::English)return streamProgressText(data);
 if(yes(data,"LiveRecording"))return progressStatusFormat("progress.format.stream-recorded",L"   Recorded: {clock}",{{L"clock",wide(mediaClock((i64)(std::max(0.0,real(data,"LiveCapturedSeconds"))*1000)))}},locale);
 const auto duration=num(data,"StreamDurationMs");if(duration<=0)return {};return progressStatusFormat("progress.format.stream-media",L"   Media: {done} / {total}",{{L"done",wide(mediaClock(std::clamp<i64>(num(data,"StreamCompletedMs"),0,duration)))},{L"total",wide(mediaClock(duration))}},locale);
}
inline std::string progressQuotaText(const Json& quota,UiLocale locale=activeUiLocale()){
 if(locale==UiLocale::English)return quotaWaitText(quota);if(!yes(quota,"Waiting"))return {};const auto seconds=num(quota,"Seconds");return progressStatusFormat("progress.format.quota",L"Download limit reached. Resuming automatically in {hours} hr {minutes} min {seconds} sec.",{{L"hours",std::to_wstring(seconds/3600)},{L"minutes",std::to_wstring((seconds/60)%60)},{L"seconds",std::to_wstring(seconds%60)}},locale);
}
inline std::string progressSubtitleText(const Json& data,UiLocale locale=activeUiLocale()){
 if(locale==UiLocale::English)return subtitleCaptureSummary(data);if(!data.contains("SubtitleCueCount")||!data["SubtitleCueCount"].is_number_integer())return {};const auto count=num(data,"SubtitleCueCount",-1);if(count<0||count>100000)return {};
 if(!count)return progressStatusText("progress.value.subtitles-none","No subtitle cues occurred in the recorded interval.",locale);return progressStatusFormat(count==1?"progress.format.subtitle-one":"progress.format.subtitle-many",L"Captured subtitle cue records: {count}",{{L"count",std::to_wstring(count)}},locale);
}
inline std::string progressMediaPhaseText(const std::string& phase,UiLocale locale=activeUiLocale()){
 if(locale==UiLocale::English)return phase;struct Entry {const char* phase;const char* key;};static constexpr Entry values[]={{"Assembling file","assembling"},{"Combining streams","combining"},{"Complete","complete"},{"Complete (no captions in recorded interval)","no-captions"},{"Paused","paused"},{"Publishing prepared file","publishing"},{"Receiving segments","segments"},{"Receiving streams","streams"},{"Retrying connection","retrying"},{"Streams retained","retained"},{"Verifying output","verifying"},{"Verifying saved tracks","saved-tracks"},{"Waiting for confirmation","confirmation"},{"Failed","failed"}};
 for(const auto& value:values)if(phase==value.phase)return progressStatusText(std::string("progress.phase.")+value.key,value.phase,locale);return phase;
}
inline std::string progressScannerText(const Json& data,UiLocale locale=activeUiLocale()){
 if(locale==UiLocale::English)return scannerSummary(data);const auto found=data.find("ScanResult");if(found==data.end()||!found->is_object())return progressStatusText("progress.scanner.none","Not scanned by UDM",locale);
 const auto state=str(*found,"Status","Unknown");auto displayed=state;struct Entry {const char* state;const char* key;};static constexpr Entry values[]={{"Pending","pending"},{"Running","running"},{"Finished","finished"},{"Attention","attention"},{"Failed","failed"},{"Interrupted","interrupted"},{"Unknown","unknown"}};
 for(const auto& value:values)if(state==value.state){displayed=progressStatusText(std::string("progress.scanner.")+value.key,value.state,locale);break;}
 return displayed+": "+str(*found,"Message"); // External/recorded message stays literal.
}
// Summary fields can contain long diagnostics. Append these values literally,
// outside the bounded short-message formatter; never parse or truncate them.
inline std::string progressInformationText(const Json& data,const std::string& message,const std::string& destination,const std::string& peak,UiLocale locale=activeUiLocale()){
 const auto captions=progressSubtitleText(data,locale);const auto label=[&](const char* key,const char* english){return progressStatusText(std::string("progress.info.")+key,english,locale);};
 return label("status","Status: ")+message+"\r\n"+label("saved","Saved as: ")+destination+"\r\n\r\nSHA-256: "+str(data,"Sha256")+"\r\n"+str(data,"FormatDescription")+(captions.empty()?std::string{}:"\r\n"+captions)+"\r\n"+label("transferred","Transferred: ")+progressBytes((double)num(data,"TransferredBytes"),locale)+(peak.empty()?std::string{}:"\r\n"+peak)+"\r\n"+label("retained","Retained media: ")+progressBytes((double)num(data,"SabrRetainedBytes"),locale)+"\r\n"+label("reused","Reused this attempt: ")+progressBytes((double)num(data,"SabrReusedBytes"),locale)+"\r\n"+label("phase","Media phase: ")+progressMediaPhaseText(str(data,"MediaPhase"),locale)+"\r\n"+label("network","Network time: ")+std::to_string(real(data,"TransferSeconds"))+" s\r\n"+label("merge","Merge time: ")+std::to_string(real(data,"MergeSeconds"))+" s\r\n"+label("scanner","Virus check: ")+progressScannerText(data,locale);
}
}
