#pragma once
#include "CategoryImageData.hpp"
#include <atlimage.h>
#include <filesystem>
#include <fstream>
#include <string_view>
#include <cstring>
namespace udm {
enum class CategoryImageOrigin {BuiltIn,External};
inline const categoryImages::Source* categoryImageSource(std::string_view key)noexcept{
 for(const auto& value:categoryImages::sources)if(key==value.key)return &value;return nullptr;
}
// Compare the small original PNG, not timestamps that installers may change.
// A changed external PNG keeps the original custom-asset behavior.
inline bool categoryPngMatches(const std::filesystem::path& path,const categoryImages::Source& source,bool* unavailable=nullptr){
 if(unavailable)*unavailable=false;std::ifstream input(path,std::ios::binary);if(!input){if(unavailable)*unavailable=true;return false;}
 for(std::size_t i=0;i<source.pngBytes;++i){const auto value=input.get();if(value==std::char_traits<char>::eof()||static_cast<unsigned char>(value)!=source.png[i])return false;}
 return input.peek()==std::char_traits<char>::eof();
}
inline bool decodeCategoryImage(ATL::CImage& image,const categoryImages::Source& source){
 if(!image.IsNull()||!source.width||!source.height||source.width>256||source.height>256||!source.runs||!source.runCount)return false;
 const auto total=std::size_t(source.width)*source.height;if(source.runCount>total)return false;std::size_t count=0;
 for(std::size_t i=0;i<source.runCount;++i){const auto n=source.runs[i].count;if(!n||n>total-count)return false;count+=n;}if(count!=total)return false;
 if(!image.Create(static_cast<int>(source.width),static_cast<int>(source.height),32,ATL::CImage::createAlphaChannel))return false;
 std::size_t at=0;for(std::size_t i=0;i<source.runCount;++i)for(unsigned pixel=0;pixel<source.runs[i].count;++pixel,++at)std::memcpy(image.GetPixelAddress(int(at%source.width),int(at/source.width)),&source.runs[i].bgra,4);
 return true;
}
inline bool loadCategoryImage(ATL::CImage& image,const std::filesystem::path& path,std::string_view key,CategoryImageOrigin* origin=nullptr){
 if(!image.IsNull())return false;const auto source=categoryImageSource(key);bool unavailable=false;
 if(source&&(categoryPngMatches(path,*source,&unavailable)||unavailable)&&decodeCategoryImage(image,*source)){if(origin)*origin=CategoryImageOrigin::BuiltIn;return true;}
 // Load custom assets through the previous decoder. Missing/corrupt defaults
 // can recover from the same built-in pixels instead of the application icon.
 if(SUCCEEDED(image.Load(path.c_str()))){if(origin)*origin=CategoryImageOrigin::External;return true;}
 if(!image.IsNull())image.Destroy();
 if(source&&decodeCategoryImage(image,*source)){if(origin)*origin=CategoryImageOrigin::BuiltIn;return true;}
 return false;
}
}
