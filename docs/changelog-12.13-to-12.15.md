# Detailed changelog: v12.13 â†’ v12.15

Desktop **12.15**, Chromium/Firefox **0.75.79**. Baseline: published v12.13, commit `4a8e05b731e00e0cf1da226cd6e6fe79c3cfd492`, browser 0.75.77. This release includes every accumulated local source, test, architecture and evidence change for 12.14 and 12.15. Intermediate development versions were not separately published.

## Version and delivery ledger

| Desktop | Browser | Scope |
|---|---|---|
| 12.13 | 0.75.77 | Previous release: exact-original reopening and recovered final publication. |
| 12.14 | 0.75.78 | Real next-generation original ownership and independently accepted complete chains; five programs, 1,562 focused assertions. |
| 12.15 | 0.75.79 | Exact original partial retirement and durable resolution with a fresh format-six barrier; five programs, 1,703 focused assertions. |

## User-visible and compatibility scope

This release strengthens an explicitly opted-in recovery protocol. It does not claim a visible download-speed, dialog-delay or browser-capture improvement. Normal fresh roots remain format four; existing roots are not automatically converted. Source and final-acceptance records remain present and immutable. Browser scripts, capture algorithms and permissions are unchanged; both manifest versions advance to account for the native improvements.

Format six uses restart protocol two and requires independently sealed origin/readiness metadata and a mandatory bounded resolution map. Older writers must refuse this new contract instead of erasing its retained outcomes. Actual preserved 12.14 and current native hosts were exercised against ready, future, pending and missing-primary cases. This is not installed desktop or live-browser acceptance.

The following implementation sections preserve the candidate-time evidence and its limitations. Statements about no installer/publication describe those development milestones; this release packages their combined qualified output.

## Independently accepted original restart chains â€” 12.14

## Gap and delivery

12.13 could recover and publish the exact original head acceptance, including a head that described 128 original source nodes. That complete source description did not prove a separate containing preparation and final acceptance for each older generation. Treating it as proof that every ancestor was accepted would allow later retirement to skip unresolved work.

The original preparation API also consumed an exclusive vector of original creators into one owner. Those ancestors could not then be supplied to a later independent preparation without losing the original ownership chain or reconstructing creators from saved metadata. Both sides of the gap must be addressed: produce real independently accepted generations and verify the complete saved chain.

### Native continuation with real parent ownership

`PreparedRestartAcceptance::prepareNext` receives a genuinely new native `CreatedRestartDraft` and a separately published, pinned parent preparation through captured shared ownership. Capture both owners by value before invoking cancellation or observation callbacks. A caller may abandon its references without destroying those actual source guards during preparation.

Require the parent's real Pinned phase, complete live source guards, matching origin and acceptance namespace, and a combined source count of at most 128. Walk the new source followed by the parent's original creators; verify every original namespace and predecessor/parts relationship, and require an unretired empty tail. Use `RestartDecisionSnapshot` to bind the new head's actual saved generation and routing to its original creator. Build, validate and flush a new acceptance stage through the existing native preparation mechanism. The new owner retains its original head and actual parent owner rather than copying or reconstructing a source creator.

Recheck live source guards before the final handoff. All fallible preparation work precedes the nonthrowing owner transfer. A failed/cancelled preparation preserves the caller's remaining owners; a stage already created is preserved under the existing staging policy. The 129th generation refuses before stage creation. The existing complete-vector preparation path remains supported with its original ownership contract.

Original source enumeration, namespace validation and temporary source-name pinning now include the retained parent chain. Each new owner contributes one new creator; it does not duplicate all predecessor creator objects. Parent pointers are immutable and the 128-source bound prevents an unbounded owner chain. Final publication still requires the real typed containing lease and admitted physical root; preparing a next generation does not itself save its descriptor or publish its final record. This continuation currently requires the still-live original parent owner. Starting a further generation from an independently reopened post-process-loss parent remains a separate typed producer integration; reopening is never promoted to a creator.

### Complete independently accepted chain qualification

`AcceptedRestartChain::open` accepts a Manager and a canonical head attempt. There is no public constructor or metadata-import route. First use actual admitted-root `ReopenedRestartAcceptance` to qualify the original head and complete physical source cohort. Require the head to be at its exact original final name; a stage is insufficient.

