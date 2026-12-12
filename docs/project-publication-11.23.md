# UDM 11.23: reconcile Site Grabber batch publication

Native source **11.23**, Chromium and Firefox source manifests **0.74.87**. This increment completes exact publication reconciliation for the canonical `addProject` batch. A failed reply after publication retains the accepted project and jobs. A rejected write restores the previous selection and does not accept its Resume intent.

## Attributed regression

A maintained probe links against the qualified 11.22 core objects and unchanged actual header dependencies. It prepares an independent native duplicate-removal outcome, then edits a project and resumes its selected original. The containing catalog physically publishes both outcomes. Throwing at `duplicate-choice-catalog-written` makes 11.22 restore the old project and Paused row in memory; a later stop save overwrites the accepted project. Five reference assertions reproduce this.

The same probe against 11.23 retains the accepted project and Queued original, invalidates the older Existing intent, and preserves that result through the later save. Five current assertions pass. This is native attribution with real catalog publication, not an IDM or installed UI timing result. Header paths are normalized before checking the reference input pins; no changed PublicationCatalogProof header is mixed into the old actor.

## Exact outer ownership

`PublicationCatalogProof::prepareControl` can now bind a selected project in addition to its job deltas and queue. It validates that the current project record exists exactly once and stores only that record. Captured snapshots must contain exactly one identical project. Missing, changed or duplicate project identities cannot prove publication. Pending witnesses for the same project are mutually exclusive. Unrelated project records are not copied into this binding.

`Manager::addProject` retains its existing model lock and transaction staging. Recovery still occurs before the deferred batch. After validation and the nested project save, it finds the actual saved record, preserving any newer browser-login ticket reconciliation performed by saveProject. It binds each added job with its full new fields and each changed or same-project existing job with its before/after delta. Identity-only before rows describe additions; an indexed old-job inventory avoids repeated searches. Borrowed row references remain stable for the synchronous save.

The existing publication mechanism records exact containing witnesses before fallible observers. On proven publication the batch keeps its jobs, project, limits and runtime scheduling state. On non-publication its previous rollback remains authoritative. Empty selection is still an actual edited-project operation and therefore has a project-only witness; it does not require a fake job.

The batch separately collects jobs passed to its internal immediate-resume path. Older Existing intent is invalidated only after the outer save is accepted. Deferred internal Resume does not itself grant acceptance. A failed batch preserves the prior intent, while duplicate-link selection cannot revive an older observation. Already active or complete originals are not resumed by this collection.

## Validation and build

[Sanitized qualification](validation/project-publication-11.23/results.json) records eight focused suites and **663 passing assertions**:

| Suite | Assertions |
| --- | ---: |
| ProjectPublicationTests | 103 |
| ControlPublicationTests | 135 |
| ExistingOfferIntentTests | 75 |
| DuplicateDecisionTaskTests | 31 |
| OriginalResponseResumeTests | 82 |
| QueueSnapshotTests | 176 |
| PublicationFailureLifetimeTests | 12 |
| CatalogDiskCreditTests | 49 |

The project suite covers twelve fault cases: empty, new, existing, mixed, duplicate-link and offline selections, each before publication or after publication with a lost reply. It verifies live/disk agreement, edited metadata, admission counts, newer intent and subsequent saving. Binding denial checks cover missing/changed jobs and missing/changed/duplicate projects. Eight project process-exit/reopen cuts cover empty/new/existing/mixed selections on each side of publication. Six previous direct-control cuts also pass, for fourteen total. Process exit does not establish physical power-loss durability.

The existing authenticated native handoff fixtures still complete their two permitted files exactly through one request each. Project fixtures do not run transfer threads; they validate admission and recovery rather than downloaded payloads or UI behavior.

Seven affected core translation units were rebuilt; 42 total core objects and five native programs are hash-pinned. Five program resource versions are 11.23.0.0. Qualified 11.22 binaries/objects and 91 installed files retain their hashes. Browser JavaScript and permissions are unchanged; only the two source manifest versions advance. No complete backend rerun, installer, installation, release or paired IDM timing acceptance is included.

## Disk preservation

Four exact generated UI-test object files from 10.95 and 10.96 were losslessly compressed. Their total logical size is 377,690,778 bytes and stored size is 34,660,352 bytes: **343,030,426 bytes (327.14 MiB) saved**. SHA-256, logical lengths and modification timestamps were checked afterward. No files were deleted. Current output uses existing toolchain/runtime inputs; no FFmpeg copies were created. Space remains limited and disk readings in the qualification are point-in-time values.

## Remaining implementation gates

The [nine-route source audit](batch-publication-audit-11.22.md) remains the inventory for other outer operations. This increment migrates Site Grabber only. Original-response reservation still needs proof before its catch block may delete response files; capture review, synchronization journals, scheduled/batch/CLI admission, redownload and top-level offline creation retain their previous saving paths. Nested offline creation inside this accepted project batch is covered by the outer project witness, not an independently migrated top-level operation.

Actual Existing/Cancel final saving remains canonical. Finish its detached coordinator and exact original presentation/resume ownership after the remaining outer routes. Profile large selections and validate installed dialog latency, capture identity, exact final bytes and IDM total/background timing separately. This synchronous proof does not remove the existing outer model lock or establish faster dialogs.


## 11.24 follow-up: published response reservations

[Reservation reconciliation](response-reservation-11.24.md) prevents rollback from deleting body/receipt files after their exact job was published. The pinned handles remain usable; a lost later delivery acknowledgement stays recoverable. Other outer routes and unreferenced pre-publication files still need their own ownership protocol. Earlier audit/source descriptions remain historical.


## 11.27 follow-up: new download ownership

[New-record publication](new-download-publication-11.27.md) now covers redownload and standalone offline creation. Proven copies survive lost save replies; nested archives stay owned by their containing transaction. Actual rendered ZIP integration passes separately from preservation fixtures. Synchronization, scheduled/batch/CLI operations and detached Existing/Cancel final saving remain separate gates; earlier pending descriptions are historical.
