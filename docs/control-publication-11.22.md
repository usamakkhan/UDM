# UDM 11.22: preserve published native controls

Native source **11.22**, Chromium and Firefox source manifests **0.74.86**. Five native programs build at 11.22.0.0. This increment fixes canonical Pause, Resume and selected queue controls after a catalog write succeeds but its reply fails. Existing/Cancel final saving still uses the canonical worker.

## Reproduced failure

A probe linked to qualified 11.21 core objects publishes Pause in the same snapshot as an independent duplicate-removal decision. A deliberately failed publication reply makes the old caller restore Queued in memory, leave the older Existing resume intent current, and overwrite the accepted Pause on its next save. Five reference assertions reproduce this behavior. This is a controlled native regression, not an IDM timing comparison.

## Publication and control authority

`ControlCatalogSave.hpp` prepares a runtime witness around the audited canonical control save. Callers retain the model lock through mutation and saving. The witness borrows before/after rows synchronously, then owns immutable changed values and removed-field predicates. It always binds Id, Folder, FileName and Status, without cloning unchanged request metadata. No new control fields are persisted.

`PublicationCatalogProof.hpp` verifies each affected row occurs exactly once, using an indexed traversal across root and nested video/audio jobs. Queue operations also bind the selected queue and the value or absence of CompletionWorkEpoch. Wrong rows, queues, epochs, captured-but-unpublished snapshots and older in-flight writes cannot satisfy this proof. Overlapping unaccepted control groups are refused.

After the real catalog commit, `controlsPublished` records all exact witnesses captured in that containing snapshot before a fallible observer runs. Completion-only saves retain their previous observer order. The old completion observer is omitted for control-only saves.

A proven publication survives a lost reply: the caller keeps accepted live state, signals its normal cancellation and invalidates older optional Existing resume intent. Its own stale storage error is cleared. An unproven failure still throws and follows the existing rollback path. A later save cannot overwrite an accepted control with the rolled-back state.

Unchanged Size, Received, Sha256, Finished and PublicationCommitId are not frozen by control binding. Changed progress fields remain bound; otherwise the existing disk-credit layer supplies the actually written counters. A real parts-file fixture writes 4 KiB while RAM reports 32 KiB and network accounting reports 64 KiB. Pause persists only the written 4 KiB and preserves cancellation ownership. The witness itself grants no file or byte credit.

Internal Site Grabber staging retains deferred canonical saving inside a catalog transaction. The outer transaction remains the authority for commit and rollback. Its own lost-reply recovery and deferred intent lifetime are not solved by this synchronous helper.

## Qualification

[Sanitized machine-readable evidence](validation/control-publication-11.22/results.json) records 560 passing assertions across seven focused suites:

| Suite | Assertions |
| --- | ---: |
| ControlPublicationTests | 135 |
| ExistingOfferIntentTests | 75 |
| DuplicateDecisionTaskTests | 31 |
| OriginalResponseResumeTests | 82 |
| QueueSnapshotTests | 176 |
| PublicationFailureLifetimeTests | 12 |
| CatalogDiskCreditTests | 49 |

The control suite covers 20 before/after-publication operation cases, containing removal, active written credit, stale writers and staged internal recovery. Six owned process-exit/reopen cases cover Pause, Resume and queue Stop on each side of publication. They establish process recovery, not physical power-loss durability.

The actual Existing decision task is held before optional resume while a newer Pause publishes and loses its reply. Pause returns successfully, the old task stays suppressed and no body request is issued. The unaccepted pre-publication Pause still permits the unchanged selected action. Two permitted authenticated native transfers complete all bytes and hashes through one request each.

Two initial fixture failures are retained separately: fresh queue loading restores saved Enabled configuration without recreating a manual run; public Resume correctly refuses recovery inside a batch, so the staged fixture must use the internal resumeAfterRecovery route used by Site Grabber. Final qualification uses the corrected fixtures and production sources.

All 411 production inputs, 42 core objects, five program objects, seven actors and five output hashes/versions are pinned. Qualified 11.21 artifacts and 91 installed files retain their hashes. Browser JavaScript and permissions are unchanged; the manifest versions advance with this improvement. The complete backend suite, installed browser workflow, natural dialog latency and paired IDM timing were not rerun.

## Build space and remaining work

