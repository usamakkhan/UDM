# Recoverable legacy ordinary-refresh admission — 11.6

December 9, 2026. Native **11.6**, Chromium and Firefox source manifests **0.74.70**. This implements the ordinary named-refresh transaction identified by the [11.5 blocking and crash probe](legacy-refresh-admission-architecture-11.5.md). The native build and qualification are complete. No installer, installation, extension activation or release is included.

## Transaction and compatibility

An eligible legacy ordinary GET refresh now retains a complete protected request before accepting its proposal. Rather than extending every old protocol-1 UI path, it explicitly adopts the existing protocol-2 native transaction and native recovery workers. The typed `LegacyRefreshPrepared` barrier has a protected envelope fingerprint and a separate protected `legacyFingerprint` for the old transport's download-only identity. The latter survives accepted persistence, native New/Refresh/Discard and browser ownership release. A legacy replay cannot change the request or inherit a token belonging to an unrelated modern operation.

The barrier stores the full request, captured browser session/proxy context and selected target and previous proposal inside a DPAPI-protected envelope. Native retained-request quotas apply; existing protocol-2 pruning rules preserve its unresolved request. No request credentials are added to the browser journal or immutable display view. Historical opaque legacy receipts retain their existing format and uncertainty semantics.

The protected context binds the projected original request/session/path/dependencies and the current refresh arm. Ordinary Begin now generates an arm marker as well as streaming Begin; Cancel and re-arm retire only staged retained-legacy presentations. A target, previous-proposal or arm change before final routing produces Review. A change during final IO is classified by the existing conditional proposal overlay. Restart has no matching live arm and cannot silently re-arm an unaccepted retained request.

The wrapper retires all first-phase publication tickets before releasing its model lock and invoking the owned protocol-2 commit. Thus a durable preparation cannot masquerade as proof of accepted proposal persistence. The final reservation publishes the complete proposal, target/proposal bindings, accepted receipt and exact refresh presentation together. It changes only the proposal on the current job, preserving newer progress and notes. It never applies the URL, replaces the original partial file, starts a transfer or submits a POST.

This removes the three intermediate canonical final saves for this route. The new route has one retained-preparation publication followed by one conditional final proposal/receipt publication. These counts describe primary catalog transactions, not every backup, flush or background filesystem operation.

## Recovery and native workers

Unproved final failure leaves the retained preparation available to the existing native refresh Retry worker and captured-link review. Inactive preparations with legacy provenance are discoverable after restart; ordinary protocol-2 preparations do not gain that behavior implicitly. Explicit native New, Refresh and Discard bind the displayed revision and use the existing owned transactions.

Legacy reconciliation stays conservative. While an owner is active, status and manual release remain uncertain. A retained unaccepted/review request cannot be abandoned through the old opaque-release endpoint. Accepted native choices reconcile as accepted and keep the old browser's acceptance-before-cancellation order. Only explicit native discard allows legacy browser ownership release. No `ok:true, status:review` result is sent through legacy Add as if it were acceptance; the wrapper reports that the complete request is retained for review.

The immutable early display remains a protocol-2 `PreparedRefreshView`, so `DownloadRefreshTask` uses its existing matching, Retry and Close behavior. No second dialog implementation, synchronous UI fallback or polling timer is introduced. This is reuse of the native engine, not a reinterpretation of historical protocol-1 opaque pending records.

## Qualification

[Sanitized final results](validation/legacy-refresh-capture-11.6/results.json) verify **5,107 current-cohort native assertions** across twelve actors, four browser test modules and the native build-script parser. All five native programs have file/display version **11.6.0.0 / 11.6**. Qualification checks 397 production inputs, 42 core objects, all actor inputs, five product objects and their header/source inputs, and five output hashes. Six core units were recompiled; shared tools/assets avoid FFmpeg copies. The previous five 11.5 products and 91 installed-file pins remain unchanged.

Native assertion counts: new legacy refresh 342; legacy Existing 394; legacy append 155; modern refresh 130; refresh reservation 43; registry 62; general reservation 189; native refresh worker 118; pending refresh worker 89; automatic pending-replacement refresh 1,062; explicit Review New 1,023; explicit Review Refresh 1,500. Browser coverage is four module runners, not four live browser sessions. The active-transfer Existing regression separately verifies the complete authenticated 1,048,647-byte payload and SHA-256 through one accepted response; this is not a video-quality or installed-browser acceptance claim.

The focused `LegacyRefreshCaptureTests` actor passes **342 assertions**, including 29 plain/context GET matrix cases, four changes between preparation and final routing, the actual joined native Retry/Close worker, actual native review New/Refresh/Discard and four owned process exits.

At the real final temporary-flush boundary, the catalog remains available, the original snapshot is unchanged and no unaccepted proposal or accepted route is visible. Successful final admission uses one snapshot. A containing writer can prove acceptance despite the originating writer's failure. Progress and live speed survive; Pause/Resume/removal, request/session/folder edits and canceled/replaced arms retain the complete request for review. Accepted replay, changed-request rejection, exact token cancellation, successive captures, shutdown joining and partial-file hashes are checked.

Four child-process exits cover retained preparation, final temporary flush, a containing publication before live installation and accepted installation. Raw primary bytes and normal restart distinguish a complete protected preparation with no proposal from a complete accepted proposal with browser context and a durable presentation. Every case retains the original ID and exact partial bytes. These are process-loss checks, not power-loss or storage-corruption acceptance.

An additional oracle reproduced a real pre-fix race: a newer proposal arriving between retained preparation and final routing could be replaced by the older capture. The protected context now binds prior proposal presence and ciphertext as well as target and arm; the final oracle preserves that newer proposal and retains the older request for review. The [sanitized failing probe](validation/legacy-refresh-capture-11.6/proposal-context-failure.log) remains evidence of the defect.

An initial test attempted accepted replay after the manager had already shut down. Admission correctly refused it. The final shutdown oracle inspects durable reconciliation instead; production closing behavior was preserved, and the [initial failure log](validation/legacy-refresh-capture-11.6/shutdown-replay-fixture-failure.log) is retained with the qualification evidence.

This fixture does not operate a physical browser or window, apply a replacement against a live origin, decode media, or compare total/finishing/background timing with IDM. Current extensions normally negotiate protocol 2 already. This change closes a legacy compatibility and recovery gap; it does not establish that every browser handoff delay is fixed.

## Remaining gates

Follow-up [11.7](review-retention-11.7.md) implements owned receipt-only pre-admission Review persistence for the audited entry points. Unknown/nested outer-lock callers retain their canonical save and remain a separate audit. Page-only matches, POST, OriginalResponse, media/special targets, pending replacements and ambiguous duplicate/restart admission retain their separate paths. Larger mixed publication groups, full filesystem/power-loss fault coverage, actual dialog paint/focus, extension/native process restart and installed browser cancellation need their own acceptance. Rebind finishing instrumentation to the current build before comparing complete background work with IDM.

The registered focused actor can be built with `native/build.ps1 -BackendTestsOnly -OmitDebugSymbols -BackendTestNames LegacyRefreshCaptureTests` and an absolute private `-OutputRoot`. Run the console actor with a fresh absolute fixture directory. Its `--crash` entry point is reserved for its own bounded child processes.

See the [current parity execution order](parity-current-10.69.md). The original inside-and-out parity goal remains open.
