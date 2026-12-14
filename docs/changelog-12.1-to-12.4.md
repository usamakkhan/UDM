# UDM 12.1 → 12.4 — complete accumulated changelog

Release **12.4**, browser integration **0.75.68**. Base: published **v12.1**, commit `4b5aa73a4d24cb20e4c63fdaa000530232931abd`. This document covers every local milestone since that release: **12.2 / 0.75.66**, **12.3 / 0.75.67**, **12.4 / 0.75.68**. No intermediate version is invented or retrospectively stamped onto an old executable.

## What users receive

- The nested queue picker and queue-name prompt now follow English/Spanish display language in loading, failure, retry, prepared and populated states. Open lists defer relabeling; typed names, canonical queue identity and local flags survive.
- Restart cleanup refuses ambiguous or unsupported live job IDs, including case aliases across distinct jobs and changes introduced during the cleanup callback. Once ambiguity is removed, a fresh valid recovery can retry normally.
- Recovery journal creation uses an explicit live prepared writer and nonreplacement publication, preserving the original file identity through flush, rename and reader binding. Failed or abandoned stages remain available rather than being guessed safe to delete.
- All five native executables report **12.4.0.0**. Chromium and Firefox manifests report **0.75.68**. Browser runtime JavaScript, permissions and capture algorithms are unchanged from v12.1.

## Current validation versus historical evidence

| Scope | Passing assertions | When |
| --- | ---: | --- |
| Thirteen native recovery/staging suites | 1,168 | Current 12.4 |
| Actual isolated native messaging host | 48 | Current 12.4 |
| Browser Node memory/VM fixtures | 76 | Current release preparation |
| Installer lock/uninstall isolation fixture | 10 | Current release preparation |
| Queue-language milestone native/UI/host | 21,022 | Historical 12.2 qualification |
| Live-ID milestone native/host | 922 | Historical 12.3 qualification |

Current release checks total **1,302**. Historical totals overlap and must not be added to current coverage. The current staging suite contributes 144 checks, including five actual child-process exits without stack unwinding. Six overlapping recovery suite assertion sequences match 12.3 exactly. These are not power-failure tests, a full backend/reference run, a 12.4 GUI rerun, physical DPI/accessibility acceptance, installed browser downloads or a fresh IDM comparison.

Qualification verifies **453 production source pins**, **42 Core objects**, all current product/actor input closures and hashes, version resources in five programs, and **91 unchanged normally installed file content hashes**. Release publication does not install the app or reload the browser on this PC.

## Evidence chronology and retained limitations

The implementation records below describe each milestone at the time it was built. Their statements that no installer or publication occurred apply to that development milestone. The final 12.4 package and publication supersede the release boundary; the original test scopes, failures and open authority requirements remain unchanged.


## Queue-choice language and File Info selector workflow — 12.2


Local native candidate **12.2**, Chromium/Firefox source manifests **0.75.66**. Published release remains **12.1 / 0.75.65**. All five native programs are built; this work creates no installer, performs no installation and makes no Git publication.

### Queue picker presentation

The nested Select a queue dialog previously used English captions and labels even after File Info's main selectors followed Spanish. Add fifteen explicit owned resources for title, loading/ready/unavailable phases, processing/remember flags, actions, creation/name prompts and fixed validation messages. Existing English wording and geometry remain unchanged. The loading, failed, retry and populated states now use a stored phase rather than deriving state from displayed text.

An acknowledged language change updates existing captions before consuming an advisory result. The prepared-list path also installs the language pulse, without starting a second queue reader. The queue-name prompt relabels its title, label and commands while leaving its unaccepted edit untouched. This is scoped to the queue picker; the generic prompt and other dialogs are not silently translated.

### One captured queue cohort

QueueChoiceView adds explicit default role metadata. captureQueueChoiceView collects ordered canonical names, existing English/collision labels and only recognized Download/Synchronization roles under the caller's existing protected read. QueueChoiceTask, FileInfoActionTask, BatchPreparationTask and BatchInitialTask use the same capture. Start and suppressed-prompt paths still skip unused queue work. Unknown roles and legacy observations do not gain default meaning from an English alias.

The display helper reuses the main shell's existing localized role/collision rules. Custom names, ampersands, Unicode and format-like sequences remain literal. Source metadata owns its strings; changing the catalog later cannot mutate an earlier cohort. Nothing here changes queue keys, saved data, ownership receipts, admission protocols, transfer authorization or eventual backend revalidation.

