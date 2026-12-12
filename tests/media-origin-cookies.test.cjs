'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path'),vm=require('node:vm'),crypto=require('node:crypto');
const root=path.resolve(__dirname,'..'),sourceRoot=process.env.UDM_SITES_SOURCE_ROOT||path.join(root,'browser'),serial=process.env.UDM_EXPECT_SERIAL==='1';
const flush=async()=>{for(let i=0;i<16;i++)await new Promise(resolve=>setImmediate(resolve));};
function deferred(){let resolve,reject;const promise=new Promise((yes,no)=>{resolve=yes;reject=no;});return {promise,resolve,reject};}
let checks=0;const outcomes=[],overlap=[];
async function check(family,name,run){await run();checks++;outcomes.push({family,name,passed:true});console.log('PASS '+family+' '+name);}
async function fixture(family,count=9,{cookies=true,permission=true}={}){
 let now=1800000000000,id=0,active=0,maximum=0;const timers=new Map(),session={},reads=[],sent=[],pending=new Map(),event=()=>({addListener(){}});
 class Clock extends Date{static now(){return now;}}
 const page='https://player.test/watch',manifest='https://playlist.test/video.m3u8',origins=Array.from({length:count},(_,i)=>'https://cdn'+i+'.test');
 const text='#EXTM3U\n#EXT-X-TARGETDURATION:1\n'+origins.map(origin=>'#EXTINF:1,\n'+origin+'/segment.ts\n').join('')+'#EXT-X-ENDLIST\n';
 const player={page,token:'origin-cookie-player',stamp:'1',current:'blob:'+page,sources:[],height:360,width:640,videoCount:1,title:'Origin cookies fixture',encrypted:false,manifests:[{url:manifest,type:'application/vnd.apple.mpegurl',page,time:now,text}]};
 let cookiePermission=permission;
 const api={storage:{local:{get:async()=>({settings:{cookies}})},session:{get:async key=>({[key]:session[key]}),set:async value=>Object.assign(session,value),remove:async()=>{}}},tabs:{get:async tabId=>({id:tabId,url:page,incognito:false})},scripting:{executeScript:async()=>[{frameId:0,documentId:'owned-doc',result:structuredClone(player)}]},permissions:{contains:async query=>query.permissions?.includes('cookies')?cookiePermission:true,onAdded:event(),onRemoved:event()},runtime:{onStartup:event(),sendNativeMessage:async(_,message)=>{sent.push(message);return {ok:true,id:'owned-handoff'};}},cookies:{getAll:async({url})=>{
  const origin=new URL(url).origin;reads.push(origin);const wait=deferred();pending.set(origin,wait);active++;maximum=Math.max(maximum,active);
  try{return await wait.promise;}finally{active--;pending.delete(origin);}
 }}};
 const sandbox={navigator:{userAgent:'owned-cookie-fixture'},UdmMedia:require(path.join(root,'browser',family,'media.js')),URL,Date:Clock,crypto,AbortController,TextEncoder,TextDecoder,
  setTimeout:(fn,ms)=>{const key=++id;timers.set(key,{fn,at:now+ms});return key;},clearTimeout:key=>timers.delete(key),
  fetch:async url=>{assert.equal(url,manifest);return {ok:true,url,body:new ReadableStream({start(controller){controller.enqueue(new TextEncoder().encode(text));controller.close();}})};}
 };
 vm.createContext(sandbox);vm.runInContext(fs.readFileSync(path.join(sourceRoot,family,'sites.js'),'utf8')+'\nglobalThis.sites=UdmSites;',sandbox);sandbox.sites.install(api);
 const message={page,token:player.token},sender={tab:{id:7},frameId:0,documentId:'owned-doc',url:page};const catalog=await sandbox.sites.list(message,sender);const choice=catalog.choices.find(row=>row.container==='mp4')||catalog.choices[0];assert(choice);
 return {reads,sent,pending,origins,player,timers,maximum:()=>maximum,
  download:()=>sandbox.sites.download({...message,key:choice.key,output:'video'},sender),
  revoke:()=>{cookiePermission=false;},
  release:origin=>pending.get(origin)?.resolve([{name:'session',value:'fake-'+origins.indexOf(origin)}]),
  async drain(){let waves=0;for(let i=0;i<count+3&&pending.size;i++){waves++;for(const origin of [...pending.keys()].reverse())this.release(origin);await flush();}return waves;},
  async expire(){now+=20001;for(const [key,timer] of timers){if(timer.at<=now){timers.delete(key);timer.fn();}}await flush();}
 };
}
(async()=>{
 for(const family of ['chromium','firefox']){
  await check(family,'independent origins overlap within the bounded read pool',async()=>{
   const h=await fixture(family);let settled=false;const result=h.download().finally(()=>{settled=true;});await flush();
   assert.equal(h.reads.length,serial?1:4);assert.equal(h.maximum(),serial?1:4);assert.equal(h.sent.length,0);assert.equal(settled,false);
   const waves=await h.drain();assert.equal((await result).ok,true);assert.equal(h.reads.length,9);assert(h.maximum()<=(serial?1:4));assert.equal(h.sent.length,1);assert.equal(waves,serial?9:3);overlap.push({family,origins:9,maximumConcurrentReads:h.maximum(),completionWaves:waves});
   const cookies=h.sent[0].originCookies;assert.deepEqual(Object.keys(cookies),h.origins);for(const [i,origin] of h.origins.entries())assert.equal(cookies[origin],'session=fake-'+i);assert.equal(h.timers.size,0);
  });
  await check(family,'one and twenty origins retain complete deterministic snapshots',async()=>{
   for(const count of [1,20]){const h=await fixture(family,count);const result=h.download();await flush();assert.equal(h.reads.length,Math.min(count,serial?1:4));await h.drain();assert.equal((await result).ok,true);assert.equal(h.sent.length,1);assert.deepEqual(Object.keys(h.sent[0].originCookies),h.origins);}
  });
  await check(family,'the origin limit rejects before reading any cookies',async()=>{
   const h=await fixture(family,21);await assert.rejects(h.download(),/Too many media origins/);assert.equal(h.reads.length,0);assert.equal(h.sent.length,0);
  });
  await check(family,'a failed read stops admission and leaves no later reads running',async()=>{
   const h=await fixture(family);const result=h.download().catch(error=>error);await flush();h.pending.get(h.reads[0]).reject(Error('Owned cookie lookup failure'));await flush();assert.match((await result).message,/Owned cookie lookup failure/);const issued=h.reads.length;await h.drain();assert.equal(h.reads.length,issued);assert.equal(h.sent.length,0);assert.equal(h.pending.size,0);
  });
  await check(family,'a stalled snapshot expires and cannot send a late download',async()=>{
   const h=await fixture(family);const result=h.download().catch(error=>error);await flush();const issued=h.reads.length;await h.expire();assert.match((await result).message,/No download was sent/);await h.drain();assert.equal(h.reads.length,issued);assert.equal(h.sent.length,0);assert.equal(h.pending.size,0);assert.equal(h.timers.size,0);
  });
  await check(family,'revoked permissions reject a completed snapshot before dispatch',async()=>{
   const h=await fixture(family);const result=h.download().catch(error=>error);await flush();h.revoke();await h.drain();assert.match((await result).message,/Cookie permissions changed/);assert.equal(h.sent.length,0);
  });
  await check(family,'anonymous requests never read or attach cookies',async()=>{
   for(const options of [{cookies:false},{permission:false}]){const h=await fixture(family,3,options);assert.equal((await h.download()).ok,true);assert.equal(h.reads.length,0);assert.equal(Object.keys(h.sent[0].originCookies).length,0);}
  });
  await check(family,'the final player check still rejects a changed video',async()=>{
   const h=await fixture(family);const result=h.download().catch(error=>error);await flush();h.player.current='blob:https://player.test/different';await h.drain();assert.match((await result).message,/video or panel settings changed/);assert.equal(h.sent.length,0);
  });
 }
 console.log('ALL '+checks+' MEDIA ORIGIN COOKIE CHECKS PASSED');
 if(process.env.UDM_COOKIE_REPORT)fs.writeFileSync(process.env.UDM_COOKIE_REPORT,JSON.stringify({passed:true,serialControl:serial,checks:outcomes,overlap,networkMediaBytes:0,harnessSha256:crypto.createHash('sha256').update(fs.readFileSync(__filename)).digest('hex'),sitesSources:Object.fromEntries(['chromium','firefox'].map(family=>[family,crypto.createHash('sha256').update(fs.readFileSync(path.join(sourceRoot,family,'sites.js'))).digest('hex')]))},null,2));
})().catch(error=>{console.error(error);process.exitCode=1;});
