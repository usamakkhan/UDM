#pragma once
#include "PendingMediaRefreshFixture.hpp"
namespace udm {
struct BatchPublicationFixture {JobPtr original;std::vector<BatchDownloadEntry> entries;DownloadQueueChoice choice;fs::path bytes,untouched;std::string digest,untouchedDigest;bool restart=false,completed=false;};
inline BatchPublicationFixture batchPublicationFixture(Manager& m,const fs::path& folder,const std::string& kind){
 BatchPublicationFixture f;f.restart=kind=="restart"||kind=="restart-mixed";f.completed=kind=="completed-replace";auto settings=m.state["Settings"];settings["DownloadFolder"]=utf8((folder/L"files").wstring());settings["CategoryFolders"]=false;settings["Connections"]=1;settings["Retries"]=0;settings["PrefetchFileInfo"]=false;settings["ProxyMode"]="Connect directly";settings["DuplicatePolicy"]=f.restart||f.completed?"Replace":kind=="existing"||kind=="repeated-existing"||kind=="mixed"?"Existing":kind=="numbered"?"Numbered":"Ask";m.setSettings(settings);
 f.original=m.add("https://example.invalid/original.bin","","original.bin","Main queue",true);f.bytes=f.original->target();
 if(f.restart){f.bytes=m.root/L"parts"/wide(f.original->id())/L"0000.part";f.original->data["PartsFolder"]=utf8(f.bytes.parent_path().wstring());}
 fs::create_directories(f.bytes.parent_path());atomicText(f.bytes,"original fixture bytes",false);f.digest=fileHash(f.bytes);if(f.restart){f.original->data["Received"]=fs::file_size(f.bytes);}if(f.completed){f.original->data["Status"]="Complete";f.original->data["Size"]=fs::file_size(f.bytes);f.original->data["Received"]=fs::file_size(f.bytes);f.original->data["Sha256"]=f.digest;}
 f.untouched=folder/L"unrelated.bin";atomicText(f.untouched,"unrelated original bytes",false);f.untouchedDigest=fileHash(f.untouched);m.state["BrowserCaptures"]["batch-original"]={{"protocol",2},{"status","accepted"},{"id",f.original->id()},{"presentation",{{"id",f.original->id()},{"kind","existing"}}}};m.save();
 f.choice.name="Main queue";f.choice.dontAsk=kind=="dont-ask"||kind=="queue-new"||kind=="scheduled";
 if(kind=="queue-new"||kind=="scheduled"){f.choice.name="Batch selected";f.choice.create=true;if(kind=="scheduled"){ScheduledDownloadWindow window;window.startUtc=epoch()+3600000;window.stopUtc=window.startUtc+3600000;window.retries=2;f.choice.window=window;}}
 const auto add=[&](const std::string& address,const char* name){f.entries.push_back({address,utf8((folder/L"files").wstring()),name,"Owned batch description",{}});};
 if(kind=="existing"||kind=="ask"||kind=="numbered"||kind=="mixed"||kind=="repeated-existing"||f.restart||f.completed)add("https://example.invalid/original.bin","original.bin");else add("https://example.invalid/new.bin","new.bin");
 if(kind=="new-many"||kind=="mixed"||kind=="restart-mixed")add("https://example.invalid/second.bin","second.bin");
 if(kind=="repeated-existing")f.entries.push_back(f.entries.front());
 if(kind=="hls"||kind=="dash"||kind=="sabr"||kind=="direct"){
  auto request=pendingMediaRequest(kind=="direct"?"direct":kind=="sabr"?"sabr":"adaptive","batch");if(kind=="dash"){request["plan"]["type"]="dash";request["plan"]["tracks"][0]["segments"][0]["url"]="https://cdn.example.test/segment.mp4?revision=batch";}f.entries.front().address=str(request,"url");f.entries.front().name="captured.mp4";f.entries.front().media=std::move(request);
 }
 if(kind=="invalid-late")add("not a valid download URL","invalid.bin");
 return f;
}
inline std::vector<JobPtr> acceptBatch(Manager& m,const BatchPublicationFixture& f){return m.offerDownloadBatch(f.entries,f.choice.name,true,"Other",&f.choice);}
}