The picker keeps its own local cohort, including newly typed names. Creating a local queue updates only that draft; the accepted choice still reports its canonical name and create/start/remember flags. Existing duplicate-name and length validation is preserved. Cancel and Schedule keep their original outcome contract. No second Manager read is added for translation or local creation.

### Open dropdown behavior

Caption locale and applied queue-label locale are tracked independently. While a dropdown is open, the picker updates surrounding text but defers list rebuilding, including English → Spanish → English → Spanish changes. After close, it adopts the latest language and retains canonical selection. The open-state check precedes label projection. Ready/failed/prepared controls keep their handles and availability rules.

The actual main File Info category/queue behavior introduced in 12.1 is now exercised directly as well. Its category and queue dropdowns remain open through language changes while a real writer holds Manager. Closed lists adopt the latest language, keep selected identity and top row, preserve a Unicode destination draft, and emit no CBN_SELCHANGE command. Job data and durable catalog bytes/timestamps remain unchanged during those language transitions. Cancel does not apply the unaccepted category, queue or destination.

These are owned native workflows, not an installed-browser or physical-DPI comparison with IDM.

### Focused qualification

| Current suite | Assertions |
| --- | ---: |
| QueueChoiceTextTests | 140 |
| QueueChoiceTaskTests | 79 |
| FileInfoActionTaskTests | 83 |
| BatchInitialTaskTests | 79 |
| BatchAdmissionTests | 103 |
| LocalizationTaskTests | 1,065 |
| FileInfoSelectorTextTests | 16 |
| Native subtotal | **1,565** |
| Existing seven-mode QueueChoiceUiTests | 81 |
| New queue-choice language/theme/mode matrix | 1,184 |
| Existing 32-case File Info status UI | 17,884 |
| New actual main File Info selector workflow | 260 |
| Owned UI subtotal | **19,409** |
| Actual native messaging host | **48** |
| Total | **21,022** |

The new queue-language fixture repeats cancel, choose, retry, create, schedule, empty and prepared modes under both initial languages and theme modes: 28 cases. Catalog writers are held before reading and after capture. Prepared mode starts zero readers; retry consumes the failure then performs one fresh advisory read. UI pulses and paint remain usable while the writer holds the model. Local creation does not save a queue. Accepted names/flags remain canonical, and all cases leave catalog contents unchanged.

The four main File Info selector cases cover both starting languages and theme modes, actual category and queue popups, repeated language changes, selection/top-row retention, literal drafts, no selection-change command, joined Cancel and zero sentinel HTTP requests. The prior 17,884 status assertion records match 12.1 exactly. Host tests use separate synthetic roots and controlled loopback requests; their positive HTTP control is distinct from the zero-request File Info fixtures.

A frozen exact 12.1 Ui/QueueChoiceUi window implementation fails the new title-language assertion. It uses the current reader ABI, Core/resources and identical observer. This is a scoped source-level GUI counterexample, not a historical whole-application reconstruction.

All five programs report **12.2.0.0**. Qualification verifies **453 production pins, 42 Core objects**, actor/product input and artifact hashes, all **452** previous source inputs (eleven exact changed inputs archived), previous programs/objects and **91 normally installed file content hashes**. Only Transfer, DashManifest and Bridge Core units rebuild. Both browser manifests advance; their scripts and permissions are unchanged.

[Complete sanitized qualification](validation/queue-dialog-language-12.2/results.json).

### Retained build and storage failures

The first main-selector fixture compile incorrectly passed CWnd pointers to the Win32 HWND-only IsWindowEnabled function. It now calls the MFC control method. This is a test-only API correction, not an application change.

The corrected compile produced its object, then the combined invocation failed with linker LNK1102. A fresh split compile later failed C1060 under low virtual-memory headroom. Neither failure is counted as a pass. The final fixture independently links the completed original object after verifying the current source/include hashes, unchanged inputs and timestamps preceding the object, plus the same Core/resource/library set. That executable then passes all 260 actual workflow assertions. The five production programs had already built successfully. No pacing delay, disabled guard or product workaround was added to accommodate the test host.

