# Automatic pending-replacement refresh — 11.3

December 9, 2026. Native **11.3**, Chromium and Firefox source manifests **0.74.67**. This candidate extends conditional address-proposal persistence to pending file replacements. All five native programs build with resource tuple 11.3.0.0 and display version 11.3. No installation, installer, extension activation or release is included.

## Owning source and behavior

An explicitly chosen Replace can retain the completed original file while a separate pending job owns staged replacement bytes. Its ReplacementOf dependency, ReplacementHash original-file proof and PreviousPath backup location must survive address refresh. [10.97](replacement-review-refresh-10.97.md) qualified explicit captured-link Review for these targets, but automatic matching ordinary and media proposals still excluded them from detached persistence.

CaptureAdmission.cpp now admits an otherwise eligible pending replacement to the existing ordinary protocol-two or media protocol-three proposal path. CatalogAdmissionReservation compares the complete existingCaptureTarget key for both ordinary and replacement targets. ExistingCaptureTarget.hpp already binds ReplacementOf, ReplacementHash and PreviousPath alongside destination, original request/session, restart attempt, media quality and child identities. The change removes the blanket replacement exclusion while retaining that exact comparison and every other eligibility check, including the OriginalResponse exclusion.

A proposal owns a protected captured request, target binding, proposed address and accepted receipt. It owns neither the original file nor a new download. During detached persistence the visible job retains its previous proposal, streams and progress. An immutable pending refresh view can be displayed, while an accepted presentation is withheld until durability is proved.

A containing catalog writer overlays only the proposed field and receipt if the exact target and previous proposal still match. Changes to replacement dependency/hash/backup, request, completion or membership produce retained review with the protected capture. Newer progress and notes remain current. If the originating writer fails after another writer proves publication, that independent proof still permits acceptance. Unproved failure preserves the exact preparation for explicit retry.

Success and explicit Apply use the canonical ordinary/media refresh routines and retain all replacement publication guards. Token cancellation acknowledges only that presentation; it cannot pause, remove, restart or overwrite either job. A newer matching proposal retires only the exact older presentation values, and cancelling an older token cannot discard the newer one.

This concerns address proposals for a pending replacement. Duplicate-policy automatic restart/overwrite, original-response admission and legacy protocol-one persistence retain their separate workflows.

## Qualification

**3,184 focused native assertions pass:** 1,062 automatic replacement proposal checks, 43 proposal-reservation controls, 1,113 explicit replacement Review regressions, 118 media-proposal checks, 48 media-kind checks, 89 ordinary pending-refresh task checks, 316 media pending-refresh task checks and 395 canonical replacement-commit controls. Eight browser receipt cases and build-script parsing pass. All 396 production input pins, 42 core objects, eight focused actors and five product hashes/resources were verified. Five previous products and all 91 installed-file pins remain unchanged. The browser source manifests differ from 0.74.66 only in version.

[Sanitized results](validation/replacement-automatic-refresh-11.3/results.json) include a 72-case matrix: ordinary links, HLS, DASH, direct video, SABR video and SABR audio, each with actual flushed-file blocking, unproved failure/retry, containing-write proof, progress, original-hash change, backup change, dependency change, request change, completion, removal, cancellation and sequential proposals.

The fixture creates the replacement through canonical duplicate resolution. It checks model availability under held persistence, both jobs and refresh routing before acceptance, an immutable pending view without accepted presentation, exact original/staged file hashes, absence of premature backups, protected route restoration, Apply, token-only cancellation, supersession and catalog restart. It performs no media network transfer and is not a claim of complete video decoding or installed browser parity. Existing ordinary/media proposal, explicit replacement Review, pending-refresh task and replacement-commit fixtures are separate regressions.

Build native/build.ps1 with an absolute OutputRoot, -BackendTestsOnly -OmitDebugSymbols and BackendTestNames ReplacementAutomaticRefreshTests. The registered case receives a fresh private directory. Shared tools/assets are linked; FFmpeg is not copied.

## Legacy protocol-one audit and next execution boundary

The current path is Manager::receive → receiveCapture in CaptureReceipts.hpp → nested Manager::receive → ordinary Bridge.cpp admission. receiveCapture keeps a recursive catalog lock across a durable pending receipt, ordinary job/proposal admission and a durable accepted receipt. A failure after pending reservation remains uncertain. reconcileCapture can durably release a missing recent token, and releaseLegacyCapture requires an explicit confirmed recovery decision. These are ownership barriers between browser and desktop.

The next design must address these steps in order:

1. Give the legacy operation a distinct registered receipt lifetime before releasing the model. A concurrent Add, reconciliation, manual release or shutdown must observe the same token owner. Do not derive permission to retry from a busy operation or an absent transient job.
2. Persist the pending barrier with a conditional receipt-only overlay. Preserve concurrent tokens and catalog edits; never install an old BrowserCaptures snapshot after unlocked IO. Prove that browser release cannot race ahead of a pending desktop owner.
3. Capture the legacy request and duplicate/refresh disposition immutably. Keep its current uncertainty semantics after process loss: legacy requests lack the retained prepared-request handshake, so a restart cannot silently replay them.
4. Add an explicit legacy admission mode to the transaction proof instead of labelling an old pending receipt as a protocol-two preparation. Append, existing reuse, refresh proposal and automatic restart need independent eligibility/rollback ownership. Direct nested callers retain synchronous behavior until audited.
5. Bind and publish the terminal receipt to the exact accepted job without undoing newer controls, history removal, requests or receipt decisions. Lost acknowledgement must reconcile accepted ownership without another body request. Existing old accepted rows without fingerprints need a documented migration/replay policy.
6. Qualify real competing Add/reconcile/release, failed pending/terminal writes, containing publications, request mismatch, job removal, normal shutdown and abrupt process loss at every barrier. Only then integrate early File Info presentation, retry/cancel and native/browser lifecycle tests.
7. Verify the installed extension/host and complete file workflow separately. Preserve the ordered total/finishing/background-IO and exact-size media matrix; these native metadata fixtures cannot close those gates.

Abrupt process/storage-loss coverage specific to automatic pending replacements also remains open. Existing normal-restart, containing-proof and explicit replacement Review results are evidence for their stated scopes only.
