#pragma once
#include <cstdint>
#include <memory>
#include <string>
#include <utility>
namespace udm {
// Display-only, immutable and in-process. It carries neither a live job nor
// request headers, cookies, proxy credentials or a promise of acceptance.
struct PreparedRefreshMedia {
 const std::string format,output;const bool sabr;const std::int64_t retained,completed;
 PreparedRefreshMedia(std::string description,std::string mode,bool streaming,std::int64_t bytes,std::int64_t milliseconds):format(std::move(description)),output(std::move(mode)),sabr(streaming),retained(bytes),completed(milliseconds){}
};
struct PreparedRefreshView {
 const std::string token,fingerprint,jobId,fileName,address,page;
 const std::int64_t received;const int protocol;const std::shared_ptr<const PreparedRefreshMedia> media;
 PreparedRefreshView(std::string operation,std::string binding,std::string id,std::string name,std::string url,std::string source,std::int64_t bytes,int version=2,std::shared_ptr<const PreparedRefreshMedia> details={}):token(std::move(operation)),fingerprint(std::move(binding)),jobId(std::move(id)),fileName(std::move(name)),address(std::move(url)),page(std::move(source)),received(bytes),protocol(version),media(std::move(details)){}
};
using PreparedRefreshViewPtr=std::shared_ptr<const PreparedRefreshView>;
}
