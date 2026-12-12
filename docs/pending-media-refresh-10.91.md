# Early media session refresh — UDM 10.91

Native **10.91**, extension source manifests **0.74.55**. Five native programs build; **1,354 focused native assertions pass** across thirteen actors, plus eight browser receipt outcome cases. All 389 production input pins, 42 core objects, five product hashes/version resources and actor include closures verify. Nine installed files remain unchanged. Browser JavaScript is unchanged from 10.90. [Sanitized evidence](validation/pending-media-refresh-10.91/results.json). This candidate is not installed or released.

Crash/UI diagnostic follow-up on unchanged 10.91: [1,749 additional assertions across 98 actual abrupt exits](media-refresh-crash-10.91.md) pass across HLS, DASH, direct video and SABR video/audio. Raw primary bytes are checked before restart; original partial files, protected identity, newer counters and prompt ownership survive. All five product hashes and nine installed files remain unchanged. The separate [captured-link review baseline](validation/capture-review-blocking-10.91/results.json) has product acceptance false: a controlled 500 ms model hold delays visible controls to 562/563 ms. [Owned review reads/decisions](captured-link-review-ownership-10.91.md) were the next implementation from that checkpoint and are now qualified in [10.92](capture-review-task-10.92.md). Early-media power-loss/storage faults and broader installed/IDM gates remain open.

## User workflow

A matching captured adaptive, direct-video, SABR-video or SABR-audio session can render the native Refresh media session form while its catalog write is pending. It shows the original filename, format/output, source page and retained-data description. Save session, Save and resume and page handoff remain disabled until the exact durable receipt and current original target bind. An already-open media recovery form receives the same pending state; a second modal is not required for it.

Failed persistence keeps that form and its protected capture available for Retry save. Retry reuses the original token, expected request fingerprint, original target/children, previous proposal and streaming marker. It cannot steal a newly armed download or silently apply an obsolete selection. A superseded capture becomes protected review; Close to review leaves it intact. Pending Cancel waits for publication on the worker, then retires only its exact accepted token or persists an unsaved-capture discard barrier. Original jobs, child identities, partial bytes and progress are preserved.

This is early session-recovery presentation. It performs no new playback/segment request and changes no media prefetch, exact-final-size calculation or physical flush policy. Controlled readiness before a held save is not browser input-to-paint timing or IDM speed parity.

## Immutable presentation boundary

`PreparedRefreshView` now carries its admission protocol and optional immutable `PreparedRefreshMedia` details. Media details contain only format, output, streaming kind, retained bytes and playable-prefix duration. There is no live JobPtr, manager, request body, cookies, headers, proxy credentials or acceptance promise in this display object. Its address/page fields use the original media page rather than signed track endpoints.

A protocol-three proposal reservation supplies this metadata after canonical media selection validation. Registry reads remain nonblocking and independent of the download-model lock. The producer copies the weak pending-refresh notifier, restores any temporary retry routing and unlocks the model before notification and catalog IO. MainWindow uses the existing exact-token/coalesced modal route and isolated capture owner. A failed notification still permits polling or the accepted-restore fallback.

The native form is built from the immutable metadata before the recovery worker resolves a live job. Initial Begin/Read stays pending or rejected until it can validate the protected fingerprint, original target binding and actual current accepted presentation cohort. A newer accepted capture can replace the early preview only through current-cohort validation and a fresh rendered view. Pending metadata never authorizes Apply.

## Retry, cancellation and failed preparation

An uncontained failed media proposal now restores the exact preparation instead of dropping its live row. The full captured request, target key, previous-proposal presence/value and original streaming marker remain inside its protected envelope. Ordinary media submissions cannot implicitly replay this failed intent. Only the joined native retry path opts in; it observes an already-owned matching operation outside the model lock and then revalidates current state.

An unchanged target with no current refresh arm may be temporarily routed for this explicit retry. Routing is restored before the producer unlocks, and a scope guard restores it on earlier exceptions. A different armed target or changed streaming marker refuses the retry without overwriting that current arm. Target/proposal conflicts are saved as review. Canonical media selection/freshness validation remains mandatory.

