# Captured-response resume preparation — 11.1

December 9, 2026. Native **11.1**, Chromium and Firefox source manifests **0.74.65**. Five native programs build. Built and uninstalled; no installer, publication or activated-extension change.

## Change and boundary

An interrupted OriginalResponse already owns a body and durable receipt. Previously its prefix hashing, seed copying, verification and flushing ran while Resume held Manager::mutex. A selected Resume could therefore hold the catalog for the duration of disk operations even though its UI command had an asynchronous wrapper.

The selected Resume and accepted content-warning entry points now explicitly permit preparation outside that lock. The permit is consumed at resumeIf entry so callbacks and nested legacy calls cannot inherit it accidentally. Other callers retain their synchronous behavior; no arbitrary recursive lock depth is released.

Under the catalog lock, Resume reconciles the response and snapshots its request, destination, queue/control identity and root. PublicationOwnership reserves the job, target and canonical seed path; an active Cancel token lets the existing Pause API persist its decision before cancellation. The manager's existing publication-owner wait also retains shutdown lifetime.

Outside the lock, held body and receipt handles exclude writers. The worker hashes the body, copies it into a unique private seed, flushes and verifies that seed, and publishes it without replacing existing data. An existing canonical seed must match. Final seed verification and flushing use one exclusive handle. Cancellation checkpoints surround phases and operate within copy/hash loops; they cannot interrupt a Windows flush already in progress.

After reacquiring the lock, Resume releases its runtime records before allocating validation work. It checks cancellation, membership, status, root and request/control identity again, and rechecks the caller's current eligibility. It preserves current notes and download/session limits, overlays only prepared seed fields, and durably queues the resume through the existing rollback path. Original captured-byte accounting retains its durable watermark. Body and receipt remain authoritative after failure or cancellation; a matching prepared seed can be reused on retry.

This removes bulk prefix IO from this specific model lease. Receipt reconciliation, final catalog persistence and global File Info decision serialization remain. It does not add a network probe, change the transport's overlap policy or claim universal speed parity.

## Qualification

**606 focused native assertions pass:** 82 preparation, 34 selected-Resume, 186 publication-ownership and 304 captured-response checks. Eight browser receipt cases and the build-script parser pass. All 396 production input pins, 42 core objects, four focused actors, five product hashes/resources, five previous products and 91 installed-file pins were verified. The two source manifests differ from 0.74.64 only in version.

See [sanitized results and retained logs](validation/original-response-resume-11.1/results.json). Focused fixtures verify model availability during a held copy, destination/job exclusion, exact seed bytes, newer note/rate-limit preservation, exactly-once captured accounting, phase failures, Pause, shutdown, identity changes, late eligibility veto, real catalog/body sharing violations, seed conflicts and legacy nested callers. Existing selected-Resume and publication ownership fixtures are included.

The loopback range oracle runs both legacy and opted-in preparation paths through seven cases each: valid continuation, changed validator, ignored ranges, ignored conditional range, protected credentials, same-origin redirect and cross-origin redirect. It checks exact requests, complete output and reopened catalogs. A four-byte captured prefix of an eight-byte file requires a four-byte identity overlap: the single continuation requests bytes 0–7 with If-Range. The original four bytes plus eight actual network bytes count as twelve quota bytes. This is validation overlap, not a separate probe or duplicate queue start.

Older fixture assumptions (private active-count access, rejection of a complete locally savable response, a separate one-byte probe, and quota excluding overlap traffic) were corrected in test code. Their failed-run evidence is retained; production transport behavior was not weakened to satisfy them. A fixed 512-byte limiter snapshot was also replaced with a bounded paid-prefix assertion: durable-save time may pay a subsequent reservation before the call returns. The original failure is retained.

## Build and remaining work

Use native/build.ps1 with an absolute OutputRoot, -BackendTestsOnly -OmitDebugSymbols and BackendTestNames OriginalResponseResumeTests or ResumeSelectionTaskTests. The registered backend case takes a fresh private output-directory argument. Run tests/original-response-resume.py against the built Udm.OriginalResponseTests.exe for the owned HTTP cases. No FFmpeg copy is needed for these fixtures.

Next address stopped File Info OriginalResponse preparation and other audited legacy/manual callers, while preserving their atomic configuration and queue decisions. Automatic replacement and protocol-one handoff remain separate. Abrupt process/storage loss, physical/installed UI and browser behavior, and paired IDM total/finishing/background-IO measurements remain unqualified by this work.
