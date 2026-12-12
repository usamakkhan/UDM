# Captured-link review ownership — execution plan from 10.91

This is the next implementation boundary after [early media crash qualification](media-refresh-crash-10.91.md). It preserves the full IDM parity objective. This plan was authored against production candidate 10.91 and extension sources 0.74.55; the implementation checkpoint below identifies the newer current scope. **Implementation checkpoint: the UI/task boundary is now implemented and qualified in [10.92](capture-review-task-10.92.md).** The original plan below records its requirements. The current 104 task, 610 actual-dialog and 48 MainWindow Exit assertions cover the owned read/decision and close stack. Follow-up: [10.93 receipt-only Discard persistence](review-discard-persistence-10.93.md) releases the model during its owned save and qualifies containing publication and twelve abrupt exits. [10.94 explicit New persistence](review-new-persistence-10.94.md) is now qualified across ordinary/POST and media variants with containing proof, cancellation and 27 abrupt exits. [10.95 conditional review Refresh](review-refresh-persistence-10.95.md) is now qualified for eligible ordinary/media proposals, protected conflict, full child revisions and 38 abrupt exits. Legacy nested/special decisions, larger-catalog/DPI and installed/IDM gates remain open.

## Current evidence and precise gap

`CaptureReviewUi.hpp` builds the real form and then calls `manager.browserCaptureReview(token)` synchronously in its initialization callback. Its choice callback reads the review again and calls `manager.resolveBrowserCaptureReview(displayed, action)` on the window thread. The latter performs canonical validation and a durable save. A busy model therefore delays construction; a busy or slow save can block the dialog's message loop.

[The current diagnostic](validation/capture-review-blocking-10.91/results.json) reproduces construction blocking in both themes using this actual form and a separate worker's 500 ms model hold: visible controls appear at 562/563 ms, after release. The fixture does not compare IDM or measure installed production `/O2` paint time. It identifies the dependency to remove, without guessing a disk/filter cause.

MainWindow's automatic prompt enumeration already uses `tryAutomaticPromptSnapshot`; it can defer without waiting for the model. Retain that boundary. The currently isolated `CaptureDialogOwner` and native Form geometry should also remain the presentation path. The required change is ownership of review reads and accepted decisions, not a new browser surface or replacement dialog.

## Required components and responsibilities

| Component | Required responsibility | Must not do |
| --- | --- | --- |
| New review task | One lazy, reusable, joined worker for Read and Choose operations; immutable result snapshots; cancellable advisory model waits; accepted decision draining | Touch HWND/CWnd, show an error dialog, activate the main window or invent a second mutation path |
| Review view | Carry the current private displayed receipt/target revision and the existing display fields as immutable data | Serialize credentials into logs or expose protected request fields in the product UI |
| `CaptureReviewDialog` | Build static controls immediately, show a loading state, render ready results and submit exact displayed choices | Acquire the Manager lock, read/resolve the review, or synchronously wait for an unfinished future on the window thread |
| Manager canonical methods | Remain authority for current-state validation and atomic New/Refresh/Discard persistence | Trust an earlier UI snapshot as permission to skip revalidation |
| Existing caller/owner | Keep exact-token coalescing, hidden main-owner isolation, modal fences and explicit recovery reopening | Mark an unshown review as completed or destroy the main frame under an active accepted decision |

Use the established model-wait and weak-notification patterns from `DownloadRefreshTask` rather than adding another polling thread or capturing a raw dialog pointer in worker callbacks. Private snapshots may contain protected revision data; render only the current name/page/status/address fields already offered by the review workflow.

## State machine and controls

1. **Reading:** create the full native form with its readonly fields empty, plain status text and Later enabled. Disable New/Refresh/Discard until a current view is ready. Start the advisory worker after controls exist; use the normal isolated foreground handoff.
2. **Ready:** render one immutable snapshot. Enable Review replacement only when its `canRefresh` value permits it. Enable New and Discard only while a current unhandled snapshot is displayed. Later, Escape and the window close button retain the request.
3. **Choosing:** freeze all decision buttons and accept exactly one command containing the displayed snapshot and explicit action. A double click or queued keyboard activation must not submit a second choice. Keep the message loop alive and show plain saving status.
4. **Closing while Reading:** cancel the advisory model wait. Close only after the task has retired, without acknowledging or discarding the capture. Do not block the window thread in a destructor join.
5. **Closing while Choosing:** retain the already accepted command and drain it. Close after its result is accounted for; never turn Close into implicit cancellation of a New/Refresh/Discard already accepted by the UI.
6. **Changed:** if canonical revalidation finds a newer receipt or target, render the new view and require a new explicit click. Never automatically replay the previous choice against refreshed details.
7. **Already handled:** if another actor has resolved the token, disable decisions and offer Close. Do not report that this window created a new download merely because another window handled the token.
8. **Read/save failure:** show an actionable error, retain the protected request and allow an explicit retry of details or a new choice against confirmed current state. An accepted receipt after an uncertain acknowledgement must be classified before offering another mutation.

