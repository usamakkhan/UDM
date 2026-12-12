# Shared HTTP identity — 10.10 / browser 0.73.74

Status: all five native products built; not installed. Both source browser manifests advance to 0.73.74. This is a backend correction, not an installed IDM timing or visual-parity result.

## Confirmed defects and implementation

The Windows HTTP transport advertised `UDM/0.35.0`, while curl advertised `UDM/0.67.0`. Both now resolve their default through one out-of-line `httpUserAgent` implementation using the native version. An explicit UserAgent preference remains authoritative over the default; explicit request headers and captured browser identities retain their existing precedence.

Captured browser identities previously inserted `User-Agent` without removing differently cased existing keys. A frozen 10.9 control reproduces Windows HTTP send error 183 when a captured identity meets a lower-case header. Curl instead sends two identity fields. `browserSessionHeaders` now uses the existing case-insensitive replacement helper, producing one captured identity field. Cookie scope, logout exclusions and identity validation remain enforced.

## Build and evidence

The build verifies 764 source inputs and 42 core objects. Fifteen core objects were recompiled using a conservative project-header dependency closure and explicit version consumers; 27 retain their qualified hashes. This is not a compiler-generated dependency scan. The out-of-line version resolver means future version increments must rebuild Transfer as well as Bridge. Twenty-one main executables and seven supplemental executables were built, including the frozen identity control. Two historical media controls are retained by hash rather than relinked against changed inline headers and older core objects.

The completed frozen control records 13 wire requests and the expected Windows failure; its native result is deliberately failed. An earlier aborting pilot is also preserved. Current Windows HTTP and curl controls complete all 14 requests and 28 assertions with exact expected identity fields, including default, empty, preference, explicit header and captured mixed-case scenarios. Eight additional browser-session policy assertions pass, covering identity replacement, cookie scope, foreign origin/port, logout and invalid captured identity rejection.

Existing regressions pass: 141 focused backend assertions, 16 canonical-header wire requests, six parallel/origin cases, 53 POST assertions, 136 admission/decoder/read assertions, 17 single-pass cases, three process-crash cases, both alias recoveries, 14 metadata requests, eight freshness controls, seven continuous-recording cases and nine direct/caption cases. Four positive recordings publish files whose physical sizes and hashes match their accepted records. These counts represent separate suites, not a full-project assertion total.

Resource transport controls still use one Windows TCP connection for nine resources in each of three runs and one curl connection for five resources in each of two runs. Held-resource cancellation releases the shared owner after joined workers in 18.188 ms in this run, before the origin releases any held headers. This is an owned loopback observation, not an IDM timing comparison or a guarantee under arbitrary load.

[Verification](validation/http-user-agent-10.10/verification.json), [current identity wire comparison](validation/http-user-agent-10.10/user-agent-qualified/qualification.json), [frozen identity control](validation/http-user-agent-10.10/baseline-complete/qualification.json), [browser policy results](validation/http-user-agent-10.10/qualified-BrowserIdentityChecks/results.json) and [source/evidence manifest](validation/http-user-agent-10.10/manifest.json) preserve exact inputs and sanitized results. No binaries or media are included in this evidence folder.

## Additional anonymous transport observation

A subsequent owned wire check covers anonymous pooled requests without an explicit Cookie header masking an automatic cookie jar. The origin sends Set-Cookie on the manifest and every resource. Both Windows HTTP and mapped-IPv6 curl complete two recordings each: 24 requests total, with no Cookie or Authorization fields, one body connection per recording, and all 20 stored resources matching payload bytes, hashes and accounting. This is HTTP loopback coverage only; authenticated browser-session cookie updates, proxies and TLS remain separate open checks. No product code changed, so versions remain 10.10 / 0.73.74.

The initial fixture omitted stable DASH IDs and was rejected before capture. Its failed native result is preserved separately; the corrected fixture supplies stable IDs and passes all four cases. [Final qualification](validation/http-user-agent-10.10/anonymous-qualified-final/qualification.json) and [initial fixture failure](validation/http-user-agent-10.10/anonymous-qualified/winhttp-0/capture-results.json).

## Delivery limits and next work

Technical verification passes and C: satisfies the build reserve. D: remains below the unchanged 1 GiB workspace reserve, so combined verification and release qualification remain false. Nine protected installed-file hashes are unchanged. No installer, installation, commit, push or explicit artifact deletion was performed. The full build entrypoint and packaging were not exercised.

Next: qualify live proxy/PAC and TLS ownership, anonymous-cookie and credential-rotation boundaries; extend final flush/receipt crash coverage; complete non-aligned multi-Period media continuity; and resume paired UI/dialog observations after desktop input is restored. The isolated 10.9 interface observation remains distinct from this backend build. Full IDM parity is not established.

Additional proxy and certificate checks identify repeated 407 negotiation as the next concrete request-efficiency target. [Wire evidence and implementation requirements](dash-proxy-observation-10.10.md).
