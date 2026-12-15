# Native proposed-catalog file observation - 12.21

Release **UDM 12.21 / Chromium and Firefox 0.75.85**. All five production programs are built. **477 current checks pass**: 420 focused native assertions and 57 actual native-host assertions, with four real process-exit cuts. Verify 470 production pins, 42 Core objects, exact actor/product inputs and 91 unchanged installed hashes. [Qualification](validation/enclosing-restart-observation-12.21/results.json). This follows the exact serializer image and final input fences in [12.20](enclosing-restart-image-12.20.md).

## Genuine observation, separate from acceptance

EnclosingRestartCatalogObservation accepts only a genuine live native serializer image from its actual enclosing scope. Independently pin the admitted physical directory and create one exclusive regular file relative to that pinned directory with FILE_CREATE and DELETE_ON_CLOSE armed at creation. Use a temporary-file hint. Write the exact serialized image, read every byte back through the same original handle, verify actual length and compare the native full-ID/volume/length/SHA256 fingerprint with the image bytes. No pathname reopen, copied fingerprint or invented file identity substitutes for that object.

This is an observation, not durability. It does not flush the private file or publish it as the primary catalog. The optional write/readback has bounded synchronous cost and is not automatically activated for ordinary downloads. The kernel removes the object when its last handle closes, including process termination; no prefix cleanup or unknown-file deletion is used.

Bind decisions through the existing RestartDecisionSnapshot parser and routing checks using the actual final head creator retained by the scope. Only a selected final head can bind a proposed decision; an atomic intermediate generation cannot acquire a fictitious independent acknowledgement. A captured decision remains data, not a containing lease or adoption/deletion capability.

## Slot and lifetime

Each image has one observation slot. Failed capture releases that slot for a same-frame retry; successful capture consumes it even after the observation is released. Reject reentrant capture and close the slot before snapshot-prepared and the writer gate. Existing observations may perform their readonly decision checks while their original frame remains valid. Recheck the native image and source scope around each observer boundary.

Wrong Managers, wrong threads, changed source/model inputs and expired frames refuse. Keep the actual native handle private, with no exposed write, namespace claim, publication or retirement method. The internal RecoveryJournal representation has no claim or retirement permission. The two new friendships are limited to this native observation family; Manager layout and persisted contracts are unchanged.

## Build capacity

Compiler objects and small fixtures use the separate C: development directory; the large App compiler object remains on D:. Preserve all earlier artifacts. The Core-object reserve is 96 MiB, based on the largest verified earlier Core object (about 23 MiB) plus at least 64 MiB headroom. The D: reserve is 224 MiB, based on the earlier App object (about 85 MiB) plus 128 MiB headroom, rounded upward. Products keep their separate 80 MiB reserve and fixtures 64 MiB. This is explicit two-volume capacity planning; no prior cleanup rejection is retried.

## Remaining integration

The existing ordinary immutable admission still needs native acceptance preparation/enrollment, complete co-created-generation and multi-head semantics, acknowledgement-aware transfer, saved-BEFORE/retired-parent capture, consuming adoption/retirement and migration of all sixteen callers. This file observation alone does not close that durable-acceptance witness or enable higher-format defaults/conversion. Installed UI/browser acceptance and IDM timing remain unverified.

The subsequent explicit request authorizes pushing to main and publishing this release. Publication does not install it. See [cumulative changelog](changelog-12.18-to-12.21.md).

## Preserved initial failure

The initial observation suite stopped before its first assertion because physical-directory ownership inspection lacked READ_CONTROL on its parent handle. Preserve that report and exact header in the tracked evidence. Add the required access right, rebuild Core, then compile/rerun in a fresh fixture root; all final checks above use the corrected source. A runner retry initially encountered an already-existing fixture root; the final run used a fresh directory. Neither unsuccessful attempt is included in the passing total.
