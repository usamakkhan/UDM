# Detailed changelog: v12.15 → v12.17

Desktop **12.17**, Chromium and Firefox **0.75.81**. Baseline: v12.15, commit `83f8bbb398d32fc91aab6485e0c999bf332cf596`, browser 0.75.79. Includes the complete accumulated 12.16 and 12.17 source, fixture, architecture and documentation changes. 12.16 was a qualified development milestone, not a separate published release.

## Version ledger

| Desktop | Browser | Delivered work |
|---|---|---|
| 12.15 | 0.75.79 | Previous published release: independently accepted generations and durable original partial inventory resolution. |
| 12.16 | 0.75.80 | Durably acknowledged source-retirement intents/outcomes, exact original-source deletion, process-loss recovery and fresh schema-seven/protocol-three barrier. |
| 12.17 | 0.75.81 | Genuine next generations after fully retired parents, saved BEFORE provenance, complete suffix retention, acknowledged successor recovery and subsequent child retirement. |

## Visible behavior and compatibility

The delivered changes harden the opt-in recovery backend. They do not establish faster downloads, faster completion dialogs or IDM speed parity. Browser capture scripts and permissions are unchanged; both manifests advance alongside the native milestones. Existing installations need an extension reload after their files are upgraded.

Default roots remain format four. Format seven is explicitly fresh and uses restart protocol three; existing roots are not automatically converted. Older writers must refuse the newer contract rather than remove acknowledged retirement evidence. Formats four, five and six retain their existing contracts. Schema seven retains bounded original inventory resolutions, source-retirement intents and source-retirement outcomes; those maps are independently validated against their actual containing catalog.

Publication does not install UDM on this PC. Native candidate-time statements below preserve their historical meaning; package verification and publication are separate records.

## Implementation, evidence and remaining work

## Durable original source retirement and recovery — 12.16

Local **UDM 12.16**, Chromium/Firefox source **0.75.80**. Published release remains **12.15 / 0.75.79**. This milestone implements actual opt-in source-record retirement, separately durable intent/outcome maps and fresh recovery across missing or foreign source nodes. It does not install, package, commit, push or publish a new release.

### Gap and delivered transition

12.15 retires exact original partial inventories and retains the acknowledged resolution, but deliberately preserves the immutable source/acceptance cohort. Its original-only reader rejects a missing source. Deleting those sources without another protocol would break fresh recovery and could allow an old name's later occupant to inherit deletion rights.

`RestartSourceRetirement::prepare` opens a private complete independently accepted cohort. Require every ancestor's own saved preparation and exact original final acceptance. Each original inventory must already have its durable resolution. Before enrolling a new source intent, read the actual original source, match its full fingerprint, independently recompute Parts/Files digest and require the original file count to equal Deleted + Missing + Foreign. Well-shaped saved JSON with the wrong count or inventory digest refuses before intent publication or source deletion.

The owner retains actual source/acceptance/root pins and a pointer-aware current consumer image. Retain the Manager lock, reject active jobs, pending/captured publications, a pending File Info decision, current graph/metadata changes, saved target aliases and unavailable provenance. Capture current input digests separately from historical inventory input hashes. A pending intent whose captured current consumer scope changed defers; completed outcomes remain permanent and never rearm a right when current jobs evolve.

### Fresh format-seven compatibility barrier

12.15 writers preserve only inventory resolutions, so adding source state as an optional format-six field would let an older save erase it. Add explicitly fresh `CatalogFormat::RetiredRestart=7`, RootProtocol 1 and RestartProtocol 3. Sealed origin and readiness both identify this exact birth contract. Announce minimum schema seven and these four exact features before publication:

- `origin-bound-root-v1`
- `immutable-restart-acceptance-v1`
- `restart-inventory-resolution-v1`
- `restart-source-retirement-v1`

The catalog requires three bounded maps, including empty maps: `RestartInventoryResolutions`, `RestartSourceRetirements` and `RestartRetiredSources`. Default fresh creation remains four. Existing roots are not promoted or converted. Formats five/six retain their previous supported contracts and cannot add source retirement through mutable fields. Current native host reads ready six and seven; the actual preserved 12.15 host refuses seven, accepts supported six and honors the announcement when primary state is absent.

### Two separate acknowledged containing writes