For each source node, require its own exact preparation in the actual independently inspected containing ledger. Verify matching origin/job, exact original source and complete typed suffix of the head chain. Each ancestor has its own decision and acceptance fingerprint; a repeated head descriptor cannot substitute for an ancestor's acceptance.

For every older ancestor, require its exact final name, reject a surviving matching stage name, open a bounded snapshot without following a leaf alias, verify full volume/file ID, length and SHA-256, and match the immutable payload to its saved preparation. Install a stable read pin on that original final name. Release each temporary payload snapshot before proceeding. Retain one source cohort from the head plus one stable pin per older acceptance, rather than repeatedly reopening and retaining every ancestor's source suffix.

Retain small attempt/descriptor-digest/acceptance-fingerprint summaries. The admitted bounded ledger contains proof data, not source requests or inventory bodies. The result exposes neither a RecoveryJournal nor source text, a creator, a publication method or a deletion capability. Its source and acceptance count must agree, and every retained pin must remain body-free.

### Saved-record freshness, cancellation and lifetime

Hold the model lock while qualifying the cohort. Before returning, independently reread the actual physical containing catalog and require every selected ancestor's exact descriptor digest, in addition to the existing root/head/source checks. Revalidate again after the final observer/checkpoint so a callback cannot replace the root or remove an ancestor after the validation event. The result does not retain the catalog read handle: ordinary later catalog publication can advance while the artifact facts remain pinned.

An error or cancellation destroys temporary owners and preserves all files. Missing, merely staged, ambiguous, corrupted, write-held or equal-byte successor objects refuse. Restoring the exact original objects allows a new qualified read. Independent cohorts coexist. Source, final-acceptance and ancestor namespace protection survives Manager shutdown/destruction; dropping the last cohort releases handles without rewriting or deleting artifacts.

This is synchronous bounded catalog/namespace IO under the model lock. No UI tick, timer, HTTP request or background deletion is added. The API remains opt-in; normal format-four behavior is unchanged. The final saved-record checks establish historical accepted facts, not a current consumer's adoption or a reusable deletion decision after later input changes.

### Current qualification

**1,562 focused assertions pass**: 1,466 across twenty native suites, 39 in the separate current-Core root process-loss probe and 57 actual native-host checks. The new suite passes **62** assertions and five actual exit-197 process-loss cuts. All nineteen overlapping 12.13 assertion sequences match exactly, including the 144-check generic staging contract and the 114-check recovered publisher.

The actual native fixture advances one job through **128 separately prepared, containing-acknowledged and final-published generations**. At lengths 1, 2, 8 and 128, qualify every independent acceptance, exact source suffix, original fingerprint and descriptor digest. Check unchanged artifact bytes, physical identities and write timestamps. Verify an ordinary later catalog save while each complete cohort is alive. Refuse generation 129 before creating a new stage.

A separate eight-source head-only control successfully reopens through the earlier API but fails complete-chain qualification because seven independently saved acceptances are absent. This directly covers the authority distinction rather than assuming a complete source list proves acceptance. Additional cases cover coexisting readers, Manager-independent lifetime, every source/final write fence, ancestor-directory rename exclusion and nondestructive release.

Eight refusal modes cover missing final/source, merely staged ancestor, both names, equal-byte final/source successors, corrupt final payload and a held final writer. Restore originals and retry. Refuse a staged head. Five cancellation boundaries preserve artifacts and allow retry. Remove an ancestor from the actual containing file while leaving the head unchanged: final validation must refuse it. Restore the file, qualify again, and refuse a late root mutation and a stopped Manager. Native next-generation cancellation and callback-abandoned shared inputs are covered through actual later containing/final publication.

Five child processes create eight genuine accepted generations and terminate without stack unwinding before the head, before an ancestor, after a pin, before final validation and after its observation. Fresh native admission qualifies the same original chain after each process loss without changing artifacts. These are actual process-loss cases, not physical power-failure tests.

All five production programs report **12.14.0.0**. Verify 461 current production pins, 42 Core objects, program/actor inputs, resource and output hashes. Verify 460 previous production pins through unchanged inputs or six exact archives, nineteen previous actors, five previous programs and 91 unchanged installed content hashes. Track exact raw source reconstruction patches and the process-loss probe snapshot. [Sanitized qualification and complete reports](validation/accepted-restart-chain-12.14/results.json).

