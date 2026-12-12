#pragma once
#include "Core.hpp"
// Owned loopback origin. It records requests and serves one small binary body.
class PostAdmissionFixture {
 const size_t maximumBodyBytes;
 SOCKET listener=INVALID_SOCKET;std::thread worker;std::atomic_bool stopping=false;std::mutex mutex;udm::Bytes submitted;std::string verb;unsigned short port=0;
 static void writeAll(SOCKET socket,const std::string& data){for(size_t at=0;at<data.size();){const auto n=::send(socket,data.data()+at,static_cast<int>(data.size()-at),0);if(n<=0)return;at+=n;}}
 void serve(SOCKET socket){DWORD timeout=2000;setsockopt(socket,SOL_SOCKET,SO_RCVTIMEO,reinterpret_cast<const char*>(&timeout),sizeof(timeout));setsockopt(socket,SOL_SOCKET,SO_SNDTIMEO,reinterpret_cast<const char*>(&timeout),sizeof(timeout));
  try{std::string request;char buffer[4096];size_t split=std::string::npos;while((split=request.find("\r\n\r\n"))==std::string::npos&&request.size()<65536){const auto n=recv(socket,buffer,sizeof(buffer),0);if(n<=0)throw std::runtime_error("Header closed");request.append(buffer,n);}if(split==std::string::npos)throw std::runtime_error("Header too large");
   const auto header=udm::lower(request.substr(0,split));const auto at=header.find("\r\ncontent-length:");const auto length=at==std::string::npos?0:std::stoull(header.substr(at+17));if(length>maximumBodyBytes)throw std::runtime_error("Body too large");while(request.size()-split-4<length){const auto n=recv(socket,buffer,sizeof(buffer),0);if(n<=0)throw std::runtime_error("Body closed");request.append(buffer,n);}
   {std::lock_guard<std::mutex> lock(mutex);verb=request.substr(0,request.find(' '));submitted.assign(request.begin()+split+4,request.begin()+split+4+length);}++requests;
   const auto body=std::string(response.begin(),response.end());writeAll(socket,"HTTP/1.1 200 OK\r\nContent-Type: application/octet-stream\r\nContent-Length: "+std::to_string(body.size())+"\r\nConnection: close\r\n\r\n"+body);
  }catch(...){}shutdown(socket,SD_BOTH);closesocket(socket);
 }
public:
 udm::Bytes response;std::atomic_uint requests=0;
 explicit PostAdmissionFixture(size_t maximum=1048576):maximumBodyBytes(maximum){WSADATA data{};if(WSAStartup(MAKEWORD(2,2),&data))throw std::runtime_error("Fixture sockets unavailable");response.resize(8192);for(size_t i=0;i<response.size();++i)response[i]=static_cast<unsigned char>((i*31+7)%251);listener=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);sockaddr_in address{};address.sin_family=AF_INET;address.sin_addr.s_addr=htonl(INADDR_LOOPBACK);if(bind(listener,reinterpret_cast<sockaddr*>(&address),sizeof(address))||listen(listener,4))throw std::runtime_error("Fixture origin unavailable");int size=sizeof(address);getsockname(listener,reinterpret_cast<sockaddr*>(&address),&size);port=ntohs(address.sin_port);worker=std::thread([this]{while(!stopping){fd_set ready;FD_ZERO(&ready);FD_SET(listener,&ready);timeval wait{0,100000};if(select(0,&ready,nullptr,nullptr,&wait)>0){auto client=accept(listener,nullptr,nullptr);if(client!=INVALID_SOCKET)serve(client);}}});}
 ~PostAdmissionFixture(){stopping=true;if(worker.joinable())worker.join();if(listener!=INVALID_SOCKET)closesocket(listener);WSACleanup();}
 std::string url()const{return "http://127.0.0.1:"+std::to_string(port)+"/form";}
 udm::Bytes body(){std::lock_guard<std::mutex> lock(mutex);return submitted;}
 std::string method(){std::lock_guard<std::mutex> lock(mutex);return verb;}
};
