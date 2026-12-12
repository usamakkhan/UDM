# Private history acknowledgement publication — 11.48

Native UDM **11.48** and Chromium/Firefox source versions **0.75.12** move the retained history-maintenance acknowledgement save outside the model lock. All five production programs build at 11.48.0.0. This candidate is not installed; no installer was created. Browser runtime code and permissions were not edited in this increment.

## Problem and accepted behavior

The 11.47 maintenance worker released the model lock for inventory recovery, catalog reading and file retirement, then reacquired it while changing the live receipt to acknowledged and saving. A held metadata write could still block other model readers. Simply releasing that lock after changing live state would prematurely expose acknowledgement to backup and sealed-upload reference discovery.

The new save keeps its delta private until exact acceptance. Normal live snapshots continue to show the pending receipt and retain its upload-body references while serialization and disk work proceed. File retirement still uses the previously accepted inventory and identity checks; private acknowledgement grants no new file-deletion authority.

## State and ownership sequence

1. Complete the existing declared file-retirement report. Prepare/protect its acknowledgement metadata outside the model lock.
2. Reacquire the model lock and revalidate the exact pending receipt and selected-row absence. Only the native retirement owner may prepare the private acknowledgement factory; it verifies that acknowledgement changes only the permitted fields of the same receipt/operation.
3. Enroll a private control entry in PublicationCatalogProof. Its before/after receipt, exact selected absence and affected identity are immutable. Live Manager state remains pending.
4. Release the model lock and call the normal save path. Mutable catalog capture overlays the private acknowledgement into the detached serialized snapshot and enrolls that writer's proof ticket **within the same registry critical section**. No projected snapshot escapes uncounted between overlay and ticket enrollment.
5. Serialization and durable replacement run outside the outer model lease. A matching concurrent writer may publish the complete same delta and prove acceptance; an unwritten capture, ID, arbitrary newer sequence or unrelated snapshot cannot.
6. Resolve captured writers without holding the model lock. Unaccepted saves leave the original pending state intact. After exact acceptance, reacquire with cancellation-aware waiting, validate current ownership and swap only the acknowledged receipt into live state. Preserve unrelated newer progress/settings.
7. Retain an accepted entry if live installation is interrupted. A later managed maintenance attempt reconciles that exact native orphan without replaying file retirement or a download. Shutdown snapshots continue to overlay accepted metadata; teardown forgets only inactive native acknowledgement entries so a new Manager at the same address cannot inherit them.

The existing canonical direct-retirement API is unchanged. Root format 3, receipt version 2 and Manager layout are unchanged. Older format/migration deployment gates remain separate.

## Error ownership correction

Review found a pre-release 11.48 heuristic could clear storageError when a newer matching writer had published the acknowledgement but then reported its own failure. The originating save could fail before writing, resolve through that newer proof, and mistakenly treat the newer accepted sequence as ownership of its error.

A retained uninstalled prototype reproduces that case in five separate assertions. The final helper performs no such clearing. Accepted proof authorizes installing the acknowledgement delta; a subsequent actual successful current save clears storage failure through the normal save path. It does not erase another writer's error on the strength of sequence equality. Five current regression assertions verify both failures, accepted installation, retained newer error and later legitimate clearing.

## Qualification

[Sanitized qualification record](validation/history-acknowledgement-11.48/results.json) contains source/object/program hashes, current native/hidden-window reports, the actual prior reference and the pre-review counterexample.

| Scope | Result |
| --- | --- |
| Twenty focused native suites | **2,176 assertions passed** |
| Actual hidden MainWindow tests | **18 assertions passed** |
| Current total | **2,194 assertions passed** |
| Actual process termination/reopen cases | **95** |
| New acknowledgement suite | 92 assertions, including **12** new process cuts |
| New newer-participant-error suite | 5 current assertions |
| Actual prior 11.47 acknowledgement implementation | 4 assertions, separate |
| Uninstalled pre-review 11.48 error-clearing prototype | 5 assertions, separate |
| Production programs | Five at 11.48.0.0 |
| Installed baseline | 91 files unchanged |

Current tests hold private preparation, actual save snapshot/temporary-file flush/publication and pre-install boundaries. Concurrent snapshots and staged-input collection finish before those holds release. Live pending references retain real sealed uploads above the native 4 MiB inline threshold. Unrelated settings saves finish before release where the held phase does not own the disk-write mutex; the flush case tests readers/collection without demanding two simultaneous serialized catalog writes.

Coverage includes unaccepted saves, accepted lost replies, newer failed writers, cancellation after accepted publication, interrupted live installation, native orphan reconciliation, shutdown projection, exact Manager-address reuse, declared temporary-file retirement and saved-file hashes. Twelve new real process cuts cover paused/completed acknowledgement preparation, pre/post storage publication and live installation; those independent crash fixtures avoid unnecessary large staged payloads. Shared control/checkpoint/duplicate-acknowledgement suites broaden verification of the common publication mechanism.

The prior comparison uses actual 11.47 Core/resource and exact frozen owning history/proof/control headers with unchanged remaining dependencies. Its concurrent reader stays blocked at the acknowledgement-save boundary until release. The current implementation completes readers while equivalent native save phases are held. This proves ordering, not natural milliseconds or IDM throughput.

Eighteen actual hidden MainWindow assertions rerun matching-wake/timer handling, Exit deferral, uninterrupted deferred Exit with the timer disabled, saved bytes and joined shutdown. They are not physical screen/input or browser tests.

The initial fixture was correctly rejected because a 2 KiB body was below the staged API minimum; zero product assertions ran. Its report is retained separately. Final input-retention fixtures use actual above-limit staged bodies. Intermediate successful runs are superseded by final-source executions and counted once. The prototype's then-current Core-object paths are historical and may be superseded; its retained source/headers/program are distinct from current qualification. No full backend or standard runner execution is claimed.

## Next execution steps

1. **Detach initial ordinary removal publication.** The 11.47 background command and off-lock inventory are active, but its accepted absence/receipt save still holds the canonical model lock. Use private exact owned deltas and writer accounting, preserving captured presentation retirement, current intent, sealed inputs and saved-file provenance. Do not expose an unaccepted live absence or permit a stale rollback.
2. **Detach guard-pruning/preference/recovery IO where justified.** Those paths and canonical direct retirement still have model-lock IO. Keep exact per-entry publication and publication-owner exclusion.
3. **Avoid repeated fallback discovery.** Unsupported/special/legacy removals keep their own canonical protocols; classify before repeating the helper's earlier recovery lookup without bypassing affected owners.
4. **Add bounded large-cache batches/indexes.** Existing 4,096-file, 65,536-directory and 16,384 inspected-media-entry limits remain; refusal preserves data rather than truncating ownership.
5. **Complete special/containing cleanup and older-writer coordination.** This increment does not substitute for those protocols or prove exclusion of unpatched/already-running writers.
6. **Install and measure visible/IDM parity after desktop access returns.** Last known Usama-session evidence was disconnected. Physical File Info/completion focus, exact size, latency, browser handoff/request counts and all final background work still need installed comparison. Full inside/outside parity remains unaccepted.

Builds and private fixtures use C: with shared tools/assets junctions and no FFmpeg copies. Native fixture cleanup retires its own declared inputs. No manual scratch deletion, installer, installation, UAC request, commit or push occurred.
