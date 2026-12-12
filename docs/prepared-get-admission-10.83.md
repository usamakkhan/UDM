# Early File Info for prepared ordinary GET captures — 10.83

## Reproduced gap

`commitBrowserCapture` held the model lock through the final job/receipt save. Unlike protocol 3 media, an ordinary protocol 2 GET had no immutable pending File Info delivery. The retained 10.82 held-write baseline reaches one accepted job but fails its early-view assertion. This identifies the code path; it is not an installed browser or IDM latency measurement.

## Implementation

For a new pure-append GET, prepare an immutable File Info view and an exact prepared-to-accepted receipt reservation. Restore tentative jobs/state and the pre-existing refresh intent before unlocking. Deliver the view outside the model lock, then persist through the existing containing-write proof. Readers see the saved protected preparation, not a tentative accepted job. Start cannot apply a decision or initiate a transfer until binding proves acceptance.

The reservation requires the exact expected protected preparation. A missing, released or changed receipt rejects its overlay; a matching accepted receipt makes repeat overlays idempotent. Protect a digest of the prepared download/context as the accepted receipt fingerprint. File Info carries its protocol independently of display data; binding checks that protocol, fingerprint, saved presentation and immutable request selection.

The production browser pipe posts the same owned pending window and provides a joined explicit retry handler. Status and release report uncertainty while the preparation has an active admission owner. Cancellation joins that owner before removing only an unconfirmed accepted offer, or durably releases the exact rejected preparation so a late commit cannot recreate it. Existing media cancellation uses a compatibility wrapper with its protocol fixed to 3. Retry, queued-action draft freezing, advanced/login readiness and main-window activation policies remain intact.

Detachment requires an awaiting-confirmation append with unchanged previous receipts and non-receipt state. POST, refresh, existing/duplicate outcomes, transaction side effects, queued-without-confirmation and legacy outer-lock callers retain the complete synchronous transaction. Browser cancellation acknowledgement remains required before the commit command; this change does not replay requests or add speculative HTTP work.

## Qualification

**999 assertions pass:** 86 preparedGet, 24 cleanup, 25 directAudio, 78 detachedMedia, 92 reservation, 55 registry, 188 binding, 96 preparedUi, 96 audioUi, 259 pendingUi. The new backend covers held writes/readers, same-token replay, containing-write acceptance despite an original writer failure, status/release ownership, rollback, explicit retry, lost acknowledgement, joined cancellation and late-commit barriers. Retained transaction checks cover protected POST bodies/restart, duplicate/replacement and numbered destination behavior.

An isolated real production pipe prepares without a window, publishes its provisional GET outside the model lock, rejects an injected save failure, retries through its actual handler, then cancels through the inbox worker. A second normal handoff posts/accepts one identity, requests one presentation and zero main-window activation callbacks, then cancels without leaving a job. Its private instance tag and catalog isolate it from installed apps. This validates callbacks and ownership, not host foreground timing.

The new native dialog actor covers review, queued cancellation, Retry and basic login in both theme configurations. It preserves the edited destination and same window through acceptance, waits for actual advanced-control readiness, leaves its owner hidden and observes no preview creation. Existing audio and pending media UI run against the same core cohort.

All 379 declared production inputs, 42 core object hashes, resource, five products and actual quoted dependencies of ten actors verify. Every final UI declared input matches. Recompile 24 affected core units; reuse 18 other objects by verified hash. Nine protected installed-file hashes and four retained browser input pins are unchanged. Product version tuples are 10,83,0,0. [Detailed evidence](validation/prepared-get-admission-10.83/results.json).

An intermediate 10.83 expected-receipt condition incorrectly treated a null existing media row as its absent optional preparation. A focused negative fixture reproduced the regression. The corrected condition rejects it before mutation; its three affected core units, all final actors and all products were rebuilt and qualified again. The failed intermediate report remains distinct from final passing evidence; no intermediate installation occurred.

## Build and next work

Native **10.83**, both extension source manifests **0.74.47**. Browser JavaScript is unchanged. Tools/assets remain shared junctions. No installer, installation, browser activation, Git publication, elevated recording or release is included.

Next extend owned presentation to prepared POST and existing-record/refresh cases with explicit non-replay and replacement ownership. Ordinary protocol 1 direct capture also remains synchronous. Qualify actual installed browser latency, main-window foreground behavior, exact pre-Start/final bytes, prefetch reuse and complete media across qualities/containers. Rebind the retained 10.79 observer before current-source recording; kernel writeback attribution and paired IDM finishing/total-background comparisons remain open. See the [ordered backlog](parity-current-10.69.md).