The first map contains immutable retiring intents bound to origin/job/attempt, original source and acceptance fingerprints, exact preparation and resolution digests, original inventory digest/count and current input digest. The second map contains immutable source outcomes bound to that original intent hash. Both layouts are closed schema-one records, at most 4 KiB each, 128 rows and 512 KiB per map. Reject unknown fields, future schemas, invalid/fractional counts, changed original bindings and detached outcomes.

Generalize the private exact native resolution enrollment to identify its own ledger key. Domain-separate live floor keys by ledger/attempt; the three ledgers cannot collide. The actual captured containing writer retains the native owner and acknowledges only its exact disposition, preparation digests, root contract and current inputs. A generic root proof and copied JSON cannot enroll a new intent or outcome.

Only actual publication accepts a floor, before fallible observers. Rejected writes restore the prior field and grant no acknowledgement; accepted writes with lost replies retain their real success. Live floors restore mutable omissions and reject replacement. Startup independently validates/imports the actual saved ledgers and gives them the same non-rearming retention. Keep mandatory empty maps through omission, scope floors to actual Manager lifetimes and retain the original per-map bounds.

### Native original-object claims and actual source retirement

After intent acknowledgement, transfer only this private cohort's original body-free read pins into `RecoveryJournal::PinnedRetirement`. Clone the held native object into a read/delete-sharing bridge before releasing the local stable pin. Never create a source owner from a name, fingerprint or parsed metadata. Other independent read pins still block DELETE.

Acquire every still-original source claim before deleting the first source. Reopen the actual bridge with DELETE and read-only sharing, then compare the named object with its held original volume/full file ID/length. Keep original bridges and acquired claims through cancellation/retry; do not reopen an already retained DELETE claim. A transient publication that starts and disappears invalidates the isolated discovery scope even if mutable inputs look restored afterward. Recheck pointer-aware current inputs, physical root identity/owner and provenance after callbacks and before each native disposition. Independently validate the actual containing catalog and all selected preparations/intents once for this pass, then hold a body-free native read pin that denies byte writers and namespace replacement. Pin compatibility and retain the original sealed origin/readiness and acceptance namespaces. Release this actual catalog pin before outcome publication. The guard is scoped to this synchronous claim window; it is not reusable permission over a later catalog.

Retire the exact claimed original through native file disposition and handle close. Preserve every foreign name. Record native phases before fallible post-action observations; captured execution survives the caller dropping its final shared reference. No prefix enumeration, recursive removal, neighbor cleanup, source creator resurrection or acceptance deletion is introduced.

| Outcome | Meaning |
|---|---|
| Deleted | This owner disposed/closed the exact original source link. External delete-sharing readers may still delay final kernel reclamation. |
| Missing | A durable intent exists and the old named source is actually absent. Do not claim this process deleted it. |
| Foreign | A durable intent exists but the name is now a different source generation/object. Preserve it and permanently withdraw the old right. |

Persist the separate outcome only after native handling. If a process dies after deletion but before that write, fresh recovery uses the acknowledged intent and final acceptance evidence to recognize missing/foreign nodes. It never infers authority from absence alone. A durable completed outcome permanently closes the old right, including if the exact old original is later restored through a retained hardlink.

### Separate original-only and retirement-aware readers

Public `ReopenedRestartAcceptance::open` and `AcceptedRestartChain::open` remain original-only: a missing source still refuses. A private retirement-aware opening path is available only to the native coordinator. It may leave a source pin absent only when an independently admitted exact intent backs that node. Completed outcomes skip probing the old source occupant entirely. Missing/foreign pending sources require that intent; all final acceptance artifacts, their independent saved suffixes and actual current containing preparations remain required and pinned.

Validate the actual saved retirement intent again with the physical root and accepted preparation chain. The private path does not manufacture a creator, permit ordinary adoption or remove ancestor evidence. It preserves the source and acceptance namespaces and returns no general deletion capability.

### Qualification

**1,862 focused checks pass**: 1,739 across twenty-two native suites, 39 separate current-Core root process-loss checks, 57 actual current-host checks, 22 actual current/prior host checks and five fresh-process assertions against the actual interrupted 128-generation root. The new source suite passes **150**. All twenty-one overlapping 12.15 native assertion arrays match exactly.

