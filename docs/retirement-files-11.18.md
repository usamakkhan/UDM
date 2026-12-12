# UDM 11.18: owned file retirement after duplicate removal

Native source version **11.18**, Chromium and Firefox source manifests **0.74.82**. This increment adds the file-retirement stage for a typed, durably accepted and live-installed duplicate removal. The actual Existing/Cancel dialog still uses its canonical worker. Separately durable acknowledgement and exact original control/presentation/resume ownership remain activation gates.

## Ownership before deletion

`DuplicateRetirementInventory` captures the selected candidate's immutable snapshot and a finite allowlist of recognized temporary files. Each file records its volume and file id, size, creation/write/change times and the identities of its directory ancestry. Discovery refuses reparse ancestry. File pins exclude ordinary data writers; directory pins allow child creation while preventing ordinary directory rename/deletion. Discovery requires a quiescent candidate and runs outside the model lock.

The manifest is account-protected and bound to the catalog root, candidate and native operation. `DuplicateRemovalPlan` includes it in the exact native outcome. `DuplicateChoicePersistence` grants a retirement capability only after actual publication proof and live installation. Prepared state, publication without installation, another root, another operation and a reused Manager address cannot grant deletion authority. The capability carries the manager's lifetime identity rather than trusting its address alone.

Recovery decrypts and validates the recorded manifest against the accepted pending outcome. It requires the candidate to be absent, re-enrols the exact outcome and obtains fresh save proof before installing the recovery lease. Recovery does not rediscover an arbitrary directory or silently substitute a new inventory.

## What can be retired

| Policy/layout | Eligible files | Preserved files |
| --- | --- | --- |
| Default keep-parts policy | Recognized retained mux output | Ordinary parts and data |
| Explicit prefetch retirement | Current-generation job data and declared part indexes; recognized SABR/adaptive cache files and completion receipt | Unknown files/indexes, user notes and unrelated generations |
| Sealed media output | Output recognized by the existing retained-media path rules | Final user targets and previous completed targets |
| Live/nested media | Recognized retained sealed output where applicable | Live segment caches and selected child target assemblies |

The existing retained-output path helper is extracted into `RetainedMediaPath.hpp`; its default live-directory inspection remains in place. Recovery can validate its metadata shape without requiring a directory already removed by an earlier attempt to exist. No directory is recursively purged or deleted. Inventories above 4,096 files, 65,536 directories or selected nesting depth 64 fail before acceptance; bounded batching remains future work.

## Execution and shutdown

`retireDuplicateFiles` is a synchronous native API for audited callers holding no outer model lock. Its retained worker acquires the current model briefly, validates the accepted receipt and reserves all declared names through publication ownership. A virtual operation name also serializes retirement. The worker then releases the model lock before file inspection or deletion. The caller keeps the Manager alive through return.

Execution protects current live targets, previous targets, part/media directories, nested tracks, retained outputs and other pending retired requests. It checks both paths and resolved object identities so shared junction aliases are accounted for. Malformed or unreadable reference inventories fail before deletion. Hard-linked files, shared files, changed generations and unexpected reparse points are preserved.

For each file, the worker closes the discovery pin, obtains an exclusive deletion handle and rechecks the complete recorded identity and directory ancestry. Open readers defer deletion. The final handle marks only that object for deletion and closes before confirmed absence can count as completion. A missing recorded file is an idempotent success; an access error is not absence. All pins are released on every exit, including deferral, so a surviving shared owner can resume normal IO. The handle handoff and checks cover ordinary filesystem changes; they are not a claim of protection against a hostile local filesystem actor.

The publication lease prevents a new download from reusing even an already-deleted reserved name until the worker finishes. The retained worker is cancellation-aware and joined before the final checkpoint; shutdown admits no new retirement. Partial cancellation leaves the pending outcome recoverable. Complete file retirement does **not** acknowledge the native outcome or permit staged request collection.

## Validation and corrected diagnostics

Five native programs build at resource version 11.18.0.0. **1,785 native assertions** pass across fourteen actors; 407 production source inputs, 42 core objects, five program objects and all actor/output hashes are pinned. The rerun records 35 process cuts, including two new retirement boundaries. Qualified 11.17 artifacts and 91 installed files are unchanged.

Final qualification is recorded in [sanitized evidence](validation/retirement-files-11.18/results.json). The native suite exercises real file operations, catalog save/install/recovery, held IO, publication reservations, shutdown and two child-process exits: immediately before deletion and after a file closes. It preserves and verifies all 4,194,327 staged POST bytes after completed retirement while acknowledgement remains pending.

The first full-cohort attempt exposed a discovery handle retaining deletion access after deferred cleanup, blocking a shared file read. A provisional attributes-only handle then failed the write-exclusion check: metadata access alone did not enforce the intended sharing constraint. The corrected design uses real read access for discovery, read/list access for directories, an exclusive final deletion handle and unconditional pin release. The provisional corrected diagnostic is separate from the rebuilt final-source qualification; failed attempts are retained in the evidence rather than counted as acceptance.

These are controlled native results. They do not establish installed browser behavior, natural File Info latency, physical power-loss durability or speed parity with IDM including background work. Browser JavaScript and permissions are unchanged; source manifest increments do not activate installed extensions.

## Next implementation gates

1. Consume the exact completed retirement result through a separately durable acknowledgement overlay. A crash or lost reply must preserve the request until acknowledgement publication is proved; shared/changed/deferred results must never acknowledge.
2. Bind Existing/Cancel original controls, remembered policy, presentation and optional resume to the same accepted decision. Cover incoming policy changes and native control races.
3. Move the audited actual UI paths onto the coordinator only after both gates pass. Keep unfinished Restart journal IO separate until it has its own owner.
4. Exclude older writers, then build/install a reviewable candidate and validate actual browser prompts, complete files and paired IDM timing through all final background IO. No installer or installation is part of this increment.


## Follow-up: durable acknowledgement in 11.19

[11.19 / browser sources 0.74.83](removal-acknowledgement-11.19.md) consumes only completed native retirement results from the same Manager lifetime. Actual save proof, containing-writer reconciliation and exact installation precede live acknowledgement and staged-input release. Failed publication and cancellation stay pending; shared input remains referenced. The actual Existing/Cancel UI still awaits original controls and presentation/resume coordination.

## Follow-up: 11.37 automatic pending recovery

[Desktop-pulsed ordinary recovery](pending-duplicate-recovery-11.37.md) now settles pending cleanup and exact accepted removal/recovery/acknowledgement orphans without replaying presentation/resume. It retains special protocols, active-work admission, per-outcome backoff and native ownership checks. The compiled desktop hook and its native task have separate current evidence; installed startup, older-writer exclusion and IDM acceptance remain open.
