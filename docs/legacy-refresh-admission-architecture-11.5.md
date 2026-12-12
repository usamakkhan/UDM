# Legacy ordinary-refresh admission: measured gaps and implementation order

December 9, 2026. Diagnostic follow-up on **UDM 11.5 / browser sources 0.74.69**. Runtime and installed files are unchanged. This is a reproduced deficiency and an execution design, not a completed performance fix.

Implementation follow-up: [11.6](legacy-refresh-capture-11.6.md) explicitly adopts the existing protocol-2 native engine for eligible legacy transport, with a separate protected transport fingerprint. It therefore avoids broadening historical protocol-1 formats or duplicating native UI dispatch. Its current qualification and remaining gates supersede the historical proposed implementation choices below; the 11.5 diagnostic evidence remains unchanged.

## What the current source actually does

`BrowserSettings.hpp` advertises `captureTransaction: 1`. The current extension's automatic-download handler in `background.js` consequently selects protocol 2; `capture-recovery.js` prepares a protected request, confirms browser cancellation, then commits it. Legacy protocol 1 is compatibility/recovery scope. The observations below must not be presented as the cause of every current-extension delay.

In protocol 1, the browser normally retains a paused response until native acceptance; its recovery journal does not persist request credentials. A native success allows browser cancellation. This differs materially from the protocol-2 order. An implementation must inspect the actual browser record instead of assuming every legacy request has already canceled the response.

`Manager::receiveLegacyBrowserCapture` publishes its opaque pending barrier outside the model, but an armed address refresh takes `acceptSynchronously`. `Manager::receive` then calls `captureAddressRefresh`, which saves the basic proposal, augments that proposal with browser session/proxy context and saves again. The legacy wrapper finally saves the accepted receipt. All three final saves run with the wrapper's outer model lock held.

The [owned probe](../benchmarks/speed/legacy_refresh_admission_probe.cpp) holds the real final temporary-file flush boundary. It tests plain GET and GET with synthetic browser session and an explicit direct proxy route. Modern refresh and legacy Existing-policy reuse are controls against the same production core cohort.

| Route | Model available at held flush | Final primary snapshots / temporary flushes | Catalog reader completed before release |
| --- | --- | --- | --- |
| Legacy armed refresh, plain | No | 3 / 3 | No |
| Legacy armed refresh, browser context | No | 3 / 3 | No |
| Modern refresh, both request variants | Yes | 1 / 1 each | Yes |
| Legacy Existing-policy reuse, both variants | Yes | 1 / 1 each | Yes |

The legacy pending barrier is excluded from these final-publication counts. A snapshot/flush count is not a count of every filesystem operation or background write. The synthetic reader wait is about 444–446 ms in the final diagnostic cohort, caused by an injected roughly 413 ms hold plus remaining work. Controls complete their reader before release. These are causal lock-boundary observations, not natural disk latency or physical dialog measurements. Control gates release as soon as their readers complete, so their short hold durations are not a paired natural-speed comparison.

## Process-loss evidence changes the required fix

Four owned child exits terminate at exact publication boundaries, with normal restart of the same private catalog. All preserve the original ID, original URL and seven exact partial bytes. They expose the following current behavior:

| Exit boundary | Durable legacy receipt | Durable proposal | Captured session and proxy in proposal | Request recoverable through captured-link review | Durable refresh presentation |
| --- | --- | --- | --- | --- | --- |
| Pending barrier published | Pending | Absent | Absent | No | No |
| Basic proposal published, before augmented snapshot | Pending | Present | Absent | No | No |
| Augmented proposal published, before acceptance snapshot | Pending | Present | Present | No | No |
| Native acceptance returned | Accepted | Present | Present | No | No |

Uncertain legacy requests correctly refuse replay. Explicit legacy recovery closes the receipt without erasing the possible proposal. The probe establishes a recovery limitation, not silent corruption or a duplicate network request: no transfer is started by these attribution fixtures.

