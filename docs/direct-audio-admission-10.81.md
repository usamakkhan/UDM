# Direct M4A File Info before catalog persistence — 10.81

## Reproduced gap

Protocol 3 already accepted YouTube direct M4A captures, but explicitly excluded them from detached admission. File Info also required a media-track view, although these captures use ordinary GET semantics. The retained 10.80 held-write fixture reaches durable acceptance but fails the early immutable-view assertion. This establishes the blocked code path, not a measured browser delay.

## Implementation

Publish an immutable File Info draft before persistence finishes for a new direct M4A offer that is a pure append. Restore the tentative live model before releasing its lock; the pending offer is not visible as accepted history. Reuse the existing admission reservation, containing-write proof, same-token replay, explicit Retry and cancellation ownership. Start cannot apply a decision or initiate transfer before accepted binding. This change creates no speculative network request by itself.

Detachment requires every previous receipt, existing job and non-receipt state entry to remain unchanged. Pruning/mutating receipts, duplicate handling, refresh/replacement and legacy outer-lock contexts retain the synchronous fallback. A newer containing write may accept the same reservation even if its original writer fails; concurrent unrelated settings/jobs remain intact.

Allow the prepared ordinary direct-response view through the same native File Info lifecycle without treating it as a media-track form. Keep destination, ordinary login and queue drafts locally editable while job-dependent Links, Schedule and Refresh details remain disabled. Preserve the existing queued-action freeze and Cancel availability. Both pending and accepted More/Less captions reflect the actual advanced-panel visibility, including captured basic login.

## Qualification

**4,965 assertions pass:** 25 audioBackend, 78 mediaBackend, 96 audioUi, 262 draftUi, 259 pendingUi, 4245 shellUi. Backend coverage includes held writes, rollback, containing-write acceptance, lost reply, replay, concurrent settings, cancellation, explicit retry, duplicate/legacy fallback, receipt pruning/mutation and invalid M4A/form rejection. The new UI actor exercises review, queued cancellation, Retry and basic login in both theme configurations. It preserves the same dialog and destination through binding, leaves the hidden owner hidden and observes zero preview creation. These are owned native fixtures, not activated browser tests.

All 336 declared production inputs, 42 core object hashes, resource and five native products verify. Recompile the five affected core units (FileWorkflows, Transfer, DashManifest, Bridge, CaptureAdmission); retain the other 37 object hashes. Actual quoted dependencies of all six actors verify, and all final UI declared inputs match. Nine protected installed-file hashes and four retained browser input pins remain unchanged. All product version tuples are 10,81,0,0. [Tracked detailed evidence](validation/direct-audio-admission-10.81/results.json).

The build initially refused an incomplete inherited source manifest; the builder now explicitly extends it with recompiled core closures. An initial core compile error and a failing basic-login caption fixture were corrected before the final runs. The retained failed reports remain distinct from passing evidence.

## Build and next work

Native **10.81**, both extension source manifests **0.74.45**. Browser JavaScript remains unchanged. Shared assets/tools remain junctions; no FFmpeg copies, installer, installation, browser activation, Git publication or release are included.

Ordinary protocol 1/2 GET/POST and existing-record admission remain separate work. Audit receipt cleanup in the older detached media path next. Installed dialog timing, exact pre-Start/final bytes, prefetch reuse and complete media across qualities/containers remain open. The retained 10.79 finishing observer needs current-source rebinding before any new trace; kernel attribution and paired IDM finishing/total-time comparisons are still unverified. See the [ordered backlog](parity-current-10.69.md).
