# Private initial history-removal publication — 11.49

Native UDM **11.49**, Chromium/Firefox source versions **0.75.13**. Move ordinary confirmed history-removal serialization and durable publication outside the model lock. Keep live rows/presentations until exact acceptance, reserve selected graphs and paths, protect saved-file aliases, and recover accepted interrupted installation without stale rollback. **2,281 current assertions** pass (2,263 focused native plus 18 hidden MainWindow), including **107 process-loss/reopen cases**; three actual 11.48 reference assertions are separate. All five programs build at 11.49.0.0; previous artifacts and 91 installed files remain unchanged. This candidate is not installed; no installer was created. Browser runtime code and permissions are unchanged in this increment.

## Observed problem

11.48 detached temporary-inventory capture and maintenance acknowledgement, but ordinary initial removal returned to the model lock for its live mutation and durable save. The frozen actual 11.48 implementation blocks a concurrent snapshot at a held snapshot-prepared checkpoint. That observation demonstrates the locking problem; it is not a wall-clock IDM benchmark.

## Publication protocol

1. Recover existing ownership through the established protocol and validate the selected ordinary graph. Special responses, duplicate protocols and unusable legacy paths retain their canonical fallback.
2. Acquire graph and final/previous path reservations, capture the immutable file inventory off-lock, then revalidate the exact current row, expected completion state and temporary paths.
3. Prepare an immutable HistoryRemovalPlan bound to the entire selected row, its native version-2 history receipt and its affected presentation tokens. No file is deleted and no receipt is acknowledged by this plan.
4. Keep the row and presentations in live state. Reserve selected graph IDs and final/previous/temporary destinations, including saved-file identity aliases. A zero-plan fast path avoids registry lookups when no private removal exists.
5. Normal mutable save capture projects exact selected absence, the receipt and bound presentation retirement, then enrolls the same writer ticket under the same registry lock. Root format 3 is also propagated to the monotonic Core format floor. Serialization and durable IO run without the outer model lease.
6. Resolve only actual matching publication. Concurrent current saves may publish the same delta; IDs, unrelated sequences and missing rows alone are insufficient. Before acceptance, failure preserves live membership. After acceptance, failure cannot resurrect serialized history.
7. Apply the immutable delta against current state and retire the selected runtime offer. Preserve newer unrelated settings/captures/progress; allocate prospective state/jobs before swapping them. If accepted installation is interrupted, report accepted removal with a warning and retain native recovery ownership.
8. Maintenance installs accepted orphaned removal before checking active rows or the live cleanup ledger, preventing self-deferral when the live ledger is still empty. Accepted snapshots remain projected through shutdown. Existing teardown forgetting removes inactive ownership so a new Manager cannot inherit old process state.

Canonical immediate removal and special protocol semantics remain separate. Manager layout, root format 3 and receipt version 2 are unchanged. The private removal grants no broader deletion authority; ordinary cleanup remains durable maintenance work.

## Validation and practical limits

- **87 new focused assertions** exercise the actual detached path, held publication checkpoints, concurrent readers and settings saves, exact immutable-plan validation, null unrelated presentations, saved-byte preservation and accepted/unaccepted interrupted installation.
- An actual legacy retained-output cleanup call cannot delete another selected owner's saved target before a live history receipt exists; hard-link identity is protected too.
- **12 new process terminations/reopens**, for paused and completed selections, cover private preparation, snapshot preparation, temporary flush, published catalog, before installation and after installation. These are process loss, not physical power loss.
- The surrounding 20 native suites and two actual hidden MainWindow tests are rebuilt and rerun. Existing command crash observers now target the real private-prepared boundary; canonical prior-reference expectations remain unchanged.
- Three frozen 11.48 reference assertions separately reproduce the initial-save reader block and verify its isolated saved bytes. They are not added to the current assertion count.
- Five production programs, 423 pinned sources, 42 core objects and their dependency hashes are verified. Installed files and frozen previous outputs are checked unchanged. C: holds new build/fixture products; tools/assets are shared by junction rather than copying FFmpeg.

[Sanitized validation record](validation/history-removal-save-11.49/results.json). All counts refer to this qualified candidate. The full backend registry was not run, the installed build was not replaced, and there is no current live browser or paired installed IDM acceptance claim.

## Remaining execution order

1. Detach remembered-removal preferences and acknowledged-guard pruning/recovery IO with exact private deltas and accepted-writer resolution. Do not add optimistic live state or broad rollback.
2. Validate large staged initial-removal input retention and bounded large-cache/multi-selection behavior. Current new fixtures are deliberately small; existing surrounding staged-input tests are not evidence of every new initial-removal interleaving.
3. Cover special response/duplicate and containing-transaction owners, eliminate repeated fallback discovery, and finish older-writer migration/deployment gates before broadening scope.
4. Restore and verify the Usama interactive session, install a qualified candidate when requested, and run paired real desktop/browser IDM workflows. Compare dialog and actual final-background-work completion; preserve valid download contents and use fixture-owned cleanup afterward.

Full inside/outside IDM parity remains an active project goal. Held-boundary responsiveness does not establish natural disk speed or zero-latency equivalence.
