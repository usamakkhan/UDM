#pragma once
#include "Core.hpp"
#include <ws2tcpip.h>
#include <regex>
#include <fstream>

// Loopback-only HTTP/1.1 server: persistent sockets and one deliberately slow range.
class TransferFixture {
    SOCKET listener = INVALID_SOCKET;
    std::thread server;
    std::vector<std::thread> clients;
    std::mutex socketsMutex;
    std::mutex rangesMutex;std::vector<udm::i64> starts;
    std::set<SOCKET> sockets;
    std::atomic_bool stopping{false};
    std::atomic_int active{0};
    bool sendAll(SOCKET socket, const char* data, size_t count) {
        for(size_t at=0; at<count && !stopping;) {
            int n=::send(socket,data+at,(int)std::min<size_t>(65536,count-at),0);
            if(n<=0)return false;
            at+=n;
        }
        return !stopping;
    }
    void serve(SOCKET socket) {
        DWORD timeout=5000;
        setsockopt(socket,SOL_SOCKET,SO_RCVTIMEO,(const char*)&timeout,sizeof(timeout));
        setsockopt(socket,SOL_SOCKET,SO_SNDTIMEO,(const char*)&timeout,sizeof(timeout));
        BOOL noDelay=TRUE;
        setsockopt(socket,IPPROTO_TCP,TCP_NODELAY,(const char*)&noDelay,sizeof(noDelay));
        Sleep(40); // Per-connection setup latency, identical for the two engine builds.
        udm::i64 sent=0; // body bytes on this connection, for the drop rule
        try {
            std::string pending;
            char buffer[65536];
            while(!stopping) {
                while(pending.find("\r\n\r\n")==std::string::npos) {
                    int n=recv(socket,buffer,sizeof(buffer),0);
                    if(n<=0)goto finished;
                    pending.append(buffer,n);
                    if(pending.size()>32768)goto finished;
                }
                auto stop=pending.find("\r\n\r\n")+4;
                auto request=pending.substr(0,stop);pending.erase(0,stop);
                const auto requestNumber=++requests;
                std::smatch match;
                bool range=std::regex_search(request,match,std::regex("Range: bytes=([0-9]+)-([0-9]*)",std::regex::icase));
                udm::i64 begin=range?std::stoll(match[1]):0;
                udm::i64 end=range&&!match[2].str().empty()?std::stoll(match[2]):size-1;
                if(begin<0||end<begin||end>=size)goto finished;
                bool probe=range&&begin==0&&end==0; if(range&&begin==262144-64)resumedPrefix=true;
                if(!probe){std::lock_guard<std::mutex> lock(rangesMutex);starts.push_back(begin);}
                bool slow=request.find(" /straggler ")!=std::string::npos&&begin==0&&!probe;
                const bool advertisedHelper=request.find(" /delayed-helper ")!=std::string::npos;
                const bool delayedHelper=advertisedHelper||request.find(" /delayed-unadvertised-helper ")!=std::string::npos;
                const bool boundaryTest=request.find(" /boundary-mismatch ")!=std::string::npos;
                const bool bounded=delayedHelper||boundaryTest||request.find(" /range-forbidden ")!=std::string::npos;
                const auto span=size/(boundaryTest?4:8);
                const bool midpointRequest=range&&(bounded?(begin==span-64&&end==2*span-1):(begin==size/2-64&&end==size-1));
                if(request.find(" /range-forbidden ")!=std::string::npos&&range&&begin>0&&!midpointRequest&&!forbiddenRanges.exchange(1)){
                    constexpr char refusal[]="HTTP/1.1 403 Forbidden\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";
                    sendAll(socket,refusal,sizeof(refusal)-1);
                    goto finished;
                }
                if(request.find(" /adjacent-pending ")!=std::string::npos){
                    if(midpointRequest){
                        helperHeadersWaiting=true;
                        Sleep(1400);
                    }else if(range&&begin==0&&end==size/2-1){
                        const auto deadline=GetTickCount64()+2500;
                        while(!stopping&&!helperHeadersWaiting&&GetTickCount64()<deadline)Sleep(10);
                    }
                }
                if(delayedHelper&&midpointRequest){
                    helperHeadersWaiting=true;
                    const auto deadline=GetTickCount64()+10000;
                    while(!stopping&&!allowHelperHeaders&&GetTickCount64()<deadline)Sleep(10);
                }
                const bool dateOnly=request.find(" /date-only")!=std::string::npos;
                const bool datePaused=request.find(" /date-only-paused-")!=std::string::npos;
                const bool dateDrop=dateOnly&&!datePaused&&request.find(" /date-only ")==std::string::npos&&!range&&requestNumber==1;
                const bool dateChanged=dateOnly&&range&&request.find("-changed ")!=std::string::npos;
                const bool dateWeak=dateOnly&&range&&request.find("-weak ")!=std::string::npos;
                const bool etagPaused=request.find(" /etag-paused-")!=std::string::npos;
                const bool resumeFixture=datePaused||etagPaused;
                const bool badOverlap=resumeFixture&&range&&request.find("-overlap ")!=std::string::npos;
                if(etagPaused&&range&&begin>0&&udm::lower(request).find("if-range: \"persistent-fixture-v1\"\r\n")!=std::string::npos)++etagResumeValidators;
                constexpr std::string_view refusalRoute=" /etag-paused-refuse-";
                const auto refusal=request.find(refusalRoute);
                if(refusal!=std::string::npos&&(range||(requestNumber>1&&request.find("-denied ")!=std::string::npos))){
                    const auto status=request.substr(refusal+refusalRoute.size(),3);
                    auto response="HTTP/1.1 "+status+" Range rejected\r\nContent-Length: 0\r\nConnection: close\r\n";
                    if(request.find("-delayed ")!=std::string::npos)response+="Retry-After: 60\r\n";
                    if(request.find("-challenge ")!=std::string::npos)response+="cf-mitigated: challenge\r\nContent-Type: text/html\r\n";
                    response+="\r\n";
                    sendAll(socket,response.data(),response.size());
                    goto finished;
                }
                if(resumeFixture&&range&&request.find("-ignored ")!=std::string::npos){range=false;begin=0;end=size-1;}
                bool missingValidator=request.find(" /missing-validator ")!=std::string::npos&&!probe;
                std::string validators;
                if(dateOnly){
                    validators=dateChanged?"Last-Modified: Thu, 22 Oct 2015 07:28:00 GMT\r\n":"Last-Modified: Wed, 21 Oct 2015 07:28:00 GMT\r\n";
                    validators+=dateWeak?"Date: Wed, 21 Oct 2015 07:28:00 GMT\r\n":"Date: Fri, 23 Oct 2015 07:28:00 GMT\r\n";
                }else if(!missingValidator){
                    if(etagPaused&&range&&request.find("-changed ")!=std::string::npos)validators="ETag: \"persistent-fixture-v2\"\r\n";
                    else if(etagPaused&&range&&request.find("-weak ")!=std::string::npos)validators="ETag: W/\"persistent-fixture-v1\"\r\n";
                    else validators="ETag: \"persistent-fixture-v1\"\r\n";
                }
                auto response=std::string(range?"HTTP/1.1 206 Partial Content\r\n":"HTTP/1.1 200 OK\r\n")+
                    validators+"Content-Length: "+std::to_string(end-begin+1)+"\r\n";
                if(range)response+="Content-Range: bytes "+std::to_string(begin)+"-"+std::to_string(end)+"/"+std::to_string(size)+"\r\n";
                if(advertisedHelper)response+="Accept-Ranges: bytes\r\n";
                response+="Connection: keep-alive\r\n\r\n";
                if(!sendAll(socket,response.data(),response.size()))goto finished;
                for(auto at=begin;at<=end;) {
                    size_t count=(size_t)std::min<udm::i64>(sizeof(buffer),end-at+1);
                    if(dropEvery>0)count=(size_t)std::min<udm::i64>((udm::i64)count,std::max<udm::i64>(0,dropEvery-sent));
                    for(size_t i=0;i<count;++i)buffer[i]=value(at+(udm::i64)i);
                    if(count&&at==begin&&midpointRequest&&request.find(" /boundary-mismatch ")!=std::string::npos)buffer[0]^=1;
                    if(count&&at==begin&&badOverlap)buffer[0]^=1;
                    if(!probe)Sleep(slow?slowDelay:fastDelay);
                    if(!sendAll(socket,buffer,count))goto finished;
                    at+=(udm::i64)count;sent+=(udm::i64)count;if(!probe)bodyBytes+=(udm::i64)count;
                    if(dateDrop&&sent>=262144)goto finished;
                    if(outageAt>0&&bodyBytes>=outageAt&&!outageStarted.exchange(true)){
                        // A network outage: every open connection is reset at once and new
                        // ones are refused until the blackout ends.
                        blackoutUntil=GetTickCount64()+outageMs;LINGER hard{1,0};std::lock_guard<std::mutex> lock(socketsMutex);
                        for(auto other:sockets){setsockopt(other,SOL_SOCKET,SO_LINGER,(const char*)&hard,sizeof(hard));closesocket(other);}
                        goto finished;
                    }
                    if(blackoutUntil&&GetTickCount64()<blackoutUntil)goto finished;
                    if(dropEvery>0&&sent>=dropEvery){
                        // Reset the connection mid-body, as a flaky server or middlebox would.
                        ++drops;LINGER hard{1,0};setsockopt(socket,SOL_SOCKET,SO_LINGER,(const char*)&hard,sizeof(hard));goto finished;
                    }
                }
            }
        } catch(...) {}
finished:
        {std::lock_guard<std::mutex> lock(socketsMutex);sockets.erase(socket);}
        shutdown(socket,SD_BOTH);closesocket(socket);--active;
    }
public:
    unsigned short port=0;
    udm::i64 size; DWORD slowDelay,fastDelay;
    std::atomic_int connections{0},requests{0},rejected{0},drops{0},forbiddenRanges{0},etagResumeValidators{0}; std::atomic_bool resumedPrefix{false},helperHeadersWaiting{false},allowHelperHeaders{false};
    // 0 = unlimited. Extra connections are reset at once, like a server with a per-client limit.
    std::atomic_int maxConnections{0};
    // 0 = never. Each connection is reset after this many body bytes.
    std::atomic<udm::i64> dropEvery{0};
    // Body bytes served by non-probe requests.
    std::atomic<udm::i64> bodyBytes{0};
    // 0 = never. Once this many body bytes were served, every connection is reset and
    // new ones refused for outageMs; recoveredAfterMs is the wait from the end of the
    // blackout to the first connection accepted after it (-1 until then).
    std::atomic<udm::i64> outageAt{0};std::atomic<ULONGLONG> outageMs{1500},blackoutUntil{0};std::atomic_bool outageStarted{false};std::atomic<long long> recoveredAfterMs{-1};
    explicit TransferFixture(udm::i64 bytes=32*1024*1024,DWORD delay=120,DWORD fast=1):size(bytes),slowDelay(delay),fastDelay(fast) {
        listener=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
        if(listener==INVALID_SOCKET)throw std::runtime_error("Transfer fixture socket failed.");
        sockaddr_in address{};address.sin_family=AF_INET;address.sin_addr.s_addr=htonl(INADDR_LOOPBACK);
        if(bind(listener,(sockaddr*)&address,sizeof(address))||listen(listener,32))throw std::runtime_error("Transfer fixture bind failed.");
        int length=sizeof(address);getsockname(listener,(sockaddr*)&address,&length);port=ntohs(address.sin_port);
        server=std::thread([this]{while(!stopping){fd_set read;FD_ZERO(&read);FD_SET(listener,&read);timeval delay{0,100000};
            if(select(0,&read,nullptr,nullptr,&delay)>0){auto client=accept(listener,nullptr,nullptr);if(client!=INVALID_SOCKET){
                if(blackoutUntil){const auto now=GetTickCount64();if(now<blackoutUntil){++rejected;LINGER hard{1,0};setsockopt(client,SOL_SOCKET,SO_LINGER,(const char*)&hard,sizeof(hard));closesocket(client);continue;}
                 if(recoveredAfterMs<0)recoveredAfterMs=(long long)(now-blackoutUntil);}
                if(maxConnections>0&&active.load()>=maxConnections){++rejected;LINGER hard{1,0};setsockopt(client,SOL_SOCKET,SO_LINGER,(const char*)&hard,sizeof(hard));closesocket(client);continue;}
                {std::lock_guard<std::mutex> lock(socketsMutex);sockets.insert(client);}
                ++active;++connections;clients.emplace_back([this,client]{serve(client);});
            }}
        }});
    }
    ~TransferFixture(){stopping=true;if(server.joinable())server.join();closesocket(listener);
        {std::lock_guard<std::mutex> lock(socketsMutex);for(auto socket:sockets)shutdown(socket,SD_BOTH);}
        for(auto& client:clients)if(client.joinable())client.join();
    }
    std::vector<udm::i64> rangeStarts(){std::lock_guard<std::mutex> lock(rangesMutex);return starts;}
    static char value(udm::i64 offset){return (char)((offset*31+offset/65536+7)%251);}
    std::string url(const char* path)const{return "http://127.0.0.1:"+std::to_string(port)+path;}
    void expected(const udm::fs::path& path)const {
        std::ofstream output(path,std::ios::binary);char buffer[65536];
        for(udm::i64 at=0;at<size;){auto count=(size_t)std::min<udm::i64>(sizeof(buffer),size-at);for(size_t i=0;i<count;++i)buffer[i]=value(at+(udm::i64)i);output.write(buffer,count);at+=count;}
        if(!output)throw std::runtime_error("Cannot write expected fixture bytes.");
    }
};