The first existing origin-permission fixture stopped before any assertion because the new checks parent inherited Modify access and its seed requests WRITE_OWNER. Grant inheritable full control only to the current user on this private checks parent, then run the same unchanged actor in a fresh fixture directory: all 99 checks pass and match the prior array. Preserve the failed zero-check report. No production ACL or assertion is weakened. The first copied host harness still named an older protocol-fixture suffix and stopped at its missing pending-root assertion; it was not a passing host run. Correct both fixture references to the current candidate's actual passed origin/admission roots, use a fresh isolated probe and count only the complete 57-check rerun.

Builds, fixtures and compiler temporary files remain on D: with the existing 256-MiB free-space reserve. Losslessly compress fourteen inactive historical compiler objects, preserving raw SHA-256, full physical file IDs and write timestamps. Reported stored-byte reduction is **1,090,152,516 bytes**; no deletion or runtime fixture/catalog compression occurs. Existing rejected deletion actions are not retried. Both browser manifests advance together; capture scripts and permissions are unchanged. No full backend, actual installed browser/UI/accessibility or paired IDM performance acceptance is claimed.

### Next execution order

1. Define and persist durable resolved/retired ancestry before granting any inventory or source retirement. Bind exact originals, current consumer/input checks and lost-reply behavior; an absent file must never become deletion authority over a successor.
2. Add tombstones and bounded safe record pruning that preserves independently accepted ancestor evidence needed by descendants. Integrate this complete-cohort input into those transitions; no plain JSON proof may replace it.
3. Migrate normal immutable producers and every current-adoption/caller lifetime, including rollback, cancellation and joins outside the model lock. Keep default roots format four and existing-root conversion disabled until the full transition is qualified.
4. Optimize typed pinned catalog reuse and move bounded work off-lock only after those ownership and input fences exist.
5. Install a qualified candidate and run real desktop/browser/accessibility checks and paired IDM comparisons through all finishing/background work.

The separately accepted ancestor-cohort prerequisite is implemented and qualified here. Durable retirement, normal activation and the full inside/outside IDM parity objective remain incomplete.

## Exact restart inventory resolution and retained outcomes â€” 12.15

## Why a new persistence contract is necessary

12.14 proves that every ancestor has its own independently saved preparation and original final acceptance. It does not close the old inventory deletion rights or permit forgetting an immutable source record. Without a durable outcome, a crash after deleting one old partial could lead recovery to reconsider a successor later placed at that name.

A standalone marker is insufficient: its identity and status could be detached from the real containing publication or lost through mutable rollback. Store the outcome in the actual catalog, acknowledge its exact native containing write and retain its immutable data independently of the caller. Startup must import and preserve that same outcome.

Older format-five writers do not retain the new field. They could erase it during a later save even though they currently defer immutable recovery. Therefore this milestone introduces an explicitly fresh **format-six** birth contract, rather than adding an erasable optional field to existing format five. This is a storage format, separate from the app's 12.15 release number.

### Fresh format six and older-reader barrier

Add `CatalogFormat::ResolvedRestart=6`, `RootProtocol=1` and `RestartProtocol=2`. The physical original producer alone creates it. Its sealed origin and readiness metadata both record CatalogSchema 6 and RestartProtocol 2. Its compatibility declaration requires minimum catalog schema 6 and exactly these features:

- `origin-bound-root-v1`
- `immutable-restart-acceptance-v1`
- `restart-inventory-resolution-v1`

The initial catalog contains empty `RestartAcceptancePreparations` and mandatory `RestartInventoryResolutions` objects. Manager admission independently checks the actual physical directory, sealed metadata, compatibility and pinned containing catalog. Missing or unsupported ledgers refuse before normal adoption. Even an empty resolution map is restored when a mutable snapshot omits it.

Existing formats four/five are not converted or promoted. A mutable Schema/RestartProtocol change cannot replace the admitted birth contract. Format five cannot announce resolution support by inserting the new field. The normal fresh-folder default stays **format four**. All existing public format-five acceptance APIs remain supported; their native creation, saved-decision binding, final publication and actual reopening now also recognize the explicitly admitted six contract.