The build reused verified unchanged inputs, compressed generated outputs and used existing tools/assets through junctions. No FFmpeg payload copies were added. A new object directory was configured for compression during compilation; no claim is made about its final compression format. The separately reviewed manual cleanup plan was not executed by the assistant, and increased free space was not attributed to that plan.

Next work, in order:

1. Extend exact publication reconciliation to outer batch transactions and their deferred control intent; audit automatic scheduling routes outside the covered APIs.
2. Complete the detached Existing/Cancel save coordinator with exact original presentation, conditional resume and cleanup/recovery ownership. Keep canonical UI saving until these gates pass.
3. Profile large queue proof construction, including per-row identifier validation. Indexed matching avoids repeated full row scans but does not establish acceptable latency.
4. Validate old-writer exclusion, installed browser handoff and complete downloaded bytes. Compare installed completion, total time and final background IO against IDM separately.

No installer, installation, release or performance-parity acceptance is included in 11.22.


## 11.23 follow-up: Site Grabber outer acceptance

[Exact project publication](project-publication-11.23.md) now reconciles the canonical Site Grabber batch and grants Existing Resume intent after its accepted outer save. Project metadata and selected new/changed job ownership are proved together, including project-only empty selection. Other batch routes and detached Existing/Cancel final saving remain separate. The 11.22 audit describes the inspected pre-fix baseline.


## 11.24 follow-up: published response reservations

[Reservation reconciliation](response-reservation-11.24.md) prevents rollback from deleting body/receipt files after their exact job was published. The pinned handles remain usable; a lost later delivery acknowledgement stays recoverable. Other outer routes and unreferenced pre-publication files still need their own ownership protocol. Earlier audit/source descriptions remain historical.


## 11.25 follow-up: canonical New/Refresh capture review

[Exact review publication](capture-review-publication-11.25.md) now binds the canonical accepted job tree and all changed capture receipts/notices. Both accepted New and Refresh survive lost save replies, including original-response refresh under admission context. Existing detached review behavior is rerun. Canonical discard, remaining outer routes and detached Existing/Cancel final saving remain separate gates; earlier audit descriptions are historical.


## 11.26 follow-up: canonical capture-store saving

[Receipt save reconciliation](capture-store-publication-11.26.md) now preserves proven preparation/release/discard/reconciliation/pruning outcomes after lost replies. Deferred saves retain outer ownership, and historical keys can be retired without weakening primary-token validation. File-backed fault and local POST checks pass. Other audited outer transactions, response-file retirement and detached Existing/Cancel final saving remain separate gates; earlier pending descriptions are historical.

## 11.28 scheduled admission follow-up

[Scheduled single admission](scheduled-admission-publication-11.28.md) now binds its created job, exact queue and changed destination preferences to actual publication. Other outer admission routes remain separate work.

## 11.29 command-line follow-up

[Non-overwrite CLI publication](cli-admission-publication-11.29.md) now retains accepted new membership and current-process Existing presentation after lost replies. Automatic Replace, nested outer admission and batch/synchronization ownership remain separate work.


## 11.30 batch publication follow-up

[Complete batch publication](batch-publication-11.30.md) now retains proven selection, related originals, queue and changed preferences/receipts after lost replies. The separate repeated-Replace probe exposes incomplete restart-chain retirement; this and synchronization/automatic-overwrite ownership remain open.


## 11.31 restart-chain follow-up

[Accepted ancestry cleanup](restart-chain-cleanup-11.31.md) fixes the newly processed repeated-Replace leak reproduced in 11.30. All accepted markers precede retirement, rejected descendants preserve bytes and the post-callback current job graph protects shared files. Lost historical inventories are not reconstructed. Standalone automatic-overwrite save replies, synchronization and installed parity remain open.


## 11.32 duplicate and CLI ownership follow-up

[Canonical duplicate publication](duplicate-save-publication-11.32.md) now reconciles unfinished/completed Replace, Numbered, removed-candidate absence, capture presentation and remembered policy. CLI Replace-policy offers use batch admission and preserve accepted backend work across separate final-confirmation failure. Legacy raw browser/bare-offer outer saves, synchronization and detached Existing/Cancel remain open.

## Follow-up: 11.33 fallback admission

[Canonical raw browser and bare-link request ownership](fallback-admission-11.33.md) now reconciles complete accepted request groups, with qualified 11.32 failure reproduction. Existing containing transactions retain authority. This follow-up has separate current evidence; earlier counts above remain historical. Synchronization, detached Existing/Cancel final saving and installed IDM acceptance remain open.
