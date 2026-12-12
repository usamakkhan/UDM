# Restart recovery: explicit lock handoff and detachment plan

Implementation follow-up **11.81 / browser sources 0.75.45**: [unowned restart transaction refusal](restart-owner-refusal-11.81.md) rejects failed actual guard enrollment for missing, foreign and closed scopes, restores both rows and rolls back its own draft. The frozen 11.80 actor loses previous partial bytes in all three cases; the unchanged current actor passes 18 checks. The current producer/caller audit is included. Legitimate restart callers still require their own enrolled acceptance/rollback lifetime; this does not implement durable acceptance, detach recovery or close all sixteen lifecycle families.

Root-protocol research on unchanged **11.67 / browser sources 0.75.31**: [fresh-root publication findings](fresh-root-publication-research-11.67.md) add **26 diagnostic assertions and two real process-loss cases**. Handle-only directory publication with open children failed here; a restricted-access, closed-child prototype preserves identity and supports explicit same-owner completion after a crash. The production origin/ready contract, parent/security policy, higher-format integration and older-writer race remain unfinished. No new root format or initializer is enabled; the existing product qualification was not rerun.

> Compatibility reader update: [11.65 checks optional announced requirements at startup and actual catalog publication](catalog-compatibility-11.65.md), with sticky refusal and bounded pinned reads. No record producer, format migration or marker protocol is enabled; the older-writer and input/IO authority gates remain open.

> Cooperative root update: [11.64 isolates physical local roots among updated Managers](catalog-root-owner-11.64.md), including aliases/processes and full destructor lifetime. A real mixed-version diagnostic still loses a row when an older writer ignores the guard. The older-writer/deployment gate, marker protocol and destructive detachment remain open.

> Discovery/authority update: [11.63 blocks descendants of present unavailable predecessors](restart-unavailable-11.63.md). Two exact pinned-target rename probes failed; the [fresh marker authority sequence](restart-marker-authority-plan-11.63.md) now binds the parser, root/old-writer, immutable create-new acceptance, reopen and IO-fence work. No new durable protocol is enabled.

> Accepted-inventory update: [11.62 claims previously committed receipts before inventory deletion](restart-committed-11.62.md). Newly written markers remain an explicit legacy branch. Bind the exact published marker object and both replacement windows next; equal JSON is not an identity proof. Destructive detachment and installed timing remain open.

> Receipt-binding update: [11.61 retains stable parsed snapshots and claims rejected receipts by file identity](restart-rejected-11.61.md), preserving different-object replacements even with identical content. Accepted markers/inventory retirement remain unchanged; no destructive detachment or installed timing claim.

> Correctness update: [11.60 blocks committed receipts with invalid present ancestry](restart-ancestry-11.60.md). Three destructive 11.59 reproductions now preserve bytes and converge after repair. This structural gate grants no detached filesystem or deletion authority; the migration below remains open.

> Implementation update: [11.59 caps optional previews and adds ancestor/parser cancellation](restart-preview-11.59.md). Large bodies skip duplicate preview reads; canonical authority and destructive IO remain unchanged and locked. No installed timing claim.

> Implementation update: [11.58 implements R2a read-only maintenance discovery](restart-discovery-11.58.md) through an explicit known caller lease. Its directory/read/parse phase is off-lock; positive canonical reread and all destructive operations remain locked. The pinned caller matrix below is the historical 11.55 audit. Other caller families, receipt ancestry, containing authority and adoption fences remain open.

> Implementation update: [11.57 supplies R1b normalized live-input capture](restart-input-image-11.57.md) and reuses it in locked canonical checks. Receipt ancestry, containing disposition authority, explicit handoff, native input-adoption fences and detached IO remain open. Its allocation result is not an installed speed benchmark.

> Implementation update: [11.56 enrolls actual restart generation/recovery lifetimes](restart-lifetime-11.56.md), including a transient epoch and pre-adoption process-loss test. This covers the producer/recovery calls, not a deferred containing disposition after the producer returns. The scoped immutable image, explicit caller handoff, input-adoption fence and detached IO below remain planned. The pinned 11.55 synchronization audit remains prior evidence.

