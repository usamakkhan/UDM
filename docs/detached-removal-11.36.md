# UDM 11.36: detached ordinary duplicate decisions

Native **11.36**, Chromium and Firefox source manifests **0.75.0**. Ordinary eligible Existing/Cancel actions in the actual dialog worker now use retained off-lock inventory, catalog writing, exact file retirement and durable native acknowledgement. Snapshot preparation and live installation still have model critical sections. The older canonical path remains explicit for captured-response candidates/originals and owner-bound Existing retargeting.

## Architectural change

Previously, the actual Existing/Cancel worker held the outer model lock while saving and cleaning the candidate. Even though the UI work ran on a thread, another model reader could not complete while the disk boundary was held. 11.35 protected acceptance but deliberately retained that synchronous lock scope.

`DuplicateRemovalCoordinator` composes the previously qualified private removal, retirement and acknowledgement protocols. It is retained before launch, joined before releasing its borrowed Manager and included in shutdown draining. The UI continues to own one command; no detached thread, window pointer or browser permission grants cleanup authority.

```mermaid
flowchart TD
    A[Actual dialog command] --> B[Capture and validate under model lock]
    B --> C[Inventory files outside model lock]
    C --> D[Revalidate and enroll immutable removal]
    D --> E[Capture current catalog under its own lock]
    E --> F[Write catalog outside outer model lock]
    F --> G{Exact publication accepted?}
    G -->|No| H[Keep candidate and bytes; report failure]
    G -->|Yes| I[Install complete accepted delta]
    I --> J[Retire identity-pinned files outside model lock]
    J --> K{All owned cleanup complete?}
    K -->|No| L[Keep durable pending outcome; report warning]
    K -->|Yes| M[Publish and install native acknowledgement]
    M --> N[Collect unreferenced staged input]
    N --> O[Guard current Existing presentation and resume]
```

The candidate remains live until exact publication is resolved and installation succeeds. Its job and destination are owned during preparation, saving and cleanup. The original stays independent: accepted Pause and queue controls can proceed and invalidate an older optional Existing resume. Incoming captures use the existing retirement-aware matching rules instead of inheriting a retiring candidate's identity.

## Owned preparation and save

Preparation captures the selected job tree and current remembered preference under the lock, then inventories retained output without holding that lock. After reacquiring it, the coordinator rechecks the prompt's candidate/request/capture ownership and exact selected snapshot. A remembered preference changed during inventory makes the action stale. The immutable selected removal is enrolled only after these checks.

The shared native writer overlays the selected absence, capture changes, remembered policy and protected Schema-2 pending outcome onto its detached snapshot. A containing writer can establish the same exact publication. A failed reply after publication cannot undo the accepted choice; an unpublished write leaves the selected candidate, capture rows and old bytes intact.

Installation applies the owned delta to current live state and preserves unrelated progress/preferences. Published but interrupted installation returns an accepted result with a warning and keeps the exact orphan exclusion/retry authority. The real dialog can retry the same accepted operation without creating another choice or deleting bytes early.

## Retirement, acknowledgement and the retry fix

After installation, only its native capability authorizes file retirement. The default path preserves the canonical keep-parts policy: it inventories retained media output rather than purging arbitrary parts or folders. Actual file identity, sharing, directory ancestry, current owners and recognized cache paths govern retirement. Uncertain/shared/changed files stay pending.

Only a complete retirement result from this Manager lifetime can authorize native acknowledgement. That acknowledgement is itself saved and installed before the staged input collector can release the last protected request body. A deferred retirement or failed acknowledgement does not grant resume/presentation or pretend that cleanup finished.

The first integration run found a real retry defect. Creating a fresh inventory for an already accepted orphan held an extra read pin after the registry reused the old inventory. The old inventory's exclusive delete open then failed, leaving the file pending. Resetting the redundant local inventory after ownership enrollment releases this extra pin; the accepted owner retains the authoritative inventory. Both actual Existing and Cancel retries now complete file retirement and acknowledgement. The failed 85-check diagnostic is not counted as passing evidence.

## Presentation and special protocols

After fully settled cleanup, the coordinator supplies an explicit native Existing presentation request. The existing lifetime/identity/accepted-control intent still gates `resumeIf`. A newer successful Pause therefore remains authoritative even when its writer contained the removal. Complete originals open the Complete presentation without starting another transfer. Cancel returns its exact accepted empty result.

Captured-response candidates and captured-response originals retain their canonical handling. Existing requests whose capture presentation has an explicit owner also keep the owner-aware canonical route. They are not forced through the ordinary immutable planner's unsupported ownership assumptions. Cancel preserves any retained capture owner while retiring its presentation. The owner-bound Existing fallback is exercised by the actual worker; a full captured-response/driver handoff remains a separate live gate.