Retain the geometry, readonly text, keyboard accelerators, theme behavior and hidden owner. Correct the currently malformed separator in the current-download status caption while touching that flow. Use product language such as “Reading saved download...” and “Finishing your choice...”; receipt protocols, worker names and lock states belong only in evidence.

## Worker algorithm and ownership

The task owns at most one queued command and one result future. It has one joined worker, a cancellation flag for advisory reads and a weak completion notifier. The dialog owns the task until the accepted command and any required current-state read have settled.

Read acquires the model through cancellable waiting. If a foreign File Info decision owns the model boundary, wait for its change notification rather than spinning or accidentally waiting on a guard created by this task itself. Under the model lock, call the canonical review reader and return an immutable view. Do not keep a live mutable JobPtr as the UI's revision proof.

Choose is not dropped by advisory cancellation. On its worker, recheck the actual review against the submitted displayed snapshot. If changed, return a stale/current-view result without mutation. If unchanged, call the existing canonical resolver for `new`, `refresh` or `discard`. Do not duplicate ordinary POST, media selection, proxy/session, destination, ownership, cancellation or encryption rules in the UI task. Classify the final token state if an exception could follow acceptance; an error message alone is not permission to replay.

The initial increment removes UI-thread model and save waits. Canonical decision persistence may still hold the model through IO on its worker. Detaching those decision transactions is a separate remaining performance boundary requiring exact reservation/containing-write proof. Do not claim the entire model is nonblocking after only moving the caller.

## UI integration and shutdown

The constructor must not read the model. Initialization creates controls, starts Read and shows the form independently of its result. A result is consumed on the window thread through the Form task pulse/weak notifier. Result-ready messages from an obsolete generation must not render into a destroyed or repurposed window.

Close records intent immediately. If only a read is waiting, cancel it and let the completion pulse finish closing. If Choose was accepted, keep the modal and drain the command even after the user asks to close. A destructor may join only a worker already retired through that lifecycle; destruction must not become another UI stall.

MainWindow's caller must remain valid while the modal stack is active. Qualify tray/system Exit and nested completion notifications during both waiting Read and accepted Choose. Defer actual main-frame destruction until the modal, result handling and any canonical accounting have returned. Restore owner enablement exactly once, including creation failure and exceptions.

## Required qualification before delivery

| Area | Cases and evidence |
| --- | --- |
| Construction | A real native form becomes visible with working Later while another worker still holds the model; test both themes and hidden owner isolation. The 10.91 blocking probe is a historical negative baseline, not a default regression test. |
| Advisory cancellation | Later/Escape/close while initial Read waits on model or foreign decision; no mutation, no request loss, no blocking UI join, no orphan worker |
| Accepted choices | Ordinary GET, prepared POST and protocol-three media; New/Refresh/Discard; exact displayed revision; inspect persisted receipt/job state and original files |
| Staleness | Original edited/removed/completed, newer captured proposal, child session/quality changes, another window resolves the token; refresh details and require a new click |
| Persistence failure | Actual prepublication save failure and retry; preserve the capture and user intent; classify a durably accepted outcome before replay permission |
| Close/Exit | Close during queued and running Choose, double clicks, result ready under another modal, actual MainWindow Exit deferral; prove commands are drained and owner restoration is exact |
| Protocol boundaries | Protocol-two review, persisted failed protocol-three preparation (wire remains uncertain), protected media review, released/discarded/already accepted tokens |
| Product presentation | Readonly fields, button enablement/captions, focus/tab order, default/Escape actions, dark/light appearance, Unicode separator, clipping at representative DPI |
| Scope honesty | Separate source implementation, owned-window checks, installed browser/Windows behavior and paired IDM latency; no complete-video or physical writeback claim from tiny fixtures |

Build against a frozen input cohort and increment both production and extension source versions once for the delivered functional improvement. Avoid another installer or FFmpeg copy. Record failed qualifications without presenting them as acceptance, and leave the full parity goal open while installed and broader workflow gates remain unresolved.

## Ordered execution

1. Implement the review task and a focused console fixture proving advisory cancellation, exact displayed choices, stale results and accepted-command draining.
2. Replace synchronous initialization and choice callbacks in the existing native form. Preserve its layout/owner; render only immutable results and correct the separator.
3. Qualify actual controls under a held model and a held save, including close/error paths. Integrate MainWindow modal/Exit ownership if the current caller does not already satisfy the required lifetime.
4. Finish the native build and verify current source/object/product/version resources; update this plan and the ordered backlog with exact passed scope.
5. At the installation milestone, compare the actual browser/desktop handoff with responsive IDM. Continue physical flush attribution and remaining feature rows independently; this review task does not settle those requirements.
