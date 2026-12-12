from pathlib import Path
import argparse,json,hashlib,re,bisect,struct,ctypes,copy
parser=argparse.ArgumentParser(description='Validate own-image flush stacks against a pinned PE64 release map and chained unwind metadata')
parser.add_argument('--build-record',type=Path,required=True);parser.add_argument('--control',type=Path,required=True);parser.add_argument('--native-report',type=Path);parser.add_argument('--binary',type=Path);parser.add_argument('--link-map',type=Path);parser.add_argument('--output',type=Path,required=True);parser.add_argument('--expect-prefinish',type=int);parser.add_argument('--expect-prepared',type=int);parser.add_argument('--expect-published',type=int);args=parser.parse_args()
if args.output.exists():raise FileExistsError('Use a fresh analysis output file')
read=lambda p:json.loads(Path(p).read_text(encoding='utf-8-sig'))
def sha(p):
 with Path(p).open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest().upper()
def require(ok,label):
 if not ok:raise ValueError(label)
b=read(args.build_record);control=read(args.control)
if args.binary:b['binaryPath']=str(args.binary)
if args.link_map:b['linkMapPath']=str(args.link_map)
reportPath=args.native_report or Path(control['run'])/'app-return.json'
require(isinstance(control.get('nativeReportSha256'),str) and sha(reportPath)==control['nativeReportSha256'],'native report identity')
require(isinstance(control.get('qpcFrequency'),int) and control['qpcFrequency']>0,'positive QPC frequency')
rawReport=read(reportPath)
require(b['sourceAppSha256']==control['sourceAppSha256'],'normal app identity')
require(control.get('passed') and control.get('normalProcessExit') and control.get('hashMatches') and control.get('bytes',0)>0,'qualified normal-exit integrity control')
require(rawReport.get('compiledVersion')==b.get('compiledVersion') and rawReport.get('exitCode')==0,'matching successful App entry')
require(sha(b['binaryPath'])==b['binarySha256']==control['sourceBinarySha256'],'observer identity')
require(sha(b['linkMapPath'])==b['linkMapSha256'],'link map identity')
image=Path(b['binaryPath']).read_bytes();pe=struct.unpack_from('<I',image,0x3c)[0];opt=pe+24;sizeOpt=struct.unpack_from('<H',image,pe+20)[0];count=struct.unpack_from('<H',image,pe+6)[0]
require(image[pe:pe+4]==b'PE\0\0' and struct.unpack_from('<H',image,opt)[0]==0x20b,'PE64 format')
preferred=struct.unpack_from('<Q',image,opt+24)[0];sizeImage=struct.unpack_from('<I',image,opt+56)[0]
sections=[struct.unpack_from('<IIII',image,opt+sizeOpt+i*40+8) for i in range(count)]
def offset(rva,length=1):
 for vs,va,rs,rp in sections:
  if va<=rva and rva+length<=va+rs and rp+rva-va+length<=len(image):return rp+rva-va
 raise ValueError('RVA outside mapped file')
rva,length=struct.unpack_from('<II',image,opt+112+3*8);require(length and length%12==0,'exception table size')
functions=[struct.unpack_from('<III',image,offset(rva+i,12)) for i in range(0,length,12)];begins=[x[0] for x in functions]
require(begins==sorted(begins) and all(a<c<=sizeImage for a,c,_ in functions),'runtime function bounds')
mapText=Path(b['linkMapPath']).read_text();require(int(re.search(r'Preferred load address is ([0-9a-fA-F]+)',mapText)[1],16)==preferred,'map preferred base')
symbols={}
for line in mapText.splitlines():
 m=re.match(r'\s+[0-9a-fA-F]{4}:[0-9a-fA-F]+\s+(\S+)\s+([0-9a-fA-F]{16})\s+f\s+(.*)',line)
 if m:symbols.setdefault(int(m[2],16)-preferred,[]).append((m[1],m[3]))
api=ctypes.WinDLL('dbghelp').UnDecorateSymbolNameW;api.argtypes=[ctypes.c_wchar_p,ctypes.c_wchar_p,ctypes.c_uint32,ctypes.c_uint32];api.restype=ctypes.c_uint32
def demangle(value):
 buffer=ctypes.create_unicode_buffer(4096)
 return buffer.value if api(value,buffer,4096,0x1000) else value