Exercise real 1-, 8- and 128-generation independent accepted chains with previously resolved original inventories. Qualify before deletion, acknowledge intents, retire actual original sources, acknowledge outcomes and retain all final acceptance identities/bytes/timestamps. Cover mandatory maps, live/startup rollback floors, conflict refusal, the strict public original-only reader, private retired-node recovery, successors and restoration of the actual original, missing/foreign/busy/unresolved sources, independent readers, saved hardlink aliases, changed inputs, discovery interference, caller abandonment, cancellation and actual rejected/lost-reply saves for both publication phases.

Fifteen malformed/future/detached record cases exercise actual fresh Manager admission without rewriting the rejected primary. A separate retained future root exercises actual current-host refusal. Thirteen actual exit-197 children cover preparation, before/after intent publication, original claims, before/after source retirement and before/after outcome publication. Fresh native recovery preserves a post-crash foreign successor and every original final acceptance. Thirteen additional actual exits cover format-seven birth/readiness; retry preserves all abandoned stages. The separate prior-contract probe includes fifteen actual exits. These are process-loss tests, not physical power-failure qualification.

All five programs report **12.16.0.0**. Recompile 24 affected C++ Core units and reuse 18 unchanged vendor C objects by verified hashes. Verify 466 production pins, all 42 objects, every current product/actor closure, resources and hashes; verify 464 previous pins through unchanged inputs or 20 exact archives, twenty-one prior actors, five previous programs and **91 unchanged installed hashes**. [Sanitized complete reports and reconstruction evidence](validation/source-retirement-12.16/results.json).

The initial full source actor passed 97 checks, including actual 128-node retirement, but stopped at fresh recovery after the intent publication. Preserve its exact actor/object/source/header and failed report. A fresh crash replay identifies the sole input difference: native startup adds `ConfirmationPending: false` when a saved paused job omits it. Canonicalize only absent/false idle representations on a detached source-input view; true and nonboolean flags refuse. Keep all other fields exact and retain the unmodified raw-input disposition check for each actual containing write. Add three direct confirmation checks and rerun the complete actor in a fresh root; do not weaken the process-loss assertions.

The first syntax-only probe caught an accidental substitution in the unrelated preparation lookup. Correct it before compiling any current Core object or runtime actor; retain the diagnostic, and count no runtime success from that failed probe. The initial private ACL command lacked the Windows numeric-SID marker and changed no permissions; its corrected grant applies only to the new private checks parent for the existing owner-assignment fixture. Production ACLs remain unchanged.

The corrected-but-unoptimized full actor reached the 128-node durable outcome but timed out at the 600-second whole-suite bound before complete qualification. Preserve its actor/object/header/source and log; do not count that incomplete run. Repeated full actual-catalog revalidation on each source is replaced by the scoped actual read pin above, with byte/name-writer exclusion tested directly. Keep the same 600-second suite bound. The first pin-window run passed three assertions but lacked READ_CONTROL for the owner query; preserve its failed report and inputs, then request the correct read-only handle access and compare its identity with the ordinary namespace pin. Change no ACL or elevation setting. Add monotonic retry-phase checks and expose outcome references only after durable completion.

A separate fresh current process opens the original 128-generation physical root left by the bounded interruption. It recognizes all durable source outcomes, preserves a newly placed foreign occupant and verifies every final acceptance identity, byte hash and timestamp. No root clone or synthetic descriptor is used.

Twenty-one previous-contract actors were built before the new coordinator-only fixes. Their factory records the entire production source set as a conservative context snapshot; that includes this otherwise uncompiled header. Verify every actual actor include closure and every linked Core/resource input against current bytes, retain the old wider snapshot through its exact archive and identify it explicitly as uncompiled. Their executable hashes and original assertion arrays remain preserved. The current 150-check feature actor compiles the final coordinator itself.

Build, compiler scratch and fixtures remain on D: with a 256-MiB target-volume reserve. Losslessly compress new immutable compiler/output artifacts and six frozen static copies with hashes, full physical identities and timestamps preserved; reported stored-byte reduction for those copies is 42,370,503 bytes. Create no new media-helper copy. Do not retry previously rejected cleanup. Historical storage cleanup deletes zero files. Native fixtures deliberately retire their own declared partial/source files; no normal user files or installed catalog is modified.

### Remaining execution order

