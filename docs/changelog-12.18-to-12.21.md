# UDM 12.18 to 12.21 — detailed cumulative changelog

Desktop **12.21**; Chromium and Firefox **0.75.85**. This release includes the previously unpublished 12.19, 12.20 and 12.21 work. It builds on release v12.18, commit `749e48ab2b43e1bd1d570c6b26a9eddb9f6736db`.

## Scope and user-visible behavior

This release strengthens native restart ownership and catalog consistency. It does not enable a new catalog format for ordinary roots, change extension scripts or permissions, or establish faster dialogs/downloads than IDM. Existing format-four roots retain their behavior. Publication does not install the release on the PC.

## 12.19 / browser 0.75.83: capture original ownership before mutation

- Capture the actual original Job and its nested native pointer graph before creating a replacement restart source.
- Bind the before-owner to its original Manager, physical routing context, thread and live enclosing frame.
- Record original raw data digests as well as pointer identity, so an equal-JSON substitute cannot impersonate the original object.
- Bind the actual operation body fingerprint and length to the genuine CreatedRestartDraft rather than accepting caller metadata as ownership.
- Transfer creator and guard ownership only after validation and reservation succeed.
- Extend the actual duplicate-restart rollback boundary across source creation and callbacks; recheck callback effects before mutation/publication.
- Retain source ownership through preparation and preserve caller rollback, original catalog bytes and partial-file bytes on refusal.
- Preserve the legacy format-four fast path without adding the new capture allocations, graph hashes or callbacks.
- Register RestartBeforeOwnershipTests; retain source provenance and the initial missing-helper fixture failure with its unchanged-actor successful rerun.
- Qualified at that development milestone: five 12.19.0.0 programs, 468 source pins, 42 Core objects and 875 focused native/host assertions. These are historical milestone results, not additional independent current-release checks.

## 12.20 / browser 0.75.84: own the exact enclosing serializer image

- Freeze the actual bounded serializer string after native restart admission, duplicate handling and proof overlays.
- Pass the same immutable bytes to the actual atomic catalog writer; do not serialize a second proposed catalog or add a preliminary primary save.
- Restrict image enrollment to the genuine enclosing native owner; provide no generic JSON/string constructor.
- Validate final producer and child identities, job metadata, root metadata/routing, top-level membership/order, final heads and removed candidates.
- Bind validation to the actual Manager, root, thread and live frame. Retained bytes remain readable after scope expiry but cannot authorize another operation.
- Refuse reentrant saves before allocating another writer sequence.
- Validate after image-frozen and snapshot-prepared callbacks and every pre-publication atomic-write boundary, without acquiring the Manager mutex under the writer gate.
- Preserve acknowledged lost-reply outcomes rather than throwing post-acknowledgement validation into rollback.
- Keep ordinary checkpoint text moves and ordinary/default-root saves outside image capture. An active retained image incurs a bounded checkpoint-text copy.
- Reproduce the actual 12.19 late equal-JSON producer-swap defect: the old call accepted a displaced object and wrote once. The corrected code refuses before writing and restores the original producer, catalog and partial.
- Expand the production pin inventory over inherited C/C++ source closures after finding a newly introduced serializer header missing from the inherited inventory; rebuild affected units and rerun qualification.
- Register EnclosingRestartCatalogImageTests. Final historical qualification: five 12.20.0.0 programs, 469 pins, 42 Core objects, 510 focused native/host assertions, and 91 unchanged installed hashes.
- Preserve graph-only and root-fenced intermediate evidence without counting repeat runs as distinct current results.

## 12.21 / browser 0.75.85: genuine proposed-catalog file observation

