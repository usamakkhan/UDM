# UDM 11.34: preserve accepted synchronization reservations

Native **11.34**, Chromium and Firefox source manifests **0.74.98**. Synchronization replacement and missing-file restoration now retain their complete accepted reservation when the save reply fails. A rejected reservation still restores the old records and worker ownership without retiring original bytes. This is native integrity work; installed browser behavior and actual IDM performance remain separate gates.

## Reproduced failure

`Manager::startSynchronization` already staged its replacement reservation and synchronization metadata together, but used a plain final save followed by unconditional rollback on an exception. A failed acknowledgment after physical publication restored the original job, removed the accepted incoming record, reinstated the checking worker and, for missing files, removed the restart journal. The catch/final save then overwrote the accepted generation with a failed check. This could discard an accepted replacement or restoration before its transfer began.

## Implementation

The worker retains its existing catalog transaction and snapshot/rollback authority. Its final reservation save now binds the exact original and incoming snapshots, or the one restored original when both identities coincide. Changed browser capture presentation rows accompany the witness. An unchanged original is still measured as the related file owner. No Manager layout or durable catalog schema changes.

The synchronous proof resolves actual publication before the existing catch may restore old jobs, original data, capture presentation, Existing-offer state, workers, speed meter and session limit. A lost reply after acceptance clears its own stale storage error and continues with the incoming worker already registered. Missing-file restart cleanup runs after accepted reservation; an unpublished reservation keeps its old partial bytes. Completed replacement proceeds through the existing measured-original publication protocol and preserves the previous complete file at its recorded backup path.

This change owns the reservation only. It does not claim new publication proof for the unchanged-file check result or the final synchronization status save. Completion file publication retains its separate protocol. Detached Existing/Cancel saving, abandoned response-file retirement and installed browser/IDM acceptance remain open.

## Attributed comparison and actual transfers

The same maintained native actor links qualified 11.33 and current 11.34 core objects/resources. Its actual header closure is checked against qualified production and prior test-input hashes; it imports no publication-proof definitions. An independent native removal shares the real containing save. Its eventual publication after an initially rejected reservation cannot grant acceptance to that rejected reservation.

Both replacement and missing-file restoration are tested before physical publication and after it. The post-publication observer records the actual saved snapshot before throwing. Qualified 11.33 reproduces discarded reservations and failed checks; 11.34 retains the complete saved reservation, continues the exact selected identity and completes the transfer.

The old reference passes **38 assertions**, counted separately. Current synchronization checks pass **44 assertions**, including every byte and exact SHA-256 of two real **32 KiB** local downloads, metadata, queue retry budget, original identity for restoration, exact previous complete-file preservation for replacement and fresh native startup. Transient synchronization flags are checked in the saved reservation; completion correctly replaces them with the final synchronization outcome.

## Current validation

Six focused suites pass **1,032 current assertions**:

| Suite | Assertions |
| --- | ---: |
| Synchronization publication | 44 |
| Browser/bare-link fallback admission | 364 |
| Restart ancestry | 218 |
| Batch publication | 307 |
| Synchronization probe | 83 |
| Synchronization retry/replacement recovery | 16 |

The current synchronization actor also supplies the comparison and is counted once. There are **22 process-exit/reopen cases** in the surrounding fallback/restart/batch suites; the new synchronization suite uses live exceptions and fresh startup, not new process-kill boundaries. Prior candidate totals are not added to this rerun.

The first new harness held its independent removal reservation while requesting shutdown and was stopped after confirming the blocked test process. Release order was corrected. Further fixture assertions were corrected from actual native behavior: the independent removal can publish during the later failure save, its candidate is gone after installation, and completed synchronization removes its transient reservation flag. Failed attempts remain private and do not contribute passing assertions. An earlier surrounding batch run failed at its first child-exit assertion during the interrupted execution period; its complete fresh rerun passes all 307 assertions. The cause of that earlier child exit was not established.

No full backend run, installed UI/browser check, paired IDM timing test, concurrent installed old-writer exclusion or physical power-loss proof is claimed.

## Build, storage and evidence

Five native programs build at **11.34.0.0**. Four affected core units rebuild: Queue, Transfer, DashManifest and Bridge. The build pins **412 production inputs**, **42 core objects**, resources, program objects and test actors. Qualified 11.33 artifacts and **91 installed files** remain unchanged. Both extension source manifests advance; JavaScript and permissions remain unchanged from 0.74.97. Installed extensions are not activated by source edits.

Lossless compression of four old generated objects recovers **58,426,144 allocated bytes (55.72 MiB)** on C:, preserving exact hashes and modification timestamps. Assets and installed tools are shared through junctions, with no FFmpeg copies. No manual generated-file deletion, installer creation, installation or release occurs.

[Sanitized qualification and complete assertion evidence](validation/synchronization-publication-11.34/results.json).

## Next execution order

1. Finish detached Existing/Cancel final-save ownership and abandoned response-file retirement.
2. Audit remaining synchronization result/final-save ownership separately from reservation acceptance.
3. Run installed browser handoffs and physical File Info/completion behavior.
4. Compare UDM with actual IDM through final background work, keeping integrity and timing evidence separate.

## Follow-up: 11.35 selected Existing/Cancel saving

[Selected canonical/dialog-worker save recovery](existing-cancel-publication-11.35.md) now reconciles actual candidate absence, capture presentation and remembered policy, while preserving newer Pause intent. This has separate current evidence. The actual worker still uses canonical model-locked IO; detached retirement/acknowledgement and installed IDM acceptance remain open.

## 11.38 follow-up

[Final synchronization result publication](synchronization-result-11.38.md) now qualifies the final metadata save separately from reservation and file publication. Broader installed parity and special ownership gates remain open.
