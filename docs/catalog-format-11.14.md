# UDM 11.14: recoverable removal catalog format

Native source version **11.14**, Chromium and Firefox source manifest versions **0.74.78**. All five native programs build at resource version **11.14.0.0**. This increment establishes a compatibility boundary before production detached Existing/Cancel removal is enabled.

## Problem and implemented boundary

A pending native removal can be the only remaining owner of a protected request after its candidate row disappears. The qualified 11.13 producer can write that state under root Schema 1. Readers that do not understand the new ownership must not load and rewrite it as ordinary data. An optional flag ignored by those readers cannot provide this protection.

`CatalogFormat.hpp` introduces supported root schemas 1 (classic) and 2 (removal transactions). Ordinary catalogs continue using 1. A valid native Schema-2 removal outcome requires root 2, including an acknowledged outcome while it remains present. The detached removal planner stamps 2 on its returned catalog. The common snapshot path detects the requirement before pruning native outcomes; the final save path repeats the check after native/admission overlays. A manager-lifetime atomic floor never decreases. Failed publication can conservatively promote that floor without publishing a removal; subsequent saves remain at 2. Once 2 is actually persisted, reopen retains it even after acknowledgement and pruning. Changing only the live mutable Schema field cannot lower the next normal checkpoint.

Root catalog Schema, native outcome Schema, product version and recovery-image Version are distinct. The recovery-image container stays at Version 1 because its layout is unchanged. Product 11.14 does not force ordinary user catalogs to root 2.

A valid legacy unversioned prototype containing the new native record is accepted by the new reader, raises the floor and upgrades on its first new save. The first-load forensic backup preserves its original bytes. Unsupported root versions/types/layouts and malformed or future native removal formats are refused before the forensic backup and startup maintenance. Later job-level validation of an otherwise supported format retains existing forensic-backup behavior. Structural format recognition neither decrypts the retired request nor authorizes acceptance or cleanup.

## Recovery-image ownership

Recovery verification accepts supported roots 1 and 2. A self-consistent image claiming root 1 while containing native removal Schema 2 is refused as needing migration. Verification does not silently rewrite an archive. Restore refuses this image before creating a transaction journal or modifying destinations.

Inventory now visits pending native retired candidates as well as visible jobs. It checks candidate identity, protected ownership and valid absolute destination metadata, then includes outside-root parts, media folders, PreviousPath and nested video/audio records. Missing declared retired paths are reported. Both live and retired retained mux outputs are included through the existing retained-media path validator. Unreadable retired ownership refuses backup before it can advertise an incomplete image. An ordinary live retained mux does not promote its catalog to root 2. Existing backup path/reparse checks still apply; no stronger global ancestor or concurrent filesystem exclusion guarantee is claimed.

A native round-trip changes five external retired assets after making an image, restores their exact original bytes through the actual recovery transaction, and reopens the catalog with the same protected pending outcome and root 2. Backup inclusion does not grant permission to delete those assets: non-GC cleanup still needs an owned, generation-bound inventory and acknowledgement protocol.

## Qualification

[Sanitized final-source evidence](validation/catalog-format-11.14/results.json) records **1,019 native assertions**, a passing current producer probe and **13 compatibility checks**. The nine assertion suites are:

| Suite | Passing assertions |
| --- | ---: |
| CatalogFormatTests | 52 |
| CatalogLoadTests | 112 |
| BackupTests | 29 |
| CatalogAdmissionRegistryTests | 62 |
| CatalogAdmissionReservationTests | 189 |
| DuplicateRemovalPlanTests | 123 |
| DuplicateChoicePersistenceTests | 187 |
| DuplicateReplacementPersistenceTests | 218 |
| StagedPostBodyRetentionTests | 47 |

These include 27 owned process-loss cuts inherited from removal-plan, Numbered, replacement and staged-body suites. The format suite separately holds a real save at its temporary-file flush, proves reader availability, injects publication failure and checks exact primary-byte preservation with conservative format promotion. It also checks same-address manager reuse, supported classic behavior and refusal before backup/maintenance, including a recognized aged staged-body file.

Three controlled baseline actors link qualified 11.13 core/resource files. Their frozen backup/restore include closure is verified against qualified source hashes. The old reader has a positive classic-format control, then refuses root 2 without changing any fixture file. Its old recovery path refuses before journal creation or source/target/image changes. These are fresh-process checks, not proof against a writer that loaded an old catalog earlier and is still running.