1. Integrate further generation creation from qualified reopened/retired parents without reconstructing source creators. Preserve independent final acceptance evidence through that continuation.
2. Define bounded safe acceptance/descriptor pruning and permanent typed saved-provenance closure. Current final artifacts are retained; no unknown/unresolved artifact cleanup is enabled. Pending intents with changed consumers need an explicit typed reauthorization transition rather than mutation of old accepted intents.
3. Integrate all sixteen normal immutable producer/current-adoption/caller lifetimes, rollback/cancellation and outside-lock joins before default activation. Existing-root conversion remains disabled.
4. Reuse typed pinned catalog/root proofs and move bounded work off-lock only after consuming scopes and security/current-input fences are explicit. The source pass now reuses one guarded actual catalog during claims; broader typed reuse and off-lock transitions remain separate. This is not a UI hot path or a measured IDM speed improvement.
5. Install a fully qualified candidate, run real desktop/browser/accessibility acceptance and compare with IDM including all finishing/background work.

Actual source retirement and crash recovery across absent/foreign source nodes are implemented and scoped here. Acceptance pruning, normal activation and the full inside/outside IDM parity objective remain unfinished.

## New native generations after retired parents — 12.17

UDM **12.17**, Chromium/Firefox source **0.75.81**. This implementation record describes the native qualification milestone. Packaging and publication are recorded separately in the 12.17 release notes; publishing does not install the candidate on this PC.

### Delivered continuation

12.16 can durably retire exact original source records and reopen their historical evidence. Its preparation API still requires every predecessor's live original creator. Reconstructing those creators from saved JSON would invent ownership over files that may no longer exist.

Add a private-constructor, noncopyable `RetiredRestartParent`. Its native capture requires a complete independently accepted and durably retired cohort under the same physically admitted format-seven root. Require an idle model and publication scope, a unique current producer at that parent attempt, and an actual saved BEFORE row exactly matching that producer's complete snapshot. Progress since the parent's original acceptance is supported after it is actually saved. Unsaved edits cannot mint this capture.

Capture the exact full BEFORE digest and actual catalog fingerprint under isolated discovery. Recheck producer pointer/path identity, current row bytes and the actual catalog object after callbacks. Retain body-free acceptance/retirement ownership and the original producer pointer; retain only small BEFORE fingerprints rather than protected job or catalog bodies. The historical catalog reader is closed before returning so subsequent state replacement remains possible. The captured object is not a source creator, rollback permission or current-generation adoption right.

`PreparedRestartAcceptance::prepareNextFromRetired` receives a genuinely new native `CreatedRestartDraft` and this native parent capture. Independently revalidate the actual saved parent dispositions and namespace. Read the actual new source under its existing native guards, match its full fingerprint, require its job/predecessor and compare its complete BEFORE row with the captured saved digest. Verify that the supplied new decision snapshot is the actual current containing object and that the original producer holds the complete saved new generation.

Build the ordinary closed acceptance payload from the new original source followed by the parent's entire qualified suffix. Keep the existing 128-node/64-KiB descriptor bounds. Prepare a real native stage and revalidate producer, parent and source before handoff. Capture shared owners by value so callback abandonment cannot manufacture or destroy native rights. Failure/cancellation preserves the new original and any abandoned stage.

### Real containing and final publication

Prepared ownership retains the actual new creator and typed retired parent rather than creating old source owners. Final publication checks only real live source names; retired nodes remain protected by their original final acceptances and durable outcome evidence. Validate that historical parent again through the actual Manager during enrollment and before publication.

Use the existing exact containing lease, native captured writer and immutable descriptor floor. Generic copied JSON cannot replace the typed prepared owner. Final rename remains the existing nonreplacement original-stage operation. The returned source count denotes the full accepted chain, including its explicitly retired suffix.

The existing live-parent `prepareNext` now appends the parent's complete immutable chain instead of enumerating only its still-live creators. It permits a nonempty last-live predecessor only when the owner retains the corresponding typed retired anchor. This supports another real live generation after a retired-parent continuation without silently dropping older nodes.

### Recovery and subsequent retirement

Add `RestartSourceRetirement::reopenAcceptedSuccessor` for an actually acknowledged new head with its original source still present. Independently qualify every older final acceptance and completed retirement disposition. Require the exact saved suffix and keep its native ownership in a private validation callback retained by the reopened cohort. The existing recovered publisher revalidates that ownership before using the original stage. No old creator is reconstructed.

The public original-only reopen remains strict. Unacknowledged stages are preserved without fabricated acceptance. Actual native startup can recognize or finish a containing-acknowledged successor through the new typed path after the creating process has exited.