## Actual reader comparison

`benchmarks/speed/duplicate_removal_responsiveness_11_35.cpp` invokes the actual `DuplicateDecisionTask` at the same held native `snapshot-prepared` boundary. The old actor uses exact qualified 11.35 task/intent headers and its core objects/resource. Compiler include output verifies the remaining native headers against qualified source hashes; shared SDK includes are recorded separately. Only two small headers are preserved, with no whole checkout or FFmpeg copy.

The old worker's model reader cannot finish until the save gate is released. The current reader completes while the gate remains held, and sees the still-private candidate. Both finish the selected Cancel, retain exact original bytes, retire retained output and join their workers. The current actor additionally verifies durable cleanup acknowledgement.

There are **8 old-reference assertions** and **9 current comparison assertions**, recorded separately. This is an attributed model-lock experiment, not a natural dialog latency measurement, installed browser result, IDM throughput benchmark or promise that every command phase is lock-free.

## Current validation

Eight focused suites pass **1,490 assertions**:

| Suite | Assertions |
| --- | ---: |
| Actual detached coordinator | 105 |
| Existing/Cancel publication | 298 |
| Existing intent and newer controls | 75 |
| Retiring capture admission | 386 |
| Removal persistence components | 231 |
| Identity-bound retirement | 55 |
| Durable native acknowledgement | 205 |
| Canonical native controls | 135 |

With the separate **9 current reader assertions**, the total is **1,499**. The old 8 assertions are separate. There are **24 process-exit/reopen cases** in the component suites; the new coordinator suite additionally exercises actual joined shutdown rather than adding new process-kill boundaries.

The new suite holds inventory, reservation saving, file retirement and acknowledgement preparation for both choices and confirms model readers complete. It checks rejected writes, lost replies, remembered policy, a containing newer Pause, exact accepted-install retry, a newer capture invalidating stale preparation and explicit canonical owner fallback. Shutdown before save preserves the candidate. Shutdown during an already-owned publication installs the accepted removal, joins all work and leaves a durable pending cleanup outcome instead of a false acknowledgement. Fresh explicit native recovery finishes that interrupted cleanup and preserves the original bytes.

The prior Existing/Cancel matrix is adapted so actual workers own their own removal transaction, rather than trying to enroll a second conflicting private choice in the same Manager. Canonical cases retain their independent containing-writer control. They still pass the same 298 checks. All selected suites and the program build use the final corrected coordinator header.

## Build, deployment and remaining work

Five programs build at **11.36.0.0**. Six affected core units rebuild: Core, Queue, Duplicates, Transfer, DashManifest and Bridge. Final evidence pins **414 production inputs**, **42 core objects**, resources, product objects and current actors, including the coordinator source correction. Qualified 11.35 artifacts and **91 installed files** remain unchanged. Browser JavaScript/permissions are unchanged from 0.74.99; both source manifests roll to **0.75.0** to keep each version part within two digits.

Assets and installed tools use junctions. No installer, installation, release, FFmpeg copy or manual disk-cleanup deletion occurs. [Sanitized qualification and complete results](validation/detached-removal-11.36/results.json).

Pending outcomes and the existing catalog compatibility floor require older-writer exclusion before deploying this source candidate. The installed app/browser are not updated here. Automatic desktop startup recovery for deferred native cleanup is not enabled; explicit native recovery is tested. Large catalog/request snapshot and installation costs still need their own measurements. Other canonical writers can still hold the model lock while waiting for the serial catalog gate; the held-reader result does not establish global command latency under that contention.

Next:

1. Add automatic retained recovery for pending cleanup and accepted-but-uninstalled outcomes, without replaying presentation/resume or losing newer captures.
2. Complete captured-response and owner-bound retarget coordination, generic removal and abandoned response-file retirement.
3. Finish synchronization final-result saves and older-writer/deployment exclusion.
4. Install a reviewable candidate, verify physical browser/File Info/completion flows and compare actual UDM/IDM through all background work.

## Follow-up: 11.37 automatic pending recovery

[Desktop-pulsed ordinary recovery](pending-duplicate-recovery-11.37.md) now settles pending cleanup and exact accepted removal/recovery/acknowledgement orphans without replaying presentation/resume. It retains special protocols, active-work admission, per-outcome backoff and native ownership checks. The compiled desktop hook and its native task have separate current evidence; installed startup, older-writer exclusion and IDM acceptance remain open.
