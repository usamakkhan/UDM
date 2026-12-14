# Live restart identity ambiguity — 12.3

Local native candidate **12.3**, Chromium/Firefox source manifests **0.75.67**. This is a live cleanup correction, not a new acceptance format. Published boundary remains **12.1 / 0.75.65**; the preceding 12.2 queue-language candidate remains local. No installer, installation, commit or publication is included.

## Reproduced gap

Canonical recovery already refused two distinct Job objects with exactly equal IDs during its initial graph walk. That lookup was case-sensitive, even though supported job/parts IDs share a Windows hexadecimal namespace. Its post-observer protection walk did not validate IDs. The later immutable input image checked paths but did not reject duplicate/case-aliased, missing or unsupported IDs.

As a result, distinct objects could occupy the same ID namespace while recovery still retired an inventoried old file and its committed receipt. The frozen 12.2 source reproduces this with two unrelated live jobs whose 32-character IDs differ only in A–F case. Their paths are explicit and do not accidentally protect the test inventory. The issue is inability to establish unambiguous live ownership; the fixture does not claim a real user's active video was lost.

## Production correction

RestartLiveProtection::jobIdentityKey validates exactly 32 ASCII hexadecimal characters and folds A–F only into a comparison key. Stored IDs, complete row values, filenames and paths retain their original spelling. The helper does not read the filesystem, acquire a model lock or grant cleanup authority.

The initial recovery graph walk now rejects null jobs, unsupported IDs and distinct objects sharing the same normalized ID. Rejected-generation lookup uses the same comparison namespace, while sameGeneration still compares the original exact row identity and generation fields. A case alias does not become proof of an accepted or rejected generation.

After restart-cleanup-ready callbacks, the current protection graph is independently validated again before any receipt claim or inventory retirement. This catches newly registered roots, attached tracks and null/ambiguous nodes. The initial valid observation cannot stand in for this later graph.

Immutable input capture applies the same ID rule. An unsupported/ambiguous image is invalid, protects inventory conservatively and cannot match a current graph. Shared references and cycles involving the **same Job object** still deduplicate before identity insertion. Distinct objects sharing an ID refuse. A single unrelated uppercase ID remains supported. Empty-graph and path/retained-output semantics remain unchanged.

The ordinary model lease still spans classification and handle deletion. No timer, pacing delay, catalog rewrite, background IO worker or extra filesystem probe was added. Only normalized ID keys are retained; no request body or complete job graph is cloned by input validation.

## Actual recovery coverage

RestartLiveIdentityTests exercises eighteen graph modes at two boundaries: before recovery and inside the cleanup observer. Its **36 actual recovery cases pass 216 assertions**.

The modes include ordinary cleanup, aliases in separate roots, parent/track, sibling tracks and different depths; exact duplicate roots/tracks; empty, absent, numeric, null, short, nonhexadecimal, embedded-NUL and overlong IDs; a null Job; an unrelated uppercase ID; and repeated references to the same object.

Each case creates a tiny private committed receipt, exact inventoried partial and unrecorded neighbor. Refused cases preserve original inventory and receipt bytes, the current job row, neighbor, and durable catalog bytes/timestamp. Removing the ambiguity then permits a fresh pass to retire only that original inventory and receipt. Positive controls still clean up on their first pass. The input image's validity/matching/protection decisions are checked against the same graph.

These are source-owned legacy committed-receipt tests. Fresh-marker rewriting and its writer-to-reader binding are separate, still-open work. A callback introduced after a fresh marker is written is not evidence that this patch keeps that marker's old bytes unchanged; that path was not the fixture's claim.

## Current focused results

| Native suite | Passed |
| --- | ---: |
| RestartLiveIdentityTests | 216 |
| RestartInputImageTests | 42 |
| RestartLiveProtectionTests | 96 |
| RestartCommittedReceiptTests | 36 |
| RestartRejectedReceiptTests | 47 |
| RestartChainTests | 222 |
| RestartAncestryTests | 36 |
| RestartRecordTests | 99 |
| PublicationIdentityAliasTests | 28 |
| CatalogFormatTests | 52 |
| Native subtotal | **874** |
| Actual native messaging host | **48** |
| Total | **922** |

Existing input-image checks retain shared/cyclic graphs and verify that unrelated multi-megabyte request data is not copied. Existing committed/rejected receipt, chain, ancestry, record, owned-publication alias and catalog-format behavior pass. The full backend registry and UI cohorts were not rerun. Historical UI totals are not added to this subtotal.

A source-level baseline compiles exact archived 12.2 Duplicates.cpp and RestartLiveProtection.hpp with the current common ABI/Core/resources and the identical observation fixture. The first seven assertion records match the current pass. Its eighth assertion fails: the alias-roots/before case deletes both the inventoried file and receipt. That failed control is retained and excluded from passing counts; it is not a reconstructed historical application/installer.

[Sanitized build, current results, frozen failure and retention verification](validation/restart-live-identities-12.3/results.json).

## Build, storage and prior evidence

All five native programs report **12.3.0.0**. Verify **453 production pins, 42 Core objects**, current actor/product input and artifact hashes, all 453 prior source inputs (six exact changed inputs archived), prior programs/objects and eleven previous actor artifacts/input closures. **91 normally installed file content hashes** still match their baseline. Duplicates, Transfer, DashManifest and Bridge Core units rebuild. Browser changes are paired manifest increments only; scripts and permissions are unchanged.

To limit peak tool memory, the private build invokes the compiler and linker sequentially in separate processes using the existing compiler flags, runtime and system libraries. The App compiler completed, but the free-space reserve stopped the following link. Preserve its exact completed object and source closure. After verified lossless compression of a retained fixture installer, the build links that object without compiling it again. No object patch, changed optimization level or source workaround is used.

The storage pass standard-compresses 84 reviewed report/manifest files, verifying exact bytes, file identities and timestamps and adding no reparse backing. A separate retained test executable uses lossless executable compression with bytes/identity/timestamp verification. The earlier directory-deletion rejection remains respected: no files were deleted, renamed or replaced. Neither pass touches state/catalog data or creates media-helper copies. Free-space deltas include background activity; both drives remain constrained.

No running user application, browser extension, installed data directory or published asset is replaced. Prior source, artifact and installed checks refer to content hashes, not a claim that every filesystem attribute stayed unchanged.

## Remaining recovery authority and next steps

This fixes live namespace eligibility; it does not establish acceptance. The [catalog-bound acceptance plan](restart-acceptance-catalog-binding-plan-11.70.md) still requires independently trusted physical roots, exact created draft/acceptance writer bindings, retained catalog decisions, all-acceptances-before-retirement, durable resolved/retired ancestry and alias/adoption fences. Existing legacy fresh-marker rewriting remains explicit. Format five is still refused by normal Managers. Destructive recovery must not move off-lock based on an identity key or an input image.

Next implement the complete original acceptance-stage writer → catalog-bound preparation → publication/rebind chain with retained decisions, then qualify the fresh higher-format producer/reader route before integrating it into normal recovery. Preserve all sixteen caller-family ownership and rollback contracts. Installed browser/media acceptance and paired IDM publication/completion/background-work measurements remain independent gates; this turn supplies no speed or whole-app parity claim.
