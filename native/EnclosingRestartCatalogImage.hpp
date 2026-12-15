#pragma once
#include "CatalogAdmissionRegistry.hpp"
#include <thread>
namespace udm {
class RestartDraftScope;
// The exact in-memory buffer from the real catalog serializer. It is neither
// a file fingerprint nor a durable acknowledgement. Only Manager can freeze it.
class EnclosingRestartCatalogImage {
 friend class Manager;friend class RestartDraftScope;friend class EnclosingRestartCatalogObservation;friend class EnclosingRestartPublication;
 mutable bool observationOpen=true,observationTaken=false;
 void closeObservation()const noexcept{observationOpen=false;}
 struct Capture {
  Manager& manager;fs::path root;std::weak_ptr<const void> frame;
  bool frozen=false,proposal=false;std::weak_ptr<const EnclosingRestartCatalogImage> frozenImage;std::shared_ptr<const std::function<void(const Json*)>> validate;std::function<void(std::shared_ptr<const EnclosingRestartCatalogImage>)> captured;
  inline static thread_local Capture* current=nullptr;
  Capture(Manager& owner,std::weak_ptr<const void> scope,std::function<void(const Json*)> check,std::function<void(std::shared_ptr<const EnclosingRestartCatalogImage>)> observe,bool draftOnly=false):manager(owner),root(owner.root),frame(std::move(scope)),proposal(draftOnly),validate(std::make_shared<const std::function<void(const Json*)>>(std::move(check))),captured(std::move(observe)){
   if(current||frame.expired()||!validate||!(*validate)||!captured)throw std::runtime_error("Another or expired enclosing serializer capture is active.");current=this;
  }
  Capture(const Capture&)=delete;
  ~Capture(){if(auto image=frozenImage.lock())image->closeObservation();current=nullptr;}
 };
 const Manager* owner;const fs::path root;const std::thread::id thread;
 const std::weak_ptr<const void> managerLifetime,frameLifetime;
 const unsigned long long sequence;const std::string serialized;const bool proposal;const std::function<void(const char*)> checkpoint;
 const std::shared_ptr<const std::function<void(const Json*)>> validateInputs;
 EnclosingRestartCatalogImage(Manager& manager,Capture& capture,std::string&& bytes,unsigned long long ticket,const std::function<void(const char*)>& notify):owner(&manager),root(manager.root),thread(std::this_thread::get_id()),managerLifetime(CatalogAdmissionRegistry::lifetimeOf(manager)),frameLifetime(capture.frame),sequence(ticket),serialized(std::move(bytes)),proposal(capture.proposal),checkpoint(notify),validateInputs(capture.validate){}
 static void validateRequest(Manager& manager){auto* capture=Capture::current;if(capture&& &capture->manager==&manager){if(capture->frozen)throw std::runtime_error("The enclosing serializer cannot capture another writer.");if(capture->frame.expired()||capture->root!=manager.root)throw std::runtime_error("The enclosing serializer lost its native request.");}}
 static std::shared_ptr<const EnclosingRestartCatalogImage> freeze(Manager& manager,const Json& snapshot,std::string& bytes,unsigned long long sequence,const std::function<void(const char*)>& checkpoint){
  auto* capture=Capture::current;if(!capture||&capture->manager!=&manager)return {};
  if(capture->root!=manager.root||capture->frame.expired()||!CatalogAdmissionRegistry::immutableRestartOf(manager))throw std::runtime_error("The enclosing serializer lost its admitted live frame.");
  if(capture->frozen)throw std::runtime_error("The enclosing serializer already froze its writer image.");(*capture->validate)(&snapshot);
  auto image=std::shared_ptr<const EnclosingRestartCatalogImage>(new EnclosingRestartCatalogImage(manager,*capture,std::move(bytes),sequence,checkpoint));
  image->validate(manager);capture->frozen=true;capture->frozenImage=image;capture->captured(image);image->validate(manager);return image;
 }
public:
 EnclosingRestartCatalogImage(const EnclosingRestartCatalogImage&)=delete;
 EnclosingRestartCatalogImage& operator=(const EnclosingRestartCatalogImage&)=delete;
 EnclosingRestartCatalogImage(EnclosingRestartCatalogImage&&)=delete;
 const std::string& bytes()const noexcept{return serialized;}
 bool isProposal()const noexcept{return proposal;}
 unsigned long long observedWriterSequence()const noexcept{return sequence;}
 void validate(const Manager& manager)const{
  const auto lifetime=managerLifetime.lock();
  if(!lifetime||owner!=&manager||thread!=std::this_thread::get_id()||frameLifetime.expired()||root!=manager.root||CatalogAdmissionRegistry::lifetimeOf(manager).lock()!=lifetime)throw std::runtime_error("The enclosing serialized image lost its native input owner.");
  (*validateInputs)(nullptr);
 }
};
}
