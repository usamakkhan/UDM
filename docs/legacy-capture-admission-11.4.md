# Legacy browser ownership and new-download admission — 11.4

December 9, 2026. Native **11.4**, Chromium and Firefox source manifests **0.74.68**. This development candidate implements distinct pending and accepted durability stages for owned legacy browser Add. All five native programs build with resource tuple 11.4.0.0 and display version 11.4. No installer, installation, browser activation or release is included.

## Previous path and new boundary

The [11.3 legacy source audit](replacement-automatic-refresh-11.3.md) identified receiveCapture holding a recursive model lock across the pending receipt, ordinary admission saves and accepted receipt. A pending receipt is an ownership barrier: losing the process after it is written does not authorize a guessed browser replay.

An audited BrowserAdmissionContext now routes legacy capture tokens to Manager::receiveLegacyBrowserCapture. It consumes the detached context while running nested canonical code, preserving direct/nested synchronous callers. A manager discovery owner spans both phases and makes shutdown wait for accepted work.

First, a new LegacyPending reservation owns only an opaque protocol-one pending receipt and protected request fingerprint. Its overlay adds the exact receipt to current catalog snapshots and conditionally prunes only unchanged expired receipts. The job does not yet exist, and no request body or credentials are retained in receipt metadata. The owner releases the model for serialization, atomic write and flush. An independently containing writer can prove the same pending barrier even if the origin fails.

The pending proof is installed into live state, then its registered publication tickets drain outside the model before the token starts a second durability proof. CatalogAdmissionRegistry::retireInstalled makes this transition explicit. A pending write cannot count as evidence that a job was accepted. Reconciliation and confirmed legacy release report uncertainty while a token is actively owned, including the interval before a live receipt exists. Duplicate Add cannot acquire that owner.

Next, canonical ordinary admission is evaluated under a deferred-save transaction. A proven fresh append in Awaiting confirmation, with all other catalog state unchanged, is removed from live state and reserved as one atomic accepted job/receipt overlay. Its destination is reserved before IO. A second unlocked write publishes both, after which installation overlays only the receipt and exact new job into current state; it does not replace an older whole catalog. Newer unrelated jobs and edits survive. No body request or destination file starts during admission.

An explicit release between phases wins over further admission. Failure before pending proof permits a later durable release with no job. Failure after a durable pending barrier remains uncertain and requires explicit legacy recovery. The request is not silently replayed. Shutdown after pending proof prevents new admission; a final acceptance that is already durably proved must still be installed before shutdown completes.

## Compatibility and retained paths

New accepted legacy receipts bind the canonical request while ignoring the transport requestId. Lost replies return the exact accepted identity. Changed requests and removed accepted history cannot create another job. Historical accepted receipts without a fingerprint retain their existing identity-only replay policy; the implementation does not pretend those older bytes prove a request binding.

Duplicate-choice, existing-job, automatic Replace/restart, armed refresh and non-confirmation admission retain their canonical final admission path. Their initial pending receipt can use the owned unlocked barrier, but their remaining job/terminal saves still need separate dispositions and qualification. New legacy File Info is presented after acceptance through the normal durable presentation route; provisional legacy controls and retry are not introduced by this change.

Protocol two and three keep their prepared-request and media semantics. Legacy pending receipts are not relabelled as prepared protocol-two requests. OriginalResponse and the existing replacement journals keep their own ownership rules.

## Qualification and reproduction

**1,724 focused native assertions pass:** 155 new legacy admission/workflow checks, 62 registry checks, 189 reservation checks, 85 prepared GET checks, 42 prepared POST checks, 62 existing-target checks, 1,062 automatic replacement regressions, 27 pending File Info retry checks and 40 historical receipt/legacy compatibility checks. Eight browser receipt cases and build-script parsing pass. All 396 production input pins, 42 core objects (24 freshly recompiled), nine focused actors and five product hashes/resources were verified. Five previous products and all 91 installed-file pins remain unchanged. Both browser source manifests differ from 0.74.67 only in version.

[Sanitized qualification](validation/legacy-capture-admission-11.4/results.json) records two-stage held-IO and containing-writer cases, same-token Add/reconcile/release races, unrelated writes and reserved destinations, both shutdown stages, unproved failures, exactly two writes, lost replies, request/transport-ID distinctions, protected POST/body handling, conditional receipt pruning, release between phases, historical receipts, canonical duplicate policies and nested callers.

The complete owned workflow admits a link with zero origin requests, starts it through FileInfoDecisionTask, downloads all 1,048,647 authenticated bytes with one accepted response and zero challenges, verifies the exact payload and SHA-256, and consumes the legacy presentation. This is an isolated ordinary-file workflow, not installed browser or media-container acceptance.

The new fixture also terminates only its own child process at five requested boundaries: pending temporary flush, durable pending installation, detached job admission, accepted temporary flush and final accepted installation. Real restarts distinguish released/uncertain/accepted ownership and retain a job only after accepted publication. These are process-loss tests; they do not establish power-loss, filesystem corruption or full background-writeback behavior.

Publication counts describe primary catalog transactions; backup work, filesystem operations and complete background IO require their own accounting.

Existing registry/reservation, prepared GET/POST, existing-target admission, automatic replacement, pending File Info retry and historical legacy/receipt checks run as regressions. The latter reuse the existing helper checks through benchmarks/speed/legacy_capture_compatibility_checks.cpp, rather than duplicating their assertions. No live browser or installed app is operated. The historical helpers are also available through Udm.NativeTests.exe --capture-transaction-checks; that existing command additionally runs prepared transaction checks.

Build native/build.ps1 with an absolute OutputRoot, -BackendTestsOnly -OmitDebugSymbols and BackendTestNames LegacyCaptureAdmissionTests. The registered actor requires a fresh private result directory and creates only its own crash children. Native assets/tools are shared through links; FFmpeg is not duplicated.

## Next execution steps and remaining parity

1. Extend conditional receipt/target ownership to legacy Existing reuse and armed ordinary/media refresh, with explicit legacy uncertainty and recovery semantics. Keep a distinct complete target/proposal binding and preserve newer controls/removal.
2. Give legacy duplicate choices and automatic restart/overwrite their own dependency, progress, private-part and restart-journal ownership. Do not generalize a pure append snapshot to those effects.
3. Qualify final acknowledgement loss, simultaneous distinct tokens, larger catalogs and legacy direct-media/streaming compatibility beyond ordinary Add. Expand storage-fault and process-loss interleavings for containing writers.
4. Integrate provisional legacy File Info only with bound accepted/pending/cancel/retry APIs and exact native lifecycle evidence. Its protocol-one ownership cannot be inferred from the modern media inbox.
5. Preserve the wider [parity execution order](parity-current-10.69.md): installed browser identity/complete media, exact pre-Start sizes, native focus/paint, localization and feature inventory, plus paired IDM total/finishing/background-IO acceptance remain open.
