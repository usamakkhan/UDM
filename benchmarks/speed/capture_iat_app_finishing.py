"""Current own-import App trace; preflight by default, never requests elevation."""
from pathlib import Path
import argparse,ctypes,hashlib,json,os,queue,shutil,subprocess,sys,threading,time,uuid
from ctypes import wintypes as W
import preflight_app_flush_capture as admission
import capture_app_finishing as transport
from origin import Origin,Options,expected_sha256
from analyze_iat_app_finishing import analyze,ui_phases

ROOT=Path(__file__).resolve().parents[2]
BASE=Path(os.environ['LOCALAPPDATA'])/'UDM-Development'
read=admission.read;require=admission.require;sha=admission.sha

def save(p,v):p.write_text(json.dumps(v,indent=2)+'\n',encoding='utf-8')

class FileInfo(ctypes.Structure):
    _fields_=[('attributes',W.DWORD),('creation',W.FILETIME),('access',W.FILETIME),('write',W.FILETIME),('volume',W.DWORD),('sizeHigh',W.DWORD),('sizeLow',W.DWORD),('links',W.DWORD),('indexHigh',W.DWORD),('indexLow',W.DWORD)]

def file_identity(path):
    k=ctypes.WinDLL('kernel32',use_last_error=True)
    k.CreateFileW.argtypes=[W.LPCWSTR,W.DWORD,W.DWORD,ctypes.c_void_p,W.DWORD,W.DWORD,W.HANDLE];k.CreateFileW.restype=W.HANDLE
    k.GetFileInformationByHandle.argtypes=[W.HANDLE,ctypes.POINTER(FileInfo)];k.GetFileInformationByHandle.restype=W.BOOL
    k.CloseHandle.argtypes=[W.HANDLE];k.CloseHandle.restype=W.BOOL
    h=k.CreateFileW(str(path),0,7,None,3,0x02000000,None)
    require(h!=ctypes.c_void_p(-1).value,'Output identity open failed')
    try:
        value=FileInfo();require(k.GetFileInformationByHandle(h,ctypes.byref(value)),'Output identity unavailable')
        return dict(volumeSerial=value.volume,indexHigh=value.indexHigh,indexLow=value.indexLow)
    finally:k.CloseHandle(h)


def preflight(args):
    b,prepared=admission.check_inputs(args.app_build,args.normal_app,args.tiny_control,args.prepared)
    live=admission.check_live(prepared,args.fixture,args.prefix_controls)
    require(live['liveReady'],'A qualified live worker is required')
    return b,prepared,live