`RestartInventoryResolution::prepareAccepted` qualifies a real complete accepted chain through the private retirement-aware reader. It recognizes already resolved old nodes without probing their names and handles only the new head's actual declared inventory. The new accepted head can then finish ordinary durable source retirement itself. Normal producer/adoption activation is still separate.

Verify both the compatible schema-seven reader from 12.16 and the actual older schema-six barrier from 12.15. The initial copied host fixture incorrectly expected 12.16 to refuse an unchanged supported layout; retain its real DASH response and correct that assertion.

No storage schema change is needed: the payload and descriptor layouts are unchanged, and format seven already preserves and validates source intents/outcomes. Formats four/five/six and the normal default four retain their existing contracts. Existing-root conversion remains disabled.

### Qualification and preserved failure

**1,910 focused assertions pass**: 1,783 across twenty-three native suites, 39 separate root process-loss assertions, 57 actual current-host assertions and 28 actual current/prior-host assertions, plus three actual 128/129 boundary checks. The new suite passes **44**. All twenty-two overlapping 12.16 assertion arrays match exactly.

Exercise actual 1-, 8- and 127-node retired parents, each followed by a real independently acknowledged/published new source and acceptance. Verify every old final's physical identity, raw hash and write timestamp, then actually resolve and retire the accepted child through the full 128-node chain. Cover fresh native admission after old creators disappear, progressed versus unsaved BEFORE data, fabricated BEFORE/predecessors, equal-JSON producer replacement, cancellation, the existing live continuation after a retired anchor and actual process loss.

Five actual exit-197 children cover stage creation/flushing, containing acknowledgement and final publication/pinning. After actual containing acknowledgement, a fresh native Manager reopens and publishes or recognizes the exact original successor with its complete retired suffix. Earlier unacknowledged cuts preserve their abandoned stages. These are process-loss tests, not physical power-failure qualification.

The first complete lifecycle run passed 27 assertions, then its preparation-cancellation fixture expected a callback that belongs to final publication. Keep the failed 28-check report and exact actor/source. Exercise the two actual preparation callbacks; move the three remaining cuts into acknowledged final publication and require a successful same-owner retry after each real cancellation. Correct the final process-loss cut to the actual stage-published callback. The fixture correction does not change application behavior.

The first actor passed two checks but its retained historical catalog reader blocked the next ReplaceFileW operation with Windows error 5. Preserve its exact executable/object/source/header and failed report. Keep native capture provenance and fingerprints while closing that past reader; do not loosen its sharing or change Windows permissions. A later run reached fourteen checks, including actual 127-to-128 publication, but exceeded its 600-second bound. Preserve its timed-out log and exact source/object/program; it is not counted as passed. Cache the fixture's complete final-file fingerprint map once rather than rehashing every final for every comparison, keep all assertions, and rerun in a fresh root with a 1,200-second bound. The corrected actor runs in a fresh fixture directory. Its new generation resets received bytes and segments while retaining the separately saved progressed BEFORE evidence.

Five programs report **12.17.0.0**. Recompile the version-dependent Core units Transfer, DashManifest, Bridge, reuse the other hash-verified Core objects and link the complete 42-object Core. Verify 467 production pins, all current actor/product inputs and output hashes, 466 previous pins through unchanged sources or 9 exact archives, twenty-two previous actors and 91 unchanged installed hashes. Preserve the earlier 12.16 uncompiled context snapshots separately when verifying those historical actors. [Complete sanitized evidence](validation/retired-parent-12.17/results.json).

Keep compiler scratch, outputs and fixtures on D: with the existing 256-MiB reserve. Losslessly compress 30 reviewed inactive older compiler/debug files, preserving raw hashes, full physical identities and write timestamps. Reported stored-byte reduction is 744,819,032 bytes. No historical cleanup deletion, media-helper copy or installed-file change is performed.

### Remaining execution order

1. Define bounded safe acceptance/descriptor pruning so the 128-node bound can advance without discarding descendant evidence or rearming retired rights. Add permanent typed saved-provenance closure and explicit reauthorization for pending intents whose consumer scope changes.
2. Integrate all sixteen normal immutable producers/current-adoption lifetimes, including saved BEFORE capture, unacknowledged process-loss rollback, cancellation and outside-lock joins. Artifact continuation does not complete those caller transactions.
3. Extend typed pinned-catalog reuse and move bounded preparation/retirement work off the model lock with explicit consuming scopes before enabling a normal new-root workflow. Existing-root conversion remains disabled.
4. Install a fully qualified candidate and compare real desktop/browser/accessibility workflows and IDM timing through all finishing/background work.

