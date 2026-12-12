"""Observe version defaults and explicit/captured identity on actual HTTP wires."""
from pathlib import Path
import hashlib,http.server,json,os,subprocess,sys,threading
root=Path(sys.argv[1]).resolve();exe=Path(sys.argv[2]).resolve();baseline='--baseline' in sys.argv[3:];version=sys.argv[4] if len(sys.argv)>4 else '10.10'
assert not root.exists();root.mkdir(parents=True);records=[]
class Handler(http.server.BaseHTTPRequestHandler):
    def log_message(self,*args):pass
    def do_GET(self):
        backend,case=self.path.strip('/').split('/');records.append(dict(backend=backend,case=case,userAgent=self.headers.get_all('User-Agent')))
        self.send_response(200);self.send_header('Content-Length','5');self.end_headers();self.wfile.write(b'owned')
server=http.server.ThreadingHTTPServer(('127.0.0.1',0),Handler);threading.Thread(target=server.serve_forever,daemon=True).start()
env=os.environ.copy();env.update(TEMP=str(root),TMP=str(root))
try:
    port=server.server_port;p=subprocess.run([str(exe),str(root/'actor'),f'http://127.0.0.1:{port}/winhttp',f'http://[::ffff:127.0.0.1]:{port}/curl'],capture_output=True,timeout=45,env=env)
    (root/'actor.log').write_bytes(p.stdout+p.stderr);result=json.loads((root/'actor/results.json').read_text(encoding='utf-8-sig'));assert len(result['observations'])==14 and not result['error'],result
    failures=[r for r in result['observations'] if not r['passed']]
    if baseline:
        assert len(failures)==1 and failures[0]['backend']=='winhttp' and failures[0]['case']=='captured-lower' and '183' in failures[0]['error'],failures
        assert p.returncode==1 and not result['passed'] and len(records)==13
    else:assert p.returncode==0 and result['passed'] and len(records)==14,result
    mismatches=[]
    for row in records:
        case=row['case'];expected='UDM/'+version if case in ['default','empty'] else 'OwnedSetting/7' if case=='setting' else 'OwnedHeader/8' if case=='header-upper' else 'OwnedLower/8' if case=='header-lower' else 'OwnedCaptured/9'
        row['expectedCurrentIdentity']=expected;row['matchesCurrentIdentity']=row['userAgent']==[expected]
        if not row['matchesCurrentIdentity']:mismatches.append(row)
        if baseline and case in ['default','empty']:assert row['userAgent']==(['UDM/0.35.0'] if row['backend']=='winhttp' else ['UDM/0.67.0']),row
    if not baseline:assert not mismatches,mismatches
    (root/'qualification.json').write_text(json.dumps(dict(passed=True,baseline=baseline,expectedNativeVersion=version,wireRequests=len(records),actorAssertions=len(result['checks']),nativeCaseFailures=failures,identityMismatchCases=mismatches,allCurrentIdentitiesCorrect=not mismatches and not failures,actorSha256=hashlib.sha256(exe.read_bytes()).hexdigest(),recipeSha256=hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),installed=False),indent=2),encoding='utf-8')
finally:
    server.shutdown();server.server_close();(root/'requests.json').write_text(json.dumps(records,indent=2),encoding='utf-8')
