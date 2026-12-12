# Detached restart receipt discovery — 11.58

Native UDM **11.58**, Chromium/Firefox source versions **0.75.22**. Move bounded restart receipt enumeration, snapshot reads and parsing outside the managed maintenance caller's model lock. Complete negative hints skip canonical scanning; known or uncertain hints require a fresh locked canonical reread. Revalidate caller/root/publication state and preserve current consumers, replacements, late arrivals, cancellation and shutdown. **3,130 assertions** pass (3,112 native across 32 focused suites plus 18 hidden MainWindow), with **132 process-loss/reopen cases**. All five programs build at 11.58.0.0; previous artifacts and 91 installed files remain unchanged. This candidate is not installed; no installer was created. Browser runtime JavaScript and permissions are unchanged.

## Actual runtime handoff

Only PendingHistoryRemovalTask's fresh managed worker calls the new private handoff. It passes its explicit unique_lock, checks that the current managed owner/identity matches the retained work, and enrolls discovery before unlocking. This is an audited single-lease caller, not an implicit unlock inserted into the recursively called Manager::recoverRestarts API.

RestartReceiptProbe performs its ordinary-path inspection, directory enumeration, stable snapshot read, JSON parsing and snapshot closure while that lease is released. Observer/cancellation boundaries are outside the model lock. The worker retains its Manager/work lifetime and discovery token until it rejoins the canonical path or exits.

After probing, it reacquires the model lock through the cancellable wait. Before canonical fallback it checks current root, stopping/transaction/File Info decision state, publication isolation, private history/duplicate owners and current active jobs. Cancellation or an exception while unlocked does not restore an obsolete model snapshot or require the canceled worker to acquire the model lock merely to return.

The other nested canonical caller families remain unchanged. Startup, containing admission/rollback, duplicate generation and synchronization do not gain an implicit unlocking path.

## Scheduling hint, not receipt authority

The result contains a canonical-needed flag and counters, not a replayable receipt, file list or deletion right. A complete scan with no recognized receipt shape skips optional canonical restart scanning. A syntactically known receipt, incomplete/budget-limited scan or uncertain read selects the existing canonical fallback. Thus the probe does not silently disable valid large or late records.

A positive hint never supplies parsed JSON to destructive recovery. Under the reacquired lease, canonical recovery rereads **current paths and bytes** and captures current live inputs through the 11.57 image. A replaced receipt is not overwritten using its old held contents. New input references are protected by the current canonical checks. No extra Job graph or request/settings copy is needed merely to schedule that fresh reread.

A negative hint is not an absence proof for guard publication. The existing history guard journal scans and accepted publication checks still run independently. A receipt arriving after an empty probe therefore keeps provenance until a fresh pass actually handles it and establishes the required absence.

## Bounds and cancellation

The probe limits enumeration to 256 entries, a snapshot to at most 32 MiB, and conservatively charged raw reads to 64 MiB per pass. Its byte charge includes possible UTF-8 BOM removal. A size/count bound or uncertain snapshot selects canonical fallback rather than treating an unfinished scan as empty.

Cancellation is checked at probe/entry/phase boundaries and snapshot read chunks, and before/after model reacquisition. The bounds constrain inspected data/counts, not wall-clock duration. No individual operating-system call is promised to return immediately. Canonical fallback still uses its existing locked IO and cancellation behavior.

Known receipts may be read/parsed twice while fallback remains: once for the hint, then authoritatively by canonical recovery. This is a staged read-only handoff, not a total-time optimization for every receipt size. Empty/malformed-only complete probes avoid the old canonical scan under the lock; positive cleanup still needs the later authority work described below.

## Verification

**80 new assertions** exercise the actual private maintenance caller and a pure read-only probe:

- Eight pure cases: missing/empty directory, unrelated suffix, malformed JSON, unsupported schema, known shape, entry bound and byte bound. Every source file remains byte-identical and the count/read budgets hold.
- Cancellation and observer interruption before work create no directory, receipt or durable outcome.
- Seven actual maintenance gates: empty, known, concurrent input change, foreign receipt replacement, cancellation, shutdown and a receipt arriving after a negative scan.
- At every native gate another thread acquires the model mutex and completes a real native snapshot while the discovery worker remains deliberately paused. Settings changes can complete too. These are synchronization/availability checks, **not measured physical disk stalls, GUI latency or IDM timings**.
- A current live consumer attached while discovery is paused keeps old inventory and its receipt. Removing that real reference permits retirement on a fresh pass. A foreign namespace replacement survives unchanged and does not replay the old parsed receipt. Cancellation/Stop close snapshots, preserve bytes and join the actual retained worker.
- The late-negative case ends the saved guard's live input scope and introduces a receipt only after the empty probe finished. The guard remains until the next fresh pass retires that receipt, proves absence and prunes metadata without changing saved bytes.

The original 70 discovery assertions remain an exact prefix of the expanded 80-check run. The broader validation reruns the previous 28 native suite set plus four newer suites: **32 native suites / 3,112 assertions**, and **18 hidden MainWindow assertions**. All **132 surrounding process-loss/reopen cases** rerun. No new durable protocol, receipt schema, catalog format or process-cut point is introduced by this read-only hint.

[Sanitized validation record](validation/restart-discovery-11.58/results.json). Five native program versions, 428 source pins, 42 Core objects, all test/UI dependencies, previous artifacts and 91 installed-file hashes verify. The standard runner command and the entire backend suite are not claimed rerun; the explicit suite set is recorded. Physical installed desktop/browser, cross-volume and paired IDM timing comparisons remain unverified.

## Current architecture status

This implements **R2a: read-only maintenance discovery handoff** in the [detachment execution plan](restart-recovery-detachment-plan-11.55.md). R1a function lifetimes and the R1b normalized live-input view remain in use; this hint does not pretend to complete immutable receipt ancestry or containing transaction authority.

Still locked/open:

1. Positive canonical reread, accepted marker writes, inventory verification/deletion and receipt retirement.
2. Final history guard journal scan/prune-save and staged-body collection IO.
3. Containing acceptance/restoration lifetime beyond a producer's return and explicit migration of the other canonical callers.
4. Native input-adoption/publication fences, current filesystem/ancestry binding, old-writer/root deployment gates and interrupted installation for genuinely detached destructive work.
5. Actual MainWindow/browser workflow and paired IDM finishing comparisons, including all final background work.

Next, eliminate redundant positive-path inspection only with a bound receipt/ancestry handoff that preserves exact current authority; do not reuse a scheduling hint as that proof. Keep existing locked destructive checks until the ownership and publication fence is complete. A background thread alone is not enough; this increment releases a known lease for a specific read-only phase.

Tools/assets are shared by junction; FFmpeg is not copied. No installation, installer, UAC, commit, push or manual cleanup deletion occurred. Full inside/outside IDM parity remains open.