Simply unlocking around the three existing saves would expose partially published browser context and leave no retained request to review after target changes. Reusing the modern reservation without extending protocol-1 recovery would also be wrong: its conflict result contains a protected preparation that legacy opaque receipts do not have.

## Required transaction design

### 1. Define the retained legacy-refresh schema and compatibility boundary

Keep historical opaque protocol-1 receipts readable, identity-only accepted rows replayable under their existing rules, and unresolved four-field pending rows uncertain. Do not reinterpret them as modern preparation or guess a missing request.

Introduce an explicitly tagged retained ordinary-refresh variant. It needs a protected complete request and bound refresh context, with a versioned envelope and exact target/proposal identity. Keep headers, cookies, POST bodies, proxy credentials and protected session values out of presentation metadata and browser storage. Reuse existing DPAPI protection and request/session/proxy validators.

Define one helper for this variant's request identity before changing consumers: legacy replay currently binds the download object, protocol 2 binds the envelope and protocol 3 binds its media request. Review, Retry, cancellation and accepted replay must all use the same declared identity for a row. A token must never change its meaning because a different caller hashes a different object.

The richer ownership barrier must durably retain the complete request before final proposal persistence releases the model. The current four-field barrier remains the old format. Add a separate typed reservation/constructor contract for the richer format rather than relaxing validation for every protocol-1 pending row. Apply native retained-request count/byte limits across protocols, and protect retained pending/review requests from age pruning until an explicit terminal decision.

### 2. Bind refresh intent before the first unlocked publication

Validate the request and select the armed original under the model. Bind its original request/session, destination, restart/replacement dependencies, current proposal and the arm's generation. Progress and descriptions must remain mergeable; request/path/session and control changes must prevent stale installation.

The current ordinary arm consists of ID and expiry, with no separate ordinary generation. Define a generation that changes on Begin/Cancel/re-arm and on replacement of its target. An unrelated newly armed target must not adopt an older request. After restart, an accepted proposal can restore a bound presentation; an unaccepted retained request requires review rather than automatic re-arming or submission.

POST, page-only matches, OriginalResponse, active/completed jobs, media targets, pending replacement dependencies, ambiguous duplicates and expired arms require individually defined outcomes. Keep each existing canonical path until its ownership contract is implemented; do not silently classify every non-match as a new job.

### 3. Publish one conditional proposal/receipt transaction

Construct the entire validated proposal, including session and proxy augmentation, privately. Do not call canonical refresh saves as visible intermediate commits. During a deferred canonical probe, record all effects, verify only the proposal changes and restore every tentative field and routing flag on success or exception.

Use a typed proposal reservation for the exact retained barrier. Its overlay changes only the current original's proposal plus that capture's receipt. Acceptance atomically pairs the complete proposal, protected target/proposal bindings and durable refresh presentation. It must never reinstall a saved whole-job snapshot, reserve a fictitious output file, apply the URL, Resume or initiate a probe/body request.

Canonical Pause/Resume/removal, address/session/path edits, a newer proposal or an arm-generation change cause a retained Review outcome. That outcome must preserve the complete protected envelope and current original state. A containing writer may prove either accepted or review outcome; proof of the earlier pending barrier cannot prove either final result. Failed unproved final writes restore only the exact transient marker, never newer canonical choices.

Publish outside the model under discovery lifetime ownership. Resolve exact publication tickets outside the model, install live state under it, then notify readers. Close/Exit must join these owners. Conflicting mutating proposals for the same original stay exclusive; receipt-only reuse's shared-owner rule must not inadvertently allow two proposal writers.

### 4. Complete recovery and browser ownership semantics together

Extend `captureSpace`, reconciliation, explicit legacy release and transaction status deliberately for the tagged variant. Retained Review must not be released as an opaque legacy request without the explicit choice that closes its native ownership. Old extensions must see an unresolved result rather than resume a browser response while native ownership remains actionable.

