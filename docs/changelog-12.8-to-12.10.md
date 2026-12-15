# UDM 12.8 → 12.10 — complete release changelog

UDM **12.10**, Chromium/Firefox integration **0.75.74**. Published base **v12.8**, commit `6d8937bbf3c5782772f61889c4db72b49e889d77`. Includes every local improvement since that release: **12.9 / 0.75.73** and **12.10 / 0.75.74**. Older executable versions, release tags and original milestone evidence retain their historical values.

## What changes in this release

The recovery protocol now has an opt-in, physically admitted format-five root, immutable startup retention of qualified preparation descriptors, and final publication of an original live-owned acceptance only after that exact operation's containing write has been acknowledged. Preserve the original stage/source identities through reply loss, cancellation, allocation failure and process loss. Refuse foreign or equal-byte replacement objects and unacknowledged/imported metadata as authority.

This is recovery protocol infrastructure. Normal fresh roots still default to format four. Existing roots are not converted. Normal immutable recovery producers, detached artifact reopening, ancestor retirement and full IDM parity remain unfinished. Browser scripts, permissions, capture matching and media algorithms have no changes from v12.8; paired manifest versions advance with the two native improvements. A release is not an installation on this PC.

## Release qualification and practical limits

| Current scope | Passing assertions | Meaning |
| --- | ---: | --- |
| Sixteen registered native suites | 1,154 | Actual current native objects and actors |
| Separate root process-loss probe | 39 | Fifteen actual child exits and real reopen |
| Actual isolated native messaging host | 57 | Controlled loopback HTTP and refusal paths |
| Browser Node fixtures | 76 | Receipt errors, POST capture and exact request context |
| Isolated installer transaction-lock fixture | 10 | Private install/uninstall and preserved partial sentinel |
| Full installed UI/browser/IDM comparison | Not run | No parity or speed claim |

**1,250 native/host/process checks**, plus **76 browser checks** and **10 separate installer-lock checks**. Historical 12.9's 1,103 assertions overlap; do not add them. The new final-publication suite passes **147** assertions. Five publication-loss children supplement fifteen current root-loss children; the generic staging suite separately preserves its existing process-loss coverage. These are process exits, not power-failure durability tests.

All fifteen overlapping native assertion arrays match 12.9 exactly, including the generic 144-check public one-shot publication contract. Verify **458** production input pins, **42** Core objects, dependencies and exact hashes for all current actors and five **12.10.0.0** programs. Earlier source changes have exact reconstruction archives/patches; previous programs and actor artifacts are preserved. All **91 installed file content hashes** remain unchanged.

The Windows x64 setup packages the current five programs and current matching browser manifests. Static media helpers, signed network runtime, type library and assets are verified against previous receipts/current source. Staging reuses links rather than creating another FFmpeg copy. Setup and browser archive SHA-256 hashes are recorded in [package evidence](validation/release-12.10/package.json) and [attachment records](validation/release-12.10/artifacts.json). Setup remains unsigned; Firefox is an unpacked integration rather than a Mozilla-signed store release.

## Detailed change map

| Area | 12.8 behavior | 12.10 behavior | Remaining boundary |
| --- | --- | --- | --- |
| Fresh-root birth contract | Origin-bound four; five not admitted | Explicit new empty five roots seal schema/protocol and physical origin | Default four; no conversion |
| Schema promotion | Mutable root state could request unsupported protocol metadata | Admitted physical format controls floor; refusal cannot poison retry | No arbitrary same-owner tamper protection |
| Reopened preparation retention | Live retained metadata only | Strict bounded descriptor ledger owned by actual admitted root | Descriptors do not reconstruct creators |
| New record enrollment | Live stage/source ownership | Same ownership plus admitted five-root union validation | Imported floor alone cannot acknowledge new lease |
| Final publication | No typed final-publication API | Exact acknowledged original owner can rename without replacement and pin | No arbitrary final/source reopen |
| Writer retirement interruption | Public generic publication remains one-shot | Private typed owner resumes original bridge/readback after lost replies/OOM | Released lease cannot mint a new publisher |
| Final pathname | Descriptive stage/final fingerprints | Independent final-name pin must match actual original object | Equal-byte successor refused |
| Caller lifetime | Captured writers retain original owner | Readonly published token also owns final/source pins | No cleanup authority |
| Recovery cleanup | Legacy paths unsuitable for five | Five defers legacy marker rewriting/retirement | Full ancestor protocol still required |
| Recovery images | Origin-bound export unsupported | Refuse five before incomplete image export/restore | Portable record export remains separate |
| Extension | Paired version 0.75.72 | Paired version 0.75.74 | Scripts/permissions unchanged |

