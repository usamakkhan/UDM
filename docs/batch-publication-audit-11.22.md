# Outer batch publication audit at UDM 11.22

Source audit only. The qualified build remains native 11.22 / browser sources 0.74.86. [Hash-pinned source excerpts](validation/batch-publication-audit-11.22/source-inventory.json) identify nine route groups. The last functional qualification remains 560 focused assertions; these findings add no runtime or IDM timing acceptance.

## Failure boundary

`saveCatalog` physically publishes through CatalogCommitCoordinator before adoption, admission/duplicate proof notification, checkpoint callbacks and cached checkpoint updates. An exception in that tail does not establish that the catalog file was unchanged. The 11.22 direct-control witness reconciles this for audited callers, not all outer batches.

| Route | Source boundary | Ownership requiring proof |
| --- | --- | --- |
| Site Grabber | Core.cpp:1333-1355 | Selected job additions/mutations and project record; rollback restores jobs, projects, limits and schedulePaused |
| Synchronization | Queue.cpp:551-579 | Incoming/original rows, replacement/restart journals, active worker, captures, offers and meter |
| CLI non-overwrite | Bridge.cpp:360-381 | New/reused job membership and pending/existing presentation; automatic Replace retains its separate journal path |
| Scheduled admission | FileWorkflows.cpp:171-187 | New job, queue draft and remembered settings; wake timer follows acceptance |
| Batch admission | FileWorkflows.cpp:218-266 | Whole selection, settings, queue, captures and replacement state; retained media retirement follows acceptance |
| Redownload | FileWorkflows.cpp:552-554 | Exact copied job membership and metadata; nested add defers to this owner |
| Offline archive | OfflineSite.cpp:245-255 | Top-level publication versus nested staging; immutable rendered-page ticket and job |
| Capture review | CaptureAdmission.cpp:767-806 | Accepted token, target/proposal identity, staged request and download/refresh presentation |
| Original response reservation | CaptureAdmission.cpp:840-850 | Reserved job plus exact response folder, body/receipt identities and handles |

These handlers roll back staged state after a final-save exception. Original-response reservation additionally closes and removes newly created body/receipt files. If its failure occurred after publication, that cleanup could leave a published reservation without its files. This is a source-derived exposure requiring runtime attribution; this audit does not claim every route reaches every tail failure or has identical behavior.

## Required design

The direct-control helper binds existing row deltas and one queue. It cannot prove added/removed membership, project/settings records, capture acceptance, response files or restart ownership. Applying it unchanged would permit partial batch acceptance. A sequence, matching status or whole-model comparison is not an adequate replacement.

Site Grabber calls internal `resumeAfterRecovery` during staging. Public Resume correctly refuses recovery inside a transaction. The internal staging call does not itself publish or establish accepted Existing intent. Unconditional invalidation there would discard older intent even if the batch fails; omitting invalidation after accepted resume can leave an older optional action alive. The outer owner needs an exact affected-job set and must grant intent only after acceptance.

## Execution order

1. Start with Site Grabber: prepare immutable membership and changed-field predicates for selected jobs, plus the exact project record, after validation and before its outer save. Leave unrelated progress to the existing written-credit layer.
2. Record exact publication before fallible observers, including containing completion/removal witnesses. Retain the witness through reconciliation. A resolver must not wait while holding a lock needed by the writer it awaits.
3. On proven publication retain staged live state and invalidate older Existing intent only for exact originals actually resumed. On non-publication preserve rollback and prior intent. Specify unchanged/no-op batches explicitly.
4. Cover new-only, existing-only, mixed, empty and duplicate-link selections, project edits and rendered archives. Inject pre/post-publication failure, process exit, old in-flight writer and wrong/partial membership. Check reopened state, subsequent saves and actual request counts.
5. Migrate simpler redownload and top-level offline ownership next. Then scheduled/batch/CLI admission; capture review and original-response reservation need request/file identity. Synchronization must stay coupled to its restart/replacement recovery protocol.
6. Complete detached Existing/Cancel saving after outer control and presentation ownership are settled. Validate installed browser behavior, complete files and paired IDM timing including final background IO separately.

