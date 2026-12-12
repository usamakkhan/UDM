"""Observe anonymous pooled resource requests without an explicit Cookie mask.

Uses an existing native capture actor. No installed app, browser or host trust
settings are changed. HTTP loopback only; this is not a TLS or IDM comparison.
"""
from pathlib import Path
import hashlib, http.server, json, os, socket, subprocess, sys, threading

root, actor = (Path(v).resolve() for v in sys.argv[1:3])
assert not root.exists()
root.mkdir(parents=True)
records, cases = [], []
payload = bytes(range(256)) * 8
pin = lambda p: hashlib.sha256(p.read_bytes()).hexdigest()
actor_pin, recipe_pin = pin(actor), pin(Path(__file__))

class Handler(http.server.BaseHTTPRequestHandler):
    protocol_version = 'HTTP/1.1'
    def setup(self):
        super().setup()
        self.connection.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
    def log_message(self, *args): pass
    def do_GET(self):
        case, leaf = self.path.strip('/').split('/')
        records.append(dict(case=case, leaf=leaf, port=self.client_address[1],
                            cookies=self.headers.get_all('Cookie'),
                            authorization=self.headers.get_all('Authorization')))
        if leaf == 'manifest.mpd':
            segments = ''.join(f'<SegmentURL media="s{n}.bin"/>' for n in range(4))
            body = ('<MPD xmlns="urn:mpeg:dash:schema:mpd:2011" id="anonymous" type="static" '
                    'mediaPresentationDuration="PT1S"><Period id="p" duration="PT1S">'
                    '<AdaptationSet id="a" mimeType="audio/mp4" codecs="mp4a.40.2">'
                    '<Representation id="r" bandwidth="64000">'
                    '<SegmentList timescale="1000" duration="250">'
                    '<Initialization sourceURL="init.bin"/>' + segments +
                    '</SegmentList></Representation></AdaptationSet></Period></MPD>').encode()
        else:
            body = payload
        self.send_response(200)
        self.send_header('Content-Length', str(len(body)))
        self.send_header('ETag', '"' + leaf + '"')
        # Manifest and each body response attempt cookie injection. No explicit
        # Cookie header exists to hide an automatically populated cookie jar.
        self.send_header('Set-Cookie', 'unexpected=must-not-replay; Path=/')
        self.end_headers()
        self.wfile.write(body)

server = http.server.ThreadingHTTPServer(('127.0.0.1', 0), Handler)
threading.Thread(target=server.serve_forever, daemon=True).start()
env = dict(os.environ, TEMP=str(root), TMP=str(root))
try:
    for backend, host in [('winhttp', '127.0.0.1'), ('curl', '[::ffff:127.0.0.1]')]:
        for attempt in range(2):
            name = f'{backend}-{attempt}'
            origin = f'http://{host}:{server.server_port}'
            config = root / (name + '-config.json')
            config.write_text(json.dumps(dict(workers=1, origins={}, manifestHeaders={},
                                             preferences={'ProxyMode': 'Connect directly'})), encoding='utf-8')
            folder = root / name
            process = subprocess.run([str(actor), str(folder), origin + '/' + name + '/manifest.mpd',
                                      'capture', str(config)], env=env, capture_output=True, timeout=30)
            (root / (name + '.log')).write_bytes(process.stdout + process.stderr)
            result = json.loads((folder / 'capture-results.json').read_text(encoding='utf-8-sig'))
            assert process.returncode == 0 and result['passed'], result
            own = [v for v in records if v['case'] == name]
            media = [v for v in own if v['leaf'] != 'manifest.mpd']
            assert len(own) == 6 and len(media) == 5, own
            assert all(v['cookies'] is None and v['authorization'] is None for v in own), own
            assert len({v['port'] for v in media}) == 1, media
            track = result['index']['tracks'][0]
            resources = [track['initialization']] + [v['resource'] for v in track['segments'].values()]
            assert len(resources) == 5 and result['accountedBytes'] == 5 * len(payload)
            for resource in resources:
                file = folder / resource['file']
                assert file.read_bytes() == payload and pin(file) == resource['sha256']
            cases.append(dict(case=name, passed=True, requests=len(own), resources=len(resources),
                              resourceConnections=1, unsolicitedCookiesReplayed=False,
                              unsolicitedAuthorization=False, bytesAndHashesExact=True))
    assert pin(actor) == actor_pin and pin(Path(__file__)) == recipe_pin
    (root / 'qualification.json').write_text(json.dumps(dict(passed=True, cases=cases,
        actorSha256=actor_pin, recipeSha256=recipe_pin, tlsTest=False, browserTest=False,
        actualIdmComparison=False, installed=False), indent=2), encoding='utf-8')
finally:
    server.shutdown()
    server.server_close()
    (root / 'requests.json').write_text(json.dumps(records, indent=2), encoding='utf-8')