## Per-milestone architectural and verification detail

The records below preserve the original local chronology. “No publication” and “published release remains 12.8” in the 12.9 record describe that milestone's original completion; this accumulated release publishes it together with 12.10. No-installation statements remain true. Focused verification does not establish complete installed recovery or IDM parity.

# Admitted restart roots and reopened retention — 12.9

Local native build **12.9**, Chromium/Firefox source **0.75.73**. Published release remains **12.8 / 0.75.72**. The new format is an explicit native API choice for a **fresh empty root**. The normal fresh-root command/API default stays at format four; existing folders are not converted. No installer, installation, commit, push or release accompanies this milestone.

## Physical contract before record authority

Catalog format five requires typed Schema=5, RootProtocol=1, RestartProtocol=1 and a canonical root nonce. FreshCatalogRoot writes an empty preparation map, flushes the original catalog, and seals origin metadata containing both CatalogSchema=5 and RestartProtocol=1. Readiness records retain the same contract. Compatibility announces MinimumCatalogSchema=5 and the exact origin-bound-root-v1 and immutable-restart-acceptance-v1 features before the directory publishes without replacement. The format-four default keeps its original producer layout.

The reader validates this exact birth contract against the actual physical directory, owner, pinned origin/readiness records and compatibility barrier. A format-four or unbound Manager cannot promote itself by changing JSON; refusal precedes any lifetime-floor update, so repairing the mutable input permits a normal retry. The sealed protocol cannot be dropped, changed or downgraded during later saves.

Format-five inspection independently pins this physical root's actual current catalog and compares the provided parsed state. A caller cannot substitute a separately assembled JSON ledger. Initial readiness still requires the original empty catalog hash. Read-only browser inspection refuses pending initialization and never finishes permissions or readiness itself.

This contract assumes supported native writers and the existing owner/filesystem scope. It is not cryptographic authenticity against arbitrary same-owner catalog editing, fabricated security metadata or owner/administrator policy changes. A root record or descriptor alone does not prove the identity of a later stage/source object or grant deletion rights.

## Small admitted ledger, independent live owner

RestartAdmissionLedger is constructed privately by successful physical-root admission. Validate the required map, its 128-entry/8-MiB bound, every strict 64-KiB descriptor, exact attempt key/origin, stage uniqueness and closed ancestry. Shared ancestors must have consistent job/source proofs. Refuse cross-record source/acceptance/catalog aliases, changed fingerprints for one object, and artifacts aliasing the actual containing catalog. Unsupported fields, future layouts, malformed maps and open/conflicting chains refuse before forensic backup, job adoption or maintenance.

Retain only descriptor data with the admitted root's lifetime. Do not copy historical jobs, request bodies, queue/capture bodies or preferences into that retained ledger. The format-five validation read temporarily parses the complete actual containing catalog; reusing a typed pinned observation without weakening independent verification remains a startup-optimization gate.

Publication projection now combines this immutable admitted ledger with actual live accepted rows. Omitted accepted records are restored; conflicting replacement refuses. Historical generation/routing digests remain descriptive, allowing current jobs and progress to evolve. Format-four persisted fields still do not self-adopt as a trusted startup floor.

Every new format-five record must have its original PreparedRestartAcceptance and creator pins. A private, scoped enrollment permits only that exact candidate through snapshot validation; it grants no capture or IO acknowledgement and is removed on every exit. Generic root controls, detached mutable/const snapshots and equally shaped JSON cannot substitute. Validate the combined descriptor/ancestry set once at enrollment; enforce union bounds across imported, live accepted and pending records. Actual captured publication alone acknowledges a new lease. Rejection, caller abandonment and lost replies retain the established distinctions.