def frame(pc):
 require(isinstance(pc,int) and 0<pc<sizeImage,'frame RVA bounds');i=bisect.bisect_right(begins,pc-1)-1;require(i>=0,'frame has runtime function');entry=functions[i];require(entry[0]<=pc-1<entry[1],'frame lies inside runtime function');visited=set();chain=[]
 for _ in range(16):
  start,end,unwind=entry;require(0<start<end<=sizeImage,'chained runtime function bounds');require(unwind not in visited,'unwind cycle');visited.add(unwind);u=offset(unwind,4);flags=image[u]>>3;require(image[u]&7==1 and not flags&~7,'supported unwind version and flags');codes=image[u+2];chain.append(start)
  if not flags&4:break
  require(not flags&3,'conflicting unwind flags');entry=struct.unpack_from('<III',image,offset(unwind+((4+codes*2+3)&~3),12))
 else:raise ValueError('unwind chain limit')
 require(entry[0] in symbols,'root function has exact map symbol');aliases=[dict(symbol=demangle(n),object=o) for n,o in symbols[entry[0]]]
 return dict(returnRva=pc,runtimeFunctionBegin=functions[i][0],unwindRootBegin=entry[0],chainedRegions=len(chain)-1,symbolAliases=aliases)
def analyze(report,identity):
 native=report['nativeObservations'];require(report['passed'] and native['hookInstalled'] and native['hookRestored'] and native['dropped']==native['activeCalls']==0,'complete observation')
 require(all(x.get('identityKnown') and x.get('fileIdentity') for x in native['records']),'known file identities')
 matches=[x for x in native['records'] if x['fileIdentity']==identity];require(matches,'final output identity has observed flushes');calls=[]
 for row in matches:
  require(row['ok'] and row['error']==0 and report['appEntryCounter']<=row['begin']<row['end']<=report['appReturnedCounter'],'valid call interval')
  stack=[frame(pc) for pc in row['ownStackRvas']];require(len(stack)>=2,'usable own stack')
  names=[alias['symbol'] for f in stack for alias in f['symbolAliases']]
  caller='PrefinishWriteback' if any('PrefinishWriteback::run' in n for n in names) else 'PreparedTransferCommit' if any('PreparedTransferCommit::startWriteback' in n for n in names) else 'PublishedWriteback' if any(n=='udm::publishedWriteback' or n.startswith('udm::publishedWriteback<') for n in names) else 'unclassified'
  calls.append(dict(seconds=(row['end']-row['begin'])/control['qpcFrequency'],caller=caller,frames=stack))
 return calls
calls=analyze(rawReport,control['outputIdentity'])
if args.expect_prefinish is not None:require(sum(x['caller']=='PrefinishWriteback' for x in calls)==args.expect_prefinish,'expected prefinish caller count')
if args.expect_prepared is not None:require(sum(x['caller']=='PreparedTransferCommit' for x in calls)==args.expect_prepared,'expected prepared caller count')
if args.expect_published is not None:require(sum(x['caller']=='PublishedWriteback' for x in calls)==args.expect_published,'expected published caller count')
negative=[]
def reject(label,mutator):
 bad=copy.deepcopy(rawReport);identity=copy.deepcopy(control['outputIdentity']);mutator(bad,identity)
 try:analyze(bad,identity)
 except (ValueError,KeyError,TypeError):negative.append(dict(name=label,passed=True));return
 raise AssertionError('Malformed evidence accepted: '+label)
reject('Wrong final volume',lambda r,i:i.update(volumeSerial=i['volumeSerial']^1))
reject('Wrong final file index',lambda r,i:i.update(indexLow=i['indexLow']^1))
reject('Dropped events',lambda r,i:r['nativeObservations'].update(dropped=1))
reject('Unrestored hook',lambda r,i:r['nativeObservations'].update(hookRestored=False))
reject('Unknown file identity',lambda r,i:r['nativeObservations']['records'][0].update(identityKnown=False))
def corrupt(r,i,pc):
 next(x for x in r['nativeObservations']['records'] if x['fileIdentity']==i)['ownStackRvas']=[pc]
reject('Out-of-image frame',lambda r,i:corrupt(r,i,sizeImage+1))
reject('Header address without unwind coverage',lambda r,i:corrupt(r,i,64))
result=dict(passed=True,nativeVersion=b['compiledVersion'],sourceBinarySha256=b['binarySha256'],normalAppSha256=b['sourceAppSha256'],mapSha256=b['linkMapSha256'],allFramesBoundToExactUnwindRoot=True,ownFrames=sum(len(x['frames']) for x in calls),calls=calls,negativeControls=negative,kernelCauseVerified=False,performanceComparison=False,scope='Exact own-image PE64 unwind roots and release-map aliases; no PDB source lines or kernel caller claim')
args.output.write_text(json.dumps(result,indent=2)+'\n');print(json.dumps(dict(passed=True,ownFrames=result['ownFrames'],negativeControls=len(negative),callers=[x['caller'] for x in calls])),flush=True)
