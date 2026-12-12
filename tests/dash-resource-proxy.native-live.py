"""Actual HTTP proxy routing and pooled DASH capture, with owned Basic challenge.

No external servers, host proxy changes, trust changes or personal credentials.
The HTTP proxy can see origin headers by design; HTTPS CONNECT is not covered.
"""
from pathlib import Path
import base64, hashlib, http.server, json, os, re, subprocess, sys, threading
from urllib.parse import urlsplit

root, actor = (Path(x).resolve() for x in sys.argv[1:3])
baseline = '--baseline' in sys.argv[3:]
assert not root.exists()
root.mkdir(parents=True)
traffic, cases = [], []
parallel_initializations = threading.Barrier(3, timeout=10)
payload = bytes(range(256)) * 8
digest = lambda p: hashlib.sha256(p.read_bytes()).hexdigest()
actor_pin, recipe_pin = digest(actor), digest(Path(__file__))
proxy_identity = 'Basic ' + base64.b64encode(b'owned-proxy:').decode()
def valid_digest(value, target):
    fields = {k: a or b for k, a, b in re.findall(r'(\w+)=(?:"([^"]*)"|([^, ]+))', value or '')}
    md5 = lambda v: hashlib.md5(v.encode()).hexdigest()
    url = urlsplit(target)
    request_target = url.path + ('?' + url.query if url.query else '')
    return (value or '').startswith('Digest ') and fields.get('username') == 'owned-proxy' and fields.get('realm') == 'owned-dash-proxy' and fields.get('nonce') == 'owned-nonce' and fields.get('qop') == 'auth' and fields.get('uri') in [target, request_target] and fields.get('response') == md5(md5('owned-proxy:owned-dash-proxy:')+':owned-nonce:'+fields.get('nc','')+':'+fields.get('cnonce','')+':auth:'+md5('GET:'+fields.get('uri','')))

class Proxy(http.server.BaseHTTPRequestHandler):
    protocol_version = 'HTTP/1.1'
    def log_message(self, *args): pass
    def do_GET(self):
        url = urlsplit(self.path)
        case, leaf = url.path.strip('/').split('/')
        digest_required = case == 'curl-rotate' and leaf in ['s1.bin', 's2.bin', 's3.bin']
        auth_required = case in ['curl-auth', 'curl-rotate', 'curl-rejected', 'curl-parallel']
        authenticated = not auth_required or (valid_digest(self.headers.get('Proxy-Authorization'), self.path) if digest_required else self.headers.get('Proxy-Authorization') == proxy_identity)
        traffic.append(dict(case=case, leaf=leaf, request=self.path, port=self.client_address[1],
                            proxyAuthorization=self.headers.get('Proxy-Authorization'),
                            authorization=self.headers.get('Authorization'), cookie=self.headers.get('Cookie'),
                            accepted=authenticated))
        if not authenticated:
            self.send_response(407)
            self.send_header('Proxy-Authenticate', 'Digest realm="owned-dash-proxy", nonce="owned-nonce", algorithm=MD5, qop="auth"' if digest_required else 'Basic realm="owned-dash-proxy"')
            self.send_header('Set-Cookie', 'proxy-poison=must-not-replay; Path=/')
            self.send_header('Content-Length', '0')
            self.end_headers()
            return
        if leaf == 'manifest.mpd':
            adaptations = []
            for track in range(3 if case == 'curl-parallel' else 1):
                suffix = f'-{track}' if case == 'curl-parallel' else ''
                segments = ''.join(f'<SegmentURL media="s{n}{suffix}.bin"/>' for n in range(4))
                adaptations.append(f'<AdaptationSet id="a{track}" mimeType="audio/mp4" codecs="mp4a.40.2">'
                    f'<Representation id="r{track}" bandwidth="64000"><SegmentList timescale="1000" duration="250">'
                    f'<Initialization sourceURL="init{suffix}.bin"/>' + segments +
                    '</SegmentList></Representation></AdaptationSet>')
            data = ('<MPD xmlns="urn:mpeg:dash:schema:mpd:2011" id="proxy" type="static" '
                    'mediaPresentationDuration="PT1S"><Period id="p" duration="PT1S">'
                    + ''.join(adaptations) + '</Period></MPD>').encode()
        else:
            data = payload
            if case == 'curl-parallel' and leaf.startswith('init-'):
                # Require three actual joined requests, rather than merely
                # configuring three workers for a single selected track.
                parallel_initializations.wait()
        self.send_response(200)
        self.send_header('Content-Length', str(len(data)))
        self.send_header('ETag', '"' + leaf + '"')
        self.send_header('Set-Cookie', 'origin-poison=must-not-replay; Path=/')
        self.end_headers()
        self.wfile.write(data)