A failed preparation is not a durable acceptance or review claim: `media-status` remains uncertain. If an ordinary later save persists it, restart reconstructs it for explicit native captured-link review. New/Refresh/Discard decisions still validate the actually displayed receipt/current target. Captured credentials remain protected on disk. Browser receipt recovery keeps its identity and does not resend an uncertain request.

Close runs exact-token cancellation on the joined worker. It waits for any current publication owner without holding the model, then reclassifies accepted, failed or reviewed state. Accepted cancellation is token-only. Failed preparation cancellation writes a discard barrier; storage failure leaves Retry close visible. Protected review is preserved by default. Published-but-unreconciled ownership is retained rather than discarded or repeatedly observed.

## Current evidence

| Fixture | Assertions | Scope |
| --- | ---: | --- |
| Pending media task | 316 | Adaptive/direct/SABR video/audio; pending, accepted, cancellation, failed retry, changed original, newer accepted cohort, foreign fingerprint; partial-file integrity |
| Actual native media UI | 384 | 32 cases across four media kinds, Save/Cancel/Retry/Review and both themes; isolated hidden owner; real held publication and containing property edits |
| Media MainWindow wake | 9 | Actual weak notification with regular timer removed and another worker holding the model; exact active ownership/coalescing |
| Streaming retry guards | 34 | Rotated marker, foreign arm, restored empty arm, protected failed request persistence, restart/native review and explicit discard |
| Ordinary early task / UI / wake | 89 / 68 / 9 | Protocol-two regression with actual native controls and timer-free routing |
| Conditional media proposals / media kinds | 118 / 48 | Containing acceptance/review, sequential and explicit-review supersession, parent/child request/progress boundaries |
| Recovery task / accepted route | 118 / 40 | Owned command lifecycle, routing and existing decision semantics |
| Proposal reservation / detached media | 43 / 78 | Conditional overlay and media append/receipt/process-boundary regression |

The media UI fixture controls only its own native windows. The MainWindow presenter hook establishes notification/ownership while the separate modal fixture establishes real controls; neither is an installed browser selection-to-paint measurement. UI actors use `/Od`; production and console fixtures use `/O2`. The existing detached-media process-death fixture retains its old boundaries; it does not establish all new early-media rejection/retry/cancellation crash states.

Eight browser receipt outcome cases pass on unchanged JavaScript in both families, with retained-review restart/replay checks. No live browser, external desktop, full media download or paired IDM comparison was performed in this qualification. Test payloads are tiny local partials; shared tools/assets junctions avoid FFmpeg duplication.

## Remaining implementation and acceptance

1. The later [98-case abrupt-exit qualification](media-refresh-crash-10.91.md) passes for pending rejection, explicit retry, cancellation and containing publication. Real power-loss/storage faults, completed-output reuse and special routes remain separate gates.
2. Follow the [owned captured-link review plan](captured-link-review-ownership-10.91.md) to move construction, reads and New/Refresh/Discard decisions onto owned workers. Preserve exact displayed revision checks, user drafts, modal ownership and Exit draining.
3. Resolve general mixed stale/newer receipt groups beyond exact-known supersession, and extend special original-response/replacement, direct-M4A refresh and protocol-one/manual/legacy paths separately.
4. Install only at a requested milestone; activate the matching extension and measure input-to-visible-controls, main-window activation, page handoff, exact size, prefetch reuse and complete media integrity across qualities/containers.
5. Rebind the physical IO observer before a fresh authorized kernel trace. Attribute the actual sequential/split blocker, preserve final durability, and compare complete process/output/background work against IDM.

Explicit fixture builds are registered in `native/build.ps1 -BackendTestsOnly -BackendTestNames PendingMediaRefreshTaskTests,PendingMediaRefreshUiTests,PendingMediaRefreshWakeUiTests,PendingMediaRefreshRetryGuardsTests -OmitDebugSymbols -OutputRoot <fresh-output>`. Pass each fixture its own fresh result directory. This qualification used the bounded direct compiler driver; the repository entry point is syntax-checked rather than redundantly rebuilt into another large output tree. No installer, installation or Git publication was performed.