A build preparation attempt also stopped at its 256 MiB free-space reserve before resource generation. A subsequent restart had overwritten the complete partial manifest; the bounded helper now resumes only a verified complete 42-object partial set. The final resource/program/input checks pass. This adaptation is private build orchestration, not a runtime change.

Automatic approval review rejected deleting three completed installer-test files with “blocked by policy”; they were not deleted. Lossless compression was used instead, with before/after SHA-256 and timestamps verified. Further inventory initially counted hundreds of old helper paths, but **280 candidate helper paths resolve to just two physical file identities** (140 links each). Only those two underlying historical helpers needed additional compression, so path count was not a measure of reclaimable space. Do not delete or rewrite those links as an assumed deduplication fix.

The first two bounded compression passes increased reported C: free space by about **407.6 MiB** and **126.2 MiB** respectively. A later pass compressed two published-hash-matching historical helpers. Records preserve exact paths, hashes and observed free space; background pagefile activity means free-space deltas are not a controlled allocation benchmark. No files, source or setup assets were deleted. C: remains low on space; the completed build is preserved.

A separate inventory command encountered intentionally denied ACL-test stage directories. It changed no permissions and did not establish a complete inventory. The completed read-only inventory and all compiler/fixture processes have ended. The original 11.94 cleanup-review rejection remains respected.

### Repeating and next work

QueueChoiceTextTests is registered in native/backend-tests.json. QueueChoiceUiTests, QueueChoiceLanguageUiTests and FileInfoSelectorWorkflowUiTests are explicit Windows-subsystem targets in native/build.ps1. Build named targets with BackendTestsOnly, BackendTestNames, OmitDebugSymbols and UseInstalledToolchain. Run each executable with one fresh output directory; provide existing media helpers/assets for File Info fixtures, and run UI cohorts sequentially. On a memory-constrained host, release compiler memory before linking and retain exact input/object receipts when reusing a completed object.

The next presentation work is the nested schedule/refresh/ZIP workflows and the main batch selectors. The full backend/reference suite, physical DPI/accessibility, installed browser/media acceptance, foreground/dialog timings, complete durable recovery authority and matched IDM measurements including background work remain open. These focused results close source-owned selector language coverage, not whole-app IDM parity.

## Live restart identity ambiguity — 12.3


Local native candidate **12.3**, Chromium/Firefox source manifests **0.75.67**. This is a live cleanup correction, not a new acceptance format. Published boundary remains **12.1 / 0.75.65**; the preceding 12.2 queue-language candidate remains local. No installer, installation, commit or publication is included.

### Reproduced gap

Canonical recovery already refused two distinct Job objects with exactly equal IDs during its initial graph walk. That lookup was case-sensitive, even though supported job/parts IDs share a Windows hexadecimal namespace. Its post-observer protection walk did not validate IDs. The later immutable input image checked paths but did not reject duplicate/case-aliased, missing or unsupported IDs.

As a result, distinct objects could occupy the same ID namespace while recovery still retired an inventoried old file and its committed receipt. The frozen 12.2 source reproduces this with two unrelated live jobs whose 32-character IDs differ only in A–F case. Their paths are explicit and do not accidentally protect the test inventory. The issue is inability to establish unambiguous live ownership; the fixture does not claim a real user's active video was lost.

### Production correction

RestartLiveProtection::jobIdentityKey validates exactly 32 ASCII hexadecimal characters and folds A–F only into a comparison key. Stored IDs, complete row values, filenames and paths retain their original spelling. The helper does not read the filesystem, acquire a model lock or grant cleanup authority.

The initial recovery graph walk now rejects null jobs, unsupported IDs and distinct objects sharing the same normalized ID. Rejected-generation lookup uses the same comparison namespace, while sameGeneration still compares the original exact row identity and generation fields. A case alias does not become proof of an accepted or rejected generation.

After restart-cleanup-ready callbacks, the current protection graph is independently validated again before any receipt claim or inventory retirement. This catches newly registered roots, attached tracks and null/ambiguous nodes. The initial valid observation cannot stand in for this later graph.

Immutable input capture applies the same ID rule. An unsupported/ambiguous image is invalid, protects inventory conservatively and cannot match a current graph. Shared references and cycles involving the **same Job object** still deduplicate before identity insertion. Distinct objects sharing an ID refuse. A single unrelated uppercase ID remains supported. Empty-graph and path/retained-output semantics remain unchanged.

