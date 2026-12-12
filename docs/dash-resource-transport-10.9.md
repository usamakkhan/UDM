# Recording-owned DASH resource transport — 10.9

Fresh HTTP sessions were still being created for independent initialization and segment bodies after the 10.6 single-pass change. In an owned HTTP/1.1 control, nine sequential resources opened nine TCP connections through Windows HTTP. A separate mapped-loopback curl control opened five connections for five resources. Native 10.9 retains bounded resource transports for a recording; both source browser manifests advance to 0.73.73.

## Ownership and identity

Live DASH creates one resource-transport scope alongside its separate metadata scope. Capture takes an explicit owner context and binds it on each joined worker. An unrelated thread cannot implicitly borrow the recording's sessions. A standalone capture creates a local owner for its window; a public storage call without an owner keeps ordinary per-request ownership. Nested scopes and worker bindings restore their previous contexts.

The owner retains at most 16 top-level sessions, keyed by canonical origin, complete transport preferences and the origin's original credential/identity headers. Per-resource ranges, validators and cache-control fields added by the body writer do not split that stable identity. A complete serialized key above 1 MiB or a full cache uses ordinary request ownership. Known entries are not evicted while requests use them. A mutex serializes lookup/construction across workers.

Body sessions enable bounded resolved-route retention: each session retains at most 16 protocol/PAC routes, with a 1 MiB route-key limit. A new route beyond either limit remains request-owned; an existing route is still reusable. The containing session mutex protects this policy. Ordinary sessions retain their previous unbounded route policy. These limits describe top-level sessions and each route map separately, not a claim that the complete nested proxy hierarchy contains only 16 objects. Live PAC/proxy acceptance remains a separate gate.

Authorization, cookie, request identity, preference, scheme or port changes select separate pools. Body requests keep their existing sanitization of browser/site/intranet credentials and use the current origin's explicit headers after redirects. Metadata/clock/discovery sessions are separate owners. Existing WinHTTP cookie disabling and curl's explicit cookie handling remain in effect; response cookies in the connection fixtures are not added to subsequent resource requests.

The same response still establishes a fresh resource version, saves its binding before body writes, and flows through the existing length/hash/flush/receipt writer. Known versions still use conditional requests. Cache scope ends normally or on an exception, while an active request's shared reference retains its transport until callbacks close. Capture's worker limit remains three.

## Qualification

The Windows HTTP candidate uses one TCP connection for nine resources in each of three runs; the frozen 10.8 control uses nine. Curl uses one connection for five resources in each of two runs; the control uses five. Requests, body accounting, stored resource bytes/SHA-256, explicit cookies and authorization match. There are no artificial response delays. Raw native process durations are retained as observations, not accepted as an IDM latency comparison or a general throughput result; host load and filesystem work vary. These connection tests use HTTP loopback, not TLS.

New ownership and route-retention suites cover explicit worker binding, nested restoration, normal/exceptional release, held request ownership, full identities, concurrent access, capacity fallback, route-factory failure and key bounds. A three-worker cancellation test holds every media response before its headers, signals parent cancellation, and requires the native process to exit before the server releases them. It checks no body consumption, no accepted receipts, joined-worker unwind and final shared-session release within three seconds. Its initial supplemental link failed during COFF conversion; relinking the unchanged compiled object succeeded. The failed link is retained; its exact cause is not established.

All five native programs build as 10.9. Verification pins 762 main source inputs, 42 core objects and 22 main executables, with five supplemental alias/HTTP/cancellation executables. Adaptive, DashManifest, Transfer and Bridge are freshly compiled; the other 38 core objects retain their qualified hashes. This includes a fresh Adaptive compilation for the new LiveDash owner rather than relying on an old inline-header object.

The 141 focused assertions pass: 24 resource-owner, 10 route-retention and 107 existing pending-version/metadata/AAC/boundary assertions. Current wire, parallel-origin, POST, admission/decoder/read, single-pass, process-crash, alias, metadata/freshness and complete-media regressions also pass. This includes 16 canonical-header wire requests, six parallel/origin cases, 53 POST assertions, 136 HTTP regression assertions, 17 single-pass cases, three real process-crash cases, 14 metadata-isolation requests, eight freshness controls, seven continuous recordings and nine direct/caption cases. Four positive recordings publish once with physical final size/SHA-256 matching their accepted records; strict negative cases publish nothing. Frozen capture baselines in complete-media fixtures remain explicit.

The held-resource test releases its shared session 18.7871 ms after parent cancellation in this run, before the origin releases any of the three held headers. This measurement includes joined capture workers and the recording's session-scope teardown. It does not represent arbitrary host load, all OS background work or an IDM comparison.

See [verification](validation/dash-resource-transport-10.9/verification.json), [Windows connection comparison](validation/dash-resource-transport-10.9/connections-qualification.json), [curl connection comparison](validation/dash-resource-transport-10.9/curl-connections-qualification.json), [resource cancellation](validation/dash-resource-transport-10.9/resource-cancellation-qualification.json) and [complete recordings](validation/dash-resource-transport-10.9/continuous-qualification.json). Source snapshots, sanitized metadata and the failed supplemental link are retained. The full build entrypoint, MIDL/tool discovery and installer packaging are not exercised.

The build-volume reserve passes on C:, while D:'s workspace reserve remains below 1 GiB. Combined verification reports `passed: false`, `technicalChecksPassed: true` and `releaseQualified: false`. Nine protected installed-file hashes remain unchanged. No installer, installation, release or explicit artifact deletion is included. Installed browser/UI behavior and actual IDM timing remain unverified.

## Post-build desktop observation

The updated unified desktop controller can capture IDM's native window and open its Help menu. The returned main-window title identifies IDM 6.43. Accessibility text was unavailable. Selecting About left the application visibly marked “Not responding” with a ghost window, so further input stopped. No About dialog, UDM UI comparison or download timing was obtained; IDM was not forcibly terminated and its download controls were not used. No private catalog screenshot or rows are included in the repository. [Sanitized observation](validation/dash-resource-transport-10.9/desktop-reference-observation.json). This supersedes the assumption that every native input path is unavailable, while leaving the actual comparison gate open.

## Ordered remaining work

1. Extend the new owner to live proxy/PAC, HTTPS/TLS, anonymous cookie-injection and credential-rotation wire controls. Verify route-cap fallback without weakening routing or authentication boundaries.
2. Inject real process stops at final flush, completion-receipt writing and receipt/index replacement. Current process-stop coverage does not simulate hardware power loss.
3. Trace request setup under the user's actual proxy/network settings, final flush and complete background work. Measure browser-to-dialog and completion timing against installed IDM after the delivery gate passes.
4. Complete non-aligned video preroll and interior AAC continuity across multiple Periods using decoded-source oracles.
5. Completed in [10.10](http-user-agent-10.10.md): shared current-version HTTP identity and captured-header collision correction, with frozen/current Windows HTTP and curl wire controls.
6. Resolve D: workspace capacity before another installed/lab delivery cycle, then compare the current UI and extension with IDM and reconcile the remaining visual/workflow gaps.
