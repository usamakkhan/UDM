'use strict';
// Only synthetic routed pages and a private headless browser; no user profile.
const {chromium}=require('playwright');
const fs=require('node:fs'),path=require('node:path'),assert=require('node:assert/strict');
const root=path.resolve(process.argv[2]),project=process.env.UDM_TEST_PROJECT||path.resolve(__dirname,'..');
const bundle=process.env.UDM_TEST_BUNDLE||'chromium',frozen=process.env.UDM_EXPECT_FROZEN==='1';
const youtube=process.env.UDM_TEST_SITE!=='generic',inflight=process.env.UDM_TEST_CAPTURE_INFLIGHT==='1';
assert(!fs.existsSync(root));fs.mkdirSync(root,{recursive:true});let browser;const checks=[];
const check=(condition,name)=>{assert(condition,name);checks.push({name,passed:true});console.log('PASS '+name);};
(async()=>{
 browser=await chromium.launch({channel:process.env.UDM_TEST_BROWSER||'chrome',headless:true});
 const page=await browser.newPage({viewport:{width:1000,height:700}}),cdp=await page.context().newCDPSession(page);
 await page.route(youtube?'https://www.youtube.com/**':'https://udm-catalog.test/**',route=>route.fulfill({contentType:'text/html',body:'<!doctype html><div id="movie_player" class="'+(youtube?'ad-showing':'')+'"><video class="html5-main-video" style="position:absolute;left:10px;top:40px;width:700px;height:400px;background:#456"></video></div>'}));
 await page.goto(youtube?'https://www.youtube.com/watch?v=abcdefghijk':'https://udm-catalog.test/watch');
 await page.evaluate(({youtube,inflight})=>{
  const popup='https://fixture.invalid/popup.html';let receive;globalThis.lookups=0;globalThis.handoffs=[];
  const rows=()=>[{key:'720',height:720,label:'Verified 720p'},...(lookups>1?[{key:'1080',height:1080,label:'Verified 1080p'}]:[])];
  globalThis.chrome={storage:{local:{get:async()=>({}),set:async()=>{}}},runtime:{id:'udm-fixture',getURL:()=>popup,onMessage:{addListener(f){receive=f;}},async sendMessage(m){
   if(['formats','site-formats'].includes(m.action)){lookups++;if(lookups===1&&inflight)return new Promise(resolve=>globalThis.releaseInitial=()=>resolve({ok:true,choices:[{key:'720',height:720,label:'Verified 720p'}]}));if(lookups===2)return new Promise(resolve=>globalThis.releaseLookup=()=>resolve({ok:true,choices:rows()}));return {ok:true,choices:rows()};}
   if(m.action==='media')handoffs.push(m.formatKey);if(m.action==='site-download')handoffs.push(m.key);return {ok:true};
  }}};
  globalThis.prepared=()=>{let r;receive({action:'prepared-video-qualities',page:location.href},{id:'udm-fixture',url:popup},v=>r=v);return r;};
  globalThis.captureReady=()=>youtube?document.documentElement.setAttribute('data-udm-content-ready','abcdefghijk:'+Date.now()):receive?.({action:'site-playlist-observed',page:location.href,time:Date.now()},{id:'udm-fixture'});
  if(!youtube){const video=document.querySelector('video');Object.defineProperty(video,'currentSrc',{get:()=> 'blob:'+location.origin+'/owned'});Object.defineProperty(video,'readyState',{get:()=>1});Object.defineProperty(video,'paused',{get:()=>false});}
  captureReady();
 },{youtube,inflight});
 for(const file of ['media.js','content.js'])await page.addScriptTag({path:path.join(project,'browser',bundle,file)});
 if(inflight){await page.waitForFunction(()=>lookups===1&&typeof releaseInitial==='function');await page.evaluate(()=>{captureReady();releaseInitial();});await page.waitForTimeout(100);}
 else if(youtube)await page.waitForFunction(()=>prepared()?.choices?.length===1);
 else{await page.waitForFunction(()=>lookups===1);await page.waitForTimeout(50);}
 const control=async name=>{const {nodes}=await cdp.send('Accessibility.getFullAXTree');return nodes.find(n=>!n.ignored&&n.role?.value==='button'&&n.name?.value===name);};
 async function click(name){const n=await control(name);assert(n,name);const {model}=await cdp.send('DOM.getBoxModel',{backendNodeId:n.backendDOMNodeId});const q=model.border;await page.mouse.click((q[0]+q[2])/2,(q[1]+q[5])/2);}
 if(inflight){
  if(frozen)check(await page.evaluate(()=>lookups===1),'Frozen in-flight preparation loses the late capture refresh');
  else{await page.waitForFunction(()=>lookups===2&&typeof releaseLookup==='function');check(true,'A capture during background preparation schedules one fresh lookup without opening the menu');await click('Download this video with UDM');await page.waitForTimeout(50);check(!!await control('Verified 720p'),'Opening during the held background refresh immediately shows known choices');await page.evaluate(()=>releaseLookup());await page.waitForTimeout(100);check(!!await control('Verified 1080p')&&await page.evaluate(()=>lookups===2),'Opening during in-flight capture receives the refreshed catalog without another lookup');}
  return;
 }
 await click('Download this video with UDM');await page.waitForTimeout(50);
 check(!!await control('Verified 720p')&&await page.evaluate(()=>lookups===1),'The first opening uses prepared choices without a second lookup');
 await page.evaluate(()=>captureReady());await page.waitForTimeout(100);
 if(frozen){
  check(await page.evaluate(()=>lookups===1)&&!await control('Verified 1080p'),'Frozen prepared cache ignores newly captured formats');
 }else{
  await page.waitForFunction(()=>lookups===2&&typeof releaseLookup==='function');
  check(!!await control('Verified 720p'),'Known choices remain visible while the capture refresh is held');
  check(await page.evaluate(()=>handoffs.length===0),'Refreshing metadata never starts a download');
  await page.evaluate(()=>releaseLookup());if(youtube)await page.waitForFunction(()=>prepared()?.choices?.length===2);else await page.waitForTimeout(50);
  check(!!await control('Verified 1080p'),'A fresh capture refreshes the open quality list without manual Refresh');
  for(let i=0;i<3;i++){await page.waitForTimeout(10);await page.evaluate(()=>captureReady());}
  await page.waitForTimeout(100);check(await page.evaluate(()=>lookups===2),'Repeated capture notifications cannot start a lookup loop');
  await click('Verified 1080p');await page.waitForTimeout(50);
  check(await page.evaluate(()=>handoffs.length===1&&handoffs[0]==='1080'),'The refreshed 1080p row hands off exactly its selected key once');
 }
})().catch(error=>{checks.push({passed:false,error:error.message});console.error(error);process.exitCode=1;}).finally(async()=>{
 await browser?.close();fs.writeFileSync(path.join(root,'results.json'),JSON.stringify({bundle,frozen,youtube,inflight,passed:checks.every(c=>c.passed),checks},null,2));
});
