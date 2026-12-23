#include "FreshCatalogRoot.hpp"
#include "CatalogDirectoryLease.hpp"
#include <iostream>
#include <future>
#include "TransferFixture.hpp"
#include "RecoverySession.hpp"
using namespace udm;
static Json inventory(const fs::path& root){Json value=Json::object();if(fs::exists(root))for(const auto& e:fs::recursive_directory_iterator(root))if(e.is_regular_file())value[utf8(e.path().lexically_relative(root).wstring())]={{"hash",fileHash(e.path())},{"size",e.file_size()},{"stamp",e.last_write_time().time_since_epoch().count()}};return value;}
static DWORD crash(const fs::path& target,const std::string& phase){wchar_t exe[32768];auto count=GetModuleFileNameW(nullptr,exe,32768);auto command=quote(std::wstring(exe,count))+L" --crash "+quote(target.wstring())+L" "+wide(phase);STARTUPINFOW startup{sizeof(startup)};PROCESS_INFORMATION info{};if(!CreateProcessW(exe,command.data(),nullptr,nullptr,FALSE,CREATE_NO_WINDOW,nullptr,nullptr,&startup,&info))throw std::runtime_error("Cannot launch fresh-root crash child.");Handle process(info.hProcess),thread(info.hThread);if(WaitForSingleObject(process.h,20000)!=WAIT_OBJECT_0)throw std::runtime_error("Fresh-root crash child remains live.");DWORD code=0;GetExitCodeProcess(process.h,&code);return code;}
int wmain(int argc,wchar_t**argv){
 if(argc==6&&std::wstring_view(argv[1])==L"--pause"){
  try{FreshCatalogRoot::create(argv[2],[&](const char* phase,const fs::path&){if(phase==utf8(argv[3])){atomicText(argv[4],"ready",false);auto deadline=GetTickCount64()+30000;while(!fs::exists(argv[5])){if(GetTickCount64()>deadline)throw std::runtime_error("Creation gate timed out.");Sleep(10);}}});return 0;}catch(const std::exception& e){std::cerr<<e.what();return 4;}
 }
 if(argc==3&&std::wstring_view(argv[1])==L"--publish"){FreshCatalogRoot::create(argv[2]);return 0;}
 if(argc==4&&std::wstring_view(argv[1])==L"--crash"){FreshCatalogRoot::create(argv[2],[&](const char* phase,const fs::path&){if(phase==utf8(argv[3])){TerminateProcess(GetCurrentProcess(),197);ExitProcess(198);}});return 9;}
 if(argc!=2)return 2;const auto root=fs::absolute(argv[1]);if(fs::exists(root))return 3;fs::create_directories(root);Json checks=Json::array(),cuts=Json::array(),extraChildren=Json::array();std::string error;auto check=[&](bool ok,const char* label){checks.push_back({{"name",label},{"passed",ok}});if(!ok)throw std::runtime_error(label);};
 try{
  {
   const auto data=root/L"desktop-parent"/L"new-profile";
   check(FreshCatalogRoot::prepareDesktop(data),"Desktop publishes a new nested profile");
   const auto pending=inventory(data);
   check(!FreshCatalogRoot::prepareDesktop(data)&&inventory(data)==pending,"Retry leaves the pending published profile intact");
   FreshCatalogRoot::initializeDesktop(data);
   {CatalogDirectoryLease lease(data);Manager desktop(data,Manager::StartupRecovery::Desktop);
    const auto image=desktop.snapshot();
    check(num(image,"Schema")==9&&num(image,"RestartProtocol")==5,"Desktop admits grouped recovery before the first download");
    desktop.save();desktop.stop();}
   const auto ready=inventory(data);
   check(!FreshCatalogRoot::prepareDesktop(data)&&inventory(data)==ready,"Reopening a ready profile never republishes it");
   {CatalogDirectoryLease lease(data);Manager desktop(data,Manager::StartupRecovery::Desktop);
    check(num(desktop.snapshot(),"Schema")==9,"Desktop reopens the initialized recovery profile");}
   const auto classic=root/L"classic";fs::create_directory(classic);
   check(!FreshCatalogRoot::prepareDesktop(classic)&&fs::is_empty(classic),"An existing empty directory is not adopted");
   {Manager legacy(classic);legacy.save();}
   const auto saved=inventory(classic);
   check(!FreshCatalogRoot::prepareDesktop(classic)&&inventory(classic)==saved,"Classic profile bytes and timestamps remain unchanged");
   const auto origin=root/L"explicit-origin";FreshCatalogRoot::create(origin);
   const auto original=inventory(origin);
   check(!FreshCatalogRoot::prepareDesktop(origin)&&inventory(origin)==original,"Explicit format four remains unchanged");
  }
  {
   const auto source=root/L"classic-profile",dest=root/L"migrated",file=root/L"saved"/L"complete.bin";
   // Elevated runners may assign Administrators as the default owner. Model
   // the per-user profile explicitly without changing an existing directory.
   auto userDirectory=[](const fs::path& path){
    HANDLE token=nullptr;DWORD length=0;
    if(!OpenProcessToken(GetCurrentProcess(),TOKEN_QUERY,&token))throw std::runtime_error("Cannot query fixture user.");
    Handle guard(token);GetTokenInformation(token,TokenUser,nullptr,0,&length);Bytes bytes(length);
    if(!GetTokenInformation(token,TokenUser,bytes.data(),length,&length))throw std::runtime_error("Cannot identify fixture user.");
    SECURITY_DESCRIPTOR descriptor{};
    SECURITY_ATTRIBUTES attributes{sizeof(SECURITY_ATTRIBUTES),&descriptor,FALSE};
    if(!InitializeSecurityDescriptor(&descriptor,SECURITY_DESCRIPTOR_REVISION)||
       !SetSecurityDescriptorOwner(&descriptor,reinterpret_cast<TOKEN_USER*>(bytes.data())->User.Sid,FALSE)||
       !CreateDirectoryW(path.c_str(),&attributes))throw std::runtime_error("Cannot create per-user fixture directory.");
   };
   userDirectory(source);
   auto refuses=[&](const fs::path& target){
    try{FreshCatalogRoot::migrateClassic(source,target);}catch(const std::exception&){return true;}return false;
   };
   {Manager live(source);live.state["Settings"]["CategoryFolders"]=false;
    live.state["Settings"]["Retries"]=7;
    auto first=live.add("https://example.invalid/one",utf8(file.parent_path().wstring()),"complete.bin","Main queue",true);
    fs::create_directories(file.parent_path());writeBytes(file,Bytes{'o','k'});
    first->data["Status"]="Complete";first->data["Size"]=2;first->data["Received"]=2;
    first->data["Sha256"]=fileHash(file);
    auto second=live.add("https://example.invalid/two",utf8(file.parent_path().wstring()),"paused.bin","Main queue",true);
    second->data["Status"]="Paused";live.save();
    check(refuses(dest)&&!fs::exists(dest),"Migration refuses an active source writer");}
   {CatalogDirectoryLease recovery(source);check(refuses(dest)&&!fs::exists(dest),"Migration refuses a live recovery session");}
   const auto original=inventory(source);auto state=parseCatalogDocument(readText(source/L"state.json"));
   check(refuses(source/L"child")&&!fs::exists(source/L"child"),"Migration cannot create a nested profile");
   fs::create_directory(source/L"parts");
   check(refuses(dest)&&!fs::exists(dest),"Unaccounted parts prevent profile publication");
   fs::remove(source/L"parts");
   const auto invalid=root/L"invalid-profile";userDirectory(invalid);
   for(const auto& issue:{"partial","duplicate","active","receipt"}){
    auto bad=state;auto& paused=bad["Downloads"][1];
    if(std::string(issue)=="partial")paused["Received"]=1;
    if(std::string(issue)=="duplicate")paused["Id"]=bad["Downloads"][0]["Id"];
    if(std::string(issue)=="active")paused["Status"]="Downloading";
    if(std::string(issue)=="receipt")bad["RestartRetiredSources"]=Json::object();
    atomicText(invalid/L"state.json",bad.dump(),false);
    bool rejected=false;try{FreshCatalogRoot::migrateClassic(invalid,dest);}catch(...){rejected=true;}
    check(rejected&&!fs::exists(dest),"Migration rejects partial, ambiguous, active and recovery-bearing input before publication");
   }
   auto large=state;large["Settings"]["FixturePadding"]=std::string(1100000,'x');
   atomicText(invalid/L"state.json",large.dump(),false);
   auto largeDest=root/L"large-migration";
   FreshCatalogRoot::migrateClassic(invalid,largeDest);FreshCatalogRoot::initializeDesktop(largeDest);
   check(parseCatalogDocument(readText(largeDest/L"state.json")).at("Settings")==large.at("Settings"),"A migrated catalog over one MiB retains its exact settings");
   const auto result=FreshCatalogRoot::migrateClassic(source,dest);
   check(num(result,"downloads")==2&&inventory(source)==original,"Migration publishes both jobs without changing the source");
   auto migrated=parseCatalogDocument(readText(dest/L"state.json"));
   check(num(migrated,"Schema")==9&&num(migrated,"RestartProtocol")==5&&
         migrated.at("Downloads")==state.at("Downloads")&&migrated.at("Queues")==state.at("Queues")&&
         migrated.at("Settings")==state.at("Settings"),"New origin retains the complete history, queues and settings");
   FreshCatalogRoot::initializeDesktop(dest);
   {Manager desktop(dest,Manager::StartupRecovery::Desktop);
    check(desktop.jobs.size()==2&&desktop.jobs.front()->target()==file&&readText(file)=="ok"&&
          str(desktop.jobs.back()->data,"Status")=="Paused","Migrated desktop retains file links and paused status");}
   const auto saved=inventory(dest);
   check(refuses(dest)&&inventory(dest)==saved&&inventory(source)==original,"Repeat migration cannot overwrite either catalog");
   const auto copy=root/L"center-copy";
   {
    RecoveryDataLease center(source);
    check(refuses(copy)&&!fs::exists(copy),"External migration cannot borrow Recovery Center ownership");
    writeBytes(center.marker(),Bytes{'x'});
    bool blocked=false;
    try{center.migrateClassic(copy);}catch(...){blocked=true;}
    check(blocked&&!fs::exists(copy),"Pending restore blocks the copy before publication");
    fs::remove(center.marker());
    auto result=std::async(std::launch::async,[&]{return center.migrateClassic(copy);}).get();
    check(yes(result,"initialized")&&num(result,"downloads")==2,"Recovery worker initializes the copied profile while retaining ownership");
    blocked=false;
    try{center.migrateClassic(copy);}catch(...){blocked=true;}
    check(blocked,"Recovery Center refuses to overwrite its copy");
   }
   check(parseCatalogDocument(readText(copy/L"state.json")).at("Downloads")==state.at("Downloads"),"Recovery Center publishes the exact original records");
   {Manager opened(copy,Manager::StartupRecovery::Desktop);
    check(opened.snapshot().at("Downloads")==parseCatalogDocument(readText(dest/L"state.json")).at("Downloads"),
          "Desktop normalizes both migration paths identically");opened.stop();}
   check(inventory(source)==original,"Recovery Center leaves the source inventory intact");
   WSADATA wsa{};if(WSAStartup(MAKEWORD(2,2),&wsa))throw std::runtime_error("Cannot start loopback fixture.");
   for(bool external:{false,true})for(bool single:{false,true}){
    auto area=root/(external?L"external-http":L"local-http");
    fs::create_directories(area);
    auto profile=area/(single?L"http-data":L"http-parts");
    auto target=area/(single?L"resume-data":L"resume-parts");
    auto temp=area/L"temporary";
    userDirectory(profile);
    TransferFixture server(1024*1024,0,0);
    auto expected=profile.parent_path()/(single?L"data-expected.bin":L"parts-expected.bin");
    server.expected(expected);auto hash=fileHash(expected);
    {
     Manager m(profile);auto prefs=m.state["Settings"];prefs["ProxyMode"]="Connect directly";
     if(external)prefs["TemporaryFolder"]=utf8(temp.wstring());
     prefs["CategoryFolders"]=false;prefs["DownloadFolder"]=utf8((area/L"saved").wstring());m.setSettings(prefs);
     auto job=m.add(server.url("/steady"),"",single?"data.bin":"parts.bin","Main queue",true,{},hash);
     job->data["Status"]="Paused";job->data["Size"]=server.size;job->data["ETag"]="\"persistent-fixture-v1\"";
     job->data["RangeSupported"]=true;job->data["Received"]=262144;
     job->data["Segments"]=Json::array({{{"Index",0},{"Start",0},{"End",server.size-1},{"Done",262144}}});
     auto folder=(external?temp/L"UDM-parts":profile/L"parts")/wide(job->id());
     fs::create_directories(folder.parent_path());userDirectory(folder);
     if(external)job->data["PartsFolder"]=utf8(folder.wstring());
     Bytes prefix(262144);for(size_t i=0;i<prefix.size();++i)prefix[i]=(unsigned char)TransferFixture::value((i64)i);
     writeBytes(folder/(single?wide(job->id())+L".data":std::wstring(L"0000.part")),prefix);m.save();
    }
    auto before=inventory(profile);
    auto originalTemp=inventory(temp);
    auto receipt=FreshCatalogRoot::migrateClassic(profile,target);FreshCatalogRoot::initializeDesktop(target);
    check(num(receipt,"externalPartialDownloads")==int(external),"Receipt identifies external temporary storage");
    {Manager restored(target,Manager::StartupRecovery::Desktop);
     auto job=restored.jobs.front();
     if(external)check(str(restored.state.at("Settings"),"TemporaryFolder").empty()&&
       str(job->data,"PartsFolder")==utf8((target/L"parts"/wide(job->id())).wstring()),"Migrated retry cannot reuse configured external storage");
     transfer(restored,job,std::make_shared<Cancel>());
     check(server.resumedPrefix,"Migrated download issues a range request at the retained prefix boundary");
     check(str(job->data,"Status")=="Complete"&&fileHash(job->target())==hash,"Resume produces the complete expected file");}
    check(before==inventory(profile)&&originalTemp==inventory(temp),"Finishing the migrated job preserves the original partial profile");
   }
   WSACleanup();
   for(bool remote:{false,true}){
    auto area=root/(remote?L"remote-media":L"local-media");fs::create_directories(area);
    auto source=area/L"classic",target=area/L"copy",temporary=area/L"temporary";
    userDirectory(source);
    auto catalog=state;
    auto& job=catalog["Downloads"][1];
    const auto id=str(job,"Id"),trackId=guid();
    auto folder=(remote?temporary/L"UDM-media":source/L"media")/wide(id);
    if(remote){fs::create_directories(folder.parent_path());userDirectory(folder);}else fs::create_directories(folder);
    auto track=Json{{"Id",trackId},{"Url","https://r1---sn.googlevideo.com/videoplayback"},
      {"Folder",utf8(folder.wstring())},{"FileName","audio.mp4"},{"Status","Complete"},
      {"Size",4},{"Received",4},{"Sha256",""}};
    if(remote){
     track["Status"]="Paused";track["Size"]=8;track["Received"]=4;
     track["Segments"]=Json::array({{{"Index",0},{"Start",0},{"End",7},{"Done",4}}});
     auto part=folder/L"parts"/wide(trackId);fs::create_directories(part);
     track["PartsFolder"]=utf8(part.wstring());
     writeBytes(part/L"0000.part",Bytes{'t','e','s','t'});
    }else{
     writeBytes(folder/L"audio.mp4",Bytes{'t','e','s','t'});
     track["Sha256"]=fileHash(folder/L"audio.mp4");
    }
    job["Audio"]=track;job["Video"]=nullptr;job["MediaOutput"]="audio";
    job["SourceUrl"]="https://www.youtube.com/watch?v=abcdefghijk";
    job["MediaFolder"]=utf8(folder.wstring());
    if(!remote){
     auto prepared=fs::path(wide(str(job,"Folder")))/(L".udm-"+wide(id)+L".muxing.m4a");
     fs::create_directories(prepared.parent_path());
     writeBytes(prepared,Bytes{'s','a','v','e','d'});
     auto selection=Job(job);
     job["RetainedMediaOutput"]={{"Version",1},{"Path",utf8(prepared.wstring())},
       {"Size",5},{"Sha256",fileHash(prepared)},
       {"Binding",retainedYouTubeOutputBinding(selection)}};
    }
    if(remote)catalog["Settings"]["TemporaryFolder"]=utf8(temporary.wstring());
    atomicText(source/L"state.json",catalog.dump(),false);
    const auto original=inventory(folder);
    auto receipt=FreshCatalogRoot::migrateClassic(source,target);
    check(num(receipt,"mediaDownloads")==1,"Migration accounts for a saved media job");
    if(!remote){
     const auto copied=fs::path(wide(str(job["RetainedMediaOutput"],"Path")));
     auto rewritten=parseCatalogDocument(readText(target/L"state.json"));
     auto prepared=retainedMediaOutputPath(rewritten["Downloads"][1]);
     check(prepared==target/L"prepared"/copied.filename()&&fileHash(prepared)==fileHash(copied)&&
       num(receipt,"preparedOutputs")==1,"Prepared output is copied independently with its receipt");
     auto altered=catalog;
     altered["Downloads"][1]["RetainedMediaOutput"]["Sha256"]=std::string(64,'0');
     atomicText(source/L"state.json",altered.dump(),false);
     bool refused=false;
     try{FreshCatalogRoot::migrateClassic(source,area/L"bad-copy");}catch(...){refused=true;}
     check(refused&&!fs::exists(area/L"bad-copy"),"Changed prepared digest is rejected before publication");
     atomicText(source/L"state.json",catalog.dump(),false);
    }
    FreshCatalogRoot::initializeDesktop(target);
    {Manager opened(target,Manager::StartupRecovery::Desktop);
     auto restored=opened.jobs.back();
     const auto copied=target/L"media"/wide(id);
     check(restored->audio&&str(restored->audio->data,"Folder")==utf8(copied.wstring())&&
       (remote?(str(restored->audio->data,"PartsFolder")==utf8((copied/L"parts"/wide(trackId)).wstring())&&
                readText(copied/L"parts"/wide(trackId)/L"0000.part")=="test"):
               fileHash(restored->audio->target())==str(track,"Sha256")),
       "Saved track progress and catalog reopen from the copy");
     opened.stop();}
    check(inventory(folder)==original,"The original media workspace remains unchanged");
    if(!remote){
     auto originalPrepared=fs::path(wide(str(job["RetainedMediaOutput"],"Path")));
     auto originalHash=fileHash(originalPrepared);
     {Manager opened(target,Manager::StartupRecovery::Desktop);
      auto restored=opened.jobs.back();
      auto reused=publishRetainedMediaOutput(opened,restored,std::make_shared<Cancel>(),retainedYouTubeOutputBinding);
      check(reused&&fileHash(restored->target())==originalHash&&
        yes(restored->data,"ReusedPrefetchedOutput"),"Copied prepared output publishes to the final destination");
      opened.stop();}
     check(fs::exists(originalPrepared)&&fileHash(originalPrepared)==originalHash,
       "Publishing the copied output leaves the original prepared file intact");
    }else if(fs::exists(appDir()/L"tools"/L"ffmpeg.exe")){
     auto completed=area/L"completed",finished=area/L"finished";
     userDirectory(completed);
     auto saved=catalog;
     auto& candidate=saved["Downloads"][1];
     auto& audio=candidate["Audio"];
     auto completedOutput=area/L"completed-output";
     fs::create_directories(completedOutput);
     candidate["Folder"]=utf8(completedOutput.wstring());
     candidate["FileName"]="completed-audio.m4a";
     auto completedTemporary=area/L"completed-temporary";
     auto workspace=completedTemporary/L"UDM-media"/wide(str(candidate,"Id"));
     fs::create_directories(workspace.parent_path());userDirectory(workspace);
     saved["Settings"]["TemporaryFolder"]=utf8(completedTemporary.wstring());
     candidate["MediaFolder"]=utf8(workspace.wstring());
     audio["Folder"]=utf8(workspace.wstring());
     auto inputAudio=area/L"test-audio.m4a";
     Cancel cancel;
     execute(appDir()/L"tools"/L"ffmpeg.exe",{L"-hide_banner",L"-loglevel",L"error",L"-nostdin",L"-y",
       L"-f",L"lavfi",L"-i",L"sine=frequency=440:duration=1",L"-c:a",L"aac",inputAudio.wstring()},30,cancel);
     fs::copy_file(inputAudio,workspace/L"audio.mp4",fs::copy_options::overwrite_existing);
     audio["Status"]="Complete";audio["Received"]=fs::file_size(inputAudio);audio["Size"]=fs::file_size(inputAudio);
     audio["Sha256"]="";audio.erase("PartsFolder");
     candidate["MediaFolder"]=utf8(workspace.wstring());
     atomicText(completed/L"state.json",saved.dump(),false);
     auto sourceHash=fileHash(workspace/L"audio.mp4");
     auto migration=FreshCatalogRoot::migrateClassic(completed,finished);
     auto copiedCatalog=parseCatalogDocument(readText(finished/L"state.json"));
     check(str(copiedCatalog["Downloads"][1]["Audio"],"Sha256")==sourceHash,
       "Migration records the verified digest of a completed track without a saved hash");
     FreshCatalogRoot::initializeDesktop(finished);
     {Manager opened(finished,Manager::StartupRecovery::Desktop);
      auto restored=opened.jobs.back();
      mediaTransfer(opened,restored,std::make_shared<Cancel>());
      check(num(migration,"mediaDownloads")==1&&str(restored->data,"Status")=="Complete"&&
        fileHash(restored->target())==str(restored->data,"Sha256"),
        "Migrated completed audio track publishes a verified output");
      opened.stop();}
     check(fileHash(workspace/L"audio.mp4")==sourceHash,"Completed media transfer preserves the original track");
    }
   }
   {
    auto profile=root/L"mixed-profile",target=root/L"mixed-copy",temp=root/L"mixed-temporary";
    userDirectory(profile);
    auto record=state;
    record["Settings"]["TemporaryFolder"]=utf8(temp.wstring());
    const auto local=wide(str(record["Downloads"][0],"Id")),outside=wide(str(record["Downloads"][1],"Id"));
    auto storage=temp/L"UDM-parts",folder=storage/outside;
    fs::create_directories(storage);userDirectory(folder);
    fs::create_directories(profile/L"parts"/local);
    for(auto& row:record["Downloads"]){
     row["Status"]="Paused";row["Received"]=2;row["Size"]=5;
     row["Segments"]=Json::array({{{"Index",0},{"Start",0},{"End",4},{"Done",2}}});
    }
    auto& paused=record["Downloads"][1];paused["PartsFolder"]=utf8(folder.wstring());
    writeBytes(profile/L"parts"/local/L"0000.part",Bytes{'a','b'});
    writeBytes(folder/L"0000.part",Bytes{'c','d'});
    writeBytes(storage/L"unrelated.bin",Bytes{'x'});
    auto reject=[&](const Json& bad){
     atomicText(profile/L"state.json",bad.dump(),false);
     try{FreshCatalogRoot::migrateClassic(profile,target);}catch(...){return !fs::exists(target);}
     return false;
    };
    auto wrong=record;wrong["Downloads"][1]["PartsFolder"]=utf8((storage/local).wstring());
    check(reject(wrong),"Foreign job path rejected");
    wrong=record;wrong["Settings"]["TemporaryFolder"]="";
    check(reject(wrong),"External storage requires its matching setting");
    wrong=record;wrong["Settings"]["TemporaryFolder"]=utf8((temp/L".." /temp.filename()).wstring());
    wrong["Downloads"][1]["PartsFolder"]=utf8((temp/L".."/temp.filename()/L"UDM-parts"/outside).wstring());
    check(reject(wrong),"Traversal aliases cannot select external payloads");
    writeBytes(folder/L"extra",Bytes{1});check(reject(record),"Unaccounted external job files rejected");fs::remove(folder/L"extra");
    {Handle writer(CreateFileW((folder/L"0000.part").c_str(),GENERIC_WRITE,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr));
     check(writer&&reject(record),"Active external writer prevents migration");}
    auto before=inventory(temp);
    {RecoveryDataLease session(profile);auto receipt=session.migrateClassic(target);
     check(num(receipt,"partialDownloads")==2&&num(receipt,"externalPartialDownloads")==1,"Mixed migration accounts for both jobs");}
    check(readText(target/L"parts"/local/L"0000.part")=="ab"&&readText(target/L"parts"/outside/L"0000.part")=="cd"&&
      !fs::exists(target/L"parts"/L"unrelated.bin"),"Independent local and external payloads share the new profile only");
    writeBytes(target/L"parts"/outside/L"0000.part",Bytes{1});
    check(before==inventory(temp),"External siblings and original bytes remain unchanged");
   }
   for(bool single:{false,true}){
    auto profile=root/(single?L"partial-data":L"partial-parts");
    auto target=root/(single?L"copy-data":L"copy-parts");
    userDirectory(profile);
    auto record=state;
    auto& paused=record.at("Downloads")[1];const auto key=wide(str(paused,"Id"));
    auto relative=fs::path(L"parts")/key;
    fs::create_directories(profile/relative);
    paused["Size"]=12;paused["Received"]=7;paused["ETag"]="\"fixed\"";
    paused["Segments"]=Json::array({Json{{"Index",0},{"Start",0},{"End",5},{"Done",4}},
                                    Json{{"Index",1},{"Start",6},{"End",11},{"Done",3}}});
    if(single)paused["PartsFolder"]=utf8((profile/relative).wstring());
    auto payload=relative/(single?key+L".data":std::wstring(L"0000.part"));
    if(!single)writeBytes(profile/relative/L"0001.part",Bytes{'g','h','i'});
    auto reject=[&](const Json& input){
     atomicText(profile/L"state.json",input.dump(),false);
     try{FreshCatalogRoot::migrateClassic(profile,target);}catch(...){return !fs::exists(target);}
     return false;
    };
    writeBytes(profile/payload,Bytes{'a'});
    check(reject(record),"Truncated payload cannot be published");
    writeBytes(profile/payload,single?Bytes{'a','b','c','d',0,0,'g','h','i',0,0,0}:Bytes{'a','b','c','d'});
    auto wrong=record;wrong["Downloads"][1]["Segments"][1]["Start"]=5;
    check(reject(wrong),"Overlapping partial map rejected");
    wrong=record;wrong["Downloads"][1]["Received"]=8;
    check(reject(wrong),"Incorrect total rejected");
    wrong=record;wrong["Downloads"][1]["PartsFolder"]=utf8((profile/L"external").wstring());
    check(reject(wrong),"External storage never shared by accident");
    auto extra=profile/relative/L"stray.part";writeBytes(extra,Bytes{1});
    check(reject(record),"Stray payload rejected");fs::remove(extra);
    auto link=root/L"alias.bin";fs::create_hard_link(profile/payload,link);
    check(reject(record),"Hard-linked payload rejected");fs::remove(link);
    {Handle writer(CreateFileW((profile/payload).c_str(),GENERIC_WRITE,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr));
     check(writer&&reject(record),"Concurrent writer prevents partial migration");}
    {RecoveryDataLease session(profile);}
    auto before=inventory(profile);
    {RecoveryDataLease session(profile);auto result=session.migrateClassic(target);
     check(yes(result,"initialized")&&num(result,"partialDownloads")==1,"Recovery Center activates a profile with verified partial storage");}
    check(fileHash(profile/payload)==fileHash(target/payload)&&
          (single||readText(target/relative/L"0001.part")=="ghi"),"Payloads retain exact bytes");
    {Manager restored(target,Manager::StartupRecovery::Desktop);
     auto job=restored.jobs.back()->data;
     check(num(job,"Received")==7&&job.at("Segments")==paused.at("Segments")&&str(job,"ETag")==str(paused,"ETag")&&
           str(job,"Status")=="Paused"&&str(job,"PartsFolder")== (single?utf8((target/relative).wstring()):std::string{}),
           "Desktop preserves segment progress, validator and independent storage");restored.stop();}
    writeBytes(target/payload,Bytes{42});
    check(before==inventory(profile),"Writing migrated payload cannot alter original files");
   }
  }
  {const auto parent=root/L"success";fs::create_directory(parent);const auto target=parent/L"state";auto receipt=FreshCatalogRoot::create(target);auto state=parseCatalogDocument(readText(target/L"state.json"));check(yes(receipt,"published")&&!yes(receipt,"initialized")&&num(state,"Schema")==4&&state["Downloads"].empty(),"Actual producer publishes a complete empty format-four catalog with pending initialization");check(fs::exists(target/L".udm-root-origin.json")&&fs::exists(target/L".udm-catalog-compatibility.json")&&!fs::exists(target/L".udm-root-ready.json"),"Publication includes origin and compatibility, never premature readiness");auto before=inventory(target);bool refused=false;try{auto pin=CatalogRootOrigin::inspect(target,state);}catch(...){refused=true;}check(refused&&inventory(target)==before,"Read-only inspection preserves a pending producer root and requires desktop initialization");{Manager m(target);check(num(m.snapshot(),"Schema")==4&&str(m.snapshot(),"RootOrigin")==str(receipt,"RootOrigin"),"Actual Manager initializes the producer's exact physical root");m.save();m.stop();}{Manager m(target);check(num(m.snapshot(),"Schema")==4&&m.jobs.empty(),"Produced root survives actual save, shutdown and reopen");m.stop();}before=inventory(target);refused=false;try{FreshCatalogRoot::create(target);}catch(...){refused=true;}check(refused&&inventory(target)==before,"Repeating creation refuses the occupied root without adopting or changing it");}
  for(const std::string mode:{"file","directory","late-directory"}){const auto parent=root/wide(mode);fs::create_directory(parent);auto target=parent/L"state";if(mode=="file")atomicText(target,"foreign file",false);if(mode=="directory"){fs::create_directory(target);atomicText(target/L"foreign.bin","foreign directory",false);}Json before;bool injected=false,refused=false;try{FreshCatalogRoot::create(target,[&](const char* phase,const fs::path&){if(std::string_view(phase)=="fresh-writers-retired"){if(mode=="late-directory"){fs::create_directory(target);atomicText(target/L"foreign.bin","late foreign directory",false);}before=mode=="file"?Json(readText(target)):inventory(target);injected=true;}});}catch(...){refused=true;}check(injected&&refused&&(mode=="file"?Json(readText(target)):inventory(target))==before,"No-replacement publication preserves preexisting and late competing destinations");}
  for(const std::string phase:{"fresh-stage-created","fresh-catalog-flushed","fresh-origin-flushed","fresh-compatibility-flushed"}){const auto parent=root/L"extra"/wide(phase);fs::create_directories(parent);auto target=parent/L"state";fs::path stage;bool refused=false,injected=false;std::string reason;try{FreshCatalogRoot::create(target,[&](const char* current,const fs::path& location){if(phase==current){stage=location;const std::string body="preserve extra child";Handle child(CreateFileW((location/L"foreign.bin").c_str(),GENERIC_WRITE,FILE_SHARE_READ,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr));if(!child)throw std::runtime_error("Cannot create interference fixture child (Windows error "+std::to_string(GetLastError())+").");DWORD written=0;if(!WriteFile(child.h,body.data(),static_cast<DWORD>(body.size()),&written,nullptr)||written!=body.size()||!FlushFileBuffers(child.h))throw std::runtime_error("Cannot flush interference fixture child (Windows error "+std::to_string(GetLastError())+").");injected=true;}});}catch(const std::exception& e){refused=true;reason=e.what();}extraChildren.push_back({{"phase",phase},{"injected",injected},{"producerRefused",refused},{"reason",reason}});check(injected,"The interference fixture creates and flushes an actual extra child before resuming the producer");check(refused&&!stage.empty()&&!fs::exists(target)&&readText(stage/L"foreign.bin")=="preserve extra child","Extra children before sealing refuse publication and remain preserved in the private stage");}
  {const auto parent=root/L"sealed";fs::create_directory(parent);auto target=parent/L"state";bool writersDenied=false,namesDenied=false,parentPinned=false;FreshCatalogRoot::create(target,[&](const char* phase,const fs::path& stage){if(std::string_view(phase)=="fresh-writers-retired"){Handle writer(CreateFileW((stage/L"state.json").c_str(),GENERIC_WRITE,7,nullptr,OPEN_EXISTING,0,nullptr));Handle extra(CreateFileW((stage/L"extra.bin").c_str(),GENERIC_WRITE,7,nullptr,CREATE_NEW,0,nullptr));writersDenied=!writer;namesDenied=!extra&&!MoveFileExW((stage/L"state.json").c_str(),(stage/L"moved.json").c_str(),0);parentPinned=!MoveFileExW(parent.c_str(),(root/L"parent-moved").c_str(),0);}});check(writersDenied&&namesDenied,"Sealed writer-close interval excludes ordinary byte edits and child namespace mutation");check(parentPinned,"Pinned parent ancestry excludes ordinary rename substitution during creation");{Manager m(target);m.stop();}}
  {const auto parent=root/L"lost-reply";fs::create_directory(parent);const auto target=parent/L"state";bool refused=false;try{FreshCatalogRoot::create(target,[&](const char* phase,const fs::path&){if(std::string_view(phase)=="fresh-root-verified")throw std::runtime_error("Lost reply");});}catch(...){refused=true;}check(refused&&fs::exists(target/L"state.json"),"A callback failure after publication preserves the complete pending root");{Manager m(target);check(num(m.snapshot(),"Schema")==4,"Actual Manager recovers a fully published root after a lost creation reply");m.stop();}}
  for(const std::wstring leaf:{L"CON",L"CONIN$",L"CONOUT$",L"LPT1.txt",L"state.",L"state ",L"foo:bar",L".."}){bool refused=false;const auto parent=root/L"bad-names";fs::create_directories(parent);try{FreshCatalogRoot::create(parent/leaf);}catch(...){refused=true;}check(refused&&fs::is_empty(parent),"Ambiguous/device destination names refuse before any stage creation");}
  {const auto parent=root/L"missing-parent";bool refused=false;try{FreshCatalogRoot::create(parent/L"state");}catch(...){refused=true;}check(refused&&!fs::exists(parent),"Creation never manufactures missing parent folders");}
  for(const std::string phase:{"fresh-stage-created","fresh-catalog-flushed","fresh-origin-flushed","fresh-compatibility-flushed","fresh-stage-sealed","fresh-writers-retired","fresh-root-published","fresh-root-verified"}){const auto parent=root/L"cuts"/wide(phase);fs::create_directories(parent);auto target=parent/L"state";check(crash(target,phase)==197,"Producer process actually exits at the requested creation boundary");const bool published=phase=="fresh-root-published"||phase=="fresh-root-verified";check(fs::exists(target)==published,"Before publication the destination is absent; after publication its complete catalog is present");if(published){auto originHash=fileHash(target/L".udm-root-origin.json");{Manager m(target);check(num(m.snapshot(),"Schema")==4&&m.jobs.empty(),"Actual Manager initializes an interrupted published producer root");m.save();m.stop();}check(originHash==fileHash(target/L".udm-root-origin.json"),"Crash completion never rewrites the minted origin identity");}else{size_t stages=0;for(const auto& e:fs::directory_iterator(parent))if(e.is_directory())++stages;check(stages==1,"Unpublished private stages remain preserved after process loss");}cuts.push_back({{"phase",phase},{"published",published}});}
 }catch(const std::exception& e){error=e.what();}
 const bool passed=error.empty()&&std::all_of(checks.begin(),checks.end(),[](const Json& c){return yes(c,"passed");});atomicText(root/L"results.json",Json{{"passed",passed},{"checks",checks},{"processLossCases",cuts},{"extraChildCases",extraChildren},{"error",error},{"scope","Actual new-folder producer, Manager initialization, ordinary interference and process-loss cuts; existing-root migration disabled."}}.dump(2),false);std::cout<<checks.size()<<" checks; "<<(passed?"passed":error)<<std::endl;return passed?0:1;
}