The actual preserved **12.14 native host** refuses a real ready six root. Both current/prior hosts honor the minimum-schema announcement if primary state is absent. The current host rejects future resolution records and uninitialized six roots before media lookup, while a ready six root reaches controlled loopback DASH HTTP. File bytes and write timestamps remain unchanged. This is actual host evidence, not a claim that the old installed desktop UI was exercised.

### Supported scope and native ownership

`RestartInventoryResolution::prepare` accepts a captured shared owner of a complete `AcceptedRestartChain`. There is no public constructor, copy route or JSON-import factory for the native resolution owner. Every required original source and final acceptance is already stable and independently catalog-bound before any partial-file claim is attempted.

Require an idle canonical model scope, no active transfer owner, no pending captured/unresolved catalog writer, and no other physical publication scope. Retain the model lock and a native discovery lifetime throughout the pass. Capture a pointer-aware live input image plus digests of the complete Downloads, Queues, BrowserCaptures and HistoryRemovals representations and the root contract. Unknown/ambiguous current ownership refuses.

The captured shared cohort survives caller abandonment. The returned resolution owner retains that cohort, root, small proof records and input/preparation digests. It retains no Manager pointer, source text, protected request body, complete job/routing graph or mutable partial-file handle after preparation returns.

This is bounded synchronous IO under the model lock. It is not used by a UI timer or ordinary format-four workflow. No background worker, browser request or speed-pacing change is introduced. Off-lock integration still requires explicit consuming scopes, cancellation fences and joins outside the model lock.

### Inventory extraction and all-before-any preflight

Read one original source snapshot at a time and compare its full raw fingerprint with the accepted source node. Strictly parse its known original restart layout. Extract only declared Parts and Files metadata; release the source text and Before/request body before proceeding to another source.

Require the Parts folder to match the original Before generation and belong to a canonical root parts generation or ordinary custom `UDM-parts` generation. Reject alternate streams, non-normal/relative paths, unsupported names, missing original file identities, inconsistent sizes, duplicate names and cross-inventory object aliases. At most 65,536 declared files are supported across the complete pass. Larger/unsupported inventories defer rather than being partially accepted.

Pin ordinary directory ancestry through native handles without following reparse points. A linked namespace is not an owned inventory directory. Distinguish a genuinely absent path from unavailable/denied metadata. Current live paths, physical aliases and history/saved provenance protect files; any such protection or uninspectable provenance defers this pass. Permanent closure based specifically on proved saved provenance remains a future typed outcome; the current code does not label an unknown boolean protection result as completed cleanup.

Acquire every still-original file claim before the first deletion. Each claim requests DELETE with read-only sharing and verifies the complete recorded volume/file ID, size, creation time and write time through that same handle. A busy writer, incompatible reader, pending/linked file or unsupported identity aborts preflight, releasing its partial claims without deleting any inventory.

Recheck current inputs after observations and before each handle retirement. The discovery lifetime, retained graph pointers and input digests reject reentrant input changes, even when a caller later restores similar JSON. There is no prefix enumeration, recursive directory removal, unknown-neighbor cleanup or path-based replacement of an already claimed object.

### Terminal rights, not a claim that every name is absent

Each original declared right has one of three terminal outcomes:

| Outcome | Meaning |
|---|---|
| Deleted | Native disposition and this owner's handle close succeeded for the exact claimed original. Other delete-sharing external readers may still determine final kernel reclamation. |
| Missing | The old named object is genuinely absent. Permanently withdraw this original right; do not infer authority over a later occupant. |
| Foreign | The current name identifies a different object or file generation. Preserve it and permanently withdraw the old original right. |

Withdrawn rights are not renewed if the old original itself is later restored. They also do not prove an absent file was previously deleted by this app. Current/provenance protection, missing identity, malformed input, busy objects and unknown metadata are deferrals, not one of these terminal outcomes.

Only after all declared rights have completed does preparation return a native candidate. If cancellation or process loss interrupts a partial pass, all immutable sources/acceptances remain present and pinned until the executing owner retires. Fresh recovery can re-read those exact original inventories, classify genuinely absent/foreign old names and continue without deleting successors. No source record is removed merely because its partial files are absent.

### Durable resolution record

