# Captured-link Review persistence without the outer catalog hold — 11.7

December 9, 2026. Native **11.7**, Chromium and Firefox source manifests **0.74.71**. Five native programs are built and qualified. No installer, installation, extension activation or release is included.

## Remaining hold addressed

The [11.6 legacy ordinary-refresh transaction](legacy-refresh-capture-11.6.md) made eligible proposal acceptance model-free. Its pre-admission rejection path still called `saveCaptureStore` under `commitBrowserCapture`'s outer model lock when the target, legacy arm/proposal or name match had changed, or the preparation required page-only review. Media retry similarly saved Review under its outer lock when the protected original or streaming route no longer matched.

11.7 introduces typed `RetainReview` ownership for those audited paths. Ordinary callers opt in through `BrowserAdmissionContext`; media retry already requires the joined owned-worker context. Nested and outer-lock callers retain their canonical behavior. This does not unlock an arbitrary unknown caller's lock.

## Receipt-only transaction

`retainCapturedReview` reserves the exact token, protected fingerprint and selection identity while the model is held, then releases it for catalog serialization and file IO. A discovery lifetime keeps shutdown from finishing before the owner settles. The reservation contains no original job, output path or exclusive destination. Its overlay updates only the selected `BrowserCaptures` row on a current snapshot.

The typed constructor requires an exact protocol-2/3 protected preparation with no presentation. The retained row may change only to Review, add its explicit link-choice target and add a protected fingerprint if the older preparation had none. Existing fingerprints, the protected request ciphertext and legacy transport provenance remain unchanged. An invented job, altered envelope or newer conflicting row is rejected. Repeated exact overlays are idempotent; unrelated receipts and all current downloads remain authoritative.

Live state remains prepared until exact publication proof is resolved. The owner waits outside the model for captured writers. A containing canonical save can prove Review even if the originating caller fails; an unproved failure leaves the exact preparation for Retry. Installation merges only the receipt and does not restore an old snapshot over progress, settings, headers, completion or removal.

Review is not acceptance of a download or proposal. Before proof, the browser sees uncertainty and native Review choices remain unavailable. After proof, native review becomes actionable with the complete retained request and no accepted download presentation. A same-token retry joins the exact owner, waits through containing durability until live installation and then observes Review. Competing explicit choices and prepared release cannot cross that ownership boundary. Post-publication reply loss cannot roll back Review or authorize request replay.

No URL is applied, transfer resumed, POST submitted, original file rewritten or media output tree allocated by retention. The shared catalog write coordinator still serializes physical publications; removing the outer model hold is not removing filesystem serialization or all snapshot-copy work.

## Controlled before/after attribution

The [ordinary Review probe](../benchmarks/speed/pre_admission_review_probe.cpp) is compiled twice: once against the unchanged 11.6 core/resource cohort, and once against 11.7. Its quoted header closure is verified unchanged against 11.6; old core hashes, resource hash and previous product hashes are pinned. This avoids describing a mixed old/new runtime as the baseline.

Both probes hold the actual review-save temporary-file flush boundary and start an independent catalog reader:

| Observation | Pinned 11.6 | Candidate 11.7 |
| --- | --- | --- |
| Catalog available at held flush | No | Yes |
| Reader finishes before writer release | No | Yes |
| Published outcome | Complete retained Review | Complete retained Review |
| Original altered or started | No | No |

Ten diagnostic assertions pass. The blocked baseline reader waited about 308 ms with an injected roughly 307 ms hold; the candidate reader finished before release. Candidate release happens as soon as that reader completes. These are causal lock-boundary controls, not natural dialog latency samples, balanced speed rankings or an IDM comparison.

## Persistence and recovery qualification

