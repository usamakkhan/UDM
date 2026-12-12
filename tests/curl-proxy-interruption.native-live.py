"""Exercise incomplete/cancelled authenticated GETs and identity rotation.

One shared production CurlSession deliberately serves every request. Owned
loopback proxies serve the body directly; no external traffic or host changes.
"""
from pathlib import Path
import base64, hashlib, http.server, json, os, subprocess, sys, threading
from urllib.parse import urlsplit

root, actor = (Path(v).resolve() for v in sys.argv[1:3])
assert not root.exists()
root.mkdir(parents=True)
payload = bytes(range(256))*16
traffic, errors = [], []
disconnects = []
release_headers = threading.Event()
pin = lambda p: hashlib.sha256(p.read_bytes()).hexdigest()
actor_pin, recipe_pin = pin(actor), pin(Path(__file__))

class Proxy(http.server.BaseHTTPRequestHandler):
    protocol_version = 'HTTP/1.1'
    def log_message(self, *args): pass
    def handle_one_request(self):
        try:
            return super().handle_one_request()
        except (ConnectionResetError, ConnectionAbortedError) as error:
            # Record the expected abandoned connection, rather than letting
            # socketserver print it without retaining a structured record.
            disconnects.append(dict(kind=type(error).__name__, clientPort=self.client_address[1]))
            self.close_connection = True
    def do_GET(self):
        url = urlsplit(self.path)
        name = url.path.strip('/')
        if name == 'after-header-cancel': release_headers.set()
        user = 'owned-two' if name == 'changed-user' else 'owned-one'
        expected = 'Basic '+base64.b64encode((user+':').encode()).decode()
        accepted = self.headers.get('Proxy-Authorization') == expected
        traffic.append(dict(name=name, target=self.path, proxyPort=self.server.server_port,
            clientPort=self.client_address[1], accepted=accepted,
            proxyAuthorization=self.headers.get('Proxy-Authorization'),
            authorization=self.headers.get('Authorization'), cookie=self.headers.get('Cookie')))
        if not accepted:
            self.send_response(407)
            self.send_header('Proxy-Authenticate', 'Basic realm="owned-interruption"')
            self.send_header('Content-Length', '0')
            self.end_headers()
            return
        if name == 'cancel-headers':
            if not release_headers.wait(10): errors.append('Held headers were not released by the next request')
        try:
            self.send_response(200)
            self.send_header('Content-Length', str(len(payload)))
            self.send_header('Set-Cookie', 'unexpected=must-not-replay; Path=/')
            self.end_headers()
            self.wfile.write(payload[:127] if name == 'truncated' else payload)
            self.wfile.flush()
            if name == 'truncated': self.close_connection = True
        except (BrokenPipeError, ConnectionResetError, ConnectionAbortedError):
            # An abandoned partial/cancelled request may close its socket.
            pass

servers = [http.server.ThreadingHTTPServer(('127.0.0.1', 0), Proxy) for _ in range(2)]
for server in servers: threading.Thread(target=server.serve_forever, daemon=True).start()
preferences = dict(ProxyMode='Use a proxy server', Proxy=f'127.0.0.1:{servers[0].server_port}',
                   ProxyBypass='', ProxyUser='owned-one', ProxySecret='', ProxyAuthMode='Automatic')
sequence = [('warm','full','complete',1), ('same','full','complete',0),
    ('partial','partial','partial',0), ('after-partial','full','complete',1),
    ('cancel-body','cancel-body','cancelled',0), ('after-body-cancel','full','complete',1),
    ('truncated','full','interrupted',0), ('after-truncated','full','complete',1),
    ('cancel-headers','cancel-headers','cancelled',0), ('after-header-cancel','full','complete',1),
    ('changed-user','full','complete',1), ('after-user','full','complete',0),
    ('changed-cookie','full','complete',1), ('after-cookie','full','complete',0),
    ('changed-authorization','full','complete',1), ('after-authorization','full','complete',0),
    ('changed-origin','full','complete',1), ('after-origin','full','complete',0),
    ('changed-route','full','complete',1), ('after-route','full','complete',0)]
specs = []
for name, action, expected, _ in sequence:
    prefs = dict(preferences)
    if name == 'changed-user': prefs['ProxyUser'] = 'owned-two'
    if name == 'changed-route': prefs['Proxy'] = f'127.0.0.1:{servers[1].server_port}'
    cookie = 'owned=changed' if name == 'changed-cookie' else 'owned=original'
    origin = 'http://other.example.test' if name == 'changed-origin' else 'http://files.example.test'
    authorization = 'Bearer owned-changed' if name == 'changed-authorization' else 'Bearer owned-origin'
    specs.append(dict(name=name, action=action, expected=expected, preferences=prefs,
        url=origin+'/'+name, headers='Authorization: '+authorization+'\r\nCookie: '+cookie+'\r\n'))
config = root/'input.json'
config.write_text(json.dumps(dict(requests=specs)), encoding='utf-8')
env = dict(os.environ, TEMP=str(root), TMP=str(root))
try:
    process = subprocess.run([str(actor), str(config), str(root/'native')], capture_output=True, env=env, timeout=25)
    (root/'native.log').write_bytes(process.stdout+process.stderr)
    result = json.loads((root/'native/results.json').read_text(encoding='utf-8-sig'))
    assert process.returncode == 0 and result['passed'], result
    assert len(result['requests']) == len(sequence)
    cases = []
    for row, (name, _, expected, challenges), spec in zip(result['requests'], sequence, specs):
        own = [v for v in traffic if v['name'] == name]
        assert row['name'] == name and row['outcome'] == expected and row['passed'], row
        assert sum(not v['accepted'] for v in own) == challenges, (name, own)
        assert sum(v['accepted'] for v in own) == 1, (name, own)
        assert all(v['authorization'] == ('Bearer owned-changed' if name == 'changed-authorization' else 'Bearer owned-origin') and v['cookie'] == ('owned=changed' if name == 'changed-cookie' else 'owned=original') for v in own), own
        assert all(v['target'] == spec['url'] and v['proxyPort'] == (servers[1].server_port if name == 'changed-route' else servers[0].server_port) for v in own), own
        body = base64.b64decode(row['bodyBase64'])
        if expected == 'complete': assert body == payload and row['bytes'] == len(payload)
        elif expected == 'partial' or name == 'cancel-body': assert body == payload[:1]
        else: assert len(body) < len(payload)
        if name == 'cancel-headers': assert row['elapsedMs'] < 3000, row
        cases.append(dict(name=name, passed=True, outcome=expected, proxyChallenges=challenges,
                          observedBytes=len(body), bodySha256=hashlib.sha256(body).hexdigest()))
    assert not errors, errors
    assert pin(actor) == actor_pin and pin(Path(__file__)) == recipe_pin
    (root/'qualification.json').write_text(json.dumps(dict(passed=True, cases=cases,
        actorSha256=actor_pin, recipeSha256=recipe_pin, oneSharedCurlSession=True,
        partialAndCancelledHandlesExcluded=True, truncatedHandlesExcluded=True,
        identityAndRouteRotationIsolated=True, trustStoreModified=False,
        externalNetwork=False, actualBrowserTest=False, actualIdmComparison=False,
        observedAbandonedConnections=disconnects, installed=False), indent=2), encoding='utf-8')
finally:
    release_headers.set()
    for server in servers:
        server.shutdown()
        server.server_close()
    (root/'requests.json').write_text(json.dumps(traffic, indent=2), encoding='utf-8')