The containing `RestartInventoryResolutions` map uses canonical attempt keys. Each closed schema-one record has:

| Field | Binding |
|---|---|
| Schema / Kind | Integer 1 / `UDM resolved restart inventory` |
| RootOrigin, Job, Attempt | Exact independently saved preparation identities |
| Source / Acceptance | Full original fingerprints from that preparation |
| PreparationSha256 | Digest of the exact typed preparation |
| InventorySha256 | Digest of original Parts and Files metadata |
| InputSha256 | Digest of the captured current-input digest set |
| Counts | Exact bounded Deleted, Missing and Foreign outcomes |

Each record is at most 2 KiB; the map contains at most 128 records / 256 KiB of record data. Reject unknown/future fields or schema, invalid kinds, foreign fingerprints, changed preparation bindings, unsupported digests and negative/fractional/oversized counts. Duplicate decoded JSON names still fail the existing catalog parser. Counts/digests are durable data, not an exposed deletion capability.

### Exact containing acknowledgement and lifetime floor

`commit` captures the actual native resolution owner, independently revalidates the physical accepted chain and exact input scope, and enrolls its typed disposition before the real save. Its serialized proof binds the proposed records, each preparation digest, root contract and complete captured current-input digest set. A generic root-control proof plus identical copied JSON is insufficient.

Allocate each provisional floor before publication. The actual captured catalog writer retains the native owner/cohort. Only its exact successful control publication marks the floor accepted, before fallible post-publication observation. An unrelated writer, rejected save, changed generation/routing/current-input snapshot or borrowed JSON cannot acknowledge the outcome.

Rejected publication restores the owner's prior resolution field and releases unaccepted floors; the immutable source cohort remains retryable. An accepted write with a lost reply remains actually accepted. Mutable omission is projected back from the accepted floor; conflicting replacement refuses without changing primary bytes. Releasing caller/lease/native handles cannot erase accepted data. Root-lifetime reconciliation and shutdown remove only the corresponding process-local floor. Fresh actual admission validates/imports persisted resolution rows and supplies the same retention floor without the old caller or process-local owner.

Already durably resolved originals are never re-probed as inventory candidates. A retry preserves the original record and every later successor. A different conflicting outcome is not merged or used to rearm a right; a fresh qualified read must recognize the actual saved resolution instead.

### Current qualification and retained corrections

**1,703 focused checks pass**: 1,589 across twenty-one native suites, 39 in the separate current-Core root process-loss probe, 57 actual current-host checks and 18 actual current/prior format-six host checks. The new inventory suite passes **123**. All twenty overlapping 12.14 native assertion arrays match exactly.

Exercise actual native independent preparation, containing acknowledgement and final publication at chain lengths 1, 8 and 128, with two inventoried original partials per generation. Verify real handle retirement, unchanged immutable source/acceptance identity/bytes/timestamps, no catalog write during candidate preparation, actual resolution publication and no protected request/body in the returned proof records.

Cover live/startup floor retention, mutable omission/conflict, saved aliases, busy readers/writers, missing identities, unmanaged/custom/linked paths, current-input changes and invalid provenance. Missing, equal-byte successor and modified-original cases preserve the other object. Restore the actual old original after resolution and confirm its right remains withdrawn. Four cancellation cuts and rejected/lost-reply saves retry through the actual native path. A structurally correct copied record plus a generic lease is refused.

**Thirteen actual exit-197 children** cover six format-six creation boundaries and seven readiness boundaries; fresh native admission finishes or recognizes readiness and preserves every abandoned stage. **Nine more actual exit-197 children** cover preflight, before/after file retirement, result/enrollment, before save, flushed temporary, real control publication and acknowledgement. Fresh recovery converges and preserves post-crash successors. These are process-loss tests, not physical power-failure validation.

The first inventory actor passed 16 checks but stopped before the 128-node retirement because its private fingerprint helper capped the primary at 1 MiB. Preserve that exact actor/object/source and failed report. Use the production 32-MiB snapshot bound only in the helper, then run a fresh fixture with the final actor; no production limit or assertion is weakened. The initial scope/code-review corrections and all qualified production bytes remain distinguishable through source snapshots and raw reconstruction patches.

