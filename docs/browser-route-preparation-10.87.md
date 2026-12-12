# Accepted browser-route preparation — UDM 10.87

Native version **10.87** accompanies extension source manifests **0.74.51**. Browser JavaScript and permissions are unchanged. This is a source/build candidate, not an installation or release.

## Changed behavior

The ordinary accepted browser-receipt branch in `MainWindow` now uses `BrowserRoutePreparationTask`. Its worker validates the exact grouped offer and protected target binding, takes automatic-capture context, captures duplicate-choice inputs, and selects the canonical next action. For an existing paused download, `Manager::presentOffer` performs its normal recovery and Resume/save on this worker. Preparation releases its outer model lease before invoking that action; recovery does not inherit an extra recursive lease.

The returned route owns the original job, exact offered tokens, duplicate snapshot, optional completion/progress/File Info choice, automatic-capture context and fresh-offer cancellation policy. A prepared null duplicate snapshot explicitly means “already checked”; the presentation helper does not reread the catalog. Completion and progress use the existing queued desktop dispatch. File Info and address refresh retain their native dialogs and owned detail/recovery tasks.

A decision lease prevents overlapping download decisions while the accepted route is being prepared, and remains held until the UI consumes the result. Modal deferral retains that result. It does not replay an already accepted Resume after a modal ownership revision. Duplicate submissions and File Info decisions retain their own canonical validation before mutation.

After presentation, `AutomaticCaptureFinishTask` owns cancellation accounting. A busy catalog cannot make this bookkeeping wait on the window thread. The active offer remains owned throughout this stage. Only successful presentation followed by finished accounting reaches the existing asynchronous exact-token acknowledgement queue. A presentation failure drains its context before Retry/Close recovery; it does not acknowledge an unseen request. Failure to create the completion thread retains the pending stage for retry instead of reopening the presented route.

## Exit and cancellation

Cancelling the initial model wait wakes the worker. A recovery/save already in progress drains; it is not abandoned. Exit may cancel/drain its own preparation lease, while actual File Info, duplicate, authentication and other modal owners remain protected. Close to tray preserves the operation.

Exit from a presentation callback is deferred until its outer drain returns. Ready route context and in-flight accounting finish on their workers before Manager destruction. Completion handlers return immediately when shutdown takes over. Closing an unpresented route does not acknowledge its request or remove its original job.

## Qualification

[Tracked results](validation/browser-route-preparation-10.87/results.json) contain assertion counts, product hashes/version resources and source-closure verification. Tests operate only their own catalogs, origins and windows.

- Route tests cover a held model, decision-lease lifetime, protected target rejection preserving a newer destination, cancelled initial reads, canonical paused-job Resume exactly once, consumed-receipt replay refusal, queued/completed/fresh/refresh routing, duplicate snapshots and the two-cancellation exclusion policy. An injected failure at the real resume save's flushed-temporary checkpoint preserves the original paused job and receipt, then a retry succeeds.
- Existing duplicate-decision tests cover canonical choices, conditional validation, worker persistence and joined cancellation.
- The actual prepared presentation helper dispatches completion and progress during a controlled 450 ms model hold, within its 250 ms responsiveness budget, without a duplicate/context/model reread, output body or receipt acknowledgement. Its final callbacks are injected; it is not an installed dialog timing comparison.
- The MainWindow fixture covers coalescing, off-thread work, ready-result modal deferral without command replay, Retry, stale tokens, actual Exit, and input/Exit while capture accounting waits behind a real writer. It removes the normal refresh timer so completion notifications must drive the lifecycle.
- Prepared-GET File Info/binding regression checks remain separate from the new route tests.

Production uses `/O2`. The final MainWindow and prepared-GET fixtures use `/Od`; the route, duplicate and prepared-dispatch fixtures use `/O2`. Declared fixture-cohort drift is retained explicitly only for the final `App.cpp` guard amendment when that file is outside a retained fixture's actual quoted include closure. No changed actual fixture dependency is waived. The final App is rebuilt; the four other native products are retained only after checking that their closures exclude the changed App source and their binaries/core inputs remain unchanged.

Shared tools/assets junctions avoid copying FFmpeg. Installed hashes, browser JavaScript pins, core hashes and version resources are verified separately from source implementation. No installer or installation is included.

## Remaining parity work

This closes the automatic accepted-route preparation and context-accounting portion of E5–E7, not the full existing/refresh admission architecture. Conditional refresh-proposal persistence, early typed routing for special targets, protocol 1 and mixed stale/newer grouped-token classification remain open. Legacy/manual `presentDownload` callers and accepting capture-exclusion settings still have synchronous work to review.

Installed browser timing, main-window foreground behavior, complete media/exact-size acceptance, native graphics/DPI/keyboard parity and paired IDM measurements including background writeback remain unproven. Rebind and qualify the current-source observer before tracing; preserve final durability until the blocking path is demonstrated.