Imported data stays attached to the root rather than being rebuilt as original creator objects or assigned a synthetic live-publication sequence in the global address index. Live floor entries also retain their registry-lifetime stamp to reject reused Manager addresses. The zero-opt-in path uses atomic fast checks; no new timer, worker, HTTP request or pacing delay is introduced.

## Deliberate recovery boundary

Normal immutable restart producers and final acceptance publication remain disabled. For an opted-in format-five root, recoverRestarts defers legacy Committed rewriting and inventory retirement; it cannot fall through to the old mutable marker path. The old image export/verifier refuses all origin-bound formats, including five, before emitting or restoring an incomplete image. Existing formats and portable record export remain separate.

The stage/source owning handoff remains the 12.8 capability: accepting or reopening descriptor data does not reopen a creator, publish its final name, authorize parts deletion or settle all ancestors. Source and stage bytes remain unchanged in the new actual save/shutdown/reopen tests. Independent same-object claims and current consumer/provenance checks are still required before destructive IO.

## Current verification

**1,103 focused assertions pass**, counted without adding historical overlapping totals:

| Scope | Assertions |
| --- | ---: |
| Fifteen registered native suites | 1,007 |
| Actual process-loss probe | 39 |
| Actual isolated native messaging host | 57 |

The new registered root-admission suite passes **80**. It covers actual fresh roots, original native stages and writes, unowned/generic/const-capture refusal, enrollment retry, accepted rollback and reopen, rejected and lost-reply outcomes, fourteen malformed/conflicting ledger modes, eight producer cuts and seven readiness cuts. The latter cuts inject observer exceptions; they are not presented as process exits.

A separate current-Core probe passes **39** checks with **fifteen actual child exits at code 197**, without stack unwinding: eight creation boundaries and seven initialization boundaries. Real Manager admission follows published-root cuts; existing metadata and abandoned stages retain full file IDs, bytes and timestamps. These are controlled process-loss checks, not power-failure durability tests. The probe source and input hashes are tracked; integrate it into the ordinary backend runner before default/new-root production activation.

Fresh-root/origin/compatibility/boundary suites pass 52/99/69/43. All ten overlapping 12.8 native assertion sequences match exactly. Actual host checks exercise both DASH and YouTube preference-reader refusal on malformed/pending five roots, and a positive loopback DASH HTTP path from a ready five root. No browser UI, external video download, installed workflow, physical DPI/accessibility, full backend run or IDM timing is implied.

The exact frozen 12.8 root/format headers plus matching 42 Core objects fail the second identical comparison-prefix assertion: that version does not refuse an undeclared restart-protocol marker in a format-four catalog. Its first assertion matches. A separate constructor probe using those exact prior Core objects refuses both a pending and ready actual format-five root, preserving all files before forensic/recovery writes. Current probe/resource code and unchanged public Manager ABI are used; these are not complete historical application reconstructions.

Verify **457 current source pins**, **42 Core objects**, all actor/product inputs and hashes, five **12.9.0.0** resources, all **456 previous production pins** with thirteen changed-source archives, ten prior actors, previous programs and **91 unchanged installed content hashes**. Fourteen source-reconstruction patches include the changed shared fixture; exact patch bytes follow the repository checkout policy. [Sanitized qualification, reports, process probes and source snapshots](validation/restart-root-admission-12.9/results.json).

## Retained development failures and storage

The first origin actor stopped with zero assertions at its fixture directory setup. An independent probe confirmed that normal inspection opened successfully while the fixture's ownership-change access failed with Windows error 5. Grant the current owner full-control inheritance only on this private checks parent; the same actor then passes all 99 checks. Both reports/probes remain. Production root policies and source assertions were not weakened.

Stop the first owned intermediate compile after review found that a refused protocol promotion could poison a format-four lifetime floor. Reject that promotion before changing the floor, and test same-Manager retry. Preserve its completed objects and stopped partial object. Preserve a second completed intermediate cohort while changing startup retention to the root-owned admitted ledger. The final input/object/program receipts refer to the corrected source; no intermediate cohort is counted as qualified.