def capture(args,b,prepared):
    rec=Path(prepared['area']);worker_queue=Path(prepared['queue']);work_parent=ROOT/'.media-cache'
    if args.ui_timing:require(set(b.get('diagnosticDefines',[]))=={'UDM_FINISH_TIMING_TEST','UDM_PRODUCTION_UI_TIMING_TEST'},'UI timing requires the separately pinned diagnostic build')
    require(shutil.disk_usage(work_parent).free>2*args.bytes+32*1024**2,'Payload headroom')
    require(shutil.disk_usage(rec).free>256*1024**2,'Trace headroom')
    utils=admission.module('iat_capture_process',ROOT/'benchmarks/speed/compare-completion.py')
    nonce=uuid.uuid4().hex;prefix='u'+nonce[:8];meta=rec/('live-'+str(time.time_ns()));meta.mkdir()
    (meta/'.udm-lifetime-capture').write_text('owned app capture');(meta/'.udm-app-observer').write_text('owned import observer')
    work=work_parent/('owned-realtime-8.58-'+nonce);work.mkdir();(work/'.udm-lifetime-data').write_text('owned app capture')
    destination=work/'files';data=work/'catalog';destination.mkdir();data.mkdir();images=meta/('native' if args.ui_timing else 'bin');images.mkdir()
    if args.ui_timing:(meta/'.udm-live-file-info-fixture').write_text('owned diagnostic timing capture')
    assets=(Path(b['binaryPath']).parent/'assets').resolve(strict=True)
    tools=(Path(b['binaryPath']).parent/'tools').resolve(strict=True)
    require(assets==(ROOT/'assets').resolve() and tools==Path(r'C:\Program Files\UDM\tools').resolve(), 'Shared runtime targets')
    share=meta/'share-runtime.ps1'
    share.write_text("param([string]$ImageRoot,[string]$Assets,[string]$Tools)\n$ErrorActionPreference='Stop'\nNew-Item -ItemType Junction -Path (Join-Path $ImageRoot 'assets') -Target $Assets | Out-Null\nNew-Item -ItemType Junction -Path (Join-Path $ImageRoot 'tools') -Target $Tools | Out-Null\n",encoding='utf-8')
    linked=subprocess.run(['powershell.exe','-NoProfile','-File',str(share),str(images),str(assets),str(tools)],capture_output=True,text=True,creationflags=subprocess.CREATE_NO_WINDOW)
    require(linked.returncode==0 and (images/'assets').resolve()==assets and (images/'tools').resolve()==tools,'Shared runtime junctions failed')
    asset_pins={name:sha(assets/(name+'.png')) for name in ['folder','all','archives','documents','music','programs','video','images','other','complete','queue','grabber']}
    save(meta/'shared-runtime.json',dict(passed=True,assetsMode='shared junction',toolsMode='shared junction',ffmpegCopied=False,categoryAssetSha256=asset_pins))
    image=images/(prefix+'a.exe');shutil.copyfile(b['binaryPath'],image);require(sha(image)==b['binarySha256'],'Observer copy differs')
    output=destination/'sample.bin';report_path=meta/'app-return.json'
    save(data/'state.json',dict(Schema=1,Settings=dict(Connections=args.connections,Parallel=1,DownloadFolder=str(destination),CategoryFolders=False,SuppressProgressDialog=True,SuppressCompletionDialog=True,Sound=False,ShowTipsOnStartup=False,ClipboardMonitor=False,PrefetchFileInfo=False,StopOnWebPage=False,DuplicatePolicy='Numbered',CloseToTray=False,UseHttp3=False,ProxyMode='Connect directly'),Downloads=[],Queues=[]))
    request_id=uuid.uuid4().hex;worker=read(worker_queue/'ready.json')
    save(meta/'controller-private.json',dict(pid=os.getpid(),work=str(work),queue=str(worker_queue),requestId=request_id,collectorSha256=prepared['collectorSha256'],sourceAppSha256=b['binarySha256'],controllerSourceSha256=sha(Path(__file__))))
    save(meta/'request-private.json',dict(requestId=request_id,workerPid=worker['pid'],prefix=prefix))
    save(worker_queue/('request-'+request_id+'.json'),dict(action='trace',captureRoot=str(meta),dataRoot=str(work),controllerPid=os.getpid(),prefix=prefix))
    origin=None;process=None;released=False;failure=None;exit_observed=False;collector_stopped=False;control=None;joined=None;reply=None;stdout=[];stderr=[];signals=queue.Queue();started=None;released_at=None;exited_at=None
    save(args.app_build.parent/'current-kernel-capture.json',dict(meta=str(meta),work=str(work),controllerPid=os.getpid()))
    def wait(path,pid,term=()):return transport.wait_record(path,utils=utils,process_id=pid,terminal_paths=term)
    def pump(stream,rows,signal=False):
        for line in stream:
            rows.append(line.rstrip())
            if signal:signals.put(line.strip())
        if signal:signals.put('<EOF>')
    def status(expected):
        while True:
            try:value=signals.get(timeout=20)
            except queue.Empty:
                require(process.poll() is None,'Original observer exited before '+expected)
                print('Observing original App PID '+str(process.pid)+' for '+expected,flush=True);continue
            require(value!='<EOF>','Original observer ended before '+expected)
            if value==expected:return
    try:
        reply=wait(worker_queue/('response-'+request_id+'.json'),worker['pid'],(worker_queue/'stopped.json',));save(meta/'collector-pid.json',reply)
        require(reply.get('accepted') is True and reply.get('collectorSha256')==prepared['collectorSha256'],'Recorder refused request')
        ready=wait(meta/'ready.json',reply['pid'],(meta/'results.json',worker_queue/('exit-'+request_id+'.json')))
        require(ready.get('started') is True and ready.get('collectorPid')==reply['pid'] and ready.get('expectedParent')==os.getpid(),'Recorder readiness differs')
        origin=Origin(Options(size=args.bytes,rate=8_000_000,latency_ms=20,no_range=args.connections==1,accept_ranges='none' if args.connections==1 else None,seed=20261113))
        env=os.environ.copy();env.update(UDM_IO_OBSERVER_REPORT=str(report_path),UDM_IO_OBSERVER_TOKEN=nonce)
        if args.ui_timing:env['UDM_TEST_UI_TRACE_FILE']=str(meta/'ui-timing.bin')
        command=[str(image),'--instance-tag',nonce,'--data-dir',str(data),'--background','/d',origin.url,'/p',str(destination),'/f','sample.bin','/n','/q']
        started=time.perf_counter();process=subprocess.Popen(command,cwd=images,env=env,stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE,text=True,encoding='utf-8',errors='replace',creationflags=subprocess.CREATE_NO_WINDOW)
        save(meta/'app-process-private.json',dict(pid=process.pid,command=command,sourceBinarySha256=b['binarySha256']))
        threading.Thread(target=pump,args=(process.stdout,stdout,True),daemon=True).start();threading.Thread(target=pump,args=(process.stderr,stderr),daemon=True).start()
        status('READY');released=True;released_at=time.perf_counter();process.stdin.write('\n');process.stdin.flush();status('DONE');raw=read(report_path)
        process.stdin.write('\n');process.stdin.flush()
        while process.poll() is None:
            try:process.wait(timeout=20)
            except subprocess.TimeoutExpired:print('Observing original App exit '+str(process.pid),flush=True)
        exited_at=time.perf_counter();exit_observed=True;require(process.returncode==0,'App exit code')
        digest=expected_sha256(args.bytes,20261113).upper();require(output.stat().st_size==args.bytes and sha(output)==digest,'Full output integrity')
        job=read(data/'state.json')['Downloads'][0];require(job['Status']=='Complete' and job['Sha256'].upper()==digest,'Completed catalog identity')
        freq=ctypes.c_longlong();require(ctypes.windll.kernel32.QueryPerformanceFrequency(ctypes.byref(freq)) and freq.value>0,'Clock unavailable')
        control=dict(passed=True,compiledVersion=b['compiledVersion'],run=str(meta),pid=process.pid,normalProcessExit=True,bytes=args.bytes,connections=args.connections,sha256=digest,hashMatches=True,job=job,outputIdentity=file_identity(output),qpcFrequency=freq.value,nativeReportSha256=sha(report_path),sourceBinarySha256=b['binarySha256'],sourceAppSha256=b['sourceAppSha256'],diagnosticProcessWallSeconds=exited_at-started,releaseToProcessExitSeconds=exited_at-released_at,inventoryRecordLimit=prepared['inventoryRecordLimit'],collectorSha256=prepared['collectorSha256'],collectorBuildSha256=sha(rec/'build-result.json'),performanceComparison=False,kernelCauseVerified=False,stdout=stdout,stderr=stderr,origin=origin.snapshot())
        save(meta/'iat-control-qualified.json',control)
        # The independent post-exit durable probe is a separate observation,
        # never silently added to or hidden inside the App-return interval.
        durable=utils.durable_output(output);save(meta/'post-exit-durable-probe.json',dict(timings=durable[1],scope='Independent controller flush after normal App exit; not an App call'))
    except BaseException as error:
        failure=error;save(meta/'failure-private.json',dict(type=type(error).__name__,error=str(error),pid=process.pid if process else None))
        if process and process.poll() is None:
            try:process.stdin.write('\n' if released else 'x\n');process.stdin.flush()
            except OSError:pass
            while process.poll() is None:
                try:process.wait(timeout=20)
                except subprocess.TimeoutExpired:print('Failed observer remains live; original PID '+str(process.pid),flush=True)
        exit_observed=process is None or process.poll() is not None
    finally:
        if origin:save(meta/'origin.json',origin.snapshot());origin.close()
        save(meta/'done.json',dict(appProcessEnded=exit_observed,failed=failure is not None))
    require(reply is not None and reply.get('accepted') is True,'No accepted recorder identity; preserve this request and work for inspection')
    kernel=wait(meta/'results.json',reply['pid']);ended=wait(worker_queue/('exit-'+request_id+'.json'),worker['pid'])
    collector_stopped=ended.get('exitCode')==0 and kernel.get('sessionAbsent') is True and kernel.get('stopStatus')==0
    require(collector_stopped,'Recorder did not prove shutdown; preserve work')
    try:
        if control:
            stacks=meta/'import-stacks.json'
            cmd=[sys.executable,str(ROOT/'benchmarks/speed/analyze_app_flush_stacks.py'),'--build-record',str(args.app_build),'--control',str(meta/'iat-control-qualified.json'),'--native-report',str(report_path),'--binary',str(image),'--output',str(stacks)]
            result=subprocess.run(cmd,capture_output=True,text=True);save(meta/'stack-analyzer-run.json',dict(exitCode=result.returncode,stdout=result.stdout,stderr=result.stderr));require(result.returncode==0,'Import stack binding failed')
            joined=analyze(kernel,read(report_path),control,image.name,read(args.prefix_controls),inventory_record_limit=prepared['inventoryRecordLimit']);joined['nativeReportSha256']=sha(report_path);joined['kernelReportSha256']=sha(meta/'results.json');save(meta/'joined-analysis.json',joined)
            if args.ui_timing:save(meta/'ui-phases-qualified.json',ui_phases((meta/'ui-timing.bin').read_bytes(),control,read(report_path)))
    except BaseException as error:
        if failure is None:failure=error
        save(meta/'analysis-failure-private.json',dict(type=type(error).__name__,error=str(error)))
    for row in b['sources']:require(sha(ROOT/row['path'])==row['sha256'],'Production source changed during capture')
    require(sha(Path(b['binaryPath']))==b['binarySha256'],'Observer changed during capture')
    if exit_observed and collector_stopped:
        if args.ui_timing:
            require(image.parent.resolve()==(meta/'native').resolve() and image.stat().st_nlink==1
                    and not image.lstat().st_file_attributes & 0x400,'Owned diagnostic image move scope')
            bin_path=meta/'bin';require(not bin_path.exists(),'Fresh cleanup image directory required');bin_path.mkdir()
            moved=bin_path/image.name;require(not moved.exists() and sha(image)==b['binarySha256'],'Diagnostic image identity before move')
            image.rename(moved);image=moved
        transport.cleanup_work(work,work_parent,meta,image)
    final=dict(transportAndIntegrityPassed=control is not None and failure is None,selectedPrefixJoinPassed=bool(joined and joined['passed']),performanceComparison=False,kernelCauseVerified=False,meta=str(meta),bytes=args.bytes,connections=args.connections,payloadRemoved=not work.exists())
    save(args.app_build.parent/('kernel-capture-'+str(args.connections)+'-'+str(args.bytes)+'-'+nonce[:8]+'.json'),final);print(json.dumps(final),flush=True)
    if failure:raise RuntimeError('Capture failed; inspect retained metadata') from failure
    return 0 if final['selectedPrefixJoinPassed'] else 75


def main():
    p=argparse.ArgumentParser(description=__doc__)
    for name in ('app-build','normal-app','tiny-control','prepared','fixture','prefix-controls'):p.add_argument('--'+name,type=Path,required=True)
    p.add_argument('--bytes',type=int,choices=(4096,4*1024**2,64*1024**2),default=64*1024**2)
    p.add_argument('--connections',type=int,choices=(1,8),default=1);p.add_argument('--run',action='store_true');p.add_argument('--ui-timing',action='store_true')
    args=p.parse_args();require(not ctypes.windll.shell32.IsUserAnAdmin(),'Normal-token controller required')
    b,prepared,live=preflight(args)
    if not args.run:print(json.dumps(dict(inputsValid=True,processesStarted=False,traceQueued=False,**live)));return 0
    return capture(args,b,prepared)

if __name__=='__main__':raise SystemExit(main())