The ordinary model lease still spans classification and handle deletion. No timer, pacing delay, catalog rewrite, background IO worker or extra filesystem probe was added. Only normalized ID keys are retained; no request body or complete job graph is cloned by input validation.

### Actual recovery coverage

RestartLiveIdentityTests exercises eighteen graph modes at two boundaries: before recovery and inside the cleanup observer. Its **36 actual recovery cases pass 216 assertions**.

The modes include ordinary cleanup, aliases in separate roots, parent/track, sibling tracks and different depths; exact duplicate roots/tracks; empty, absent, numeric, null, short, nonhexadecimal, embedded-NUL and overlong IDs; a null Job; an unrelated uppercase ID; and repeated references to the same object.

Each case creates a tiny private committed receipt, exact inventoried partial and unrecorded neighbor. Refused cases preserve original inventory and receipt bytes, the current job row, neighbor, and durable catalog bytes/timestamp. Removing the ambiguity then permits a fresh pass to retire only that original inventory and receipt. Positive controls still clean up on their first pass. The input image's validity/matching/protection decisions are checked against the same graph.

These are source-owned legacy committed-receipt tests. Fresh-marker rewriting and its writer-to-reader binding are separate, still-open work. A callback introduced after a fresh marker is written is not evidence that this patch keeps that marker's old bytes unchanged; that path was not the fixture's claim.

### Current focused results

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

### Build, storage and prior evidence

All five native programs report **12.3.0.0**. Verify **453 production pins, 42 Core objects**, current actor/product input and artifact hashes, all 453 prior source inputs (six exact changed inputs archived), prior programs/objects and eleven previous actor artifacts/input closures. **91 normally installed file content hashes** still match their baseline. Duplicates, Transfer, DashManifest and Bridge Core units rebuild. Browser changes are paired manifest increments only; scripts and permissions are unchanged.

To limit peak tool memory, the private build invokes the compiler and linker sequentially in separate processes using the existing compiler flags, runtime and system libraries. The App compiler completed, but the free-space reserve stopped the following link. Preserve its exact completed object and source closure. After verified lossless compression of a retained fixture installer, the build links that object without compiling it again. No object patch, changed optimization level or source workaround is used.

The storage pass standard-compresses 84 reviewed report/manifest files, verifying exact bytes, file identities and timestamps and adding no reparse backing. A separate retained test executable uses lossless executable compression with bytes/identity/timestamp verification. The earlier directory-deletion rejection remains respected: no files were deleted, renamed or replaced. Neither pass touches state/catalog data or creates media-helper copies. Free-space deltas include background activity; both drives remain constrained.

No running user application, browser extension, installed data directory or published asset is replaced. Prior source, artifact and installed checks refer to content hashes, not a claim that every filesystem attribute stayed unchanged.

### Remaining recovery authority and next steps

This fixes live namespace eligibility; it does not establish acceptance. The [catalog-bound acceptance plan](restart-acceptance-catalog-binding-plan-11.70.md) still requires independently trusted physical roots, exact created draft/acceptance writer bindings, retained catalog decisions, all-acceptances-before-retirement, durable resolved/retired ancestry and alias/adoption fences. Existing legacy fresh-marker rewriting remains explicit. Format five is still refused by normal Managers. Destructive recovery must not move off-lock based on an identity key or an input image.

Next implement the complete original acceptance-stage writer → catalog-bound preparation → publication/rebind chain with retained decisions, then qualify the fresh higher-format producer/reader route before integrating it into normal recovery. Preserve all sixteen caller-family ownership and rollback contracts. Installed browser/media acceptance and paired IDM publication/completion/background-work measurements remain independent gates; this turn supplies no speed or whole-app parity claim.

## Original-writer restart staging — 12.4


UDM **12.4**, Chromium/Firefox source **0.75.68**. This milestone separates stage preparation from publication while retaining the original native file object. Release packaging and publication are recorded separately in [release notes](release-v12.4.md). Historical 12.2 and 12.3 documents retain their original local-candidate status.

### Problem and implementation

The existing createNew operation performed creation, writing, flush, rename and reader binding in one call. A future catalog-bound acceptance coordinator needs a live prepared writer that can be retained before deciding whether publication is authorized. A pathname, matching content hash or successfully parsed record cannot substitute for that ownership.