A later test run stops at the existing 256-MiB pre-operation reserve before starting another compiler. Lossless compression verifies raw hashes, complete queried file identity and timestamps for **347** inactive reports/documents/static libraries. D: uses WOF LZX; C: inactive top-level receipts use standard NTFS compression. Thirty-two SDK/MSVC library cache files retain exact bytes and are subsequently used by successful native links. Reported stored sizes decrease by about **379 MiB**; this is not a controlled drive-free-space benchmark, and C: free-space fluctuations are not attributed to this build or compression. No prior object deletion was retried, no files were deleted by storage cleanup, and no additional FFmpeg copy was created. Compiler, test and metadata output remain on D: through the existing reserve and unchanged compiler flags.

## Next execution gates

1. Publish an original live acceptance stage only through its own exact accepted containing proof and independently admitted format-five root; preserve all collision, reply-loss and cancellation outcomes.
2. Add qualified artifact reopening after process loss as a separate anchored capability. Match actual volume/file ID/raw length/hash, original stage/source names and complete ancestry; do not mint a CreatedRestartDraft from JSON.
3. Require every ancestor's catalog-bound preparation and matching final acceptance before any retirement. Define resolved/retired ancestry and safe bounded pruning; missing names do not invent tombstones.
4. Integrate normal restart producers and all sixteen caller/adoption lifetimes. Keep default root creation at four and existing-root conversion disabled until the complete protocol is qualified.
5. Reuse typed pinned catalog observations to reduce duplicate startup work, preserving root verification. Move destructive IO off model locks only after the actual owner/adoption fences and outside-lock cancellation/joins exist.
6. Register the process-loss probe in the ordinary runner, install a qualified major candidate, and verify actual desktop/browser/media behavior and matched IDM timing through all background work.

This milestone closes fresh-format admission and qualified startup metadata retention. It does not complete immutable recovery, normal activation or overall IDM parity.


---

# Original-owner final acceptance publication — 12.10

Native **12.10**, Chromium/Firefox source **0.75.74**. This milestone follows 12.9's physically admitted format-five roots and root-owned reopened descriptor ledger. It completes original live-owner final acceptance publication only. It does not activate the normal immutable recovery producer or authorize cleanup.

## Required authority and commit point

RetainedRestartPublication::publish requires an actual live PreparedRestartAcceptance, that exact operation's containing catalog lease, a non-stopped Manager, and the independently admitted physical format-five root. Enrollment, a higher catalog sequence, an imported startup descriptor, a generic control proof or an unrelated Manager cannot substitute for acknowledgement of the actual captured write.

Authorization checks the Manager and registry lifetime, active lease, actual accepted sequence, live retained row, exact immutable descriptor, admitted root envelope and original stage owner's shared ownership block. The resulting strong owner is the canonical enrolled native owner; a raw pointer wrapped in a different shared control block is refused. A fresh lease over already retained metadata must receive its own actual acknowledgement.

The caller acquires a fail-fast per-owner publication guard before taking the model lock. Concurrent/reentrant publication refuses before it can wait on that lock. The publisher does not wait for an unresolved lease and does not join workers under the model lock. Bounded publication IO remains under that lock until caller/adoption fences permit a separate off-lock coordinator. This is an explicit remaining integration limit, not a performance claim.

Pin both ordinary, non-reparse restart and acceptance namespaces. Match the actual acceptance parent identity, not only its path spelling. Pin the original source names against their actual retained creator identities. Preallocate the returned token before final IO. Before the rename, run the observer/checkpoint, then revalidate stop/cancellation, accepted proof, root/descriptor and original creator pins. An observer cannot release the lease or change the root/descriptor and still authorize publication from an earlier check.

The nonreplacement rename of the original stage object is the commit point. A cancellation before it preserves the exact stage for same-owner retry. A cancellation signaled afterward cannot undo publication or report an invented rollback. The operation finishes binding the actual published object when possible and reports its real state.

## Original object through writer retirement and readback

RecoveryJournal::Prepared retains its original parent, writer, raw bytes, complete captured fingerprint and reader. The new private continuation is accessible only through the typed prepared owner. The public generic publish API remains one-shot, preserving its existing refusal and event contract.

