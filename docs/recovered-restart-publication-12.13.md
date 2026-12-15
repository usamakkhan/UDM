# Recovered original acceptance publication — 12.13

UDM **12.13**, Chromium/Firefox **0.75.77**. This milestone adds a separate publication capability for an actual original acceptance reopened after process loss. It builds on 12.11/12.12 read-only artifact qualification. Release packaging is documented separately; this record describes the native implementation and its qualification.

## Problem and authority boundary

12.10 could finish publication only while its original live writer owner remained available. 12.12 could independently reopen and pin an exact saved acceptance and complete source chain, but deliberately offered no way to publish a surviving stage. Reconstructing a creator from saved JSON or borrowing an unrelated live catalog acknowledgement would grant authority that the reopened data did not possess.

`RecoveredRestartPublication` accepts only a real `ReopenedRestartAcceptance`. Its constructors and the underlying journal transition remain private. Preparation independently checks the Manager's admitted physical root, actual current containing catalog, exact root origin, attempt and descriptor. Every original source remains pinned and body-free. This is historical acceptance publication, not adoption by a current job generation, a source creator, a catalog rewrite or a cleanup right.

## Preparation and ownership transfer

Allocate the coordinator and shared ownership control block before transferring any input handle. Capture the input pointer and exact descriptor, run the optional cancellation checkpoint, then verify the input still exists, is pinned and is unchanged before borrowing fields. Revalidate the actual root again. A callback that destroys the caller's input therefore refuses safely instead of dereferencing freed storage.

Open the ordinary acceptance directory and compare its full physical identity with the already qualified parent. Build a private bridge with `ReOpenFile` on the exact pinned original object, retaining its immutable volume/file ID, length and fingerprint. Allocate paths, fingerprint and native publisher before the final nonthrowing pin transfer. A preparation failure leaves the caller's original capability intact unless the caller itself explicitly abandoned it. No arbitrary path is used to reconstruct an original writer.

For an already published final acceptance, retain the original stable read pin and return Pinned. Ordinary repeated publication is idempotent after reauthorization. A recovered stage starts Prepared.

## Native transition and exact-object checks

Retain the original bridge before retiring only this coordinator's stable acceptance read pin. Other independent read pins remain intact and correctly block a DELETE claim. Run cancellation and actual root/catalog revalidation after retiring the local read pin. Reopen the held original object with DELETE access and read-only sharing, excluding competing namespace deletion while the claim is held.

Inspect the actual stage name without following a leaf reparse point. Require a regular file with the same full physical file ID and raw length as the held original. Rename through the held original parent with native replacement disabled. Reauthorize immediately before the native rename. Equal-byte successors and foreign destinations never become the original and are never overwritten.

On precommit refusal, retire the temporary DELETE claim while retaining the original bridge. This permits restoration of the same original stage name and safe same-owner retry. On successful rename, record Published before notifying observers. Close the rename handle, then independently bind a stable final-name read pin against the exact held original fingerprint. Record Pinned before notifying observers. The generic public `RecoveryJournal::Prepared::publish` contract remains one-shot.

## Cancellation, lost replies and lifetime

Cancellation is checked before commit. A cancellation raised after the rename cannot invent rollback; final binding reports the actual committed state. Exceptions after rename retain the original bridge and real phase so a retry completes binding without another rename. Foreign final-name successors are preserved; restoration of the exact original permits continuation. Allocation failures while binding retain the original object and publication state.

An atomic operation guard refuses concurrent publication before waiting for the model lock. The executing method retains a shared reference to itself, so observer-driven destruction of the caller's last reference cannot destroy an in-progress coordinator. The operation guard and model lock retire before the last execution reference. No join occurs inside the model lock.

Reopening and publication perform bounded synchronous catalog/namespace IO under that lock. No HTTP request, worker, UI timer, pacing delay, background file deletion or automatic retry loop is introduced. Off-lock execution still requires explicit current-consumer and ownership fencing.

## Qualification and evidence

**1,500 focused assertions pass**: 1,404 across nineteen native suites, 39 in the separate root process-loss probe, and 57 actual native-host checks. The new recovered-publication suite passes **114** assertions. Its actual stage/final fixtures cover chains of 1, 2, 8 and 128 originals; exact IDs/bytes/timestamps; ownership transfer; unchanged catalog/source records; independent readers; collisions; stage/final equal-byte successors; root changes; stopped Managers; cancellation; four reply-loss boundaries; concurrency; caller/input abandonment; thirteen allocation budgets; and six actual child exits with code 197. Those child exits do not unwind the native stack. They are not power-failure tests.

All eighteen overlapping 12.12 assertion sequences match exactly, including the 144-check generic staging suite. Previous root/reopening/busy-publication child cases remain separately reported rather than double-counted as new cases. Five production programs report **12.13.0.0**. Verify 460 production source pins, 42 Core objects, program/test input closures, resource hashes, 459 prior source pins through unchanged inputs or six exact archived changes, eighteen prior actors, five prior programs and 91 unchanged installed hashes.

Track raw reconstruction patches and the separate process-loss probe source with exact-byte Git attributes. Sanitize local paths and user SIDs from the [qualification record](validation/recovered-restart-publication-12.13/results.json). The source pin guard stopped the initial test launch after a reviewed coordinator update; refresh the prepared pin set before compiling the final actor. No stale actor is counted. A lossless second compression pass covered nine inactive historical compiler objects, preserving hashes/identities/timestamps; no file deletion or runtime fixture compression occurred.

## Remaining execution gates

1. Independently qualify and require every ancestor's catalog-bound preparation and final acceptance before any source retirement. A head acceptance with a complete chain alone is insufficient.
2. Define durable resolved/retired ancestry, tombstones and bounded safe pruning. Missing files confer no authority.
3. Connect normal immutable producers and all current-consumer/adoption lifetimes, including cancellation, rollback, ownership transfer and outside-lock joins. Default new roots remain format four and existing-root conversion remains disabled.
4. Optimize typed catalog reuse and off-lock work only after those fences are explicit.
5. Run broad installed browser/UI/accessibility and paired IDM performance acceptance. These focused results establish neither complete IDM parity nor installed end-to-end behavior.
