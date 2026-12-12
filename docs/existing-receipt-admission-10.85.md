# Receipt-only acceptance for existing downloads — 10.85

## Reproduced gap

10.84 retained a synchronous commit for an ordinary prepared capture that reused a job under the Existing policy. Its held-write fixture returns the correct original accepted identity, then fails the responsive-model/detached assertion. The separate [10.84 UI probe and architecture](existing-refresh-handoff-architecture-10.84.md) remain retained evidence for their own cohort; they are not a new 10.85 timing result.

## Implementation

Introduce explicit `AppendOwned` and `ExistingReuse` reservation dispositions. Existing reuse owns a projected request/destination/restart key and a receipt transition, not a full job snapshot. Progress, segments, size, status, speed and attempt-time changes are excluded from that key. The key includes protected request/header/session/proxy identities and lexically normalized destination; request/path/restart changes remain significant. No target key or plaintext URL is added to a receipt: persist a protected target digest.

For a pure ordinary Existing-policy reuse, restore live jobs/settings before releasing the model. Stage only a private presentation marker in its still-prepared receipt. Pending presentation readers require accepted status, so this marker cannot open an unaccepted window. Every persistence overlay replaces the exact preparation with accepted receipt metadata and preserves the current Downloads array. It cannot append, replace or resurrect the original job, and does not reserve the original output as a new destination.

Canonical Pause, Resume, Remove and address-edit saves already clear capture presentations for the original ID. Clearing this staged marker therefore cancels the older automatic route. The reservation accepts the capture without reintroducing that presentation, preserving the newer job state or removal. A successful containing write can prove acceptance even if the initial writer fails. If every writer fails, remove only the exact transient marker and restore the retryable preparation.

Property edits and automatic cookie/session persistence can change request identity without clearing presentation metadata. Their saves must remain valid. Snapshot overlay and live receipt installation both revalidate the current target and retire a stale automatic route, while preserving the changed or removed original. A receipt-only capture is accepted history, not permission to resume a changed request. The target key is captured from the bridge's already-validated known duplicate; no additional duplicate scan/decryption pass is introduced. Manager-scoped, nested and masked observation tests verify that the private callback does not leak.

Cancellation has an explicit receipt-only branch: resolve its owner, then retire only that capture's presentation or save its failed-preparation release barrier. It never ends original prefetch, pauses, resets or removes the existing job. Newer presentation tokens stay pending. Protected target binding is checked before restoring a still-pending existing route; a stale request is refused rather than overwritten or resumed.

This path deliberately produces no provisional new-download File Info view. Existing completion/progress routing remains in place after acceptance. Awaiting-confirmation targets, original-response ownership, pending replacement, refresh and other protocols retain their existing path. The ordinary Existing-policy path does not by itself complete the remaining UI-worker or refresh-proposal work.

## Qualification

**1,239 assertions pass:** 62 existingReuse, 33 targetIdentity, 42 preparedPost, 85 preparedGet, 24 cleanup, 25 directAudio, 78 detachedMedia, 92 reservation, 55 registry, 188 binding, 104 postUi, 96 preparedUi, 96 audioUi, 259 pendingUi. New integration coverage includes held writes/readers, controlled progress/segment/speed edits, containing-write success with original-writer failure, canonical Pause/Resume/Remove/address/property edits and session persistence, rollback/retry, joined accepted/rejected cancellation, newer-token preservation, lost reply, target-binding refusal and native restart with retained/removed history. Unit coverage distinguishes receipt-only versus append ownership, immutable identity versus progress, conditional route retirement, malformed preparations and no snapshot mutation on refusal.

The new interleavings use owned catalogs and controlled model edits; they are not a real active-download performance measurement. Existing POST/GET/media, rollback/registry/binding, full 8 KiB single-POST transfer and four native-dialog suites run against the current core cohort. [Detailed evidence](validation/existing-receipt-admission-10.85/results.json) keeps the initial baseline and the expanded final actor scope separate.

All 380 production input pins, 42 core object hashes, resource, five products and actual quoted dependencies of fourteen actors verify. Every final UI declared input matches. Recompiled core units: Core, FileWorkflows, Transfer, DashManifest, Bridge, CaptureAdmission; 36 other objects are reused by verified hash. All product tuples are 10,85,0,0. Nine protected installed-file hashes and four retained browser input pins are unchanged.

## Build and next work

Native **10.85**, both extension source manifests **0.74.49**. JavaScript is unchanged. Shared assets/tools remain junctions. No installer, installation, browser activation, Git publication, kernel recorder or IDM comparison is included.

Next move accepted existing/refresh route preparation, duplicate context and Existing-policy resume off the UI thread; retain modal, close and acknowledgement ownership. Then implement conditional refresh-proposal acceptance and early typed existing/refresh presentation. The retained synchronous UI helper remains an open source gap. Complete protocol 1 and installed exact-size/prefetch/foreground/finishing acceptance separately. See [E2–E8 architecture](existing-refresh-handoff-architecture-10.84.md) and the [ordered backlog](parity-current-10.69.md).

Release gate: target restoration currently computes its request binding in that synchronous helper, including potentially large protected form data. Move this work to the owned route worker and qualify large-form input-to-paint before presenting this candidate as an installed responsiveness improvement. Source/backend qualification does not close that gate.

The worker must also classify obsolete versus valid newer tokens in a grouped offer. The current late-binding check can only refuse a stale restored group; it does not yet provide an owned review/retirement flow for a property/session change after acceptance. Keep that user-facing recovery gate open rather than treating receipt-only acceptance as complete existing-download parity.
