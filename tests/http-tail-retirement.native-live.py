"""Own loopback response retirement, callback lifetime, and full-transfer checks.

Use freshly built actors; never installs software, kills a process, deletes a
file, or uses a personal UDM profile. Guard tests do not save response bodies.
"""
from pathlib import Path
import argparse,hashlib,json,subprocess,sys,threading,time
sys.dont_write_bytecode=True
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'benchmarks/speed'))
from origin import Origin,Options,Request,BLOCK,expected_sha256

def read(p):return json.loads(Path(p).read_text(encoding='utf-8-sig'))
def save(p,v):Path(p).write_text(json.dumps(v,indent=2)+'\n',encoding='utf-8')
def sha(p):
 with Path(p).open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest().upper()
def execute(command,log,record):
 with Path(log).open('w') as stream:
  p=subprocess.Popen(list(map(str,command)),stdout=stream,stderr=subprocess.STDOUT,creationflags=subprocess.CREATE_NO_WINDOW)
  save(record,dict(pid=p.pid,executable=str(command[0])))
  while p.poll() is None:
   try:p.wait(timeout=25)
   except subprocess.TimeoutExpired:print('Observing original test process '+str(p.pid),flush=True)
 return p.returncode
def settled(origin):
 deadline=time.monotonic()+5
 while True:
  value=origin.snapshot()
  if value['detail'] and all(c['closed'] is not None for c in value['detail']):return value
  if time.monotonic()>=deadline:raise RuntimeError('Origin has not observed connection disposal')
  time.sleep(.01)

def guards(exe,root):
 (root/'.udm-http-tail-control').write_text('Owned guard tests')
 policy=root/'ownership.json'
 code=execute([exe,'http://127.0.0.1:1',policy,'ownership'],root/'ownership.log',root/'ownership-process.json')
 ownership=read(policy);assert code==0 and ownership['passed'] and all(c['passed'] for c in ownership['checks'])
 cases=[]
 for trial in range(1,5):
  cases += [(trial,m) for m in (['ordinary','early'] if trial%2 else ['early','ordinary'])]
 cases += [(5,m) for m in ['pending','delayed','disabled']]
 results=[]
 for trial,mode in cases:
  origin=Origin(Options(size=2*1024**2,rate=1_000_000,latency_ms=20,no_range=True,accept_ranges='none',seed=20261113))
  name=str(trial)+'-'+mode;report=root/(name+'.json')
  try:
   code=execute([exe,origin.url,report,mode],root/(name+'.log'),root/(name+'-process.json'))
   r=read(report);assert code==0 and r['passed'],r
   assert all(c['passed'] for c in r['checks']) and r['consumed']==4096 and r['prefixSha256'].upper()==expected_sha256(4096,20261113).upper()
   assert r['closingAcknowledgedBeforeContextRelease'] and not r['fullFileDownloaded']
   network=settled(origin);assert network['requests']==1
   request=network['detail'][0]['requests'][0];assert request['method']=='GET' and request['range'] is None
   if mode in ('early','pending'):assert r['closedDuringConsumer']
   if mode=='delayed':assert not r['closedDuringConsumer'] and r['postConsumerDisposalMs']>=100
   r.update(trial=trial,originBytes=network['bytes_sent'],normalProcessExit=True,bodyPayloadSaved=False)
   save(report,r);save(root/(name+'-origin.json'),network);results.append(r)
   print(json.dumps(dict(part='guard',trial=trial,mode=mode,checks=len(r['checks']),originBytes=r['originBytes'])),flush=True)
  finally:
   save(root/(name+'-origin-final.json'),origin.snapshot());origin.close()
 pairs=[]
 for trial in range(1,5):
  pair={r['mode']:r for r in results if r['trial']==trial}
  assert pair['early']['originBytes']<pair['ordinary']['originBytes']
  pairs.append(dict(trial=trial,ordinaryBytes=pair['ordinary']['originBytes'],earlyBytes=pair['early']['originBytes']))
 return dict(passed=True,processes=len(results)+1,checks=sum(len(r['checks']) for r in results)+len(ownership['checks']),ownershipChecks=len(ownership['checks']),pairs=pairs,bodyPayloadFiles=0,scope='Actual production guard and pending-tail admission; not an IDM speed comparison')