- Add EnclosingRestartCatalogObservation, constructible only from the genuine live native serializer image in its actual enclosing scope.
- Pin and verify the admitted physical parent directory, including its ownership/security information; request READ_CONTROL explicitly for that check.
- Create one exclusive native regular file relative to the held parent handle with FILE_CREATE and DELETE_ON_CLOSE armed at creation.
- Write the exact proposed bytes in bounded chunks, read them back through the same original handle, and verify length, SHA-256, volume and full native file identity.
- Keep the handle private and expose no mutating, namespace-claim, publication or retirement method. Internal RecoveryJournal claim/retirement permissions remain disabled.
- Bind the existing RestartDecisionSnapshot parser to the actual selected final head and genuine retained creator. Atomic intermediate generations cannot obtain invented independent acknowledgements.
- Permit one successful observation per image. Failed capture releases its slot for a same-frame retry; reentrant capture refuses. Close unused slots before snapshot-prepared/the writer gate.
- Recheck native source/image ownership around every observer boundary. Reject wrong Manager/thread, changed input and expired frames.
- Use temporary-file hints and kernel handle cleanup on normal close, failure and process exit. Preserve similarly named foreign files; do not scan/delete by filename prefix.
- Do not flush the temporary observation or represent it as durable acceptance. Observation is optional and is not automatically added to ordinary downloads.
- Register EnclosingRestartCatalogObservationTests, including actual child-process exits at create, write, readback and ready boundaries.
- Preserve the initial access-rights test failure and its correction rather than counting failed runs as successful qualification.

## Build, provenance and disk use

The release uses matching native application, native host, monitor, setup helper and automation versions. Both extension manifests advance together; browser implementation scripts and permissions remain unchanged since v12.18. Current validation and payload hashes are recorded separately under docs/validation.

Large App compilation and packaging use D:; small fixtures and matching products use C:. Measured allocation units are 128 KiB on D: and 4 KiB on C:, explaining why small fixtures were placed on C:. The earlier 12.20 work recovered about 203 MiB through lossless compression of selected inactive static files, with identity/hash/timestamp checks and zero deletions. Automatic approval review rejected fixture deletion as “blocked by policy”; it was not retried.

## Explicit remaining gaps and execution order

1. Complete native acceptance preparation/enrollment in the actual containing writer, using genuine proposed-file observations rather than fabricated file identities.
2. Define complete co-created intermediate-generation and multiple-head semantics independently from acknowledged ancestors.
3. Resolve acknowledgement-aware transfer and lost replies before choosing rollback or publication recovery.
4. Finish saved-BEFORE and retired-parent capture bridges, consuming adoption/retirement scopes and all sixteen caller-family migrations.
5. Add bounded provenance pruning and qualify activation/conversion before enabling higher-format defaults.
6. Run installed desktop/browser acceptance and paired IDM timing including final background work. No new installed/UI/browser/IDM parity result is claimed here.

The real ordinary format-seven duplicate-admission audit remains a separately failing durable-acceptance witness; source/partials are preserved, but complete acceptance binding is still missing. Passing unit/native-host checks must not be interpreted as completion of that gate or full IDM parity.

## Implementation and evidence links

- [12.19 ownership implementation](native-restart-before-12.19.md)
- [12.20 serializer image implementation](enclosing-restart-image-12.20.md)
- [12.21 proposed file observation](enclosing-restart-observation-12.21.md)
- [12.19 qualification](validation/native-restart-before-12.19/results.json)
- [12.20 qualification](validation/enclosing-restart-image-12.20/results.json)
- [Current 12.21 qualification](validation/enclosing-restart-observation-12.21/results.json)
- [Release payload and artifact hashes](validation/release-12.21/package.json)

## Final release qualification

The current 12.21 build passes **477 checks**: 42 proposed-observation, 171 serializer-image, 79 decision-snapshot, 85 recovery-journal, 43 catalog-boundary, and 57 actual native-host assertions. Four child-process exits exercise kernel cleanup. All five programs report 12.21; 470 production pins, 42 Core objects, resource bytes, actor/product inputs, preserved prior outputs and 91 installed hashes were verified. The separate durable-acceptance witness still fails and is excluded from 477. Historical 12.19/12.20 counts above are not added to this current total.

The fresh Windows setup is 61,459,668 bytes, SHA-256 `0a1cb71b53893e6f4b5395f62b65e2a6405de6bdc0b13b275dc20f291ab0dbd0`. The compiler signature is valid; the setup is unsigned. Unchanged network/media payload hashes match the recorded prior package. Browser archive contents were read back and matched their source files. Installer lifecycle tests were not repeated for this release; installer implementation is unchanged.
