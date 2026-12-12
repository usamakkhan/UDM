# UDM 11.37: automatic pending duplicate recovery

Native **11.37**, Chromium and Firefox source manifests **0.75.1**. Desktop maintenance now starts retained background recovery for ordinary pending duplicate cleanup and exact accepted-but-uninstalled native outcomes. Recovery does not create another choice, reopen its dialog or resume the original download. It defers active work and special ownership protocols.

## Desktop integration

`MainWindow::requestModelMaintenance` pulses `PendingDuplicateRecoveryTask` after window creation, alongside the existing model maintenance request. The window destructor finishes the task. Manager shutdown also cancels and joins retained recovery/file/acknowledgement workers before its final catalog checkpoint. Headless Manager construction does not independently start a second recovery owner.

The pulse itself never waits for the model lock or performs catalog/file IO. One lazy worker performs one outcome per pass. Completed work is harvested on the desktop owner. Empty scans are throttled; the cursor rotates across pending outcomes. Other manager lifetimes cannot inherit its cursor, diagnostics or authority, even if the same memory address is reused.

```mermaid
flowchart TD
    A[Desktop maintenance pulse] --> B{Decision or transfer work active?}
    B -->|Yes| C[Defer without recovery writes]
    B -->|No| D{Accepted uninstalled native ticket?}
    D -->|Yes| E[Resume exact installation or acknowledgement]
    D -->|No| F[Select next eligible stored pending outcome]
    F --> G{Ordinary supported ownership?}
    G -->|No| H[Preserve outcome and files; record deferral]
    G -->|Yes| I[Decode inventory and enroll recovery]
    I --> J[Publish and install exact recovery proof]
    E --> K[Retire only identity-matched owned files]
    J --> K
    K --> L{Cleanup complete?}
    L -->|No| M[Keep pending; apply per-outcome backoff]
    L -->|Yes| N[Publish and install native acknowledgement]
    N --> O[Collect only unreferenced staged input]
```

## Accepted-orphan authority

The publication registry exposes recovery only for a durable, uninstalled removal, retirement-recovery or acknowledgement whose previous owner has ended and whose publications have drained. It cannot borrow a running command, select another operation or turn an absent job into permission.

A live accepted removal orphan installs its original immutable delta, then completes its owned cleanup. A recovery orphan settles its already-published capability. An acknowledgement orphan installs the exact already-published acknowledgement rather than generating a replacement decision. Fresh desktop loads recover from the protected pending outcome already stored in the catalog. Already acknowledged outcomes are not replayed.

The service retains newer preferences, unrelated settings, original bytes and accepted browser history. Settling a live uninstalled remembered choice applies the preference that was actually accepted; it does not override a later successfully accepted policy. Cleanup recovery of an already-installed choice does not replay its old remembered preference.

## File and input ownership

Account-protected retirement inventories are decoded outside the recovery factory's own model critical sections. Exact current acceptance and the same data root are revalidated before enrollment. Snapshot copying and installation still take the model lock and retain their existing large-catalog costs.

Deletion requires the existing native accepted/installed retirement capability and identity, ancestry, sharing and current-owner checks. Changed generations, linked/shared files, locked files and uninspectable protected inventory remain pending. No recursive purge or arbitrary path cleanup is added.

Only completed native retirement authorizes durable acknowledgement. Staged input referenced solely by the retired row remains retained until that acknowledgement is saved and installed; input still referenced by another live job remains available afterward. Actual **4,194,321-byte** staged-input checks cover both final-owner release and independent shared ownership.

Captured-response rows/tracks and owner-bound Existing presentation histories are explicitly deferred for their owning protocol. The service validates this boundary for stored outcomes and live accepted orphans instead of assuming that any Schema-2 row is an ordinary cleanup permission. Malformed or unsupported outcomes are not deleted or falsely acknowledged.

## Admission, fairness and disk writes

Before admitting recovery, the worker checks the native active/ownership state. Active transfers, captured-response receiving work and ordinary file operations defer a new pass; exact accepted recovery orphans remain eligible. This is admission control, not a transfer throttle or a complete IO scheduler. A transfer starting after admission can still contend with an already-owned disk phase.

