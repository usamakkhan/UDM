# 11.80: synchronization restart publication guards

Native candidate **11.80**, Chromium/Firefox source manifests **0.75.44**. No installer or installation is included. The alternate desktop connection also failed to initialize with the missing kernel-assets path; no live GUI/IDM comparison is claimed.

## Audit and reproduced loss

The project/synchronization audit found one explicit restart producer outside `Duplicates.cpp`: missing-destination synchronization in `Queue.cpp`. It stages a restart inside `catalogTransaction`, then adds synchronization metadata and registers the worker before the complete outer save. It had no `RestartDraftScope`, so the creator's read pin ended inside `restartDuplicate` before that save was accepted.

The frozen 11.79 native actor starts the actual synchronization worker against a local 32 KiB HTTP fixture, with a missing final file and a three-byte old partial inventory. At the actual reservation's `snapshot-prepared` point, it runs reentrant recovery and rejects the outer write. Recovery accepted the staged live generation, replaced its marker, and removed the old partial before publication. The worker rolled back its model but could not restore those bytes. The retained failure records one source, changed/deleted source metadata, failed before-acceptance preservation and a missing old partial after rejection.

The Site Grabber/project append branches inspected here use `add`, `addOfflineProject` and existing-job resume, without producing a new restart through those branches. They were not given an unnecessary restart owner. This call-path finding does not close their other adoption, recovery, cancellation or publication gates, or the full sixteen-family audit.

## Implementation

Synchronization now creates an enclosing `RestartDraftScope` before extracting its checking worker and entering the staging transaction. Native restart creation transfers its actual same-object source/read pin and discarded candidate identity into that scope.

The complete final original and incoming snapshots use exact row bindings. `saveEnclosingRestartCatalog` binds the final restart generation and removed-candidate absence alongside the existing capture changes. Source pins remain held through real accepted publication or proof-based reconciliation of a lost reply.

On rejection, the existing code first restores jobs, original data, captures, offers, worker registration, worker display state, meter and session limit. Only then are the guards released for rejected-draft recovery. On success, the actual accepted scope releases before canonical cleanup; the selected restart inventory is retired after acceptance. The completed-file replacement path retains its existing verified-original protocol and uses complete final rows.

This is live enrolled retention. It adds no immutable acceptance ledger, persistent original-source reference, new disk format, long-term retention floor or destructive recovery outside the model lock. Legacy marker replacement and its writer/reader identity gap remain open after release.

## Validation

The unchanged native actor now passes 30 checks across rejection, ordinary acceptance and published reply loss. Every pre-publication reentrant pass preserves both old bytes and the actual source record. Successful paths transfer all local fixture bytes with the exact final digest, retain the original identity/description/queue budget, and recover under a fresh root owner.

A second suite passes 14 checks across two actual process exits: before reservation publication and after its durable control checkpoint. Both run reentrant recovery before terminating. Old bytes remain present until process exit; fresh startup preserves the rejected inventory and permits retirement only for the published generation. An accepted interrupted transfer is paused/resumable and is never presented as completed bytes. These are process-loss cases, not physical power-loss tests.

Two older synchronization fixtures failed after 8 and 12 checks because they reopened a root while its stopped Manager still existed. The corrected fixtures explicitly finish held ownership and destroy the old Manager before constructing the fresh writer. Their original assertions are retained, and their corrected runs pass 44 reservation-publication and 122 final-result checks. Failed binaries/reports and reconstructable source corrections are retained separately; the production root exclusion policy was not relaxed.

All **6,014 assertions pass**: 5,966 across 32 focused native suites and 48 actual native-host checks, including 45 process-loss/reopen cases. All preceding 28 check sequences remain unchanged. All five production programs are built at **11.80.0.0**. Qualification verifies 437 production source pins, 42 Core objects, test inputs, current and previous artifacts, both manifests and 91 unchanged installed files. The full backend registry was not rerun. [Sanitized validation record](validation/synchronization-restart-guards-11.80/results.json).

Thirty older generated outputs were compressed with their contents, identity, size and modification time preserved, reclaiming 291,387,744 physical bytes (about 278 MiB). No temporary outputs were manually deleted. Source, build, install and live comparison remain distinct records.

## Remaining work

Continue the indirect restart-producing capture/review and special transaction families. Audit exact final rows, removed candidates, native capture overlays and rollback lifetimes for each. Persistent accepted/retired ancestry, source provenance, root binding and lifecycle/alias/adoption fences still gate a higher-format protocol and off-lock destructive recovery. The GUI, installed browser workflow, complete real media and paired IDM timing/background work remain live acceptance gates.
