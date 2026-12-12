# 11.83: provisional File Info private details outside opening

Native candidate **11.83**, Chromium/Firefox source manifests **0.75.47**. Extension runtime code and permissions are unchanged. No installer or installation is included.

## Opening-path finding

Accepted File Info already used a background initial-read task. Provisional browser File Info instead called `setInitialView` before creating its Form, resolving the selected address synchronously; full-control initialization also decoded captured/site login details on the UI thread. Protected or slow private metadata could therefore postpone the very provisional window intended to appear before admission persistence finishes.

`FileInfoInitialTask::startPrepared` now reads only an owned immutable prepared view. It has no Manager wake owner and needs no live Job or catalog lock. Both accepted and prepared tasks share the same address/login decoder and cancellation checks. The existing identity/receipt validation and accepted-job binding remain separate; an advisory read never accepts a download, authorizes POST replay or starts a transfer.

## Presentation and cancellation

Provisional File Info primes its inexpensive render metadata and geometry without decoding protected fields, starts its read while the native frame is created, and can show the existing loading controls immediately. Start/Later remain disabled until private details are prepared. The owned task wake rebuilds full controls in the same HWND, including prepared Basic authentication, without waiting for the admission writer. Metadata failure retains Retry/Cancel and the same pending handoff. Retry repeats only the private read, not the browser capture or its network request.

While initial provisional details are loading, Cancel requests the existing inbox-owned cancellation and closes the dialog without acquiring admission's model lock. The read is cancelled and joined during cleanup. A Windows decrypt already in progress is not forcibly interrupted; final cleanup may still wait for that native call, so this is not a zero-latency guarantee.

The loading frame now reserves at least 160 dialog units before full rendering. Review caught that priming a compact media layout could otherwise leave loading controls below its client area. Full media controls return to their existing compact dimensions after preparation; ordinary and media Cancel rectangles are tested inside the actual client bounds.

Address/credential decoding remains private and in-process. Initial input snapshots are still validated when binding the actual accepted job. Size provenance, selected request, destination validation, Start/Later persistence and original POST rules are unchanged. No additional preview or transfer request is introduced.

## Validation

The prepared-detail unit fixture passes fourteen assertions after its original Manager has been destroyed. It covers exact view identity and Basic credentials, no catalog bytes/timestamp change, duplicate-start refusal, cancellation, failure, retry and a missing view. Existing initial-read and loading-view suites pass 85 and 40 assertions, and completion readiness passes 47.

The actual metadata UI fixture passes **134 assertions** across light/dark GET and segmented-media cases. It holds private decoding and the real native admission checkpoint simultaneously. It proves visible, paintable initial File Info, disabled Start with actionable and fully visible Cancel, same-window editable controls before admission release, Basic details, explicit read retry without a new pending generation, cancellation and zero preview construction. The existing prepared GET and POST UI suites pass **96 and 104 checks**. All **568 targeted assertions pass**: 186 across four native suites, 334 across three actual native UI fixtures and 48 actual native-host checks. All five programs are built at **11.83.0.0**. Qualification verifies 438 production pins, 42 Core objects, current test/product inputs, prior artifacts, both manifests and 91 unchanged installed files. The initial-read and completion-readiness check sequences are identical to 11.82. The full backend registry was not rerun.

[Sanitized validation record](validation/pending-file-info-details-11.83/results.json). These are owned scheduling and native-control fixtures; they do not establish installed-browser latency or paired IDM performance. No installer, installation, manual temporary-file deletion or media-helper copy occurred.

An initial loading-view run stopped after fourteen checks because the isolated release directory lacked media-helper links. The failed actor/report are retained. After linking the existing installed tools/assets directories, the unchanged actor passed all forty checks; no FFmpeg copy or assertion removal was involved. Pre-layout native/UI results are also retained separately from final qualification.

## Next work

Complete installed-browser File Info acceptance and paired IDM first-actionable-paint timing, including current output-size proof, body-request accounting and background finishing work. Continue other pending variants and recovery/adoption families. A native fixture and an early window do not establish full IDM parity or completion of the project.
