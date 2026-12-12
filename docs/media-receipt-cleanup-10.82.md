# Keep detached media receipt cleanup consistent — 10.82

## Reproduced gap

The 10.81 video path pruned expired receipts in its tentative transaction, then restored the old live receipt map before releasing the model lock. Its reservation overlaid only the new job and receipt. Final live installation likewise only appended the new receipt. The owned baseline with two expired receipts delivers the early immutable File Info view but fails the live cleanup assertion. It stops there; it does not prove the full-journal case by itself.

The reader rejects more than 2,048 receipts. Restoring a full expired journal and appending one receipt could therefore leave a catalog the receipt reader refuses. Cleaning during synchronous admission alone would preserve correctness by delaying File Info; the implemented change keeps early presentation and carries cleanup through the existing background acceptance operation.

## Implementation

The immutable admission reservation now owns the exact old receipt values removed by validation. Use one receipt-merge operation for both persistence overlays and accepted live installation. Remove a retired key only if its current value equals the reservation's old value. Preserve newer presentation/cancellation/acceptance values and unrelated settings/jobs. Repeated overlays are idempotent. Validate the merged capacity before adding the reserved job to a snapshot; a rejected overlay leaves the input snapshot unchanged.

Media admission derives this cleanup from its original and validated receipt maps. Direct M4A's existing pure-append gate and synchronous cleanup fallback remain in place. Containing-write publication, rollback, same-token replay, retry and cancellation ownership continue to use the existing durability proof. No prefetch, request, final flush, file-publication or timing policy changes.

## Qualification

**618 assertions pass:** 24 cleanup, 25 directAudio, 78 detachedMedia, 81 reservation, 55 registry, 96 audioUi, 259 pendingUi. The focused actor covers two and 2,048 expired receipts, early immutable delivery, replay, restart, failed original write rollback, successful containing-write acceptance and concurrent settings/receipt changes. Reservation tests additionally reject oversized snapshots without mutation, preserve newer receipt values, accept full expired cleanup, prove idempotence and reject malformed cleanup metadata. Existing integrated reservation/registry, media and audio workflows and pending File Info UI run against the current core cohort.

All 342 declared production inputs, 42 core object hashes, the resource, five products and actual quoted dependencies of seven test actors verify. All final UI declared inputs match. Recompiled core units: Core, FileWorkflows, Transfer, DashManifest, Bridge, CaptureAdmission; 36 unchanged objects are reused by verified hash. All product version tuples are 10,82,0,0. Nine protected installed-file hashes and four retained browser pins are unchanged. [Detailed evidence](validation/media-receipt-cleanup-10.82/results.json) preserves baseline and intermediate fixture limitations separately.

## Build and next work

Native **10.82**, both extension source manifests **0.74.46**. Browser JavaScript is unchanged. Assets/tools use shared junctions. No installer, installation, browser activation, Git publication, elevated recorder or release is included.

Next address a pure-new protocol 2 ordinary GET commit, then POST and existing-record/refresh variants. `commitBrowserCapture` currently holds the model lock through its final save; its saved protected request must remain retryable until the accepted replacement is proven. The protocol 3 reservation cannot simply be reused unchanged: it requires a fingerprint and rejects an existing receipt with a different value, whereas protocol 2 must replace its exact prepared receipt. Define an immutable expected-prepared-to-accepted transition, containing-write proof and cancellation/retry ownership before enabling early presentation. Never replay a POST or begin transfer before browser cancellation and durable acceptance are proven.

Installed dialog timing, pre-Start exact bytes, prefetch reuse, complete media across qualities/containers and paired IDM completion/total-background timing remain open. Rebind the retained 10.79 observer before tracing current sources. See the [ordered backlog](parity-current-10.69.md).
