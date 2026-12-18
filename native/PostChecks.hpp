#include "RestartTestCatalog.hpp"
#pragma once
#include "CapturedResponseTestAccess.hpp"
#include "PostBodyStore.hpp"
class FormFixture {
 SOCKET listener=INVALID_SOCKET;std::thread server;std::vector<std::thread> clients;std::atomic_bool stopping{false};std::mutex mutex;
 static std::string field(const std::string& message,const std::string& key){std::istringstream lines(message);std::string line;while(std::getline(lines,line)){if(line=="\r"||line.empty())break;auto at=line.find(':');if(at!=std::string::npos&&lower(line.substr(0,at))==lower(key))return trim(line.substr(at+1));}return {};}
 static void sendAll(SOCKET socket,const std::string& data){size_t at=0;while(at<data.size()){auto n=::send(socket,data.data()+at,(int)std::min<size_t>(65536,data.size()-at),0);if(n<=0)return;at+=n;}}
 void serve(SOCKET socket){try{
  DWORD timeout=3000;setsockopt(socket,SOL_SOCKET,SO_RCVTIMEO,(char*)&timeout,sizeof(timeout));std::string message;char buffer[8192];size_t end=std::string::npos,required=0;
  for(;;){auto n=recv(socket,buffer,sizeof(buffer),0);if(n<=0)break;message.append(buffer,n);end=message.find("\r\n\r\n");if(end!=std::string::npos){std::smatch match;required=end+4;if(std::regex_search(message,match,std::regex("Content-Length: ([0-9]+)",std::regex::icase)))required+=std::stoull(match[1]);if(message.size()>=required)break;}if(message.size()>MaxStagedPostBytes+32768)break;}
  auto a=message.find(' '),b=message.find(' ',a+1);auto method=message.substr(0,a),path=message.substr(a+1,b-a-1);auto body=end==std::string::npos?"":message.substr(end+4);auto headers=lower(message.substr(0,end));
  {std::lock_guard<std::mutex> lock(mutex);records.push_back({{"method",method},{"path",path},{"body",b64(Bytes(body.begin(),body.end()))},{"range",headers.find("range:")!=std::string::npos},{"referer",field(message,"Referer")},{"cookie",field(message,"Cookie")},{"agent",field(message,"User-Agent")}});}
  if(path=="/303"||path=="/managed-303"||path=="/307"||path=="/cross307"){
   const bool redirectToGet=path=="/303"||path=="/managed-303";
   auto code=redirectToGet?"303 See Other":"307 Temporary Redirect";auto target=redirectToGet?"/file":path=="/307"?"/echo":"http://localhost:"+std::to_string(port)+"/echo";
   sendAll(socket,std::string("HTTP/1.1 ")+code+"\r\nLocation: "+target+"\r\nContent-Length: 0\r\nConnection: close\r\n\r\n");
  }else if(path=="/busy")sendAll(socket,"HTTP/1.1 503 Service Unavailable\r\nRetry-After: 0\r\nContent-Length: 0\r\nConnection: close\r\n\r\n");
  else if(path=="/short")sendAll(socket,"HTTP/1.1 200 OK\r\nContent-Length: 50\r\nConnection: close\r\n\r\nshort");
  else if(path=="/file"){
   std::smatch match;bool range=std::regex_search(message,match,std::regex("Range: bytes=([0-9]+)-([0-9]+)",std::regex::icase));size_t first=range?(size_t)std::stoull(match[1]):0,last=range?(size_t)std::stoull(match[2]):payload.size()-1;
   auto text=std::string("HTTP/1.1 ")+(range?"206 Partial Content":"200 OK")+"\r\nETag: \"post-fixture\"\r\nContent-Length: "+std::to_string(last-first+1)+"\r\nConnection: close\r\n";
   if(range)text+="Content-Range: bytes "+std::to_string(first)+"-"+std::to_string(last)+"/"+std::to_string(payload.size())+"\r\n";
   sendAll(socket,text+"\r\n"+payload.substr(first,last-first+1));
  }else sendAll(socket,"HTTP/1.1 200 OK\r\nContent-Type: application/octet-stream\r\nContent-Length: "+std::to_string(body.size())+"\r\nConnection: close\r\n\r\n"+body);
 }catch(...){}shutdown(socket,SD_BOTH);closesocket(socket);}
public:
 unsigned short port=0;std::string payload;Json records=Json::array();
 FormFixture(){payload.resize(3*1024*1024+17);for(size_t i=0;i<payload.size();++i)payload[i]=(char)((i*37+11)%251);listener=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);sockaddr_in a{};a.sin_family=AF_INET;a.sin_addr.s_addr=htonl(INADDR_LOOPBACK);if(bind(listener,(sockaddr*)&a,sizeof(a))||listen(listener,32))throw std::runtime_error("Form fixture bind failed.");int n=sizeof(a);getsockname(listener,(sockaddr*)&a,&n);port=ntohs(a.sin_port);server=std::thread([this]{while(!stopping){fd_set set;FD_ZERO(&set);FD_SET(listener,&set);timeval wait{0,100000};if(select(0,&set,nullptr,nullptr,&wait)>0){auto s=accept(listener,nullptr,nullptr);if(s!=INVALID_SOCKET)clients.emplace_back([this,s]{serve(s);});}}});}
 ~FormFixture(){stopping=true;server.join();closesocket(listener);for(auto& client:clients)client.join();}
 std::string url(const char* path){return "http://127.0.0.1:"+std::to_string(port)+path;}
 Json snapshot(){std::lock_guard<std::mutex> lock(mutex);return records;}
};
static void postChecks(const fs::path& root){
 FormFixture fixture;udm::test::RestartTestCatalog fixtureCatalog(root/L"form-downloads");fixtureCatalog.current().state["Settings"]["DownloadFolder"]=utf8((root/L"post-files").wstring());fixtureCatalog.current().state["Settings"]["CategoryFolders"]=false;fixtureCatalog.current().state["Settings"]["ProxyMode"]="Connect directly";
 std::string body="export=monthly&token=fixture-secret&name=%E2%9C%93";Json request={{"method","POST"},{"contentType","application/x-www-form-urlencoded"},{"body",b64(Bytes(body.begin(),body.end()))}};
 auto msg=Json{{"action","add"},{"url",fixture.url("/echo")},{"filename","form.bin"},{"request",request},{"downloadLater",true}};
 auto job=fixtureCatalog.current().receive(msg);check(readPostRequest(job->data)["body"]==request["body"]&&job->data.dump().find("fixture-secret")==std::string::npos&&job->data.dump().find(str(request,"body"))==std::string::npos,"POST request survives encrypted browser handoff without plaintext body storage");
 fixtureCatalog.current().beginPrefetch(job);check(!fixtureCatalog.current().isActive(job)&&fixture.snapshot().empty(),"File Info never prefetches or submits a POST");
 auto other=request;other["body"]=b64(Bytes{'x'});auto different=fixtureCatalog.current().offerDownload(fixture.url("/echo"),"","other.bin","Main queue",true,{},other);auto get=fixtureCatalog.current().offerDownload(fixture.url("/echo"),"","get.bin");check(str(different->data,"DuplicateOf").empty()&&str(get->data,"DuplicateOf").empty(),"POST duplicate identity includes method and body, independently of GET");
 job->data["Status"]="Awaiting confirmation";check(fixtureCatalog.current().receive(msg)==job,"Repeated handoff of one pending POST reuses its download record");job->data["Status"]="Paused";
 auto malformed=request;malformed["contentType"]="text/plain\r\nInjected: yes";rejects([&]{validatePostRequest(malformed,fixture.url("/echo"));},"POST rejects injected Content-Type");malformed=request;malformed["body"]=b64(Bytes(MaxBrowserPostBytes+1,1));rejects([&]{validatePostRequest(malformed,fixture.url("/echo"));},"POST rejects bodies larger than 4 MiB");malformed=request;malformed["body"]="!";rejects([&]{validatePostRequest(malformed,fixture.url("/echo"));},"POST rejects malformed base64");
 rejects([&]{fixtureCatalog.current().configure(job,{{"Url",fixture.url("/other")}});},"POST properties cannot move a stored form body to a different endpoint");check(!fixtureCatalog.current().canRefreshAddress(job),"Generic URL refresh cannot turn a form download into GET");
 transfer(fixtureCatalog.current(),job,std::make_shared<Cancel>());auto first=fixture.snapshot();check(readText(job->target())==body&&first.size()==1&&str(first[0],"method")=="POST"&&!yes(first[0],"range")&&!yes(job->data,"RangeSupported"),"One exact POST streams and publishes without probes, ranges or repeat submissions");

 {
  // Check the publication commit separately from later worker cleanup saves.
  std::atomic_int hashSaves=0;
  std::atomic_bool published=false,finished=false;
  Manager managed(root/L"managed-form-finish");
  managed.state["Settings"]["CategoryFolders"]=false;
  managed.state["Settings"]["ProxyMode"]="Connect directly";
  auto saved=managed.add(fixture.url("/managed-303"),utf8((managed.root/L"files").wstring()),
                         "form.bin","Main queue",true,{},"",request);
  managed.resume(saved);
  managed.filePublished=[&](const JobPtr& record){
   if(record!=saved)return;
   const auto catalog=Json::parse(readText(managed.root/L"state.json"));
   const auto committed=catalog.at("Downloads").at(0);
   published=managed.isActive(saved)&&fs::is_regular_file(saved->target())&&
     str(committed,"Status")=="Complete"&&str(committed,"Sha256")==fileHash(saved->target());
  };
  managed.event=[&](const JobPtr& record,bool complete){if(record==saved&&complete)finished=true;};
  CapturedResponseTestAccess::saveCheckpoint(managed,[&](const char* point){
   if(std::string_view(point)!="publication-catalog-written")return;
   Lock lock(managed.mutex);
   if(str(saved->data,"Status")=="Complete"&&!str(saved->data,"Sha256").empty())++hashSaves;
  });
  managed.tick();
  const auto deadline=GetTickCount64()+5000;
  while(!finished&&GetTickCount64()<deadline)Sleep(10);
  const auto catalog=Json::parse(readText(managed.root/L"state.json"));
  const auto record=catalog.at("Downloads").at(0);
  check(finished&&hashSaves==1&&!record.at("FinishPhases").contains("LateHash"),
        "One publication commit carries the inline hash before UI completion");
  check(published,"Publication notifies the UI after its catalog commit and before worker cleanup");
  check(readText(saved->target())==fixture.payload&&str(record,"Sha256")==fileHash(saved->target()),
        "The final completion checkpoint contains the exact published file digest");
  managed.stop();
  CapturedResponseTestAccess::saveCheckpoint(managed,{});
 }

 for(size_t size:{size_t(65537),size_t(262145),size_t(2*1024*1024+17),MaxBrowserPostBytes}){
  Bytes data(size);for(size_t i=0;i<size;++i)data[i]=(unsigned char)((i*37+17)%256);
  auto large=request;large["body"]=b64(data);large["contentType"]="application/octet-stream";
  auto largeJob=fixtureCatalog.current().add(fixture.url("/echo"),"","large-form.bin","Main queue",true,{},"",large);
  auto start=fixture.snapshot().size();transfer(fixtureCatalog.current(),largeJob,std::make_shared<Cancel>());
  auto rows=fixture.snapshot();auto output=readText(largeJob->target(),MaxBrowserPostBytes+1);
  check(Bytes(output.begin(),output.end())==data&&rows.size()==start+1&&str(rows[start],"body")==str(large,"body")&&!yes(rows[start],"range"),"Large binary POST preserves exact bytes with one native request");
  Manager reopened(udm::test::savedClassicCatalog(fixtureCatalog.current()));auto saved=std::find_if(reopened.jobs.begin(),reopened.jobs.end(),[&](const auto& x){return x->id()==largeJob->id();});
  check(saved!=reopened.jobs.end()&&readPostRequest((*saved)->data)["body"]==large["body"],"Large encrypted POST body survives reopening the saved download catalog");
 }

 { // Bodies above the inline limit are staged in chunks over the pipe, sealed outside the catalog, and replayed byte for byte.
  const size_t size=6*1024*1024+13;Bytes data(size);for(size_t i=0;i<size;++i)data[i]=(unsigned char)((i*131+7)%256); // every byte value, including sequences that are not UTF-8
  const auto sha=sha256Hex(data);auto partOf=[&](const std::string& t){return postBodyPath(fixtureCatalog.current().root,t,L".part");};auto binOf=[&](const std::string& t){return postBodyPath(fixtureCatalog.current().root,t,L".bin");};
  rejects([&]{beginStagedPostBody(fixtureCatalog.current(),{{"size",(i64)MaxBrowserPostBytes},{"sha256",sha},{"contentType","application/octet-stream"}});},"Staging rejects bodies that fit the inline limit");
  rejects([&]{beginStagedPostBody(fixtureCatalog.current(),{{"size",(i64)MaxStagedPostBytes+1},{"sha256",sha},{"contentType","application/octet-stream"}});},"Staging rejects bodies above 64 MiB");
  rejects([&]{beginStagedPostBody(fixtureCatalog.current(),{{"size",(i64)size},{"sha256",sha},{"contentType","text/plain\r\nInjected: yes"}});},"Staging rejects an injected content type");
  auto begun=beginStagedPostBody(fixtureCatalog.current(),{{"size",(i64)size},{"sha256",sha},{"contentType","application/octet-stream"}});const auto token=str(begun,"bodyToken");
  check(yes(begun,"ok")&&postBodyToken(token)&&num(begun,"chunkBytes")==(i64)PostBodyChunkBytes&&fs::exists(partOf(token)),"Staging opens a part file and advertises the chunk size");
  auto chunk=[&](size_t offset,size_t count){return appendStagedPostBody(fixtureCatalog.current(),{{"bodyToken",token},{"offset",(i64)offset},{"data",b64(Bytes(data.begin()+offset,data.begin()+offset+count))}});};
  rejects([&]{chunk(PostBodyChunkBytes,size-PostBodyChunkBytes);},"Chunks must arrive in order");
  rejects([&]{appendStagedPostBody(fixtureCatalog.current(),{{"bodyToken","0123456789abcdef0123456789abcdef"},{"offset",0},{"data",b64(Bytes{1})}});},"Unknown body tokens are rejected");
  rejects([&]{appendStagedPostBody(fixtureCatalog.current(),{{"bodyToken",token},{"offset",0},{"data",b64(Bytes(PostBodyChunkBytes+1,1))}});},"Chunks above the frame budget are rejected");
  rejects([&]{finishStagedPostBody(fixtureCatalog.current(),{{"bodyToken",token}});},"An incomplete body cannot be finished");
  size_t sent=0;bool acknowledged=true;while(sent<size){auto n=std::min(PostBodyChunkBytes,size-sent);auto reply=chunk(sent,n);sent+=n;acknowledged=acknowledged&&yes(reply,"ok")&&num(reply,"received")==(i64)sent;}
  check(acknowledged&&fs::file_size(partOf(token))==size,"Each chunk is acknowledged with the bytes received so far");
  rejects([&]{appendStagedPostBody(fixtureCatalog.current(),{{"bodyToken",token},{"offset",(i64)size},{"data",b64(Bytes{1})}});},"Chunks past the declared size are rejected");
  auto finished=finishStagedPostBody(fixtureCatalog.current(),{{"bodyToken",token}});auto request=finished["request"];
  check(yes(finished,"ok")&&str(request,"bodyFile")==token&&num(request,"bodySize")==(i64)size&&str(request,"bodySha256")==sha&&fs::exists(binOf(token))&&!fs::exists(partOf(token)),"Finishing verifies the checksum and seals the body file");
  auto stored=readText(binOf(token),MaxStagedPostBytes*2);check(stored.size()>=size&&stored.find(std::string(data.begin()+4096,data.begin()+4096+256))==std::string::npos,"The sealed body file holds no plaintext run of the body");
  check(finishStagedPostBody(fixtureCatalog.current(),{{"bodyToken",token}})==finished&&readText(binOf(token),MaxStagedPostBytes*2)==stored,"Retrying a sealed token returns the same receipt without rewriting its contents");
  auto forged=request;forged["bodyFile"]="../state.json";rejects([&]{validatePostRequest(forged,fixture.url("/echo"));},"Body references are bare hex tokens, never paths");
  forged=request;forged["bodySize"]=(i64)MaxBrowserPostBytes;rejects([&]{validatePostRequest(forged,fixture.url("/echo"));},"A staged reference cannot describe an inline-sized body");
  forged=request;forged["body"]="";rejects([&]{validatePostRequest(forged,fixture.url("/echo"));},"A request carries either inline bytes or a staged reference, not both");
  auto staged=fixtureCatalog.current().add(fixture.url("/echo"),"","staged-form.bin","Main queue",true,{},"",request);
  check(!str(staged->data,"ProtectedRequest").empty()&&staged->data.dump().size()<8192&&readPostRequest(staged->data)["bodyFile"]==token,"The download record keeps a small reference to the staged body rather than the bytes");
  auto start=fixture.snapshot().size();transfer(fixtureCatalog.current(),staged,std::make_shared<Cancel>());auto rows=fixture.snapshot();auto output=readText(staged->target(),MaxStagedPostBytes+1);
  check(Bytes(output.begin(),output.end())==data&&rows.size()==start+1&&str(rows[start],"body")==b64(data)&&str(rows[start],"method")=="POST"&&!yes(rows[start],"range"),"A staged body is submitted once with exactly the original bytes");
  {auto& reopened=fixtureCatalog.restart();auto saved=std::find_if(reopened.jobs.begin(),reopened.jobs.end(),[&](const auto& x){return x->id()==staged->id();});
   check(saved!=reopened.jobs.end()&&readStagedPostBody(reopened,readPostRequest((*saved)->data))==data&&fs::exists(binOf(token)),"The staged body survives reopening the catalog and still verifies");}
  const auto rebind=[&](JobPtr& previous){
   for(const auto& current:fixtureCatalog.current().jobs)if(current->id()==previous->id()){previous=current;return;}
   throw std::runtime_error("Saved POST job missing after restart");
  };
  rebind(staged);rebind(job);
  auto copy=fixtureCatalog.current().redownload(staged);check(readPostRequest(copy->data)["bodyFile"]==token,"Redownload shares the staged body reference");
  {auto exported=exportCatalog(fixtureCatalog.current(),{copy},true)["Downloads"][0];check(yes(exported,"RequiresRequestCapture")&&!exported.contains("ProtectedRequest")&&!exportCatalog(fixtureCatalog.current(),{staged},true)["Downloads"][0].contains("ProtectedRequest"),"Catalog export never carries a staged body reference, even with credentials");}
  fixtureCatalog.current().remove(staged);check(fs::exists(binOf(token)),"The body file stays while another record references it");fixtureCatalog.current().remove(copy);check(!fs::exists(binOf(token)),"Removing the last reference deletes the body file");
  rejects([&]{fixtureCatalog.current().add(fixture.url("/echo"),"","missing.bin","Main queue",true,{},"",request);},"Admission rejects an already missing body");
  writeBytes(binOf(token),Bytes(stored.begin(),stored.end()));auto orphan=fixtureCatalog.current().add(fixture.url("/echo"),"","orphan.bin","Main queue",true,{},"",request);check(fs::remove(binOf(token)),"Simulate loss after admission");rejects([&]{transfer(fixtureCatalog.current(),orphan,std::make_shared<Cancel>());},"A missing staged body stops the transfer before any request");
  check(fixture.snapshot().size()==rows.size()&&!yes(orphan->data,"PostAttempted"),"A stopped transfer sends nothing and leaves the form unattempted");fixtureCatalog.current().remove(orphan);
  Bytes other=data;other[100]^=1;auto bad=beginStagedPostBody(fixtureCatalog.current(),{{"size",(i64)size},{"sha256",sha256Hex(other)},{"contentType","application/octet-stream"}});const auto badToken=str(bad,"bodyToken");
  sent=0;while(sent<size){auto n=std::min(PostBodyChunkBytes,size-sent);appendStagedPostBody(fixtureCatalog.current(),{{"bodyToken",badToken},{"offset",(i64)sent},{"data",b64(Bytes(data.begin()+sent,data.begin()+sent+n))}});sent+=n;}
  rejects([&]{finishStagedPostBody(fixtureCatalog.current(),{{"bodyToken",badToken}});},"A body whose bytes do not match the declared checksum is rejected");
  check(!fs::exists(partOf(badToken))&&!fs::exists(binOf(badToken)),"A rejected staging leaves no files behind");
  {std::ofstream stray(partOf("ffffffffffffffffffffffffffffffff"),std::ios::binary);stray<<"left by a crash";}pruneStagedPostBodies(fixtureCatalog.current());check(!fs::exists(partOf("ffffffffffffffffffffffffffffffff")),"Part files no staging owns are pruned");
 }
 {Manager full(root/L"post-catalog-limit");full.state["Settings"]["DownloadFolder"]=utf8((root/L"post-catalog-files").wstring());full.save();auto saved=readText(full.root/L"state.json");
  full.state["FixturePadding"]=std::string(32*1024*1024-512,'x');
  rejects([&]{full.add(fixture.url("/echo"),"","overflow.bin","Main queue",true,{},"",request);},"A POST that would exceed reloadable history size is rejected before acknowledgement");
  check(full.jobs.empty()&&readText(full.root/L"state.json")==saved&&Manager(udm::test::savedClassicCatalog(full)).jobs.empty(),"Oversized history keeps the previous catalog readable and rolls back the new job");
  full.state.erase("FixturePadding");
 }
 auto copy=fixtureCatalog.current().redownload(job);check(readPostRequest(copy->data)==readPostRequest(job->data),"Explicit redownload retains the encrypted form request");
 auto normal=exportCatalog(fixtureCatalog.current(),{job});check(yes(normal["Downloads"][0],"RequiresRequestCapture")&&!normal["Downloads"][0].contains("ProtectedRequest"),"Catalog omits POST bodies unless encrypted credentials are explicitly included");
 Manager imported(root/L"post-import");importCatalog(imported,normal,utf8((root/L"post-import-files").wstring()));rejects([&]{imported.resume(imported.jobs[0]);},"Catalog without a form body requires browser recapture rather than GET");auto protectedCopy=exportCatalog(fixtureCatalog.current(),{job},true);Manager restored(root/L"post-import-encrypted");importCatalog(restored,protectedCopy,utf8((root/L"post-import-encrypted-files").wstring()),true);check(readPostRequest(restored.jobs[0]->data)==readPostRequest(job->data),"Encrypted catalog restores the exact form request for the same Windows account");
 auto make=[&](const char* route){return fixtureCatalog.current().add(fixture.url(route),"","post.bin","Main queue",true,{},"",request);};
 auto redirect=make("/303");size_t before=fixture.snapshot().size();transfer(fixtureCatalog.current(),redirect,std::make_shared<Cancel>());auto records=fixture.snapshot();int posts=0,gets=0;for(size_t i=before;i<records.size();++i)(str(records[i],"method")=="POST"?posts:gets)++;check(posts==1&&gets==1&&readText(redirect->target())==fixture.payload,"303 uses one full GET for a file below the parallel threshold");
 auto same=make("/307");before=fixture.snapshot().size();transfer(fixtureCatalog.current(),same,std::make_shared<Cancel>());records=fixture.snapshot();check(records.size()==before+2&&str(records[before],"body")==str(records[before+1],"body")&&readText(same->target())==body,"Same-origin 307 preserves exact form body");
 auto cross=make("/cross307");before=fixture.snapshot().size();rejects([&]{transfer(fixtureCatalog.current(),cross,std::make_shared<Cancel>());},"Cross-origin 307 does not disclose the form body");check(fixture.snapshot().size()==before+1,"Cross-origin POST redirect sends no request to the new origin");
 auto busy=make("/busy");before=fixture.snapshot().size();rejects([&]{transfer(fixtureCatalog.current(),busy,std::make_shared<Cancel>());},"Failed form submission surfaces its HTTP error");check(fixture.snapshot().size()==before+1,"503 does not cause automatic form resubmission");rejects([&]{transfer(fixtureCatalog.current(),busy,std::make_shared<Cancel>());},"Repeated worker invocation cannot replay an attempted form");check(fixture.snapshot().size()==before+1,"Attempt marker persists before the first network submission");
 busy->data["Status"]="Failed";fixtureCatalog.current().resume(busy);check(!yes(busy->data,"PostAttempted"),"Explicit Start re-arms a failed form submission");fixtureCatalog.current().pause(busy);
 auto shortJob=make("/short");rejects([&]{transfer(fixtureCatalog.current(),shortJob,std::make_shared<Cancel>());},"Truncated POST response is never published as complete");check(!fs::exists(shortJob->target()),"Truncated form response preserves the output destination");
}
static void completionActionChecks(const fs::path& root){
 Manager m(root/L"completion-actions");auto job=m.add("https://example.test/file.bin",utf8((root/L"completion-files").wstring()));
 check(m.takeDownloadCompletion(job).empty(),"Completion actions are off by default");rejects([&]{m.setCompletionAction(job,"Launch command",30);},"Completion action rejects arbitrary commands");rejects([&]{m.setCompletionAction(job,"Restart",1);},"Completion actions require a cancellable countdown");
 m.setCompletionAction(job,"Exit UDM",30,true);check(m.takeDownloadCompletion(job).empty()&&yes(job->data,"CompletionActionArmed"),"Incomplete downloads cannot trigger their completion action");job->data["Status"]="Complete";auto spec=m.takeDownloadCompletion(job);check(str(spec,"Action")=="Exit UDM"&&num(spec,"DelaySeconds")==30&&yes(spec,"WaitForOthers"),"Successful completion produces the explicitly selected action and wait policy");check(m.takeDownloadCompletion(job).empty()&&!yes(job->data,"CompletionActionArmed"),"Completion action is consumed and saved exactly once");
 rejects([&]{m.setCompletionAction(job,"Shut down");},"Already completed downloads cannot be armed after the fact");m.setCompletionAction(job,"None");check(!exportCatalog(m,{job},true)["Downloads"][0].contains("CompletionActionArmed"),"Catalogs never import armed system actions");
}
