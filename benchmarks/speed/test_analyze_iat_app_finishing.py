"""Controls for exact-file import selection and unchanged kernel join refusals."""
import copy, json
from test_analyze_app_finishing import fixture
from analyze_iat_app_finishing import analyze, import_phase, public_import

kernel, old_snapshot, old_receipt, identity, controls = fixture()
file_id = dict(volumeSerial=1, indexHigh=2, indexLow=3)
row = dict(api='FlushFileBuffers', begin=21, end=40, tid=9, ok=True, error=0,
           fileIdentity=file_id, identityKnown=True)
raw = dict(old_receipt['appReturn'], compiledVersion='10.97',
           nativeObservations=dict(hookInstalled=True,hookRestored=True,dropped=0,activeCalls=0,records=[row]))
control = dict(passed=True,compiledVersion='10.97',normalProcessExit=True,hashMatches=True,
               pid=7,sourceBinarySha256='A'*64,sourceAppSha256='D'*64,
               bytes=8,sha256='B'*64,job=old_receipt['job'],qpcFrequency=1000,outputIdentity=file_id)
checks=[]
def check(ok,name):
    assert ok,name
    checks.append(dict(name=name,passed=True))
def run(k=kernel,r=raw,c=control):return analyze(k,r,c,'u12345678a.exe',controls)
# Fixture's expected image/PID are authoritative, not the arbitrary label above.
expected=kernel['targets'][0]['image'];control['pid']=kernel['targets'][0]['pid']
def run(k=kernel,r=raw,c=control):return analyze(k,r,c,expected,controls)
valid=run();check(valid['passed'] and valid['kernelJoined'],'Exact-file import phase joins existing complete kernel fixture')
check(valid['nativeWritesObserved'] is False and valid['nativeFlushSyscallObserved'] is False
      and 'bodyWrites' not in valid and 'lastBodyWriteToMfcReturnMs' not in valid,
      'Import mode cannot claim unobserved native write coverage')
for name,change in [
 ('unrestored',lambda r,c:r['nativeObservations'].update(hookRestored=False)),
 ('dropped',lambda r,c:r['nativeObservations'].update(dropped=1)),
 ('active',lambda r,c:r['nativeObservations'].update(activeCalls=1)),
 ('wrong-file',lambda r,c:c.update(outputIdentity=dict(volumeSerial=2,indexHigh=2,indexLow=3))),
 ('unknown-file',lambda r,c:r['nativeObservations']['records'][0].update(identityKnown=False)),
 ('failed-call',lambda r,c:r['nativeObservations']['records'][0].update(ok=False)),
 ('boolean-error',lambda r,c:r['nativeObservations']['records'][0].update(error=False)),
 ('bad-clock',lambda r,c:c.update(qpcFrequency=0)),
 ('out-of-entry',lambda r,c:r['nativeObservations']['records'][0].update(begin=1)),
 ('version',lambda r,c:c.update(compiledVersion='old')),
 ('incomplete-file',lambda r,c:c.update(hashMatches=False)),
 ('unconfirmed-exit',lambda r,c:c.update(normalProcessExit=False)),
 ('boolean-exit',lambda r,c:r.update(exitCode=False)),
]:
 r,c=copy.deepcopy(raw),copy.deepcopy(control);change(r,c)
 try:value=run(r=r,c=c);rejected=not value['passed']
 except (ValueError,KeyError):rejected=True
 check(rejected,name)
r=copy.deepcopy(raw);r['nativeObservations']['records'].append(dict(row,begin=22,end=42));check(not run(r=r)['passed'],'Overlapping same-file flushes are ambiguous')
snapshot=dict(raw['nativeObservations'],frequency=1000,outputIdentity=file_id)
snapshot['records']=[dict(row,begin=6,end=20),dict(row,begin=21,end=25),dict(row,begin=26,end=50,fileIdentity=dict(volumeSerial=9,indexHigh=9,indexLow=9))]
phase=import_phase(snapshot,8,raw);check(phase['flush']['begin']==21 and phase['bodyFlushCalls']==2,'Choose last exact-file flush rather than slowest call or metadata flush')
check(public_import(phase)['selectedImportFlushMs']==4,'Report actual selected import interval')
k=copy.deepcopy(kernel);k['eventsLost']=1;check(not run(k=k)['passed'],'Existing kernel loss gate remains mandatory')
k=copy.deepcopy(kernel);k['targets'][0]['pid']+=1;check(not run(k=k)['passed'],'Cross-process join remains rejected')
# A collector-capacity change must be explicit; preserve the 16K default.
k=copy.deepcopy(kernel);inv=k['unknownSchemaInventory'];original=inv['threadWindowRecords'];out=copy.deepcopy(original[1]);out['counter']=35;inside=copy.deepcopy(original[2]);inside['counter']=35
inv['threadWindowRecords']=original[:3]+[copy.deepcopy(x) for _ in range(9000) for x in (out,inside)]+original[3:]
n=len(inv['threadWindowRecords']);inv['retainedTargetThreadEvents']=n;inv['threadWindowEvents']=n+10
check(not run(k=k)['passed'],'Old 16K default refuses larger observations')
expanded=analyze(k,raw,control,expected,controls,inventory_record_limit=65536)
check(expanded['passed'] and expanded['inventoryRecordLimit']==65536,'Explicit 64K mode validates more than 16K records without losing accounting gates')
inv['threadWindowRecords']=original[:3]+[copy.deepcopy(x) for _ in range(33000) for x in (out,inside)]+original[3:]
n=len(inv['threadWindowRecords']);inv['retainedTargetThreadEvents']=n;inv['threadWindowEvents']=n+10
check(not analyze(k,raw,control,expected,controls,inventory_record_limit=65536)['passed'],'64K remains bounded')
check(not analyze(kernel,raw,control,expected,controls,inventory_record_limit=65537)['passed'],'Undeclared capacity refused')
from analyze_iat_app_finishing import ui_phases
import struct
header=struct.pack('<8sIIqIiiIqq8s',b'UDMUIT1\0',1,128,1000,123,2,0,64,5,0,bytes(8))
events=struct.pack('<IIqq40s',1,9,10,11,b'first')+struct.pack('<IIqq40s',1,9,20,21,b'second')
data=header+events+bytes(126*64);uc=dict(pid=123,qpcFrequency=1000);ur=dict(appEntryCounter=5,appReturnedCounter=60)
parsed=ui_phases(data,uc,ur);check(parsed['passed'] and parsed['eventCount']==2 and parsed['events'][1]['sincePreviousSameThreadMs']==10,'Native UI marker format and per-thread intervals')
for name,offset,value in [('ui-magic',0,b'WRONG!!!'),('ui-pid',24,struct.pack('<I',124)),('ui-clock',16,struct.pack('<q',999)),('ui-dropped',32,struct.pack('<i',1)),('ui-count',28,struct.pack('<i',129)),('ui-width',36,struct.pack('<I',63)),('ui-unready',64,struct.pack('<I',0)),('ui-outside-app',72,struct.pack('<q',1))]:
 altered=bytearray(data);altered[offset:offset+len(value)]=value
 try:ui_phases(bytes(altered),uc,ur)
 except ValueError:check(True,name)
 else:raise AssertionError(name)
try:ui_phases(data[:-1],uc,ur)
except ValueError:check(True,'Truncated UI trace refused')
else:raise AssertionError('Truncated UI trace accepted')
print(json.dumps(dict(passed=True,checks=len(checks),controls=checks,actualCaptureStarted=False)))