Recompile **24 affected C++ Core objects**, reuse 18 unchanged vendor C objects by verified hashes, and rebuild all five production programs as **12.15.0.0**. Verify **464 production pins**, complete program/actor closures, resources and artifacts. Verify 461 previous production inputs through unchanged files or sixteen exact archives, twenty previous actors, five prior programs and **91 unchanged installed hashes**. The actual old host's preserved digest is also verified. [Sanitized qualification and reports](validation/restart-inventory-resolution-12.15/results.json).

Keep build/fixture/compiler scratch on D: with the existing 256-MiB reserve. Grant inheritable full control only on this private checks parent for the existing owner-assignment fixture. Losslessly compress 23 inactive historical compiler/debug files with raw hashes, physical identities and timestamps preserved; reported stored-byte reduction is **1,337,660,611 bytes**. No historical cleanup deletion is attempted. Native tests do create and retire their own declared partial files; that is separate from storage cleanup. No media-helper copies, installed-file changes, full backend/UI/browser acceptance or IDM timing claim accompany this local milestone.

### Remaining execution order

1. Add durable source-retiring/retired states and tombstones with their own older-reader/writer barrier. Before any original source deletion, independently verify its exact source fingerprint, inventory digest and count consistency against the actual resolved record, current consumers and complete accepted ancestry. Missing sources need an explicit durable disposition; the record's JSON alone grants no new IO right.
2. Transfer the actual pinned original source into a private native claim without adopting an equal-byte successor. Persist the retiring disposition before deletion; recognize real deletion/reply loss only from that disposition. Preserve final acceptance/ancestry evidence needed by descendants.
3. Define bounded safe pruning and a typed permanent saved-provenance closure. Do not erase unknown or unresolved sources/stages, replace resolution records, or infer retirement from absence.
4. Support a further generation from a qualified reopened parent without recreating old source creators. Migrate all sixteen normal producer/current-adoption/caller lifetimes, rollback paths and outside-lock joins before enabling a normal new-root workflow. Existing-root conversion stays disabled.
5. Optimize typed pinned-catalog reuse and move bounded work off-lock only after consuming/ownership fences are explicit. Then install a qualified candidate and compare real desktop/browser/accessibility and IDM timing through all finishing/background work.

This closes the scoped original inventory retirement and retained resolution stage. It does not complete source/acceptance retirement, normal immutable recovery activation or the full inside/outside IDM parity objective.

## Current validation ledger

Historical cohort totals are not added to the current total. Current native suite results follow; separate host/process probes complete the 1,703 total.

| Suite | Assertions | Result |
|---|---:|---|
| RestartInventoryResolutionTests | 123 | Passed |
| AcceptedRestartChainTests | 62 | Passed |
| RecoveredRestartPublicationTests | 114 | Passed |
| FreshRootPublicationBusyTests | 26 | Passed |
| RestartArtifactReopeningTests | 110 | Passed |
| RestartFinalPublicationTests | 147 | Passed |
| RestartRootAdmissionTests | 80 | Passed |
| FreshCatalogRootTests | 52 | Passed |
| CatalogOriginTests | 99 | Passed |
| CatalogCompatibilityTests | 69 | Passed |
| CatalogBoundaryTests | 43 | Passed |
| RestartWriterLifetimeTests | 34 | Passed |
| RestartLiveFloorTests | 41 | Passed |
| RestartCatalogDispositionTests | 73 | Passed |
| PreparedRestartAcceptanceTests | 99 | Passed |
| RootControlPublicationTests | 53 | Passed |
| ExactControlRowPublicationTests | 43 | Passed |
| CatalogCommitCoordinatorTests | 46 | Passed |
| CatalogFormatTests | 52 | Passed |
| RecoveryJournalStageTests | 144 | Passed |
| RestartDecisionSnapshotTests | 79 | Passed |
| Separate current-Core root process-loss probe | 39 | Passed; fifteen actual process exits |
| Actual current native host | 57 | Passed |
| Actual current/prior format-six hosts | 18 | Passed |
| **Current native/host/process total** | **1,703** | **Passed** |
| Separate release browser fixtures | 76 | Passed; receipt errors, paused POST and request context |
| Isolated installer lifecycle | 10 | Passed; lock exclusion, install/uninstall and preserved partial bytes |