This completes the scoped native retired-parent continuation and its child artifact lifecycle. Default activation, pruning, the complete caller protocol and full inside/outside IDM parity remain unfinished.

## Current validation ledger

Historical candidate totals are not added to the current total.

| Native suite | Assertions | Result |
|---|---:|---|
| RetiredRestartParentTests | 44 | Passed |
| AcceptedRestartChainTests | 62 | Passed |
| CatalogBoundaryTests | 43 | Passed |
| CatalogCommitCoordinatorTests | 46 | Passed |
| CatalogCompatibilityTests | 69 | Passed |
| CatalogFormatTests | 52 | Passed |
| CatalogOriginTests | 99 | Passed |
| ExactControlRowPublicationTests | 43 | Passed |
| FreshCatalogRootTests | 52 | Passed |
| FreshRootPublicationBusyTests | 26 | Passed |
| PreparedRestartAcceptanceTests | 99 | Passed |
| RecoveredRestartPublicationTests | 114 | Passed |
| RecoveryJournalStageTests | 144 | Passed |
| RestartArtifactReopeningTests | 110 | Passed |
| RestartCatalogDispositionTests | 73 | Passed |
| RestartDecisionSnapshotTests | 79 | Passed |
| RestartFinalPublicationTests | 147 | Passed |
| RestartInventoryResolutionTests | 123 | Passed |
| RestartLiveFloorTests | 41 | Passed |
| RestartRootAdmissionTests | 80 | Passed |
| RestartSourceRetirementTests | 150 | Passed |
| RestartWriterLifetimeTests | 34 | Passed |
| RootControlPublicationTests | 53 | Passed |
| Current-host loopback probes | 57 | Passed |
| Current/prior-host compatibility | 28 | Passed |
| Separate root process-loss probe | 39 | Passed; 15 actual child exits |
| Actual 128/129 continuation boundary | 3 | Passed |
| **Current focused total** | **1910** | **Passed** |
| Separate browser fixtures | 76 | Passed; receipt handling, paused POST capture, request context |
| Isolated installer lifecycle | 10 | Passed; transaction exclusion, install/uninstall, preserved partial bytes |

The full unrelated backend suite, installed live browser/video acceptance, physical power-loss durability and paired IDM performance were not established by these checks. Actual process exit is not equivalent to power failure.

## Failures retained and corrected

- The first 12.17 actor passed two assertions, then exposed a protected historical catalog handle blocking subsequent catalog replacement. Capture now retains native provenance and fingerprints while closing the obsolete reader; sharing rules and Windows permissions were not weakened.
- A corrected actor reached the 127-to-128 publication and preservation checks, but exceeded its 600-second fixture limit. Its log and exact source/object/program are retained. Cache the fixture's complete final fingerprint map once and preserve every assertion; rerun in a fresh root with a 1,200-second bound.
- Release preparation overlapped compiler, large-chain fixture and installer compression work. Windows commit exhaustion caused a bad-allocation result and compiler/linker failures. Preserve those reports and rerun affected work serially. None of the interrupted results is counted as passing.
- A copied host probe initially expected the previous version, then ran before its origin fixture pointer existed. Correct its expected version and sequence it after native fixture completion. No application behavior was changed for these harness corrections.

The first complete lifecycle run passed 27 assertions, then its preparation-cancellation fixture expected a callback that belongs to final publication. Keep the failed 28-check report and exact actor/source. Exercise the two actual preparation callbacks; move the three remaining cuts into acknowledged final publication and require a successful same-owner retry after each real cancellation. Correct the final process-loss cut to the actual stage-published callback. The fixture correction does not change application behavior.

## Build and package provenance

Five production programs report **12.17.0.0**. The current build verifies **467 production source pins** and links all 42 Core objects; version-dependent units are Transfer, DashManifest, Bridge. Historical artifacts and archived changed inputs are verified separately. Generated executables, compiler intermediates, raw runtime catalogs and private trace files are excluded from Git.

Setup packages the five qualified programs, matched browser manifests, current static assets, unchanged verified media tools/type library and signed network runtime. No extra FFmpeg/FFprobe copies are created for staging: existing static directories are linked. Setup itself is unsigned, and the Firefox archive is not a Mozilla-signed store release.

