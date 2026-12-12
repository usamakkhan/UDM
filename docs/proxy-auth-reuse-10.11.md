# Retain negotiated proxy authentication — 10.11 / browser 0.73.75

All five native products are built as 10.11; both source browser manifests advance to 0.73.75. Technical verification passes on the final binaries. Combined delivery acceptance remains false because D: is below its unchanged reserve. No installer or installation is included.

## Observed cause and change

The 10.10 owned proxy control reproduces one authentication challenge for every request even though media requests reuse a connection. A six-request recording incurs six 407 responses. The curl transport previously created and destroyed an easy handle for every resource, discarding its negotiated authentication state.

Retain up to 16 detached easy handles inside the existing owning CurlSession. Only automatic authenticated HTTP-proxy GETs are eligible, and only after a successful response is fully consumed. A retained handle is exclusively removed from the pool before another request configures it. All pool operations and attached-handle operations use the session mutex. Overflow retains ordinary request ownership; no busy handle is stolen.

The identity includes the complete transport preferences, canonical origin including port/scheme, and all non-conditional request headers. Origin authorization, cookies, proxy route, credentials and policy changes cannot borrow another identity's retained handle. Resource URL paths and overwritten Range/conditional fields do not invalidate otherwise matching authentication. Identity serialization is capped at 1 MiB. POST, HEAD, origin-Digest, direct and anonymous proxy requests keep ordinary handle ownership.

Request headers and callback pointers are detached before retention. Failed, incomplete, paused or callback-failed requests are discarded. Each checkout replaces URL, headers and callback state; it also resets the previous request's FRESH_CONNECT flag, which a successful Negotiate fallback can set. The owning session releases all retained handles during destruction. The implementation does not remember an offered scheme and force Basic; curl retains and renegotiates its own authentication state.

The official [reset documentation](https://curl.se/libcurl/c/curl_easy_reset.html) describes option reset. The inspected [curl implementation](https://github.com/curl/curl/blob/master/lib/easy.c) explicitly clears authentication state in curl_easy_reset, so this implementation replaces request-local options without calling reset. The vendored headers identify curl 8.22.0; the linked library is pinned through the native build input records. No third-party source is copied for this change.

## Controls and acceptance

Compare frozen 10.10 and current actors with the same recipe and verify physical resource bytes, SHA-256, accounting, exact origin headers, proxy identity and accepted request counts. The fixture proxy directly serves owned content: it proves routing and header values at that proxy, not upstream forwarding or HTTPS CONNECT isolation.

The sequential Automatic/Basic target is six challenges reduced to two: one for the separate manifest transport and one for the shared media transport. A Basic-to-Digest change midway through the recording must still succeed; its target is six challenges reduced to three, preserving negotiated Digest responses. The concurrent fixture selects three actual tracks and holds their initialization responses at a three-party barrier, requiring real simultaneous requests. Its target is 16 challenges reduced to four with three media connections. Invalid credentials must remain rejected without accepted resource requests. The barrier establishes concurrency, not a latency comparison.

Eighteen policy assertions cover resource-condition variation, changed origin/port/scheme, proxy route/user/secret/bypass, origin authorization/cookies, excluded request kinds, explicit authentication policies, oversized identities and malformed headers. Existing POST replay, cancellation, process-crash, identity, metadata, recording and complete-media regressions must also pass on the final binaries. Successful trusted TLS, CONNECT isolation, live PAC routing and protocol-specific Digest/NTLM/Negotiate interruption controls remain open. The later [20-case shared-session follow-up](proxy-auth-interruption-10.11.md) qualifies Basic-authenticated partial, cancelled, truncated and identity-rotation requests on the wire.

Initial pilot artifacts are preserved. An initial Digest fixture accepted only absolute digest-uri and incorrectly rejected curl's origin-form value; the corrected verifier validates the digest cryptographically against either legitimate target form. An initial user-agent invocation omitted its version-position argument and compared 10.11 against the old 10.10 expectation; the final invocation supplies 10.11 explicitly. Early proxy tests configured three workers for one track and did not prove concurrency; the final three-track barrier fixture supersedes that weak check. None is represented as a product defect or hidden as a passing final run.

## Final qualification

The same final recipe passes against frozen 10.10 and the final 10.11 capture actor. Sequential challenges fall from six to two, Basic-to-Digest rotation from six to three, and three simultaneous tracks from 16 to four. All 35 resources across the five successful cases retain exact bytes, hashes and accounting; the sixth case rejects invalid credentials. Three resource connections are observed in the real concurrent case. Unauthenticated Windows HTTP and curl proxy routing remain correct.

The final native build pins 765 source inputs, 42 core objects and 21 main executables. Adaptive, Bridge, Streaming and Transfer were rebuilt; 38 core objects retain their previous qualified hashes. Seven supplemental executables were also relinked, including the 18-assertion reuse policy checks. Historical user-agent and media controls remain frozen rather than being relinked against new headers.

All final regressions pass: 141 existing focused backend assertions, 18 reuse-policy assertions, eight browser-identity assertions, 28 user-agent assertions over 14 wire requests, 16 canonical-header wire cases, six parallel/origin cases, 53 POST assertions, 136 admission/decoder/read assertions, 17 single-pass cases, three process-crash cases, alias recovery, 14 metadata requests, eight freshness controls, seven continuous recordings and nine direct/caption cases. Four positive continuous recordings publish once with exact physical size and hash. Four anonymous recordings exclude unwanted cookie replay, and both engines reject untrusted HTTPS media. These are separate suites, not a claimed whole-project test total.

Held-resource cancellation releases its shared owner after joined workers in 32.6044 ms in this run, before any held response headers are released. This is the existing direct-transport cancellation check, separate from the later authenticated interruption follow-up and arbitrary background-work latency.

[Verification](validation/proxy-auth-reuse-10.11/verification.json), [final proxy comparison](validation/proxy-auth-reuse-10.11/current/proxy-qualified/qualification.json), [frozen control](validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-three-workers/qualification.json), [policy assertions](validation/proxy-auth-reuse-10.11/current/qualified-CurlRequestReuseChecks/results.json) and [source/evidence manifest](validation/proxy-auth-reuse-10.11/manifest.json).

## Delivery limits

D: remains below the unchanged 1 GiB workspace reserve. Builds and owned runtime files live on C: and reference installed shared media tools in place. No installer, installation, release, commit, push or explicit artifact deletion is included. Final verification confirms the build-volume reserve and nine protected installed-file hashes unchanged. The owned build area is approximately 198 MiB excluding shared-tool junctions. The full build entrypoint and installer packaging were not exercised. This is a request-efficiency improvement, not proof of complete IDM parity or an installed timing advantage.
