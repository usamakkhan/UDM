# UDM 11.11: retain complete staged form downloads through native admission

Native source version **11.11**; Chromium and Firefox source manifest versions **0.74.75**. This is a prerequisite to the remaining Existing/Cancel duplicate-choice migration. Those removal transactions are not migrated in this change.

## Reproduced loss

The 11.10 native control sealed a 4,194,305-byte binary form body, prepared its capture without adding a live job, then called the actual staged-body cleanup. Cleanup removed the body: the prepared receipt alone did not protect it. An accepted or reviewed browser handoff could consequently fail later with missing input. The maintained control is `benchmarks/speed/prepared_post_body_cleanup_probe.cpp`.

## Ownership from upload through publication

Receiving, Sealing and Sealed phases retain upload ownership through finish and the gap before native preparation. Creation and registration share the staging mutex; the part uses exclusive CREATE_NEW. A sealed or sealing upload rejects later chunks. Active sealing remains protected from concurrent pruning, including after its temporary file has been written and after its sealed file has been published.

Sealing verifies every original byte and SHA-256, protects the body for the Windows account, writes a new temporary file, explicitly flushes it and publishes it without replacing an existing sealed file using a write-through move. A failed pre-publication write keeps the original part retryable. A reply failure after publication retains the sealed body; exact finish retry returns its reference without another upload. This is Windows flush and process-loss coverage, not physical power-loss acceptance.

Only actual successful catalog publication acknowledges a native protected proof bound to the root, token, size, hash and exact encrypted owner. Publication reads small signature metadata and uses a nonblocking attempt to drain the ownership proof; it does not wait behind another body's chunk write. Subsequent staging operations drain queued proofs. No request bytes are copied into the catalog.

## Complete reference inventory

Cleanup retains references in live downloads, protected refresh offers and proposals, video/audio children, prepared and review protocol-2/3 envelopes, previous proposals, and immutable private admission reservations. The registry attachment is removed at destruction and does not change Manager's public layout. An unreadable protected owner conservatively retains sealed bodies rather than inferring that they are unused.

A new preparation or ordinary Add verifies the staged body before taking ownership. An already accepted receipt remains authoritative on replay after its input body has legitimately retired; it cannot create another POST. The last released adopted reference allows immediate reclamation. Unclaimed sealed files retain a one-hour recovery grace, while unacknowledged orphan parts from a dead receiver are reclaimable. The collector rejects reparse directories and entries, and recognizes only flat opaque-token files with known staging suffixes.

Reference collection and deletion still share the model lock. Moving cleanup IO outside that lock requires a separate conditional deletion lease. This change does not claim to remove all catalog-lock IO or complete the duplicate-removal migration.

## Qualification status

All five native programs build at resource version **11.11.0.0**. **825 focused native assertions** pass across StagedPostBodyRetention (47), PreparedPostAdmission (42), CatalogAdmissionRegistry (62), CatalogAdmissionReservation (189), LegacyRefreshCapture (342), RefreshCaptureAdmission (130) and PeriodicSyncLive (13). The synchronization actor waits both real one-minute intervals without advancing the clock. Earlier fixture failures are preserved separately from final acceptance. Browser test fixtures were corrected for the existing 64 MiB staged limit, 128 MiB memory budget, live download revalidation and credential-sharing rules; extension JavaScript and permissions are unchanged.

The 47-assertion focused suite exercises actual begin/chunk/finish operations above 4 MiB, concurrent sealing and cleanup, independent chunk-write contention, exact retry, private admission, conservative protected-owner handling, missing-input rejection and three real child process exits. Its local HTTP workflow requires no POST before Start, exactly one POST carrying all 4,194,321 original input bytes, a complete 8,192-byte response and matching SHA-256, followed by accepted replay after input retirement. These are native/module checks, not installed browser acceptance.

[Sanitized qualification](validation/staged-post-body-retention-11.11/results.json) pins 401 production inputs, 42 core objects, five retained program objects, seven native actors and all five output hashes/versions. The previous 11.10 programs/core objects and 91 installed files retain their hashes. Three browser modules pass **79 assertions**; their final log and a corrected fixture-failure log are retained beside the report. The prepared-GET, duplicate-choice and publication suites from earlier candidates are not counted as final-source 11.11 acceptance.

The initial synthetic private-admission fixture incorrectly used a protocol-2 accepted receipt without its prepared barrier; it now uses a valid protocol-1 legacy pending/accepted pair. A separate reservation run lacked media-helper junctions in the new output directory; it passed after sharing the existing tools and assets. Neither failed run is included in final acceptance.

No installation, installer, release, desktop timing or paired IDM comparison is included. Tools and assets are shared; no FFmpeg copy is created. No manual test-file cleanup is performed in this change, and previously rejected cleanup is not retried.

## Next work

Retain versioned removed-row decision outcomes independently of live candidate membership. Then migrate Existing and Cancel with explicit original/candidate, browser token, presentation and policy bindings, using conditional native ownership and exact publication proof. Preserve newer incoming captures for review instead of allowing an older cancellation to consume them. Unfinished Restart needs a separate generation-bound parts/journal transaction. Installed UI/browser behavior and end-to-end IDM timing, including background IO, remain acceptance gates.

## Storage constraint

Both drives remain critically constrained: the final qualification measured approximately 148 MiB free on C: and 143 MiB on D:. Early full-margin build/check attempts stopped at their free-space guard. The completed build reuses qualified core objects and shares tools/assets; only this candidate’s own compiler objects were moved between explicit output paths. No previously rejected cleanup was retried. More builds and installed comparison need working space; cached drive displays must not substitute for actual destination free-space measurements.
