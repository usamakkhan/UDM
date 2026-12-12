"""Reject untrusted HTTPS media after admitting an HTTP DASH manifest.

Own ephemeral key only; does not import certificates or disable verification.
"""
from pathlib import Path
import datetime, hashlib, http.server, ipaddress, json, os, ssl, subprocess, sys, threading
from cryptography import x509
from cryptography.hazmat.primitives import hashes, serialization
from cryptography.hazmat.primitives.asymmetric import rsa
from cryptography.x509.oid import NameOID

root, actor = (Path(v).resolve() for v in sys.argv[1:3])
assert not root.exists()
root.mkdir(parents=True)
traffic, cases = [], []
digest = lambda p: hashlib.sha256(p.read_bytes()).hexdigest()
actor_pin, recipe_pin = digest(actor), digest(Path(__file__))
key = rsa.generate_private_key(public_exponent=65537, key_size=2048)
name = x509.Name([x509.NameAttribute(NameOID.COMMON_NAME, 'UDM owned untrusted media')])
now = datetime.datetime.now(datetime.timezone.utc)
cert = (x509.CertificateBuilder().subject_name(name).issuer_name(name).public_key(key.public_key())
        .serial_number(x509.random_serial_number()).not_valid_before(now-datetime.timedelta(minutes=1))
        .not_valid_after(now+datetime.timedelta(hours=1))
        .add_extension(x509.SubjectAlternativeName([x509.IPAddress(ipaddress.ip_address(v))
                        for v in ['127.0.0.1', '::ffff:127.0.0.1']]), False).sign(key, hashes.SHA256()))
(root/'key.pem').write_bytes(key.private_bytes(serialization.Encoding.PEM, serialization.PrivateFormat.PKCS8, serialization.NoEncryption()))
(root/'cert.pem').write_bytes(cert.public_bytes(serialization.Encoding.PEM))

class Media(http.server.BaseHTTPRequestHandler):
    def log_message(self, *args): pass
    def do_GET(self):
        traffic.append(dict(kind='unexpected-media', path=self.path))
        self.send_response(200)
        self.send_header('Content-Length', '0')
        self.end_headers()

media = http.server.ThreadingHTTPServer(('127.0.0.1', 0), Media)
context = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
context.load_cert_chain(root/'cert.pem', root/'key.pem')
media.socket = context.wrap_socket(media.socket, server_side=True)

class Manifest(http.server.BaseHTTPRequestHandler):
    def log_message(self, *args): pass
    def do_GET(self):
        case = self.path.strip('/')
        host = '127.0.0.1' if case == 'winhttp' else '[::ffff:127.0.0.1]'
        base = f'https://{host}:{media.server_port}/'
        traffic.append(dict(kind='manifest', case=case))
        body = ('<MPD xmlns="urn:mpeg:dash:schema:mpd:2011" id="tls" type="static" mediaPresentationDuration="PT1S">'
                '<Period id="p" duration="PT1S"><AdaptationSet id="a" mimeType="audio/mp4" codecs="mp4a.40.2">'
                '<Representation id="r" bandwidth="64000"><SegmentList timescale="1000" duration="1000">'
                f'<Initialization sourceURL="{base}init.bin"/><SegmentURL media="{base}segment.bin"/>'
                '</SegmentList></Representation></AdaptationSet></Period></MPD>').encode()
        self.send_response(200)
        self.send_header('Content-Length', str(len(body)))
        self.end_headers()
        self.wfile.write(body)

manifest = http.server.ThreadingHTTPServer(('127.0.0.1', 0), Manifest)
for server in [media, manifest]:
    threading.Thread(target=server.serve_forever, daemon=True).start()
env = dict(os.environ, TEMP=str(root), TMP=str(root))
config = root/'config.json'
config.write_text(json.dumps(dict(workers=1, preferences={'ProxyMode': 'Connect directly'})), encoding='utf-8')
try:
    for case in ['winhttp', 'curl']:
        folder = root/case
        process = subprocess.run([str(actor), str(folder), f'http://127.0.0.1:{manifest.server_port}/{case}',
                                  'capture', str(config)], env=env, capture_output=True, timeout=30)
        (root/(case+'.log')).write_bytes(process.stdout+process.stderr)
        result = json.loads((folder/'capture-results.json').read_text(encoding='utf-8-sig'))
        assert process.returncode != 0 and not result['passed'], result
        assert len(result['checks']) >= 2 and all(v['passed'] for v in result['checks']), result
        error = result['error'].lower()
        assert any(v in error for v in ['12175', 'certificate', 'ssl', 'trust']), result
        assert not any(v['kind'] == 'unexpected-media' for v in traffic), traffic
        assert not any(folder.rglob('*.receipt')), list(folder.rglob('*'))
        cases.append(dict(case=case, passed=True, expectedNativeFailure=True, error=result['error'],
                          manifestAdmitted=True, httpsApplicationRequests=0))
    assert digest(actor) == actor_pin and digest(Path(__file__)) == recipe_pin
    (root/'qualification.json').write_text(json.dumps(dict(passed=True, cases=cases, actorSha256=actor_pin,
        recipeSha256=recipe_pin, trustStoreModified=False, certificateVerificationDisabled=False,
        successfulTlsReuseCovered=False, installed=False), indent=2), encoding='utf-8')
finally:
    for server in [manifest, media]:
        server.shutdown()
        server.server_close()
    (root/'requests.json').write_text(json.dumps(traffic, indent=2), encoding='utf-8')