Twenty overlapping 12.14 native assertion arrays match exactly. The new suite includes 123 assertions, thirteen actual format-six birth/readiness exits and nine inventory/publication exits. These are process-loss tests, not physical power-loss qualification. The initial fixture-only fingerprint bound failure is retained with its source/actor/object and corrected fresh-root rerun; no production limit or assertion was weakened.

Verify 464 production source pins, 42 Core objects (24 recompiled C++ units and 18 hash-verified unchanged vendor C objects), all five current program input closures/resources/output hashes, 461 prior pins through sixteen exact archives, twenty prior actors, five prior programs and 91 unchanged installed hashes. Raw source reconstruction patches and process-probe snapshots are included in tracked evidence.

## Packaging and delivery

Build a fresh Windows x64 setup using the five qualified 12.15.0.0 programs. Reuse verified existing media tools, network runtime and type library with current assets, avoiding another full FFmpeg copy. Ship the paired Chromium/Firefox source ZIP, this changelog and SHA256SUMS.txt. Package hashes and payload records are tracked separately. Setup is unsigned; Firefox is not a Mozilla-signed store package. Publishing does not install on this PC. Reload existing unpacked extensions after their files are upgraded and confirm 0.75.79.

## Storage accounting

The two milestones losslessly compressed fourteen and twenty-three inactive historical compiler/debug files respectively. Recorded stored-byte reductions were 1,090,152,516 and 1,337,660,611 bytes, with raw hashes, physical identities and timestamps preserved. They are historical allocation receipts, not current drive-free-space promises. Runtime catalogs and fixtures were not compressed. Historical cleanup deletion count is zero; deliberately creating/retiring the new tests' own declared partial files is separate. Previously rejected cleanup actions were not retried.

## Remaining execution order and limits

1. Persist source-retiring intents and retired-source tombstones with a suitable older-writer barrier; qualify exact original inventory/count consistency before deleting any immutable source record.
2. Bridge original pinned native objects into claims, recover genuine deletion/lost replies without adopting foreign successors, and retain ancestry evidence required by descendants.
3. Add bounded safe pruning, permanent typed saved-provenance closure and further generation creation from qualified reopened parents.
4. Integrate all sixteen normal producer/current-adoption lifetimes, rollback/cancellation and joins outside the model lock before default activation. Existing-root conversion remains disabled.
5. Optimize pinned catalog reuse and bounded off-lock work after ownership fences exist. Then perform installed desktop/browser/accessibility acceptance and paired IDM comparisons including all finishing/background work.

No full backend/UI sweep, installed browser comparison, physical power-failure test or new IDM timing is claimed by this release.

## Evidence

- [12.14 implementation](accepted-restart-chain-12.14.md) and [complete sanitized reports](validation/accepted-restart-chain-12.14/results.json).
- [12.15 implementation](restart-inventory-resolution-12.15.md) and [complete sanitized reports](validation/restart-inventory-resolution-12.15/results.json).
- [Release notes](release-v12.15.md), [payload manifest](validation/release-12.15/package.json) and [attachment hashes](validation/release-12.15/artifacts.json).

## Complete changed-file inventory


The following 65 files comprise this release change set, including this changelog, raw reconstruction evidence and package records. Generated binaries, private runtime catalogs, compiler scratch and trace files are excluded from Git.