After the original writer renames without replacement, retain an independent handle to that same object before retiring the write handle. Keep this bridge through observer exceptions and allocation failure. Reopen that original handle for a byte-writer-excluding reader, verify volume and full 128-bit file ID, verify raw length, rewind explicitly, and compare every raw byte against the original prepared bytes.

Copy the cached fingerprint before transferring bytes or installing the reader handle. Require its move to be nonthrowing. Install the verified reader only after all fallible fingerprint/buffer operations have succeeded. Retrying an allocation failure cannot encounter a half-transferred byte buffer or a lost original object bridge. Close the redundant bridge only after successful reader installation.

The original object's handle alone is insufficient to prove the final name. Independently pin the final filename and require its actual identity/fingerprint to match the original reader and descriptor. A same-byte foreign successor is a conflict. Neither an equal hash nor an expected basename authorizes adopting or overwriting that foreign object. Restore the actual original object to its final name in the private fixture and the same owner can converge normally.

## Explicit phases and returned ownership

PreparedRestartAcceptance exposes atomic Prepared, Published and Pinned phases. The published phase becomes visible immediately after successful rename, before a fallible reply observer. The pinned phase records successful final-name binding. No reader or writer capability is reconstructed from these descriptive phase values.

The private PublishedRestartAcceptance constructor takes the canonical owning prepared object. The result is non-default-constructible and noncopyable, exposes readonly path/descriptor/fingerprint/source count, and keeps the original final/source pins alive after the caller and containing lease are released. It exposes no cleanup, inventory retirement or source-creator constructor.

Lost replies at rename, write-handle retirement, original-object binding and final-name binding preserve real state. The same owner and valid accepted lease resume the private continuation without a second rename. Repeated successful retrieval returns the same pinned object. Releasing the accepted lease before a later retry refuses new authority; qualified reopening after owner loss remains separate work.

## Current qualification

**1,250 focused native/host/process assertions pass**, plus **76 separate browser Node checks**.

| Scope | Assertions |
| --- | ---: |
| Sixteen registered native suites | 1,154 |
| New original-owner final publication suite (included above) | 147 |
| Separate root process-loss probe | 39 |
| Actual isolated native messaging host | 57 |

Current production input pins: **458**. All five production programs report **12.10.0.0**.

The new registered RestartFinalPublicationTests exercises native chains of 1, 2, 8 and 128 generations, immutable payload preservation, unchanged source/catalog objects, exact ordered events, original-owner lifetime, idempotence, byte-write/rename exclusion, premature publication, fresh-lease acknowledgement, format-four refusal, foreign Manager/lease/owner and borrowed control-block refusal.

It also covers five pre-rename observer mutations, early/late precommit cancellation, postcommit cancellation, four lost-reply boundaries, foreign/equal-byte final collisions, a same-byte final-name successor, concurrent publisher refusal and stopped Manager refusal. Thirty-three allocation budgets inject failure after actual write-handle retirement; every case preserves the actual original published object and converges using the same original owner.

Five actual child processes exit at code 197 without stack unwinding: before final publication, after rename, after write-handle retirement, after original-object binding and after final-name pinning. Reopen the actual Manager, verify the admitted descriptor and unchanged original source, and refuse to resurrect a publisher from imported data. These are controlled process-loss tests, not power-failure durability tests.

The separate current-Core root process-loss probe runs fifteen additional child exits across fresh-root creation and readiness. The generic staging suite keeps its exact previous 144-assertion sequence, including its one-shot public API behavior. All fifteen overlapping 12.9 native assertion sequences are compared exactly. Historical totals are not added to the current release count.

Actual isolated native-host checks cover malformed/pending root refusal, request identity preservation, unchanged metadata and successful controlled-loopback DASH access. Three browser Node fixture scripts cover receipt errors, paused POST capture and exact request-context handling; they do not establish installed browser behavior.