RecoveryJournal now exposes prepareNew and a noncopyable Prepared capability. Preparation pins the immediate ordinary parent directory, creates a unique stage with CREATE_NEW relative to that handle, writes the bounded original bytes, flushes them, verifies the writer's length and captures the original volume/file identity and raw fingerprint. Prepared owns the parent, writer, intended final name, stage name and payload. Its descriptive fingerprint does not grant acceptance or cleanup authority.

Two closed purposes choose the stage namespace: RestartDraft retains `.udm-restart-<guid>.stage`; AcceptanceCandidate uses `.udm-restart-acceptance-<guid>.stage`. Unknown purposes refuse. AcceptanceCandidate names a possible future object; it does not validate an acceptance descriptor or prove that a catalog committed it. Both retain the existing 32 MiB bound and reject relative paths, alternate streams and unsupported destinations.

Publication renames the original writer relative to its pinned parent with replacement disabled. A foreign final file, even one containing identical bytes, remains intact. A collision before the rename leaves the original prepared writer available for an explicit retry. Successful rename marks the capability published before invoking observers, preventing a callback exception from permitting a second publication.

A read bridge retains the original object while the writer closes. The final reader is reopened from that bridge with byte-write exclusion; volume/file identity, length and every raw byte are checked. Only after exact readback does the reader adopt the previously computed fingerprint and payload. Namespace replacement cannot silently bind a different file. Same-size mutation, growth or a competing writer during the close boundary refuses binding.

The existing createNew API delegates to prepareNew followed by publish. Original legacy event names and ordering remain creation, flush, publication, writer close and binding. Acceptance-purpose events use their separate prefix. The normal original-draft producer therefore exercises the shared mechanism without enabling a new on-disk recovery format.

Destruction closes held handles and preserves abandoned stages. It does not delete by prefix, infer ownership from a name or retire an inventory. Post-rename failures preserve the published record; pre-rename failures preserve the stage. This favors retained evidence over unauthorized cleanup.

### Focused validation

RecoveryJournalStageTests passes **144 assertions**, covering both purposes and empty, embedded-NUL, UTF-8 BOM and 1,048,585-byte bodies. It checks raw fingerprints, original identities, writer/rename exclusion, parent retention, event order, one-shot publication, foreign and identical-byte collisions, same-stage retry, simultaneous preparations, abandoned stages and an existing-directory target.

Observer exceptions are injected at all five boundaries. Writer-close cases exercise same-object byte mutation, growth, a competing writer and namespace replacement. Five separate native child processes exit with code 197 at creation, flush, publication, writer close and binding, without C++ stack unwinding. The parent verifies the exact observed object, fingerprint, bytes and stage/final namespace afterward. These are actual process-loss tests; they do not establish power-loss or storage-controller durability.

The current run also covers draft creation, created generations, enclosing publication scope, live identity eligibility, committed/rejected receipts, ancestry chains, restart records, acceptance descriptors/anchors, decision snapshots and catalog-format compatibility. See [sanitized results and complete build input hashes](validation/restart-stage-12.4/results.json). The release notes give final verified totals; historical 12.2 UI counts are not represented as a current UI rerun.

### Build and remaining authority

The native build retains 42 Core objects with exact source/include hashes and produces all five version-stamped programs. Queue, FileWorkflows, Duplicates, Transfer, DashManifest, Bridge and CaptureAdmission rebuild for the changed header closure. Compiler and linker run separately with the existing optimization, runtime and system-library settings; completed objects are retained and verified. Objects and compiler scratch use the repository's ignored local media-cache area to reduce pressure on C:. No new FFmpeg copy is required.

The fingerprint's hash is computed once before publication and reused only after exact readback. This adds an explicit writer-length query and a prepared-owner object; it is not a demonstrated speed optimization. There is no paired IDM timing result for this milestone.

Still required: independently trusted physical roots; exact catalog-bound preparation and retained committed disposition; immutable acceptance publication; durable resolved/retired ancestry; all required acceptances before any retirement; caller-family adoption/publication fences; safe off-lock ownership and shutdown. Existing legacy fresh-marker rewriting remains separate. Normal Managers still refuse format five. Full backend/reference, installed browser/media, physical accessibility/DPI and matched IDM measurements remain open. The [acceptance plan](restart-acceptance-catalog-binding-plan-11.70.md) remains the execution authority.

