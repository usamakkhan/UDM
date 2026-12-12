#pragma once
#include "Core.hpp"
#include <future>
// Only 4 KiB crosses loopback. Withholding the body proves that response size
// reaches the display before EOF, without a UI timer or a disposable HEAD.
class HeldSizeOrigin {
 SOCKET listener=INVALID_SOCKET;std::thread server;std::vector<std::thread> clients;std::atomic_bool stopping=false;
 std::promise<void> release,releaseHeaders;std::shared_future<void> body=release.get_future().share(),headers=releaseHeaders.get_future().share();
 static void sendAll(SOCKET socket,const std::string& bytes){for(size_t at=0;at<bytes.size();){const auto count=send(socket,bytes.data()+at,static_cast<int>(bytes.size()-at),0);if(count<=0)return;at+=count;}}
 void serve(SOCKET socket){
  DWORD timeout=3000;setsockopt(socket,SOL_SOCKET,SO_RCVTIMEO,reinterpret_cast<const char*>(&timeout),sizeof(timeout));std::string request;char buffer[1024];
  while(request.find("\r\n\r\n")==std::string::npos&&request.size()<32768){const auto count=recv(socket,buffer,sizeof(buffer),0);if(count<=0)break;request.append(buffer,count);}
  ++requests;if(request.rfind("HEAD ",0)==0)++heads;headers.wait();
  sendAll(socket,"HTTP/1.1 200 OK\r\nContent-Length: "+std::to_string(payload.size())+"\r\nContent-Type: application/octet-stream\r\nContent-Disposition: attachment; filename=signal.bin\r\nETag: \"size-signal\"\r\nConnection: close\r\n\r\n");
  body.wait();if(request.rfind("HEAD ",0)!=0)sendAll(socket,payload);shutdown(socket,SD_BOTH);closesocket(socket);
 }
public:
 unsigned short port=0;std::atomic_uint requests=0,heads=0;const std::string payload=std::string(4096,'x');
 explicit HeldSizeOrigin(bool holdHeaders=false){
  if(!holdHeaders)allowHeaders();
  listener=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);sockaddr_in address{};address.sin_family=AF_INET;address.sin_addr.s_addr=htonl(INADDR_LOOPBACK);
  if(bind(listener,reinterpret_cast<sockaddr*>(&address),sizeof(address))||listen(listener,8))throw std::runtime_error("Cannot open owned size origin.");int length=sizeof(address);getsockname(listener,reinterpret_cast<sockaddr*>(&address),&length);port=ntohs(address.sin_port);
  server=std::thread([this]{while(!stopping){fd_set set;FD_ZERO(&set);FD_SET(listener,&set);timeval timeout{0,100000};if(select(0,&set,nullptr,nullptr,&timeout)>0){const auto client=accept(listener,nullptr,nullptr);if(client!=INVALID_SOCKET)clients.emplace_back([this,client]{serve(client);});}}});
 }
 void allowBody(){try{release.set_value();}catch(...) {}}
 void allowHeaders(){try{releaseHeaders.set_value();}catch(...) {}}
 ~HeldSizeOrigin(){allowHeaders();allowBody();stopping=true;server.join();closesocket(listener);for(auto& client:clients)client.join();}
 std::string url()const{return "http://127.0.0.1:"+std::to_string(port)+"/signal.bin";}
};