A rotating cursor prevents an unavailable outcome from starving a ready one. Each failed/deferred outcome gets its own retry delay: **5, 10, 20, 40, 80, 160, then at most 300 seconds**, plus normal pulse timing. Other ready outcomes can proceed. An idle scan does not erase the last meaningful result/error. A held-file test confirms repeated pulses before eligibility perform no additional catalog writes.

A real 32 KiB download is held at its actual worker event. Recovery performs no attempt while that transfer owns its work, resumes after ownership retires, and preserves every output byte, final SHA-256 and previous saved file. This does not establish natural completion latency or IDM speed parity under arbitrary disk contention.

## Current validation

Nine focused suites pass **1,590 current assertions**:

| Suite | Assertions |
| --- | ---: |
| Pending desktop recovery | 100 |
| Detached dialog coordination | 105 |
| Existing/Cancel publication | 298 |
| Existing intent and newer controls | 75 |
| Retiring capture admission | 386 |
| Removal persistence components | 231 |
| Identity-bound retirement | 55 |
| Durable native acknowledgement | 205 |
| Canonical native controls | 135 |

There are **30 actual process-exit/reopen cases** across these suites. Six new child exits occur after real selected publication, installation or acknowledgement for both Existing and Cancel. Fresh Desktop-mode Managers use the same pulse/task as the compiled desktop hook to recover pending cleanup. Original status/bytes and history remain intact, newer settings stay current, and no recovery presentation/transfer event is emitted.

Additional tests cover live accepted removal and acknowledgement orphans, round-robin deferral, real locked-file retry, malformed inventory, unsupported protocol boundaries, staged input, joined shutdown and the next desktop lifecycle, exact Manager-address reuse, model-lock admission responsiveness, detached inventory readers, bounded retry writes and a complete real foreground file. The new task itself has **100 assertions**. No previous reader-comparison assertions are added as current reruns.

The first diagnostic recovered files correctly but discarded its final report when finishing; the finish handoff now harvests it. A later idle scan could erase a useful error; only meaningful results now replace it. Per-outcome backoff and special-protocol/active-work admission were added before qualification. Earlier source-revision attempts are not counted. Provenance checks invalidated stale actor records, and final-source suites/programs were rebuilt or retained only with matching source hashes.

## Build and evidence

Five native programs build at **11.37.0.0**. Seven affected core units rebuild: Core, FileWorkflows, Duplicates, Transfer, DashManifest, Bridge and CaptureAdmission. Evidence pins **415 production inputs**, **42 core objects**, resources, product objects and actors, including the chain of task-header refinements. Qualified 11.36 artifacts and **91 installed files** remain unchanged. Browser JavaScript/permissions remain unchanged from 0.75.0; both source manifests advance to **0.75.1**.

Assets and installed tools remain shared through junctions. No FFmpeg copy, manual disk-cleanup deletion, installer, installation or release is part of this work. [Sanitized qualification and complete results](validation/pending-duplicate-recovery-11.37/results.json).

The desktop hook is compiled and its exact native task is exercised, including Desktop-mode restart loads. An installed physical window/startup and paired IDM comparison were not run. Process loss is not physical power-loss proof. Schema-2 outcomes still require older-writer exclusion before deployment. Snapshot/installation CPU costs and contention from other canonical writers remain separate performance gates.

## Next execution order

1. Complete special captured-response/owner retarget coordination and generic removal/abandoned response-file retirement.
2. Finish synchronization final-result save ownership and audit mutable original/session interactions.
3. Enforce and verify older-writer exclusion before upgrading a live user catalog.
4. Install a reviewable candidate, test physical browser/File Info/completion behavior and compare UDM with actual IDM through all background work.

## 11.38 follow-up

[Final synchronization result publication](synchronization-result-11.38.md) now qualifies the final metadata save separately from reservation and file publication. Broader installed parity and special ownership gates remain open.