At inspection C: had about 110 MiB free and D: 30 MiB. No new compilation, installation or cleanup was attempted. Documentation alone does not increment native or extension versions.


## 11.23 follow-up: Site Grabber outer acceptance

[Exact project publication](project-publication-11.23.md) now reconciles the canonical Site Grabber batch and grants Existing Resume intent after its accepted outer save. Project metadata and selected new/changed job ownership are proved together, including project-only empty selection. Other batch routes and detached Existing/Cancel final saving remain separate. The 11.22 audit describes the inspected pre-fix baseline.


## 11.24 follow-up: published response reservations

[Reservation reconciliation](response-reservation-11.24.md) prevents rollback from deleting body/receipt files after their exact job was published. The pinned handles remain usable; a lost later delivery acknowledgement stays recoverable. Other outer routes and unreferenced pre-publication files still need their own ownership protocol. Earlier audit/source descriptions remain historical.


## 11.25 follow-up: canonical New/Refresh capture review

[Exact review publication](capture-review-publication-11.25.md) now binds the canonical accepted job tree and all changed capture receipts/notices. Both accepted New and Refresh survive lost save replies, including original-response refresh under admission context. Existing detached review behavior is rerun. Canonical discard, remaining outer routes and detached Existing/Cancel final saving remain separate gates; earlier audit descriptions are historical.


## 11.26 follow-up: canonical capture-store saving

[Receipt save reconciliation](capture-store-publication-11.26.md) now preserves proven preparation/release/discard/reconciliation/pruning outcomes after lost replies. Deferred saves retain outer ownership, and historical keys can be retired without weakening primary-token validation. File-backed fault and local POST checks pass. Other audited outer transactions, response-file retirement and detached Existing/Cancel final saving remain separate gates; earlier pending descriptions are historical.


## 11.27 follow-up: new download ownership

[New-record publication](new-download-publication-11.27.md) now covers redownload and standalone offline creation. Proven copies survive lost save replies; nested archives stay owned by their containing transaction. Actual rendered ZIP integration passes separately from preservation fixtures. Synchronization, scheduled/batch/CLI operations and detached Existing/Cancel final saving remain separate gates; earlier pending descriptions are historical.

## 11.28 follow-up: scheduled single admission

[Scheduled publication](scheduled-admission-publication-11.28.md) reconciles the new job, one-time queue and changed destination preferences together. Earlier scheduled-route findings describe the inspected pre-fix baseline.

## 11.29 follow-up: non-overwrite CLI handoff

[CLI publication](cli-admission-publication-11.29.md) reconciles canonical New/Ask membership and live Existing presentation. Nested outer owners and automatic Replace remain separate; full batch/synchronization ownership is still open.


## 11.30 batch publication follow-up

[Complete batch publication](batch-publication-11.30.md) now retains proven selection, related originals, queue and changed preferences/receipts after lost replies. The separate repeated-Replace probe exposes incomplete restart-chain retirement; this and synchronization/automatic-overwrite ownership remain open.


## 11.31 restart-chain follow-up

[Accepted ancestry cleanup](restart-chain-cleanup-11.31.md) fixes the newly processed repeated-Replace leak reproduced in 11.30. All accepted markers precede retirement, rejected descendants preserve bytes and the post-callback current job graph protects shared files. Lost historical inventories are not reconstructed. Standalone automatic-overwrite save replies, synchronization and installed parity remain open.


## 11.32 duplicate and CLI ownership follow-up

[Canonical duplicate publication](duplicate-save-publication-11.32.md) now reconciles unfinished/completed Replace, Numbered, removed-candidate absence, capture presentation and remembered policy. CLI Replace-policy offers use batch admission and preserve accepted backend work across separate final-confirmation failure. Legacy raw browser/bare-offer outer saves, synchronization and detached Existing/Cancel remain open.

## Follow-up: 11.33 fallback admission

[Canonical raw browser and bare-link request ownership](fallback-admission-11.33.md) now reconciles complete accepted request groups, with qualified 11.32 failure reproduction. Existing containing transactions retain authority. This follow-up has separate current evidence; earlier counts above remain historical. Synchronization, detached Existing/Cancel final saving and installed IDM acceptance remain open.