- `CHANGELOG.md`
- `browser/README.md`
- `browser/chromium/manifest.json`
- `browser/firefox/manifest.json`
- `docs/accepted-restart-chain-12.14.md`
- `docs/architecture.md`
- `docs/changelog-12.13-to-12.15.md`
- `docs/file-info-pending-admission-architecture.md`
- `docs/idm-parity-architecture-plan.md`
- `docs/idm-parity-execution-plan-20261107.md`
- `docs/next-major-release.md`
- `docs/release-v12.15.md`
- `docs/restart-acceptance-catalog-binding-plan-11.70.md`
- `docs/restart-inventory-resolution-12.15.md`
- `docs/validation/accepted-restart-chain-12.14/baseline/reconstruct-browser__chromium__manifest.json.patch`
- `docs/validation/accepted-restart-chain-12.14/baseline/reconstruct-browser__firefox__manifest.json.patch`
- `docs/validation/accepted-restart-chain-12.14/baseline/reconstruct-native__PreparedRestartAcceptance.hpp.patch`
- `docs/validation/accepted-restart-chain-12.14/baseline/reconstruct-native__ReopenedRestartAcceptance.hpp.patch`
- `docs/validation/accepted-restart-chain-12.14/baseline/reconstruct-native__Version.hpp.patch`
- `docs/validation/accepted-restart-chain-12.14/baseline/reconstruct-native__backend-tests.json.patch`
- `docs/validation/accepted-restart-chain-12.14/results.json`
- `docs/validation/accepted-restart-chain-12.14/source-snapshot/ProtocolProcessLoss.cpp.txt`
- `docs/validation/release-12.15/artifacts.json`
- `docs/validation/release-12.15/checks.json`
- `docs/validation/release-12.15/package.json`
- `docs/validation/restart-inventory-resolution-12.15/baseline/reconstruct-browser__chromium__manifest.json.patch`
- `docs/validation/restart-inventory-resolution-12.15/baseline/reconstruct-browser__firefox__manifest.json.patch`
- `docs/validation/restart-inventory-resolution-12.15/baseline/reconstruct-native__AcceptedRestartChain.hpp.patch`
- `docs/validation/restart-inventory-resolution-12.15/baseline/reconstruct-native__CatalogCompatibility.hpp.patch`
- `docs/validation/restart-inventory-resolution-12.15/baseline/reconstruct-native__CatalogFormat.hpp.patch`
- `docs/validation/restart-inventory-resolution-12.15/baseline/reconstruct-native__CatalogRootOrigin.hpp.patch`
- `docs/validation/restart-inventory-resolution-12.15/baseline/reconstruct-native__Core.hpp.patch`
- `docs/validation/restart-inventory-resolution-12.15/baseline/reconstruct-native__FreshCatalogRoot.hpp.patch`
- `docs/validation/restart-inventory-resolution-12.15/baseline/reconstruct-native__PublicationCatalogProof.hpp.patch`
- `docs/validation/restart-inventory-resolution-12.15/baseline/reconstruct-native__ReopenedRestartAcceptance.hpp.patch`
- `docs/validation/restart-inventory-resolution-12.15/baseline/reconstruct-native__RestartAcceptanceDescriptor.hpp.patch`
- `docs/validation/restart-inventory-resolution-12.15/baseline/reconstruct-native__RestartAdmissionLedger.hpp.patch`
- `docs/validation/restart-inventory-resolution-12.15/baseline/reconstruct-native__RestartCatalogDisposition.hpp.patch`
- `docs/validation/restart-inventory-resolution-12.15/baseline/reconstruct-native__RestartDecisionSnapshot.hpp.patch`
- `docs/validation/restart-inventory-resolution-12.15/baseline/reconstruct-native__Version.hpp.patch`
- `docs/validation/restart-inventory-resolution-12.15/baseline/reconstruct-native__backend-tests.json.patch`
- `docs/validation/restart-inventory-resolution-12.15/results.json`
- `docs/validation/restart-inventory-resolution-12.15/source-snapshot/PreInspectionBound-RestartInventoryResolutionTests.cpp.txt`
- `docs/validation/restart-inventory-resolution-12.15/source-snapshot/ProtocolProcessLoss.cpp.txt`
- `native/AcceptedRestartChain.hpp`
- `native/AcceptedRestartChainTests.cpp`
- `native/CatalogCompatibility.hpp`
- `native/CatalogFormat.hpp`
- `native/CatalogRootOrigin.hpp`
- `native/Core.hpp`
- `native/FreshCatalogRoot.hpp`
- `native/PreparedRestartAcceptance.hpp`
- `native/PublicationCatalogProof.hpp`
- `native/README.md`
- `native/ReopenedRestartAcceptance.hpp`
- `native/RestartAcceptanceDescriptor.hpp`
- `native/RestartAdmissionLedger.hpp`
- `native/RestartCatalogDisposition.hpp`
- `native/RestartDecisionSnapshot.hpp`
- `native/RestartInventoryResolution.hpp`
- `native/RestartInventoryResolutionTests.cpp`
- `native/RestartResolutionDisposition.hpp`
- `native/RestartResolutionRecord.hpp`
- `native/Version.hpp`
- `native/backend-tests.json`