Verify current source pins, all 42 Core objects, actor/product dependencies, resource and five 12.10.0.0 program versions. Verify previous production inputs through unchanged bytes or exact before-source archives, all previous actor/program artifacts, and 91 unchanged installed file hashes. Reconstruction patches and the private process probe source preserve their raw bytes in tracked evidence. [Sanitized results and input/artifact records](validation/restart-final-publication-12.10/results.json).

## Storage and operational scope

Build and fixture output stay on D: with a 256-MiB target-volume reserve. The private checks parent receives current-owner full-control inheritance for the existing ownership fixture; production root permissions are unchanged. Additional cached compiler/SDK libraries, tools and symbols are compressed losslessly, with raw hashes, complete file IDs and timestamps verified. The second library pass stopped at its strict post-compression assertion; only its preceding 92 verified entries are counted. The retained failed pass is not presented as a completely successful cleanup. No old rejected deletion is retried, no user download is removed, and no additional FFmpeg payload copy is created. Package staging reuses verified static/runtime payloads through links.

Publishing this milestone does not install UDM or reload browser extensions on this PC. No full backend suite, installed browser/UI, external media download, physical DPI/accessibility or paired IDM timing claim follows from these focused tests.

## Remaining execution gates

1. Add qualified artifact/source reopening after process loss, independently anchored to the admitted root and exact volume/file identity/raw length/hash. Never construct an original creator from JSON, path spelling or an equal-byte successor.
2. Require each ancestor's catalog-bound preparation and matching final acceptance before retiring any inventory. Publishing a head with a complete source chain does not publish every ancestor's independent acceptance.
3. Define durable resolved/retired ancestry, safe bounded pruning and tombstone rules. Missing files are not accepted retirement evidence.
4. Integrate normal producers and all caller/adoption lifetimes. Keep default fresh-root format four and existing-root conversion disabled until the entire protocol is qualified.
5. Move destructive IO off model locks only with original-owner/adoption fences and outside-lock cancellation/joins; reuse typed pinned observations to avoid duplicate startup parsing without weakening root verification.
6. Resume full installed browser/UI/accessibility and paired IDM performance acceptance separately. Complete parity is not established by protocol qualification.



## Exact checkout-byte audit

A post-commit Windows checkout audit found 28 inherited inputs whose Git newline conversion did not reproduce their qualified build bytes: 23 LF-only files and five existing mixed-ending files. Add narrowly scoped checkout attributes: preserve LF for the former and exact raw bytes for the latter. Stage the existing qualified bytes for the five mixed-ending inputs; comparison ignoring line-ending whitespace finds no source logic change. No historical tag or executable is rewritten. The already built programs and package remain qualified because their actual compiler input files are unchanged. The final release commit is checked against all 458 production input hashes and exact raw reconstruction patches/source snapshots before push.

## Changed-file inventory