The current recovery transaction commits a format-2 image and verifies all **4,194,327 staged input bytes**, SHA-256 `2635210324e9accf1eb0768989622c8708907e19ce04fde7d05c6d5be4e12649`. Actual Numbered, Replace, Existing and Cancel native workflows preserve that independently pending input and format in controlled fixtures. A controlled old unversioned producer is upgraded by the current reader; the old reader then refuses the migrated catalog without file changes. Fixture construction installs projected state for this proof; the production detached removal coordinator is not enabled.

Build evidence pins **404 production inputs**, **42 core objects**, five retained program objects, ten main actors, three current compatibility actors, three baseline actors and five output hashes/PE versions. Qualified 11.13 artifacts and **91 installed files** retain their hashes. Extension JavaScript and permissions are unchanged. Source manifest increments do not activate installed extensions; the previous 79 browser module assertions belong to 11.11 and are not counted again.

No installation, installer, release, physical dialog, live browser or paired IDM latency acceptance is included. Controlled correctness checks do not establish natural speed parity or physical power-loss durability. Full-image restore and manual catalog edits are separate from normal checkpoint monotonicity.

## Working space

Compiler artifacts are losslessly compressed; tools/assets are shared through junctions and no FFmpeg copy is created. No manual cleanup deletion or retry of previously rejected cleanup is performed. At final qualification C: has 737,988,608 free bytes and D: has 209,321,984 free bytes. These are measurements, not an attribution of all changes in free space. Development compression must be accounted for in later speed comparisons.

## Next implementation and activation gates

1. Connect immutable Existing/Cancel plans to a lifetime-owned retiring candidate and current-original binding. Preserve active-original progress and controls while publication is pending; reject unsupported owners explicitly.
2. Retain or defer complete incoming ordinary, legacy, media and refresh captures while that candidate is private. Keep presentation ownership distinct from historical receipt identifiers.
3. Overlay the complete row, presentation, policy and outcome delta onto each current snapshot, publish outside the model lock, reconcile containing-writer proof and lost replies, and install only the accepted result.
4. Add immutable generation-bound cleanup inventory/leases for parts, prefetch, previous paths and retained media. Preserve shared or changed files, recover interrupted cleanup and bind exact native acknowledgement to completion. Staged-input GC alone cannot authorize this work.
5. Prove restart/retry through preparation, flush, publication, installation, cleanup and acknowledgement, then migrate unfinished Restart separately. Existing/Cancel final saves currently retain the canonical outer model-lock path.
6. Before activating production format-2 outcomes, close or exclude old writers. Fresh-open refusal does not prevent an already-running older process from writing cached state; the current recovery data lease is not a demonstrated cross-session exclusion solution.
7. Measure large inline POST/receipt inventories before activation. Structural validation currently uses existing native outcome helpers, including protected string reads; their cost with very large bindings is unmeasured. Consider reference-based inspection in that implementation, preserving conservative refusal.
8. Complete installed UI/browser acceptance and paired IDM measurements including file publication, final flush, callbacks and background work. Keep the full architectural backlog open: this format boundary is one prerequisite, not full parity.

## Follow-up: 11.15 validation allocation

[11.15 / browser 0.74.79](removal-validation-11.15.md) removes protected-payload and boolean-key allocations from native removal inspection while preserving the tested interpretations. This addresses one large-record validation cost from the activation gates. Complete snapshot, binding, serialization and publication costs still require measurement, and the lifetime-owned Existing/Cancel coordinator and cleanup gates remain open. Historical qualification above is unchanged.

## Follow-up: 11.16 typed removal persistence

[11.16 / browser 0.74.80](removal-persistence-11.16.md) connects immutable removal plans to the production writer's exact publication proof and conditional installation, including containing writers, lost replies, durable-orphan retry and protected input retention. Controlled publication ownership and six process cuts qualify this component; the actual native Existing/Cancel UI worker is not switched yet. Complete incoming-capture retention, typed file cleanup/acknowledgement and presentation/resume ownership before activation. Historical qualification above remains unchanged.

## 11.39 follow-up

[Desktop/recovery directory ownership](catalog-directory-lease-11.39.md) adds a session-independent kernel file-sharing lease for cooperating current entry points while retaining same-session legacy compatibility. Actual prior execution still ignores a file-only owner; unpatched older writers must remain excluded during activation. Physical second-session acceptance is still open.