Status: **audited and synchronization-probed against 11.55 / extension sources 0.75.19; implementation remains open**. This document does not introduce an application version or claim a speed fix. The current five-program 11.55 build remains unchanged and uninstalled.

## Findings that determine the design

The actual recoverRestarts implementation acquires ModelMutex and retains it through directory inspection, receipt reads, chain validation, durable marker writes, live ownership/identity checks, deletion handles and receipt retirement. ModelMutex preserves recursive locking and exposes no ownership-depth query or operation that releases someone else's lock.

Sixteen production call sites occur in seven owning source files. Most occur beneath a caller's existing lock or a containing transaction. The maintenance path already uses a background worker but calls recovery while retaining its unique_lock. A new background thread alone therefore does not remove the exclusion experienced by model readers.

A private diagnostic executable linked the actual qualified 11.55 Core objects/resource and used real tiny retained restart inventory. At the canonical restart-cleanup-ready checkpoint, a bounded test gate held recovery. Both a direct caller and an explicitly nested-lock caller prevented another thread's try_lock and a native snapshot reader from completing. After the gate opened, recovery and the reader joined, the owned obsolete file and receipt retired, unrelated bytes remained intact and the snapshot matched the disk catalog. All **12 synchronization assertions** passed.

The 40 ms waits are deliberate observation gates, **not disk latency measurements**. They do not establish the cause or duration of an installed completion delay, an IDM comparison, or failure of every GUI command. They prove the exclusion and nesting behavior that an implementation must remove. [Bound source hashes, call sites and diagnostic evidence](validation/restart-lock-audit-11.55/results.json).

## Current caller ownership and migration matrix

| Owning source / call lines | Actual context | Authority that must survive | Migration requirement |
| --- | --- | --- | --- |
| Core.cpp:348 | Manager constructor, after adopting loaded jobs | Startup chain interpretation before optional old-byte retirement | Separate loaded-state acceptance from optional cleanup; keep canonical startup behavior until deferred ownership is established. No assumption of an already published Manager. |
| Duplicates.cpp:215,237 | restartDuplicate, entered from locked duplicate/admission/synchronization callers | Old inventory, draft journal, exact accepted or rejected generation | Enroll the actual journal producer before creating its journal; do not confuse preliminary recovery with the producer's lifetime. Preserve immediate generation preparation until its containing transaction has accepted or rolled back. |
| CanonicalAdmission.hpp:31,36,64 | Rollback, constructor and accepted commit; class documents caller-held lock | Restored predecessor on rejection; exact containing control-catalog acceptance on success | Rollback must not queue a speculative destructive plan. Queue optional cleanup only from the final restored/accepted state. Do not call an implicit unlocking API from RAII unwinding. |
| FileWorkflows.cpp:210,287,292 | offerDownloadBatch, guarded by its outer Lock | Atomic repeated/mixed restart membership and restoration | Return or schedule a cleanup owner after the entire batch disposition is known; preserve all predecessor journals until acceptance is proved. |
| CaptureAdmission.cpp:309,315,615,622 | Direct-audio admission and capture commit/rollback under their unique_lock | Capture receipt, browser presentation, routing and accepted-catalog proof | Carry a caller-owned lock explicitly where handoff is supported. Do not release or roll back a containing admission merely because cleanup is pending or its reply is lost. |
| Queue.cpp:591,594 | Missing-destination synchronization, under worker's Lock | Original/incoming rows, active cancellation, queue membership and restoration | Do not detach while live transaction state or an extracted original worker token is tentative. Hand off after the success or restoration branch has settled. |
| PendingHistoryRemovalTask.hpp:18 | Managed maintenance worker retains its unique_lock | Pending removal acknowledgements, saved provenance, subsequent guard pruning and staged bodies | First independent runtime migration target. Pass the known lock lease to a new audited entry point; keep guard pruning and body cleanup as separate phases with their existing authorities. |

