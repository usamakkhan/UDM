# Responsive captured-link review — UDM 10.92

Native **10.92**, extension source manifests **0.74.56**. Five native programs build; **1,305 focused native assertions pass** across seven actors, plus eight unchanged-JavaScript browser receipt outcome cases. All 390 production input pins, 42 core object hashes, five product hashes/version resources and actor include closures verify. Nine installed files remain unchanged. [Sanitized qualification](validation/capture-review-task-10.92/results.json). This candidate is not installed or released.

Follow-up: [10.93](review-discard-persistence-10.93.md) detaches receipt-only Discard persistence and extends the current native/crash qualification. New/Refresh and legacy nested Discard saves remain synchronous. The evidence below remains scoped to 10.92.

## Resulting behavior

Review captured download creates its native controls before reading the model. Its readonly fields remain unpopulated and New/Refresh/Discard disabled while the worker reads; Later, Escape and Enter can retain the capture and close without waiting for a held model. Ready details arrive as an immutable view. The captured request is not accepted or applied just because its form is visible.

Explicit New, Review replacement or Discard submits one exact displayed view to an owned worker. Decision buttons freeze until the result is handled. A stale target/receipt returns current details and requires another explicit click. A failed save retains the request and shows current details/error recovery. Already handled tokens cannot silently replay a choice or create another job. The original request bodies, media selection/session rules, files and retained byte counts stay under the canonical resolver.

Close or Enter during an accepted save does not drop it. The dialog remains responsive while its choice drains. Actual main-window Exit forwards closure to the review, defers frame destruction and completes after the modal/task stack returns. If a submitted choice fails during Exit, the error stays visible until the user explicitly retries or acknowledges Close; repeated Exit does not hide it. The hidden main list stays hidden through the isolated capture owner.

The malformed current-download separator is replaced with a plain readable dash. Existing readonly field geometry and native theme/ownership paths are retained. A Retry details button supports failed reads without exposing backend terminology in the workflow.

## Worker and lifetime boundary

`CaptureReviewTask` owns one lazy, reusable, joined worker, one queued command and one result future. Read uses cancellable model/foreign-File-Info-decision waiting. An accepted Choose is not cancelled by Close and waits for foreign ownership to settle. The worker invokes `browserCaptureReview` and `resolveBrowserCaptureReview`; it does not access HWNDs or show dialogs. Only the weak Form notifier crosses back to the window thread.

The task rechecks the authoritative review against the submitted immutable view before calling the canonical resolver. It does not replicate ordinary POST, media, duplicate, proxy/session, destination or encryption policy. After a choice exception it classifies current review state before returning another actionable view. A known saved result remains terminal after a reply/notification failure; an already handled result does not claim that this window performed the other actor's choice.

`CaptureReviewDialog` contains no direct Manager read or decision call. It creates its loading shell, consumes task results on its pulse and retains the task through accepted-command completion. Enter routes through the same safe close path rather than bypassing the drain. Read/save errors expose explicit current-detail retry; an unknown view leaves mutations disabled.

MainWindow records active review ownership and a UI-only close callback. The callback is cleared before the dialog is destroyed, including exceptions and owner re-enablement. A deferred Exit cannot destroy MainWindow while that stack or an accepted choice is active. Completion uses the existing weak maintenance notification and deferred-close path; no worker owns a raw dialog/main-window callback.

## Controlled performance evidence

The [10.91 diagnostic](validation/capture-review-blocking-10.91/results.json) remains a version-scoped negative baseline: a deliberate 500 ms model hold prevented the old review form from becoming visible until 562/563 ms.

The new fixture holds the model until after the modal closes. All sixteen initial-loading cases show native controls, actionable Later/Enter and disabled decisions before release, then close before the holder is released. Their first visible-control observations range from 171–328 ms in this run. This proves the model dependency was removed from shell construction/cancellation. It is not an equal-workload timing ratio, complete-data readiness, installed `/O2` latency or a paired IDM benchmark. Data-bearing decisions still wait for the worker's validated view.

Canonical decision persistence still holds the model during its save on that worker. The UI thread stays responsive, but the entire model/backend has not become nonblocking. Detaching those decision transactions needs a separate exact reservation/containing-write proof. Large-catalog snapshot lifetime, representative DPI/layout and installed behavior also remain separate gates.

## Current qualification

| Fixture | Assertions | Scope |
| --- | ---: | --- |
| Review task | 104 | Reusable off-thread reads, exact/stale/handled choices, model/foreign-decision cancellation, accepted-choice draining, actual save failure and saved-reply failure; ordinary, retained POST and media/prepared-media inputs |
| Actual review UI | 610 | 66 cases across both themes and four retained-input kinds; blocked initial read, Later/Enter, held save with Close/Enter, New/Refresh/Discard, read/save errors and stale details |
| MainWindow review Exit | 48 | Six actual modal/main-frame cases in both themes: blocked read, successful accepted save, failed save with acknowledgement; hidden list and callback lifetime |
| Accepted browser restore UI | 77 | Existing/refresh routing, modal retention, duplicate/obsolete/retry and close/accounting regression |
| Early media refresh UI | 384 | Existing typed media preview/accept/retry/cancel/review regression across 32 native cases |
| Accepted route / prepared POST | 40 / 42 | Existing route lifecycle and protected ordinary form ownership/body regression |

The retained POST review state is synthesized as supported recovery input; this does not claim normal POST preparation generates a refresh context. All New/Refresh/Discard decisions still use the real canonical resolver. Test files are tiny synthetic partials; no video is downloaded or decoded by this qualification. The prepared-POST regression retains its own separate transfer/ownership scope.

UI actors use `/Od`; production and console actors use `/O2`. Native fixtures operate only their own windows and test-created files. They do not control installed UDM, IDM or the browser. Browser JavaScript remains unchanged from 10.91 and eight receipt outcome cases pass in both families. No installer, installation or Git publication was performed. Shared tools/assets junctions avoid another FFmpeg copy.

## Reproduction and next work

The focused fixtures are explicit opt-in targets: `native/build.ps1 -BackendTestsOnly -BackendTestNames CaptureReviewTaskTests,CaptureReviewUiTests,CaptureReviewExitUiTests -OmitDebugSymbols -OutputRoot <fresh-absolute-output>`. Pass each resulting program a separate fresh result directory and share the already verified media tools with a junction for the media fixture inputs. The repository entry point is syntax-checked and registered; this qualification used the bounded compiler driver rather than generating another duplicate core tree.

Next detach canonical review decision persistence only with exact current-target/receipt/proposal ownership, atomic acceptance or protected review, containing-writer proof, cancellation and crash qualification. Continue general mixed stale/newer groups and original-response/replacement/direct-M4A/manual/legacy/protocol-one variants. Keep the earlier [10.91 crash evidence](media-refresh-crash-10.91.md) version-scoped rather than claiming it validates every new review decision boundary.

At the installation milestone, activate matching extension files and measure actual selection-to-visible/data-ready controls, foreground behavior, exact final size, complete media integrity and total/background completion against responsive IDM. Physical flush attribution, real power-loss/storage faults, large catalogs/DPI and remaining feature/localization rows stay open in the [current execution plan](parity-current-10.69.md).