Extend `pendingBrowserCaptureReviews`, `browserCaptureReview`, `resolveBrowserCaptureReview`, reservation validation and native recovery UI for the retained variant. Explicit New, Refresh and Discard must bind the displayed revision and preserve newer edits. A stale modal cannot clear a successor proposal or acknowledge its tokens.

Update the extension's durable state machine and native capability negotiation if richer results are exposed to protocol-1 callers. `capture-recovery.js` currently recognizes only accepted/released for legacy reconciliation and explicit release; its submit path treats any `ok` reply as acceptance. A bare `{ok:true,status:"review"}` is therefore insufficient. Browser cancellation, native acceptance/review and browser/native explicit recovery choices need separate durable proofs. Never store request credentials in the browser ownership journal.

### 5. Integrate the existing native refresh worker

Provide immutable display-only metadata through `PreparedRefreshView`; no synchronous catalog read or poll timer should be added to early display. `DownloadRefreshTask::matches`, Retry and Close currently handle protocol 2/3 identities and dispatch Retry to modern commit/media paths. They need an explicit retained-legacy branch and cannot simply treat protocol 1 as protocol 2.

Before proof, Apply remains unavailable. After proof, the same native dialog binds the current proposal and original. Retry resubmits only the owned persistence transaction, not the browser request or network transfer. Close acknowledges only the shown token after ownership settles. Keep the main download list hidden during browser-origin dialog presentation and qualify actual first paint/focus separately.

### 6. Replace the diagnostic oracle with product acceptance

Next implementation increment: native **11.6**, Chromium and Firefox source manifests **0.74.70**, assuming no other functional change advances them first. The current diagnostic does not increment runtime versions.

Required gates, in execution order:

1. Constructor/schema and old-format compatibility tests, malformed/oversize protected envelope rejection, native quotas and pruning.
2. Actual final-flush gate: model remains available, one complete final proposal/receipt publication, no visible intermediate proposal or accepted route.
3. Progress/notes/limits merge; Pause/Resume/removal; changed request/session/path/arm; old/new proposals; unrelated containing writes; all-writers-fail and lost-reply cases.
4. Child exits at rich barrier, final temporary flush, containing publication and live installation; raw primary bytes must pair complete context with the correct receipt. Keep the existing four observed crash states as the before-fix baseline.
5. Explicit New/Refresh/Discard, Retry and Close with actual native worker ownership, stale revision refusal and joined shutdown. No extra requests from lookups, persistence, Cancel or Retry.
6. Browser journal restart/cancellation races for old opaque rows and the new capability. Test actual Chromium/Firefox behavior independently of module fixtures.
7. Install and compare physical dialog input-to-first-paint, main-window foreground state, exact pre-Start size, actual complete file/hash and origin request count. Rebind current finishing instrumentation before paired IDM total/finishing/background-IO acceptance.

Do not declare the legacy gap complete from a nonblocking model probe alone. Current-extension live-path qualification and the larger inside-and-out parity inventory remain separate priorities in the [current execution plan](parity-current-10.69.md).

## Evidence and reproducibility

[Sanitized qualification](validation/legacy-refresh-attribution-11.5/results.json): **79 diagnostic assertions, ten cases, four real owned process exits**. The final probe's source and input hashes, 396 production inputs, 42 core hashes, five unchanged production binaries and 91 unchanged installed files are checked. `productAcceptance` is explicitly false. No UDM installer, installation, version bump, kernel recording, actual browser operation or paired IDM comparison was performed.

Compile `benchmarks/speed/legacy_refresh_admission_probe.cpp` against the pinned 11.5 core/resource cohort and run its console executable with one fresh absolute private directory. Normal mode creates only owned fixtures; `--crash` is reserved for its own bounded child processes. No FFmpeg copy, large test body or external origin is needed. The seven-byte payloads can be removed after their hashes and results have been recorded.