## Source and test inventory relative to v12.1

This inventory includes all tracked modifications and newly added source/evidence documents in the release. Generated executables, media binaries, private catalogs, compiler objects and local trace paths are excluded from Git. GitHub source archives are generated from the release tag.

- `CHANGELOG.md`
- `browser/README.md`
- `browser/chromium/manifest.json`
- `browser/firefox/manifest.json`
- `docs/architecture.md`
- `docs/changelog-12.1-to-12.4.md`
- `docs/file-info-pending-admission-architecture.md`
- `docs/idm-parity-architecture-plan.md`
- `docs/idm-parity-execution-plan-20261107.md`
- `docs/next-major-release.md`
- `docs/queue-dialog-language-12.2.md`
- `docs/release-v12.4.md`
- `docs/restart-acceptance-catalog-binding-plan-11.70.md`
- `docs/restart-live-identities-12.3.md`
- `docs/restart-stage-12.4.md`
- `docs/validation/queue-dialog-language-12.2/results.json`
- `docs/validation/release-12.4/browser-checks.json`
- `docs/validation/release-12.4/installer-lock-lifecycle.json`
- `docs/validation/release-12.4/package.json`
- `docs/validation/restart-live-identities-12.3/results.json`
- `docs/validation/restart-stage-12.4/results.json`
- `native/BatchAdmissionTask.hpp`
- `native/BatchAdmissionTests.cpp`
- `native/BatchInitialTask.hpp`
- `native/BatchInitialTaskTests.cpp`
- `native/Duplicates.cpp`
- `native/FileInfoActionTask.hpp`
- `native/FileInfoActionTaskTests.cpp`
- `native/FileInfoSelectorWorkflowUiTests.cpp`
- `native/Localization.hpp`
- `native/QueueChoiceLanguageUiTests.cpp`
- `native/QueueChoiceTask.hpp`
- `native/QueueChoiceTaskTests.cpp`
- `native/QueueChoiceText.hpp`
- `native/QueueChoiceTextTests.cpp`
- `native/QueueChoiceUi.hpp`
- `native/README.md`
- `native/RecoveryJournal.hpp`
- `native/RecoveryJournalStageTests.cpp`
- `native/RestartLiveIdentityTests.cpp`
- `native/RestartLiveProtection.hpp`
- `native/Ui.hpp`
- `native/Version.hpp`
- `native/backend-tests.json`
- `native/build.ps1`

## Release assets and upgrade

Download the x64 setup, paired browser ZIP, this complete changelog and SHA256SUMS.txt from [v12.4](https://github.com/usamakkhan/UDM/releases/tag/v12.4). The setup is unsigned; the compiler signature and all packaged native versions are checked. Unchanged media/network/type-library inputs are hash-verified against v12.1 and reused without additional FFmpeg copies. Current assets are checked against the source tree; both browser ZIP variants are verified byte for byte.

Close UDM and browsers using its connector before running setup. Reload an existing unpacked browser integration after its files are upgraded and confirm 0.75.68. Firefox files are not a Mozilla-signed store package. Installation, extension activation and live playback/download acceptance remain separate from publishing.

## Remaining IDM parity work, in execution order

1. Establish independent physical-root trust and an exact retained catalog disposition for each prepared acceptance object. A fingerprint or unrelated catalog save is not acceptance.
2. Finish immutable acceptance publication, resolved/retired ancestry and all-acceptances-before-retirement integration. Keep legacy fresh-marker rewriting explicit; do not activate format five through this staging API.
3. Complete all caller-family adoption/publication fences and lifecycle contracts before moving destructive IO off-lock. Join workers without holding ModelLock.
4. Extend presentation coverage to nested schedule/refresh/ZIP workflows and batch selectors; qualify physical DPI, accessibility and the installed browser/desktop path.
5. Compare IDM and UDM with matched files, publication/completion timestamps and all background work. This release does not demonstrate universal speed superiority or whole-app parity.

See [release notes](release-v12.4.md), [current exact build and native/host evidence](validation/restart-stage-12.4/results.json), [package manifest](validation/release-12.4/package.json), [browser fixtures](validation/release-12.4/browser-checks.json), [installer lock fixture](validation/release-12.4/installer-lock-lifecycle.json) and [the acceptance execution plan](restart-acceptance-catalog-binding-plan-11.70.md).
