# DASH proxy and untrusted TLS observations — 10.10

These additional owned wire checks use the already built 10.10 capture actor. There is no product change, version increment, installation, external traffic, proxy-setting change or certificate-store modification. Combined delivery acceptance remains false because D: is below its unchanged reserve.

## HTTP proxy routing and authentication

Three complete capture cases pass: Windows HTTP to a reserved `.test` origin through the fixture proxy, curl for a loopback origin through the explicit proxy, and curl with automatic proxy authentication negotiating an offered Basic challenge. The proxy directly serves the owned manifest and payload; it does not forward traffic to a second server. Consequently this proves request routing, header contents at the proxy and complete capture, not credential stripping at a separate upstream origin or HTTPS CONNECT isolation.

Every case has six accepted requests: one manifest and five resources. The five resources share one proxy connection. All 15 resources match payload bytes, stored hashes and accounting. Origin Authorization and Cookie retain their exact expected values. Proxy-Authorization is absent for unauthenticated cases and exactly the owned identity for accepted authenticated requests. No injected response cookie contaminates the explicit origin cookie.

The authenticated case also exposes a remaining request-efficiency gap: **six separate 407 challenges**, one per manifest/resource request, despite media connection reuse. The five media requests share a socket but each new curl request renegotiates the offered scheme. This is an observed extra round trip, not a measured IDM performance difference.

The initial fixture selected explicit Basic and incorrectly required a challenge. Explicit Basic sent its configured identity preemptively and the complete capture succeeded; the fixture assertion failed. The corrected fixture uses Automatic and observes six real 407 responses. Both sets of wire/native records are retained rather than representing the initial assertion as a product failure.

## Untrusted HTTPS resource rejection

A separate HTTP manifest points at HTTPS initialization/media resources using an ephemeral, untrusted certificate. Both Windows HTTP and mapped-IPv6 curl admit the manifest and reject the media certificate before any HTTPS application request. Native results are intentionally failed with Windows error 12175 and curl's certificate error respectively; the enclosing qualification passes because rejection is required. Windows trust and certificate verification remain untouched.

The test origin logged a connection-reset exception while the client abandoned the untrusted connection. This does not invalidate the recorded certificate rejection; zero media HTTP requests reached its handler. This check does not prove successful trusted TLS connection reuse, TLS session resumption, hostname mismatch handling or proxy CONNECT behavior.

## Next implementation and acceptance

1. Investigate retaining successfully negotiated proxy authentication within the owning curl transport. Scope any remembered choice to the complete proxy route, credentials and authentication policy; never share across direct routes, origins with different owners or changed credentials. Preserve automatic preference among Basic/Digest/NTLM/Negotiate rather than globally forcing Basic.
2. Learn only from a successful challenged exchange, never from an unauthenticated offer or a failed login. Preserve protocol-specific Digest and connection-oriented authentication state. Bound retained state and synchronize it with attached handles. Do not introduce shared easy-handle mutation across workers.
3. Reproduce the six-challenge baseline, then require fewer avoidable challenges with identical bytes/hashes, policy and origin headers. Include rejected credentials, changed offers, credential/route rotation, parallel requests and cancellation. POST replay restrictions remain mandatory.
4. Qualify successful trusted TLS and CONNECT in the isolated lab after storage capacity permits its restart; do not weaken certificate validation to make the test pass.

[Proxy qualification](validation/http-user-agent-10.10/proxy-qualified-final/qualification.json), [proxy wire requests](validation/http-user-agent-10.10/proxy-qualified-final/requests.json), [untrusted media qualification](validation/http-user-agent-10.10/untrusted-tls-qualified/qualification.json) and [source/evidence manifest](validation/http-user-agent-10.10/manifest.json).

## Implementation follow-up

The scoped reuse change is built and qualified in [10.11](proxy-auth-reuse-10.11.md). It reduces the observed repeated challenges while retaining curl negotiation, complete-byte checks and invalid-credential rejection. Remaining authentication-specific cancellation, trusted TLS/CONNECT and PAC gates are listed there.