- `.gitattributes`
- `CHANGELOG.md`
- `browser/README.md`
- `browser/chromium/manifest.json`
- `browser/firefox/manifest.json`
- `docs/architecture.md`
- `docs/changelog-12.8-to-12.10.md`
- `docs/file-info-pending-admission-architecture.md`
- `docs/idm-parity-architecture-plan.md`
- `docs/idm-parity-execution-plan-20261107.md`
- `docs/next-major-release.md`
- `docs/release-v12.10.md`
- `docs/restart-acceptance-catalog-binding-plan-11.70.md`
- `docs/restart-final-publication-12.10.md`
- `docs/restart-root-admission-12.9.md`
- `docs/validation/release-12.10/artifacts.json`
- `docs/validation/release-12.10/checks.json`
- `docs/validation/release-12.10/package.json`
- `docs/validation/restart-final-publication-12.10/baseline/reconstruct-browser__chromium__manifest.json.patch`
- `docs/validation/restart-final-publication-12.10/baseline/reconstruct-browser__firefox__manifest.json.patch`
- `docs/validation/restart-final-publication-12.10/baseline/reconstruct-native__Core.hpp.patch`
- `docs/validation/restart-final-publication-12.10/baseline/reconstruct-native__CreatedRestartDraft.hpp.patch`
- `docs/validation/restart-final-publication-12.10/baseline/reconstruct-native__PreparedRestartAcceptance.hpp.patch`
- `docs/validation/restart-final-publication-12.10/baseline/reconstruct-native__PublicationCatalogProof.hpp.patch`
- `docs/validation/restart-final-publication-12.10/baseline/reconstruct-native__RecoveryJournal.hpp.patch`
- `docs/validation/restart-final-publication-12.10/baseline/reconstruct-native__RestartCatalogTestFixture.hpp.patch`
- `docs/validation/restart-final-publication-12.10/baseline/reconstruct-native__RetainedRestartPublication.hpp.patch`
- `docs/validation/restart-final-publication-12.10/baseline/reconstruct-native__Version.hpp.patch`
- `docs/validation/restart-final-publication-12.10/baseline/reconstruct-native__backend-tests.json.patch`
- `docs/validation/restart-final-publication-12.10/results.json`
- `docs/validation/restart-final-publication-12.10/source-snapshot/ProtocolProcessLoss.cpp.txt`
- `docs/validation/restart-root-admission-12.9/baseline/reconstruct-browser__chromium__manifest.json.patch`
- `docs/validation/restart-root-admission-12.9/baseline/reconstruct-browser__firefox__manifest.json.patch`
- `docs/validation/restart-root-admission-12.9/baseline/reconstruct-native__Backup.hpp.patch`
- `docs/validation/restart-root-admission-12.9/baseline/reconstruct-native__CatalogAdmissionRegistry.hpp.patch`
- `docs/validation/restart-root-admission-12.9/baseline/reconstruct-native__CatalogCompatibility.hpp.patch`
- `docs/validation/restart-root-admission-12.9/baseline/reconstruct-native__CatalogFormat.hpp.patch`
- `docs/validation/restart-root-admission-12.9/baseline/reconstruct-native__CatalogRootOrigin.hpp.patch`
- `docs/validation/restart-root-admission-12.9/baseline/reconstruct-native__Duplicates.cpp.patch`
- `docs/validation/restart-root-admission-12.9/baseline/reconstruct-native__FreshCatalogRoot.hpp.patch`
- `docs/validation/restart-root-admission-12.9/baseline/reconstruct-native__PublicationCatalogProof.hpp.patch`
- `docs/validation/restart-root-admission-12.9/baseline/reconstruct-native__RestartAcceptanceDescriptor.hpp.patch`
- `docs/validation/restart-root-admission-12.9/baseline/reconstruct-native__RestartCatalogTestFixture.hpp.patch`
- `docs/validation/restart-root-admission-12.9/baseline/reconstruct-native__Version.hpp.patch`
- `docs/validation/restart-root-admission-12.9/baseline/reconstruct-native__backend-tests.json.patch`
- `docs/validation/restart-root-admission-12.9/results.json`
- `docs/validation/restart-root-admission-12.9/source-snapshot/PriorRootReader.cpp.txt`
- `docs/validation/restart-root-admission-12.9/source-snapshot/ProtocolProcessLoss.cpp.txt`
- `drivers/signed-network/CaptureSession.hpp`
- `native/Backup.hpp`
- `native/BrowserCookies.hpp`
- `native/CatalogAdmissionRegistry.hpp`
- `native/CatalogCompatibility.hpp`
- `native/CatalogFormat.hpp`
- `native/CatalogRootOrigin.hpp`
- `native/Core.hpp`
- `native/CreatedRestartDraft.hpp`
- `native/Duplicates.cpp`
- `native/FreshCatalogRoot.hpp`
- `native/GlobalLimiter.hpp`
- `native/GrabberBrowserSession.hpp`
- `native/MonitorTests.hpp`
- `native/PreparedRestartAcceptance.hpp`
- `native/PublicationCatalogProof.hpp`
- `native/PublishedRestartAcceptance.hpp`
- `native/README.md`
- `native/RecoveryJournal.hpp`
- `native/RestartAcceptanceDescriptor.hpp`
- `native/RestartAdmissionLedger.hpp`
- `native/RestartCatalogTestFixture.hpp`
- `native/RestartFinalPublicationTests.cpp`
- `native/RestartRootAdmissionTests.cpp`
- `native/RetainedRestartPublication.hpp`
- `native/Version.hpp`
- `native/backend-tests.json`