class TransferOrigin(Origin):
 def __init__(self,mode):
  self.mode=mode;self.denials=0;self.full_id=None;self.full_closed=threading.Event();self.denied_after_close=None;self.harness_error=None
  small=mode in ('single','short')
  super().__init__(Options(size=4096 if small else 8*1024**2,rate=8_000_000,latency_ms=20,chunk=65521,no_range=small,accept_ranges='none' if small else 'bytes',seed=20261113,drop_every=2*1024**2 if mode=='interrupted' else 0,drop_stride=2))
 def _serve(self,sock,conn):
  try:super()._serve(sock,conn)
  finally:
   if conn.id==self.full_id:self.full_closed.set()
 def deny(self,sock,conn,method,target,headers):
  record=Request(self.now(),method,target,headers.get('range'),403,0,-1,outcome='deliberate-helper-refusal')
  with self.lock:conn.requests.append(record)
  sock.sendall(b'HTTP/1.1 403 Forbidden\r\nContent-Length: 0\r\nConnection: keep-alive\r\n\r\n')
  record.headers_sent=record.finished=self.now();return True
 def unusual_body(self,sock,conn,method,target,headers):
  ranged='range' in headers
  if ranged:
   begin,end=map(int,headers['range'][6:].split('-'));length=end-begin+1
   # No Content-Length: the extra byte must reach the normal EOF check rather
   # than being hidden behind the HTTP parser's declared-length boundary.
   head=f'HTTP/1.1 206 Partial Content\r\nContent-Range: bytes {begin}-{end}/{self.o.size}\r\nETag: {self.o.etag}\r\nConnection: close\r\n\r\n'.encode()
  else:
   begin,end,length=0,self.o.size-1,self.o.size
   head=f'HTTP/1.1 200 OK\r\nContent-Length: {length}\r\nETag: {self.o.etag}\r\nAccept-Ranges: none\r\nConnection: close\r\n\r\n'.encode()
  record=Request(self.now(),method,target,headers.get('range'),206 if ranged else 200,begin,end)
  with self.lock:conn.requests.append(record)
  sock.sendall(head);record.headers_sent=self.now();budget=[conn.bytes,time.perf_counter(),0]
  count=length if ranged else length-1;at=begin
  while count:
   offset=at%BLOCK;take=min(count,BLOCK-offset)
   self._send_all(sock,self.block[offset:offset+take],conn,record,budget);at+=take;count-=take
  if ranged:self._send_all(sock,b'X',conn,record,budget)
  record.finished=self.now();record.outcome='deliberate-excess' if ranged else 'deliberate-short';return False
 def _respond(self,sock,conn,method,target,headers):
  range_value=headers.get('range');start=int(range_value[6:].split('-')[0]) if range_value else None
  if start is None:self.full_id=conn.id
  if self.mode=='initial-denied' and range_value:
   self.denials+=1;return self.deny(sock,conn,method,target,headers)
  if self.mode in ('restore','retired'):
   conn.rate=1_000_000 if start is None else 8_000_000
   if start is not None and 0<start<4*1024**2-64 and self.denials==0:
    self.denials+=1
    if self.mode=='retired' and not self.full_closed.wait(15):self.harness_error='Donor connection did not close before delayed refusal'
    self.denied_after_close=self.full_closed.is_set()
    if self.mode=='retired':
     # Once no accepted donor remains, HTTP 403 is an intentional fatal
     # authorization response. A closed connection instead exercises the
     # existing recoverable admission path and the unowned retired tail.
     record=Request(self.now(),method,target,range_value,0,start,0,outcome='deliberate-late-connection-close')
     record.finished=self.now()
     with self.lock:conn.requests.append(record)
     return False
    return self.deny(sock,conn,method,target,headers)
  if self.mode=='short' or self.mode=='excess' and range_value:return self.unusual_body(sock,conn,method,target,headers)
  return super()._respond(sock,conn,method,target,headers)

def transfers(exe,root):
 rows=[]
 for mode in ['single','ranged','initial-denied','restore','retired','interrupted','short','excess']:
  origin=TransferOrigin(mode);target=root/mode;digest=expected_sha256(origin.o.size,20261113)
  try:
   code=execute([exe,target,origin.url,digest,mode,origin.o.size],root/(mode+'.log'),root/(mode+'-process.json'))
   r=read(target/'results.json');assert code==0 and r['passed'],r
   assert r['checks'] and all(c['passed'] for c in r['checks']) and origin.harness_error is None
   if mode=='initial-denied':assert origin.denials>=1
   if mode=='restore':assert origin.denials==1 and origin.denied_after_close is False
   if mode=='retired':assert origin.denials==1 and origin.denied_after_close is True
   network=settled(origin)
   if mode=='single':assert network['requests']==1 and network['bytes_sent']==4096
   if mode=='interrupted':assert network['drops']>=1
   if mode=='excess':assert 'more bytes than the declared range' in r['job']['FixtureRejection']
   row=dict(mode=mode,passed=True,checks=len(r['checks']),normalProcessExit=True,nativeResult=str(target/'results.json'),requests=network['requests'],originBytes=network['bytes_sent'],denials=origin.denials,deniedAfterDonorClosed=origin.denied_after_close)
   save(root/(mode+'-origin.json'),network);rows.append(row);save(root/'cases.json',rows)
   print(json.dumps(row),flush=True)
  finally:
   save(root/(mode+'-origin-final.json'),origin.snapshot());origin.close()
 return dict(passed=True,processes=len(rows),checks=sum(r['checks'] for r in rows),cases=rows,scope='Actual production full-file integrity, range credit, refused-tail interleavings and EOF rejection; no IDM speed or installed/browser qualification')

def main():
 parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--exe',type=Path,required=True);parser.add_argument('--output-root',type=Path,required=True);parser.add_argument('--part',choices=('guards','transfers'),required=True);args=parser.parse_args()
 exe=args.exe.resolve();root=args.output_root.resolve()
 if root.exists():raise ValueError('Use a fresh isolated output root')
 root.mkdir(parents=True);before=sha(exe)
 try:result=globals()[args.part](exe,root)
 except BaseException as failure:
  save(root/'failure.json',dict(passed=False,error=str(failure)));raise
 assert sha(exe)==before
 result.update(executableSha256=before,driverSha256=sha(__file__),installed=False)
 save(root/'qualification.json',result);print(json.dumps(dict(part=args.part,passed=True,processes=result['processes'],checks=result['checks'])),flush=True)
if __name__=='__main__':main()
