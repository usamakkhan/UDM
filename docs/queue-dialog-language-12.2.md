# Queue-choice language and File Info selector workflow — 12.2

Local native candidate **12.2**, Chromium/Firefox source manifests **0.75.66**. Published release remains **12.1 / 0.75.65**. All five native programs are built; this work creates no installer, performs no installation and makes no Git publication.

## Queue picker presentation

The nested Select a queue dialog previously used English captions and labels even after File Info's main selectors followed Spanish. Add fifteen explicit owned resources for title, loading/ready/unavailable phases, processing/remember flags, actions, creation/name prompts and fixed validation messages. Existing English wording and geometry remain unchanged. The loading, failed, retry and populated states now use a stored phase rather than deriving state from displayed text.

An acknowledged language change updates existing captions before consuming an advisory result. The prepared-list path also installs the language pulse, without starting a second queue reader. The queue-name prompt relabels its title, label and commands while leaving its unaccepted edit untouched. This is scoped to the queue picker; the generic prompt and other dialogs are not silently translated.

## One captured queue cohort

QueueChoiceView adds explicit default role metadata. captureQueueChoiceView collects ordered canonical names, existing English/collision labels and only recognized Download/Synchronization roles under the caller's existing protected read. QueueChoiceTask, FileInfoActionTask, BatchPreparationTask and BatchInitialTask use the same capture. Start and suppressed-prompt paths still skip unused queue work. Unknown roles and legacy observations do not gain default meaning from an English alias.

The display helper reuses the main shell's existing localized role/collision rules. Custom names, ampersands, Unicode and format-like sequences remain literal. Source metadata owns its strings; changing the catalog later cannot mutate an earlier cohort. Nothing here changes queue keys, saved data, ownership receipts, admission protocols, transfer authorization or eventual backend revalidation.

The picker keeps its own local cohort, including newly typed names. Creating a local queue updates only that draft; the accepted choice still reports its canonical name and create/start/remember flags. Existing duplicate-name and length validation is preserved. Cancel and Schedule keep their original outcome contract. No second Manager read is added for translation or local creation.

## Open dropdown behavior

Caption locale and applied queue-label locale are tracked independently. While a dropdown is open, the picker updates surrounding text but defers list rebuilding, including English → Spanish → English → Spanish changes. After close, it adopts the latest language and retains canonical selection. The open-state check precedes label projection. Ready/failed/prepared controls keep their handles and availability rules.

The actual main File Info category/queue behavior introduced in 12.1 is now exercised directly as well. Its category and queue dropdowns remain open through language changes while a real writer holds Manager. Closed lists adopt the latest language, keep selected identity and top row, preserve a Unicode destination draft, and emit no CBN_SELCHANGE command. Job data and durable catalog bytes/timestamps remain unchanged during those language transitions. Cancel does not apply the unaccepted category, queue or destination.

These are owned native workflows, not an installed-browser or physical-DPI comparison with IDM.

## Focused qualification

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

## Retained build and storage failures

The first main-selector fixture compile incorrectly passed CWnd pointers to the Win32 HWND-only IsWindowEnabled function. It now calls the MFC control method. This is a test-only API correction, not an application change.

The corrected compile produced its object, then the combined invocation failed with linker LNK1102. A fresh split compile later failed C1060 under low virtual-memory headroom. Neither failure is counted as a pass. The final fixture independently links the completed original object after verifying the current source/include hashes, unchanged inputs and timestamps preceding the object, plus the same Core/resource/library set. That executable then passes all 260 actual workflow assertions. The five production programs had already built successfully. No pacing delay, disabled guard or product workaround was added to accommodate the test host.

A build preparation attempt also stopped at its 256 MiB free-space reserve before resource generation. A subsequent restart had overwritten the complete partial manifest; the bounded helper now resumes only a verified complete 42-object partial set. The final resource/program/input checks pass. This adaptation is private build orchestration, not a runtime change.

Automatic approval review rejected deleting three completed installer-test files with “blocked by policy”; they were not deleted. Lossless compression was used instead, with before/after SHA-256 and timestamps verified. Further inventory initially counted hundreds of old helper paths, but **280 candidate helper paths resolve to just two physical file identities** (140 links each). Only those two underlying historical helpers needed additional compression, so path count was not a measure of reclaimable space. Do not delete or rewrite those links as an assumed deduplication fix.

The first two bounded compression passes increased reported C: free space by about **407.6 MiB** and **126.2 MiB** respectively. A later pass compressed two published-hash-matching historical helpers. Records preserve exact paths, hashes and observed free space; background pagefile activity means free-space deltas are not a controlled allocation benchmark. No files, source or setup assets were deleted. C: remains low on space; the completed build is preserved.

A separate inventory command encountered intentionally denied ACL-test stage directories. It changed no permissions and did not establish a complete inventory. The completed read-only inventory and all compiler/fixture processes have ended. The original 11.94 cleanup-review rejection remains respected.

## Repeating and next work

QueueChoiceTextTests is registered in native/backend-tests.json. QueueChoiceUiTests, QueueChoiceLanguageUiTests and FileInfoSelectorWorkflowUiTests are explicit Windows-subsystem targets in native/build.ps1. Build named targets with BackendTestsOnly, BackendTestNames, OmitDebugSymbols and UseInstalledToolchain. Run each executable with one fresh output directory; provide existing media helpers/assets for File Info fixtures, and run UI cohorts sequentially. On a memory-constrained host, release compiler memory before linking and retain exact input/object receipts when reusing a completed object.

The next presentation work is the nested schedule/refresh/ZIP workflows and the main batch selectors. The full backend/reference suite, physical DPI/accessibility, installed browser/media acceptance, foreground/dialog timings, complete durable recovery authority and matched IDM measurements including background work remain open. These focused results close source-owned selector language coverage, not whole-app IDM parity.