[Native qualification](validation/retired-parent-12.17/results.json) · [12.16 qualification](validation/source-retirement-12.16/results.json) · [Package manifest](validation/release-12.17/package.json) · [Release artifacts](validation/release-12.17/artifacts.json)

## Remaining execution order

1. Implement bounded immutable evidence pruning without discarding descendant provenance or rearming retired deletion rights.
2. Integrate all sixteen normal immutable producer/current-adoption transactions, including unacknowledged process-loss rollback, cancellation and outside-lock joins.
3. Move bounded preparation and retirement work off the model lock with explicit ownership scopes; complete typed pinned-catalog reuse before normal activation.
4. Install a qualified candidate and compare real desktop, browser, accessibility and completion/background timing with IDM.

## Complete changed-file inventory

- `CHANGELOG.md`
- `browser/README.md`
- `browser/chromium/manifest.json`
- `browser/firefox/manifest.json`
- `docs/architecture.md`
- `docs/changelog-12.15-to-12.17.md`
- `docs/file-info-pending-admission-architecture.md`
- `docs/idm-parity-architecture-plan.md`
- `docs/idm-parity-execution-plan-20261107.md`
- `docs/next-major-release.md`
- `docs/release-v12.17.md`
- `docs/restart-acceptance-catalog-binding-plan-11.70.md`
- `docs/retired-parent-12.17.md`
- `docs/source-retirement-12.16.md`
- `docs/validation/release-12.17/artifacts.json`
- `docs/validation/release-12.17/checks.json`
- `docs/validation/release-12.17/package.json`
- `docs/validation/retired-parent-12.17/baseline/reconstruct-browser__chromium__manifest.json.patch`
- `docs/validation/retired-parent-12.17/baseline/reconstruct-browser__firefox__manifest.json.patch`
- `docs/validation/retired-parent-12.17/baseline/reconstruct-native__PreparedRestartAcceptance.hpp.patch`
- `docs/validation/retired-parent-12.17/baseline/reconstruct-native__ReopenedRestartAcceptance.hpp.patch`
- `docs/validation/retired-parent-12.17/baseline/reconstruct-native__RestartInventoryResolution.hpp.patch`
- `docs/validation/retired-parent-12.17/baseline/reconstruct-native__RestartSourceRetirement.hpp.patch`
- `docs/validation/retired-parent-12.17/baseline/reconstruct-native__RetainedRestartPublication.hpp.patch`
- `docs/validation/retired-parent-12.17/baseline/reconstruct-native__Version.hpp.patch`
- `docs/validation/retired-parent-12.17/baseline/reconstruct-native__backend-tests.json.patch`
- `docs/validation/retired-parent-12.17/logs/Allocation-parent-run.log.txt`
- `docs/validation/retired-parent-12.17/logs/Interrupted-setup-build.log.txt`
- `docs/validation/retired-parent-12.17/logs/Timed-retired-parent-run.log.txt`
- `docs/validation/retired-parent-12.17/logs/Udm.CatalogCompatibilityTestsRestartStage-build.log.txt`
- `docs/validation/retired-parent-12.17/logs/Udm.CatalogOriginTestsRestartStage-build.log.txt`
- `docs/validation/retired-parent-12.17/logs/Udm.RestartRootAdmissionTestsRestartStage-build.log.txt`
- `docs/validation/retired-parent-12.17/logs/callback-fixture-run.log.txt`
- `docs/validation/retired-parent-12.17/results.json`
- `docs/validation/retired-parent-12.17/source-snapshot/Callbacks-RetiredRestartParentTests.cpp.txt`
- `docs/validation/retired-parent-12.17/source-snapshot/Initial-RetiredRestartParent.hpp.txt`
- `docs/validation/retired-parent-12.17/source-snapshot/Initial-RetiredRestartParentTests.cpp.txt`
- `docs/validation/retired-parent-12.17/source-snapshot/Initial-protocol-host.py.txt`
- `docs/validation/retired-parent-12.17/source-snapshot/ProtocolProcessLoss.cpp.txt`
- `docs/validation/retired-parent-12.17/source-snapshot/Timed-RetiredRestartParentTests.cpp.txt`
- `docs/validation/retired-parent-12.17/source-snapshot/backend-tests-before-timeout.json.txt`
- `docs/validation/source-retirement-12.16/baseline/reconstruct-browser__chromium__manifest.json.patch`
- `docs/validation/source-retirement-12.16/baseline/reconstruct-browser__firefox__manifest.json.patch`
- `docs/validation/source-retirement-12.16/baseline/reconstruct-native__AcceptedRestartChain.hpp.patch`
- `docs/validation/source-retirement-12.16/baseline/reconstruct-native__CatalogCompatibility.hpp.patch`
- `docs/validation/source-retirement-12.16/baseline/reconstruct-native__CatalogFormat.hpp.patch`
- `docs/validation/source-retirement-12.16/baseline/reconstruct-native__CatalogRootOrigin.hpp.patch`
- `docs/validation/source-retirement-12.16/baseline/reconstruct-native__Core.hpp.patch`
- `docs/validation/source-retirement-12.16/baseline/reconstruct-native__FreshCatalogRoot.hpp.patch`
- `docs/validation/source-retirement-12.16/baseline/reconstruct-native__PublicationCatalogProof.hpp.patch`
- `docs/validation/source-retirement-12.16/baseline/reconstruct-native__RecoveryJournal.hpp.patch`
- `docs/validation/source-retirement-12.16/baseline/reconstruct-native__ReopenedRestartAcceptance.hpp.patch`
- `docs/validation/source-retirement-12.16/baseline/reconstruct-native__RestartAcceptanceDescriptor.hpp.patch`
- `docs/validation/source-retirement-12.16/baseline/reconstruct-native__RestartAdmissionLedger.hpp.patch`
- `docs/validation/source-retirement-12.16/baseline/reconstruct-native__RestartCatalogDisposition.hpp.patch`
- `docs/validation/source-retirement-12.16/baseline/reconstruct-native__RestartDecisionSnapshot.hpp.patch`
- `docs/validation/source-retirement-12.16/baseline/reconstruct-native__RestartInventoryResolution.hpp.patch`
- `docs/validation/source-retirement-12.16/baseline/reconstruct-native__RestartResolutionDisposition.hpp.patch`
- `docs/validation/source-retirement-12.16/baseline/reconstruct-native__RestartResolutionRecord.hpp.patch`
- `docs/validation/source-retirement-12.16/baseline/reconstruct-native__Version.hpp.patch`
- `docs/validation/source-retirement-12.16/baseline/reconstruct-native__backend-tests.json.patch`
- `docs/validation/source-retirement-12.16/results.json`
- `docs/validation/source-retirement-12.16/source-snapshot/BeforePinnedCatalog-RestartSourceRetirement.hpp.txt`
- `docs/validation/source-retirement-12.16/source-snapshot/BeforePinnedCatalog-RestartSourceRetirementTests.cpp.txt`
- `docs/validation/source-retirement-12.16/source-snapshot/BeforeReadControl-RestartSourceRetirement.hpp.txt`
- `docs/validation/source-retirement-12.16/source-snapshot/Initial-RestartSourceRetirement.hpp.txt`
- `docs/validation/source-retirement-12.16/source-snapshot/Initial-RestartSourceRetirementTests.cpp.txt`
- `docs/validation/source-retirement-12.16/source-snapshot/ProtocolProcessLoss.cpp.txt`
- `docs/validation/source-retirement-12.16/source-snapshot/ResumeInterrupted.cpp.txt`
- `native/AcceptedRestartChain.hpp`
- `native/CatalogCompatibility.hpp`
- `native/CatalogFormat.hpp`
- `native/CatalogRootOrigin.hpp`
- `native/Core.hpp`
- `native/FreshCatalogRoot.hpp`
- `native/PreparedRestartAcceptance.hpp`
- `native/PublicationCatalogProof.hpp`
- `native/README.md`
- `native/RecoveryJournal.hpp`
- `native/ReopenedRestartAcceptance.hpp`
- `native/RestartAcceptanceDescriptor.hpp`
- `native/RestartAdmissionLedger.hpp`
- `native/RestartCatalogDisposition.hpp`
- `native/RestartDecisionSnapshot.hpp`
- `native/RestartInventoryResolution.hpp`
- `native/RestartResolutionDisposition.hpp`
- `native/RestartResolutionRecord.hpp`
- `native/RestartSourceRecord.hpp`
- `native/RestartSourceRetirement.hpp`
- `native/RestartSourceRetirementTests.cpp`
- `native/RetainedRestartPublication.hpp`
- `native/RetiredRestartParent.hpp`
- `native/RetiredRestartParentTests.cpp`
- `native/Version.hpp`
- `native/backend-tests.json`