The numbers are source lines at the pinned audit, not an assertion that future edits keep them stable. The JSON record binds every call site's owning file bytes. Test/helper call sites and the Core.hpp declaration are excluded from the count.

## Required API boundary

Keep canonical recoverRestarts as the synchronous fallback while callers migrate. Do not insert mutex.unlock inside it: releasing one recursive level cannot release the caller's lease, and releasing an unknown number of levels would violate caller ownership and transaction invariants.

Introduce a separate internal maintenance entry point with an explicit known unique_lock and ManagedModelWork owner. It must require that its caller has not retained another model-lock level; its initial supported caller is the maintenance worker, not every admission path. The caller cannot claim this just because unique_lock.owns_lock returns true. Prove the entry path and include a nested-call rejection/fallback test.

Return a structured result distinguishing no work, deferred/busy, canceled, retained inventory, successful retirement and unexpected failure. Never translate cancellation or uncertain ownership into acknowledged deletion. The synchronous fallback must remain visible in the migration matrix until actually removed and verified.

## Planned state machine and authority

1. **Enroll under the model lock.** Reject shutdown, active containing transactions or an incompatible private decision. Retain managed work before launch. Acquire a runtime discovery lifetime before detached discovery starts. Capture only relevant Job graph and receipt identities, root, restart generations and live file/cache references; omit unrelated request bodies and preference caches.
2. **Discover outside the lock.** Inspect the ordinary receipt directory, read candidate receipts and retain exact identity/content bindings. Unknown schema, malformed, duplicate, cyclic, unreadable or replaced receipts remain available for retry/inspection. Discovery grants no deletion or catalog publication right.
3. **Revalidate under the lock.** Confirm root/Manager lifetime, cancellation, exact current generation and input-owner image, publication epoch and containing disposition. A live job or alias attached by another caller must invalidate or update the plan before it gains authority. Do not reuse the pre-callback graph as current ownership.
4. **Acquire a complete input/publication fence.** This is an implementation gate, not an existing feature. Exact path-key reservations alone do not exclude a newly adopted containing cache folder, previous path, nested input or filesystem alias. Native input adoption must participate before mutation/consumption, not merely when a later save captures JSON. Unrelated descriptions/rate/queue preferences should remain usable when they do not change file authority.
5. **Durably mark accepted chains outside the lock.** Prove the complete accepted ancestry before retiring a descendant receipt. Preserve the all-markers-before-any-retirement rule and legacy committed-marker interpretation. A failed marker leaves retryable state. Do not make a rejected draft authoritative through a successful cleanup callback.
6. **Authorize one bounded inventory unit.** Bind measured file identity, size, timestamp, ordinary path and necessary ancestry protections outside the lock. Revalidate current model ownership under the lock, then act only while the complete fence remains effective. A handle pin alone is not proof that the current live Job graph has no consumer. Keep the 11.55 saved/previous/retained/cache protections and existing permanent saved-provenance retirement precedence.
7. **Retire and reconcile.** Delete only unchanged inventoried names through the established handle protocol. Preserve foreign replacements and unrecorded neighbors. Retire a receipt only when every declared right is settled or permanently relinquished. An interrupted live installation or lost reply must recover from accepted durable evidence instead of restoring obsolete authority.
8. **Release and join.** All success, cancellation, busy, exception and shutdown exits release their own fences and handles. Stop cancels admission, waits for actual owned work and cannot return with a live recovery worker. Window closure must not detach it.

These steps are planned contracts. Neither a private restart publication fence nor detached restart IO is implemented by this audit.

## Input and writer coverage gate

Before any destructive detached path is enabled, account for all of these owners:

- Root and nested Video/Audio Job saved names and PreviousPath; duplicate, cyclic and shared graph nodes.
- Explicit/default PartsFolder and MediaFolder, containing directories, file-valued fields, case aliases, directory aliases and hard links. The 11.55 matrix must stay green.
- Validated retained media outputs and unknown/uninspectable ownership that must preserve inventory.
- Active transports, actual Move/Rename, replacement publishing/recovery, duplicate restart creation, staged request bodies and private removal/acknowledgement/settings deltas where they can affect file authority.
- New native job/input adoption, imported/restored rows, stream refresh, relocation, recovery and containing rollback. A check only at catalog serialization is too late if live input adoption can happen first.
- Other Manager instances/processes and older installed writers for the same root. The current process-local publication epoch is not a cross-process exclusion protocol. Either enforce a proven root/deployment gate or keep the destructive path closed for those configurations.
- Filesystem changes outside the model. Specify and verify what the file/ancestry bindings exclude; do not assume the model lock or a normalized path string controls external filesystem writers.

Do not add a minimum-format bump or root migration solely to bypass this checklist. Choose it only with a concrete compatible ownership protocol and recovery story.

## Cancellation, batching and responsiveness

Check cancellation before each discovery/read batch and before every authority transition. Reacquiring the model lock must use the existing cancellable wait. An observational timeout is not permission to kill/restart a live worker or report it complete. Account explicitly for an operating-system call that has not yet returned; a canceled flag cannot itself guarantee interruption of that call.

Bound graph traversal, receipt discovery, ancestor inspection and inventory units without silently treating an unfinished batch as complete. Persist only the state that genuinely requires durable recovery; avoid copying whole protected request/settings caches into every work item.

Responsiveness acceptance must include actual MainWindow command/decision paths while real filesystem work is pending. A fast naked snapshot API, a hidden window test or moving the same locked function to another thread is insufficient. Final comparison must include output publication, final saves/flushes, joins and background work; no pacing or presentation delay can stand in for a faster completion.

## Concrete implementation sequence

**R1 — lifetime and immutable input preparation.** Enroll actual restart journal creation/recovery and define a detached scoped ownership image with no mutation/deletion capability. Test image coverage, aliases, malformed inputs, root identity and no unrelated payload copies. Keep runtime fallback locked.

**R2 — read-only detached discovery.** Add the explicit maintenance caller handoff and cancellable discovery with exact receipt bindings. Prove direct and nested callers behave correctly, callbacks/new owners invalidate stale plans and Stop joins real work. Still perform destructive work through the canonical fallback.

**R3 — input-adoption and publication fence.** Integrate all native adoption/mutation and journal producers identified above. Prove a consumer cannot appear and disappear unnoticed or consume a candidate while its right is pending. Cover containing rollback, exact accepted catalog publication, old-writer/root gating and unknown ownership. Do not unlock destructive cleanup until this gate is met.

**R4 — bounded detached marker/deletion/retirement.** Move IO in authority order, preserving all-markers-before-retirement, identities and saved provenance. Add process loss at each new durable boundary, including partial marker prefixes and interrupted retirement. Verify retry convergence and permanent preservation cases.

**R5 — caller migration and UI acceptance.** Migrate the sixteen call sites by transaction family. Start with maintenance; handle construction, accepted admission, rejected/unwinding admission and synchronization separately. Remove a fallback only after its source path and tests prove the new contract. Increase both application and extension source versions for each actual product improvement, build the five native programs, and verify installed behavior separately.

## Required proof before declaring this gap closed

- Existing repeated/mixed restart chains, 11.55 live-input matrix, 11.54 move/shutdown ownership, saved-provenance and staged-body retention remain correct.
- New Job/cache/previous/retained/runtime aliases introduced at every detached boundary prevent stale retirement; removing the real reference permits eventual cleanup.
- Marker failure, cancellation, stale generation, malformed/cyclic chain, lost acknowledgement and process loss preserve exact accepted authority, foreign files and retryability.
- Shutdown drains the actual off-lock work without leaking registry entries or waiting while holding the lock a worker needs.
- Input images omit unrelated payloads; current source/object/resource hashes and the physical saved bytes bind the reports.
- Actual installed UI/browser flows remain responsive, and paired IDM comparisons include all finishing/background work. No fixed-size benchmark alone establishes universal parity.

The audit changes documentation/evidence only. It creates no installer, installs no app, changes no extension runtime, sends no input to another Windows session and performs no manual cleanup deletion. Full IDM parity remains open.
