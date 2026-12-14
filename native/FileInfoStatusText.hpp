#pragma once
#include "FileInfoCaptionText.hpp"
#include "MediaSize.hpp"
#include "QueueRetry.hpp"
namespace udm {
inline bool fileInfoAddressRejected(const Json& record){const auto status=num(record,"LastHttpStatus");return !yes(record,"BrowserVerificationRequired")&&(status==403||status==404||status==410);}
inline i64 fileInfoTrackBytes(const Json& record,bool media){if(!media||str(record,"Status")=="Complete")return 0;i64 total=0;for(const auto* key:{"Video","Audio"}){const auto found=record.find(key);if(found==record.end()||!found->is_object())continue;const auto length=num(*found,"Size",-1);if(length<0||length>std::numeric_limits<i64>::max()-total)return reportedMediaSize(record);total+=length;}return total>0?total:reportedMediaSize(record);}
// Text inputs are borrowed only during this synchronous call; output owns its text.
struct FileInfoSizeContext {bool media=false,directResponse=true,draftLoginChanged=false,active=false,replacementPending=false,waitingForSlot=false,trimResponse=false,formRequest=false;i64 savedOutputSize=-1,assembledOutputSize=-1;std::string_view extensionType,initialDetail,previewLookupError,prefetchError;};
struct FileInfoSizeText {std::string amount,caption,status,compact,detail,mime;bool waitingForAssemblySize=false;};
// The suggestion is typed data. Display prefixes never participate in filename selection.
struct FileInfoServerNameView {std::string name;bool checking=false,unavailable=false;std::string text(UiLocale locale=activeUiLocale())const {if(!name.empty())return fileInfoCaptionText("Server name: ",locale)+name;return checking?fileInfoCaptionText("Checking server filename...",locale):unavailable?fileInfoCaptionText("No server filename available.",locale):std::string{};}};
inline std::string fileInfoBytes(i64 size,UiLocale locale=activeUiLocale()){if(size<0)return fileInfoCaptionText("Unknown",locale);auto value=bytes(size);if(locale==UiLocale::Spanish&&size<1024)value.replace(value.size()-5,5,"bytes");return value;}
inline std::string fileInfoAmount(const Json& data,UiLocale locale=activeUiLocale()){const auto value=downloadSizeLabel(data);if(value==bytes(-1))return fileInfoBytes(-1,locale);if(locale==UiLocale::Spanish&&value.size()>=6&&value.substr(value.size()-6)==" Bytes")return value.substr(0,value.size()-5)+"bytes";return value;}
inline std::string fileInfoByteLine(const std::string& caption,i64 size,UiLocale locale=activeUiLocale()){return fileInfoCaptionText(caption,locale)+": "+std::to_string(size)+" bytes";}
inline std::string fileInfoRetainedLine(const Json& record,UiLocale locale=activeUiLocale()){const auto retained=num(record,"SabrRetainedBytes");if(retained>0&&num(record,"StreamCompletedMs")<=0)return fileInfoCaptionText("No playable progress yet. Refresh to continue.",locale);return retained>0?fileInfoBytes(retained,locale)+fileInfoCaptionText(" verified. Refresh to continue.",locale):fileInfoCaptionText("Refresh the media session to continue.",locale);}
inline std::string fileInfoRetryLabel(const Json& record,UiLocale locale=activeUiLocale()){if(yes(record,"BrowserVerificationRequired"))return fileInfoCaptionText("Complete website verification in your browser",locale);if(!fileInfoRequiresExplicitHttpRetry(record))return {};return "HTTP "+std::to_string(num(record,"LastHttpStatus"))+" - "+fileInfoCaptionText(fileInfoAddressRejected(record)?"Refresh the address if the link expired":"Start Download to retry",locale);}
inline FileInfoSizeText fileInfoSizeText(const Json& current,const Json& metadata,const std::string& phase,const FileInfoSizeContext& context,UiLocale locale=activeUiLocale()){
 const auto media=context.media,directResponse=context.directResponse,draftLoginChanged=context.draftLoginChanged,active=context.active,replacementPending=context.replacementPending,waitingForSlot=context.waitingForSlot,trimResponse=context.trimResponse;
 const auto savedOutputSize=context.savedOutputSize,assembledOutputSize=context.assembledOutputSize;const auto& extensionType=context.extensionType;const auto formDetail=context.formRequest?fileInfoCaptionText("Form download (POST). Restarting submits the form again.",locale):std::string{};const auto initialDetail=context.formRequest?std::string_view(formDetail):context.initialDetail;const auto& previewLookupError=context.previewLookupError;const auto& prefetchError=context.prefetchError;
 const bool pending=yes(current,"ConfirmationPending"),matchingPrefetch=pending&&active&&!draftLoginChanged,savingReceipt=matchingPrefetch&&str(current,"ConnectionStatus")==SavingPrefetchReceipt,ftpWaiting=matchingPrefetch&&str(current,"ConnectionStatus")=="Waiting for FTP confirmation",prefetchFailed=pending&&!active&&str(current,"Status")=="Failed",sessionRejected=yes(current,"SabrSessionRefreshRequired");
 const auto explicitRetryLabel=draftLoginChanged?std::string{}:fileInfoRetryLabel(current,locale);
 auto hasDirectResponseHeaders=[directResponse](const Json& record){return directResponse&&hasNonemptyString(record,"ResponseFileNameUrl")&&str(record,"ResponseFileNameUrl")==str(record,"Url");};
 auto trackBytes=[media](const Json& record){return fileInfoTrackBytes(record,media);};
 auto byteLine=[](const std::string& caption,i64 size){return caption+": "+std::to_string(size)+" bytes";};
 auto retainedLine=[locale](const Json& record){return fileInfoRetainedLine(record,locale);};
   const bool hasResponseHeaders=hasDirectResponseHeaders(current);
   // Admission clears the old response marker. A matching active HTTP
   // response can report its length while the transfer validates the body.
   const bool replacementHasHeaders=replacementPending&&matchingPrefetch&&hasResponseHeaders;
   const bool addressPending=directResponse&&yes(current,"RefreshPendingValidation")&&!replacementHasHeaders;
   i64 length=draftLoginChanged||addressPending?-1:num(current,"Size",-1);auto mime=draftLoginChanged?std::string{}:str(current,"ContentType");std::string status;
   const bool showingPreview=!pendingHttpGzip(current)&&(draftLoginChanged||(!active&&!hasResponseHeaders));
   const auto checkedSize=phase=="Ready"?num(metadata,"Size",-1):-1;
   // Admission clears the response URL. Keep the HEAD size as a hint until
   // the GET supplies its own headers, even when those headers omit a size.
   const bool keepReportedSize=matchingPrefetch&&directResponse&&length<0&&
    !hasResponseHeaders&&checkedSize>=0;
   bool previewSize=false;
   if((showingPreview&&phase=="Ready")||keepReportedSize){
    if(checkedSize>=0||!directResponse)length=checkedSize;
    previewSize=checkedSize>=0;
    if(showingPreview)mime=str(metadata,"ContentType");
    status=yes(metadata,"CalculatedMediaSize")?fileInfoCaptionText("Calculated final MP4: ",locale)+std::to_string(length)+fileInfoCaptionText(" bytes from complete sample metadata and a codec probe.",locale):checkedSize<0?fileInfoCaptionText("The metadata check did not return a size.",locale):directResponse?fileInfoCaptionText("The server reported this size. The download response supplies the final size.",locale):fileInfoCaptionText("File details checked. No file data has been saved.",locale);
   }
   else if(showingPreview&&phase=="Checking")status=media?fileInfoCaptionText("Calculating final size from media headers. You can start now; calculation may take several minutes.",locale):fileInfoCaptionText("Checking file details...",locale);
   else if(showingPreview&&phase=="Error")status=str(metadata,"Message");
   else if(draftLoginChanged)status=fileInfoCaptionText("Login changed. Refresh details to check this request.",locale);
   // An edited login describes a different request even though its URL has
   // not changed. Keep the original prefetch available if the edit is undone.
   const auto exactPrefetch=matchingPrefetch&&(directResponse||str(current,"MediaPhase")=="Waiting for confirmation")?num(current,"PrefetchedFinalSize",-1):-1;
   const bool waitingForAssemblySize=media&&matchingPrefetch&&exactPrefetch<0&&
    (str(current,"Status")=="Merging"||assembledOutputSize>=0);
   const auto measuredPrefetch=matchingPrefetch&&exactPrefetch<0?assembledOutputSize:-1;
   if(exactPrefetch>=0){length=exactPrefetch;status=directResponse?
    (num(current,"Received")<num(current,"Size")?
     fileInfoCaptionText("Final size from the response. Background download is still receiving bytes.",locale):
     savingReceipt?fileInfoCaptionText("Final size is known. UDM is checking the downloaded data.",locale):
     fileInfoCaptionText("Final size checked against the prefetched response. Waiting for confirmation.",locale)):
    fileInfoCaptionText("Exact final file: ",locale)+std::to_string(length)+fileInfoCaptionText(" bytes. Prefetched and verified; waiting for confirmation.",locale);}
   else if(measuredPrefetch>=0){
    length=measuredPrefetch;
    status=fileInfoCaptionText("Assembled file: ",locale)+std::to_string(length)+fileInfoCaptionText(" bytes. Verification is in progress. You can start now.",locale);
   }
   const bool calculatedSize=!active&&phase=="Ready"&&yes(metadata,"CalculatedMediaSize")&&length>=0;
   const bool exactMediaSize=exactPrefetch>=0||measuredPrefetch>=0||calculatedSize;
   const auto savedSize=exactMediaSize?-1:savedOutputSize;
   if(savedSize>=0){
    length=savedSize;
    status=fileInfoCaptionText("Saved output: ",locale)+std::to_string(length)+fileInfoCaptionText(" bytes. UDM verifies the file before saving it to your destination.",locale);
   }
   const bool preparingMedia=media&&active&&pending&&!exactMediaSize&&savedSize<0;
   if(preparingMedia)status=fileInfoCaptionText("Preparing exact final size by downloading and assembling the selected streams in the background. You can start now.",locale);
   const auto trackSize=!exactMediaSize&&savedSize<0?trackBytes(current):0;
   // Once the GET has answered, only that response can establish its final size.
   const auto reportedSize=directResponse&&!hasResponseHeaders&&!draftLoginChanged&&length<0?reportedDirectResponseSize(current):0;
   const bool estimated=length<0&&!trackSize&&mediaSizeHint(current)>0;
   auto sizeText=trackSize>0?fileInfoBytes(trackSize,locale):length>=0?fileInfoBytes(length,locale):draftLoginChanged||addressPending?fileInfoBytes(-1,locale):fileInfoAmount(current,locale);
   const bool serverReportedSize=directResponse&&previewSize&&exactPrefetch<0;
   const bool responseSize=directResponse&&length>=0&&!addressPending&&!serverReportedSize;
   if(reportedSize>0)sizeText=fileInfoBytes(reportedSize,locale);
   else if(length<0&&!trackSize&&!estimated&&waitingForSlot)sizeText=fileInfoCaptionText("Waiting...",locale);
   else if(length<0&&!trackSize&&!estimated&&preparingMedia)sizeText=fileInfoCaptionText("Preparing...",locale);
   else if(length<0&&phase=="Checking"&&!trackSize&&!estimated)sizeText=fileInfoCaptionText("Checking...",locale);
   if(trackSize>0)status=fileInfoCaptionText("Selected tracks: ",locale)+std::to_string(trackSize)+fileInfoCaptionText(" bytes. Final file size may differ.",locale)+(phase=="Checking"?fileInfoCaptionText(" Calculating final size...",locale):"");
   else if(reportedSize>0&&status.empty())status=fileInfoCaptionText("Size reported by the browser. The download response supplies the final size.",locale);
   else if(estimated)status=fileInfoCaptionText("Approximate size from the selected media tracks. The final file size may differ after combining them.",locale);
   if(waitingForSlot)status=fileInfoCaptionText("Waiting for a transfer slot to start downloading in the background.",locale);
   const auto sizeCaption=exactPrefetch>=0?fileInfoCaptionText("Exact final size",locale):measuredPrefetch>=0?fileInfoCaptionText("Assembled size",locale):calculatedSize?fileInfoCaptionText("Calculated size",locale):savedSize>=0?fileInfoCaptionText("Saved output size",locale):trackSize>0?fileInfoCaptionText("Selected track size",locale):reportedSize>0||serverReportedSize?fileInfoCaptionText("Reported size",locale):estimated?fileInfoCaptionText("Estimated size",locale):mime.empty()?std::string(extensionType):mime;
   std::string compactText;
   if(!explicitRetryLabel.empty())compactText=explicitRetryLabel;
   else if(sessionRejected)compactText=retainedLine(current);
   else if(exactPrefetch>=0)compactText=byteLine(fileInfoCaptionText("Exact final size",locale),length);
   else if(measuredPrefetch>=0)compactText=byteLine(fileInfoCaptionText("Assembled size",locale),length);
   else if(calculatedSize)compactText=byteLine(fileInfoCaptionText("Calculated final size",locale),length);
   else if(savedSize>=0)compactText=byteLine(fileInfoCaptionText("Saved output",locale),length);
   else if(responseSize)compactText=byteLine(trimResponse||replacementHasHeaders?fileInfoCaptionText("Response size",locale):fileInfoCaptionText("File size",locale),length);
   else if(serverReportedSize)compactText=byteLine(fileInfoCaptionText("Server-reported size",locale),length);
   else if(trackSize>0)compactText=byteLine(fileInfoCaptionText("Selected tracks",locale),trackSize);
   else if(reportedSize>0)compactText=byteLine(fileInfoCaptionText("Browser-reported size",locale),reportedSize);
   else if(estimated)compactText=byteLine(fileInfoCaptionText("Estimated size",locale),mediaSizeHint(current));
   else if(waitingForSlot)compactText=fileInfoCaptionText("Waiting for a transfer slot",locale);
   else if(draftLoginChanged&&phase!="Checking")compactText=fileInfoCaptionText("Size pending login validation",locale);
   else if(addressPending&&!draftLoginChanged)compactText=fileInfoCaptionText("Size pending address validation",locale);
   else if(matchingPrefetch&&hasResponseHeaders&&length<0)compactText=fileInfoCaptionText("Final size pending",locale);
   else if(preparingMedia)compactText=fileInfoCaptionText("Preparing final size",locale);
   else if(ftpWaiting)compactText=fileInfoCaptionText("Start Download to begin this FTP transfer",locale);
   else if(phase=="Checking")compactText=fileInfoCaptionText("Checking size",locale);
   else if(!prefetchError.empty()&&!active&&!draftLoginChanged)compactText=fileInfoCaptionText("Background download could not start",locale);
   if(prefetchFailed&&explicitRetryLabel.empty()&&!draftLoginChanged&&!sessionRejected){
    if(!compactText.empty())compactText+="  |  ";
    compactText+=fileInfoCaptionText("Background download stopped",locale);
   }
   const auto previewText=status;
   if(status.empty()&&!previewLookupError.empty())status=previewLookupError;
   auto detailText=status.empty()?std::string(initialDetail):status;
   if(!explicitRetryLabel.empty())detailText=str(current,"Error",explicitRetryLabel);
   else if(sessionRejected)detailText=fileInfoCaptionText("Refresh the media session in your browser to continue.",locale);
   else if(prefetchFailed&&!draftLoginChanged)detailText=fileInfoCaptionText("Background download stopped: ",locale)+str(current,"Error");
   else if(ftpWaiting)detailText=fileInfoCaptionText("This FTP server does not support resume. Start Download to begin.",locale);
   else if(replacementPending&&!waitingForSlot&&!matchingPrefetch&&!draftLoginChanged)
    detailText=fileInfoCaptionText("Start Download to check the replacement address and file size.",locale);
   else if(exactPrefetch<0&&matchingPrefetch)detailText=fileInfoCaptionText("Downloaded: ",locale)+fileInfoBytes(num(current,"Received"),locale)+fileInfoCaptionText(". Waiting for your confirmation.",locale);
   else if(!prefetchError.empty()&&!active&&!draftLoginChanged){detailText=fileInfoCaptionText("Background download could not start: ",locale);detailText.append(prefetchError);}
 return {sizeText,sizeCaption,previewText,compactText,detailText,mime,waitingForAssemblySize};
}
}