proxy = http.server.ThreadingHTTPServer(('127.0.0.1', 0), Proxy)
threading.Thread(target=proxy.serve_forever, daemon=True).start()
env = dict(os.environ, TEMP=str(root), TMP=str(root))
try:
    for name, origin, auth in [('winhttp', 'http://files.example.test', False),
                               ('curl-loopback', 'http://127.0.0.1:1', False),
                               ('curl-auth', 'http://files.example.test', True),
                               ('curl-rotate', 'http://files.example.test', True),
                               ('curl-parallel', 'http://files.example.test', True),
                               ('curl-rejected', 'http://files.example.test', True)]:
        preferences = dict(ProxyMode='Use a proxy server', Proxy=f'127.0.0.1:{proxy.server_port}', ProxyBypass='')
        if auth:
            # Automatic mode waits for the proxy's offered Basic challenge.
            # Explicit Basic may send credentials preemptively by design.
            preferences.update(ProxyUser='owned-proxy', ProxySecret='', ProxyAuthMode='Automatic')
            if name == 'curl-rejected': preferences['ProxyUser'] = 'wrong-owned-user'
        headers = {'Authorization': 'Bearer owned-origin', 'Cookie': 'owned=origin'}
        config = root / (name + '-config.json')
        config.write_text(json.dumps(dict(workers=3 if name == 'curl-parallel' else 1, preferences=preferences, origins={origin: headers},
                                         manifestHeaders=headers)), encoding='utf-8')
        folder = root / name
        process = subprocess.run([str(actor), str(folder), origin + '/' + name + '/manifest.mpd', 'capture',
                                  str(config)], env=env, capture_output=True, timeout=30)
        (root / (name + '.log')).write_bytes(process.stdout + process.stderr)
        result = json.loads((folder / 'capture-results.json').read_text(encoding='utf-8-sig'))
        own = [v for v in traffic if v['case'] == name]
        accepted = [v for v in own if v['accepted']]
        media = [v for v in accepted if v['leaf'] != 'manifest.mpd']
        if name == 'curl-rejected':
            assert process.returncode != 0 and not result['passed'] and not accepted, (result, own)
            assert own and all(v['leaf'] == 'manifest.mpd' for v in own), own
            cases.append(dict(case=name, passed=True, expectedNativeFailure=True, acceptedRequests=0,
                              rejectedRequests=len(own), error=result['error']))
            continue
        assert process.returncode == 0 and result['passed'], result
        count = 15 if name == 'curl-parallel' else 5
        assert len(accepted) == count+1 and len(media) == count, own
        assert all(v['request'].startswith(origin + '/') for v in own), own
        assert all(v['authorization'] == headers['Authorization'] and v['cookie'] == headers['Cookie'] for v in own), own
        assert all(valid_digest(v['proxyAuthorization'], v['request']) if name == 'curl-rotate' and v['leaf'] in ['s1.bin','s2.bin','s3.bin'] else v['proxyAuthorization'] == (proxy_identity if auth else None) for v in accepted), own
        connections = len({v['port'] for v in media})
        assert connections == (3 if name == 'curl-parallel' else 1), own
        if auth:
            challenges = sum(not v['accepted'] for v in own)
            if name == 'curl-parallel':
                assert challenges == (16 if baseline else 4), own
            else:
                assert challenges == (6 if baseline else 3 if name == 'curl-rotate' else 2), own
        tracks = result['index']['tracks']
        assert len(tracks) == (3 if name == 'curl-parallel' else 1)
        resources = [resource for track in tracks for resource in [track['initialization']] + [v['resource'] for v in track['segments'].values()]]
        assert len(resources) == count and result['accountedBytes'] == count * len(payload)
        for resource in resources:
            file = folder / resource['file']
            assert file.read_bytes() == payload and digest(file) == resource['sha256']
        cases.append(dict(case=name, passed=True, acceptedRequests=len(accepted),
                          proxyChallenges=sum(not v['accepted'] for v in own), mediaConnections=connections,
                          resources=count, actualConcurrentInitializations=3 if name == 'curl-parallel' else 1,
                          exactOriginIdentity=True, exactProxyIdentity=True,
                          bytesAndHashesExact=True))
    assert digest(actor) == actor_pin and digest(Path(__file__)) == recipe_pin
    (root / 'qualification.json').write_text(json.dumps(dict(passed=True, cases=cases,
        actorSha256=actor_pin, recipeSha256=recipe_pin, baseline=baseline, proxyServesOwnedOrigin=True,
        tlsConnectCovered=False, externalNetwork=False, installed=False, actualIdmComparison=False), indent=2), encoding='utf-8')
finally:
    proxy.shutdown()
    proxy.server_close()
    (root / 'requests.json').write_text(json.dumps(traffic, indent=2), encoding='utf-8')