[Sanitized final evidence](validation/review-retention-11.7/results.json) records **6,185 current-cohort native assertions** across fourteen behavior actors, plus the ten separate attribution assertions. Four browser module tests and the native build-script parser pass. All 397 production inputs, 42 core objects, current actors and their inputs, five product objects and five output versions/hashes are checked. Six core units were recompiled. All five programs have file/display version **11.7.0.0 / 11.7**; the previous five 11.6 products and 91 installed-file pins are unchanged.

The new `RetainCaptureReviewTests` suite passes **1,193 assertions across 96 matrix cases**, plus sixteen owned process-loss cuts and constructor/overlay checks. The matrix covers ordinary changed-target context, a supported retained page-choice context, adopted legacy transport, HLS, DASH, direct media and SABR video/audio. The page-choice fixture explicitly constructs the retained context; it is not live browser page matching.

Each kind exercises actual flushed-file model availability, failure after flush, failure before originating IO, containing publication, current progress, headers, removal, settings, conflicting choices, joined retries, shutdown and lost reply. Protected request bytes, envelope identity, legacy binding, exact original partial bytes and absence of accepted presentation are checked. These metadata fixtures are not complete video downloads or arbitrary partial-file resume qualification.

Sixteen actual child exits span ordinary, legacy, HLS and SABR at `review-retain-detached`, final temporary flush, an independent containing publication and `review-retain-committed`. Raw primary bytes are inspected before normal restart. Unproved cuts retain preparation; proved cuts retain Review with the same protected request, original ID and partial bytes. No accepted job is invented. This establishes process-loss behavior, not power-loss or filesystem-corruption recovery.

## Actual original transfer during retention

The [active-transfer actor](../benchmarks/speed/retained_review_active_transfer.cpp) adds nine assertions. It prepares a replacement while the original is paused, starts the original against an owned authenticated loopback origin and then commits the now-obsolete captured intent. The active target requires Review.

With the Review caller held **before its originating IO**, the original downloads all **1,048,647 bytes**, completes persistence and matches both exact payload bytes and SHA-256. Its completion save provides a containing proof of Review. The older Review caller then fails intentionally; installation retains Review without changing the completed original, its URL or its final snapshot. The origin observes one request, one authenticated body response and zero authentication challenges. The unused replacement remains retained for explicit choice.

This demonstrates native transfer/persistence integration and absence of a replacement body request in that owned workflow. It is not a physical browser test, a video decode/quality result, a test holding the shared file-write mutex through completion, or measurement of all OS background writeback.

## Regression scope and reproduction

Native assertion counts are: retention 1,193; legacy refresh 342; ordinary refresh admission 130; media retry guards 34; media proposal 118; registry 62; general reservation 189; native refresh worker 118; pending ordinary worker 89; pending media worker 316; automatic pending-replacement refresh 1,062; explicit Review New 1,023; explicit Review Refresh 1,500; actual original transfer 9. Browser coverage means four module runners, not four live browser sessions.

The registered focused suite can be built with `native/build.ps1 -BackendTestsOnly -OmitDebugSymbols -BackendTestNames RetainCaptureReviewTests` and an absolute private `-OutputRoot`. Run its console actor with one fresh absolute fixture directory. Its crash entry point is reserved for its own bounded child processes. Benchmark actors use the matching core/resource cohort; the attribution actor additionally takes `baseline` or `candidate`. Test fixtures for this work use D:, and tools/assets are shared without FFmpeg copies.

## Remaining parity work

Unknown/nested outer-lock callers and broader legacy/manual/settings persistence still require separate ownership audits. Legacy special targets, OriginalResponse, duplicate/restart policy, wider mixed operations and real storage/power-loss faults remain open. No physical dialog first-paint/focus, installed browser cancellation, full media exact-size/container matrix or paired IDM startup/total/finishing/background acceptance was performed.

The finishing observer must be rebound to 11.7 before any current-source trace; an old source-version qualification or expired recorder permission is not current acceptance. Continue with the ordered gates in the [current execution plan](parity-current-10.69.md). The full inside-and-out parity goal remains active.
