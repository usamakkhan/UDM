#pragma once
#include "FileInfoInitialView.hpp"
#include "FileInfoNameTask.hpp"
#include "MediaSize.hpp"
#include "FileInfoStatusText.hpp"
namespace udm {
// Advisory, immutable display values only. They never authorize a transfer or
// replace the initial reader's membership/request/current-metadata checks.
struct FileInfoLoadingView {
 bool available=false;std::string address,category,destination,description;
 std::string amount=fileInfoBytes(-1),kind,detail,serverName;
};
inline FileInfoLoadingView fileInfoLoadingView(const std::shared_ptr<const FileInfoInitialView>& prepared,const std::string& jobId,UiLocale locale=activeUiLocale()){
 FileInfoLoadingView result;result.amount=fileInfoBytes(-1,locale);if(!prepared||prepared->jobId!=jobId)return result;
 result.available=true;const auto& data=prepared->data;
 result.address=str(data,"SourceUrl",str(data,"Url"));result.category=str(data,"Category");result.destination=utf8(prepared->target.wstring());result.description=str(data,"Description");
 i64 length=-1;
 // These are recorded immutable inputs, not a claim that an old cache still
 // owns the current file. Initial preparation revalidates before enabling Start.
 const bool matchingPrefetch=prepared->prefetchActive&&yes(data,"ConfirmationPending");
 const auto finalSize=matchingPrefetch&&(prepared->directResponse||str(data,"MediaPhase")=="Waiting for confirmation")?num(data,"PrefetchedFinalSize",-1):-1;
 if(finalSize>=0){length=finalSize;result.kind=fileInfoCaptionText("Recorded final size",locale);result.detail=fileInfoByteLine("Recorded final size",length,locale);}
 else if(matchingPrefetch&&prepared->assembledSize>=0){length=prepared->assembledSize;result.kind=fileInfoCaptionText("Assembled size",locale);result.detail=fileInfoByteLine("Recorded assembled size",length,locale);}
 else if(prepared->savedSize>=0){length=prepared->savedSize;result.kind=fileInfoCaptionText("Saved output size",locale);result.detail=fileInfoByteLine("Saved output",length,locale);}
 if(length>=0){result.amount=fileInfoBytes(length,locale);return result;}
 if(prepared->media&&str(data,"Status")!="Complete"){
  i64 total=0;bool known=false,unknown=false;
  for(const auto* key:{"Video","Audio"})if(auto found=data.find(key);found!=data.end()&&found->is_object()){
   const auto size=num(*found,"Size",-1);if(size<0||size>std::numeric_limits<i64>::max()-total){unknown=true;break;}known=true;total+=size;
  }
  length=known&&!unknown&&total>0?total:reportedMediaSize(data);
  if(length>0){result.kind=fileInfoCaptionText("Selected track size",locale);result.detail=fileInfoByteLine("Selected tracks",length,locale);}
  else if((length=mediaSizeHint(data))>0){result.amount="~ "+fileInfoBytes(length,locale);result.kind=fileInfoCaptionText("Estimated size",locale);result.detail=fileInfoByteLine("Estimated size",length,locale);return result;}else length=-1;
 }else{
  length=httpOutputSize(data);if(length>=0){result.kind=fileInfoCaptionText("Recorded size",locale);result.detail=fileInfoByteLine("Recorded size",length,locale);}
  else if((length=reportedDirectResponseSize(data))>0){result.kind=fileInfoCaptionText("Reported size",locale);result.detail=fileInfoByteLine("Browser-reported size",length,locale);}else length=-1;
  if(!prepared->media){const auto name=fileInfoServerSuggestion(data,false,false,{},Json::object());if(!name.empty()&&safeName(name)==name)result.serverName=name;}
 }
 if(length>=0)result.amount=fileInfoBytes(length,locale);
 return result;
}
}
