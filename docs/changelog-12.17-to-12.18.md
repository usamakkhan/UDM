# Detailed changelog: v12.17 to v12.18

Desktop **12.18**, Chromium and Firefox **0.75.82**. Baseline: v12.17, commit `cf6a2ac4cff12c98f42886d1f5fdf8429e932de5`. This release includes every local application, test, architecture and evidence change since that baseline. There is one functional version increment; browser scripts and permissions are unchanged.

## Release scope

The desktop now invokes qualified acceptance-publication recovery through its managed maintenance route. Previously, the recovery APIs existed but the actual MainWindow maintenance loop did not call them. An acknowledged original stage left by an interrupted process can now be completed automatically on eligible idle immutable roots.

This improves an opt-in recovery backend. Ordinary roots remain format four; existing roots are not converted. It does not establish faster transfers, installed GUI/browser acceptance or IDM timing parity. Publication does not install this build on the PC.

## Application integration

- Add `PendingRestartPublicationTask.hpp`, implemented as the existing publication family's nested `MaintenanceTask`, without changing Manager layout or adding broad friendship.
- Give MainWindow one task owner, pulse it through `requestModelMaintenance`, and finish it before the other maintenance owners during destruction.
- Retain the background participant with Manager before launching; join on cancellation, window teardown and Manager stop. Do not detach a worker.
- Return immediately for ordinary roots. Defer active or null consumers, active nested media, confirmations, File Info decisions, catalog transactions and pending publication ownership.
- Select at most one record, rotate selection fairly, back off failed rows from five seconds to five minutes, and cache exact completed observations for the live Manager/root.

## Authority and recovery behavior

- Treat live preparation metadata as a scheduling hint only. Independently read the actual primary catalog and sealed physical root and match the complete descriptor before publication.
- Reopen the native original acceptance/source cohort; recover genuine retired-parent successors through the existing independently qualified retirement path.
- Rename only the held original stage without replacement. Preserve foreign objects, competing names, busy writers and ambiguous namespaces.
- Preserve the published final after a lost reply; later passes verify that final without a second rename.
- Do not save Manager state, change generations, adopt inputs, retire sources/inventories or delete unknown files. Publication IO still runs under a model lease; background scheduling alone does not establish full off-lock responsiveness.

## Test and evidence changes

| Qualification | Passing checks |
|---|---:|
| New PendingRestartPublicationTaskTests | 52 |
| ManagedModelWorkTests | 12 |
| ManagerModelWorkTests | 17 |
| ModelMaintenanceTests | 27 |
| RecoveredRestartPublicationTests | 114 |
| CatalogBoundaryTests | 43 |
| Actual native host | 57 |
| Separate exact production MainWindow observation | 5 |
| **Distinct passing checks** | **327** |

The task suite includes four real child process-loss exits, formats five/six/seven, ordinary-root no-op behavior, exact identity/byte preservation, retired-parent recovery, rejected unacknowledged hints, foreign replacements, contention, retry/backoff, cancellation, joins and lost replies. The overlapping recovered-publication and catalog-boundary assertion arrays match 12.17. The backend test registry applies a 180-second bound.

The production follow-up runs the exact uninstrumented 12.18 GUI executable as an isolated background instance. The real MainWindow route publishes its original stage automatically and preserves source, descriptors, retirement records and raw catalog bytes. Its 651.54 ms polled launch-to-observation interval is not a dialog, download or IDM comparison. Normal interactive Exit and installed rendering were not tested.

Preserve the initial failed fixture and its correction: a verifier attempted an exclusive read of its own still-owned stage; only test-side shared reading and unsaved-hint teardown changed. Preserve the first production metric error, which compared JSON reserialization, and the corrected fresh raw-byte-hash rerun. Do not count duplicate runs as extra coverage.

## Verified unfinished integration

An additional real current-Core Replace audit confirms that immutable format-seven admission saves one resulting generation in one containing write but creates no acceptance preparation/artifact. The original source and partial remain preserved. Its desired durable-acceptance assertion **fails** and is excluded from the 327 passing checks.

`docs/enclosing-restart-integration-gate-12.18.md` records the executed witness and detailed next order: captured native BEFORE ownership; exact proposed serialized AFTER image; atomic multi-head/intermediate-generation ownership; complete containing enrollment; acknowledgement-aware rollback; qualified adoption and retirement; migration of all sixteen caller families; pruning and eventual activation. These features are not delivered by this release.

## Build, documentation and disk handling

All five production programs are built at 12.18.0.0. Reverify 468 source pins, 42 Core objects and all five output hashes before packaging. Recompile the actual App and version-dependent dependency closures; preserve exact prior-source reconstruction records and prior artifact identities. The 91-file installed baseline remains unchanged in the recorded qualification.

Update the native/browser readmes, architecture, parity architecture/execution plans, File Info admission plan, acceptance-binding plan and next-major-release head. Add tracked sanitized evidence for maintenance, the actual MainWindow route, the failing enclosing-admission witness and lossless space recovery. Compiler products and local runtime fixtures remain ignored.

Recorded disk recovery compresses selected static archived compiler/library/header files while checking raw SHA256, file identity and timestamps. It deletes no user downloads, live catalogs or source inventories. Disk-space figures are point-in-time observations, not a promised current capacity.

## Compatibility and release limitations

- Desktop 12.18 pairs with both extension manifests 0.75.82. Existing unpacked extensions need reloading after their installed files are updated.
- Format-four defaults and all existing compatibility barriers remain unchanged.
- Installer signing and payload verification are recorded separately in `docs/validation/release-12.18/`.
- Full IDM inside/outside parity, normal immutable producer/adoption activation, pruning, installed browser/UI acceptance and paired completion timing remain open.

## Complete implementation and follow-up records

## Managed acceptance-publication maintenance — 12.18

Local **UDM 12.18 / Chromium and Firefox source 0.75.82**. Five native programs build at 12.18.0.0. **322 focused assertions pass**, comprising 265 across six native suites and 57 actual native-host checks. Published main/release remains 12.17. This candidate is not installed, committed, packaged or released.

## Concrete gap closed

12.17 could independently reopen a genuinely acknowledged original acceptance stage, publish it and recover a new head through fully retired parents. These APIs were qualified, but the real desktop maintenance loop never invoked them. A process that exited after containing acknowledgement could therefore leave its acceptance stage unfinished until a dedicated caller explicitly recovered it.

Add `PendingRestartPublicationTask`, implemented by the publication family's nested `MaintenanceTask`. The existing publisher friendship contains the private Manager idle checks; do not grant a new general-purpose Manager friend or change its layout. The standalone task header explicitly includes its managed-work dependency. The outer publisher gains only a nested type declaration.

MainWindow owns one task beside the existing duplicate/history maintenance tasks. `requestModelMaintenance` pulses it through the existing maintenance route. MainWindow destruction finishes it before releasing the other task owners. These four source bindings are checked, and the actual MainWindow translation unit is rebuilt. Installed message-loop/timer behavior remains a separate acceptance gate.

## Scheduling and ownership

A default/ordinary root returns before scheduling work, reading files or acquiring a model lease. Immutable roots first use a nonblocking model-lock attempt and current-state scheduling hints. Defer active top-level or nested media consumers, null consumers, true/unknown confirmations, File Info decisions, catalog transactions, pending publication scopes and stopping Managers.

The live preparation row supplies a hint, never authority. Use the small acceptance identity/stage/final/origin hint to avoid rehashing completed descriptor bodies on every tick. Hash the complete descriptor only for the selected worker. Cache completed observations for this live Manager/root. A changed root resets scheduling state; Manager lifetime tokens prevent address reuse from inheriting old task ownership.

Select at most one record for a new participant. Advance a cursor and wrap to earlier keys so a refused row cannot monopolize selection. Failed rows back off from five seconds up to five minutes. Only one participant is active per task. Repeated unchanged completed finals require no new worker or filesystem observer. This cache is not a source pin, adoption capability or deletion authorization.

Retain the `ManagedModelWork` with the Manager before starting it. The worker receives an isolated promise and immutable scheduling values. Results remain bounded, including a 4,096-character diagnostic. Reap and join completed work before releasing the Manager participant; never detach it. Window teardown cancels and joins the task. Manager stop independently cancels and joins retained participants before its final checkpoint, even when a worker was holding its model lease.

## Actual containing and original-object publication

The fresh worker acquires the cancel-aware model lease and rechecks root identity and every idle condition. Read the actual primary catalog, independently inspect its sealed physical root and compare it with this Manager's admitted root. Require the selected attempt and full descriptor digest to match that actual containing ledger. A copied or unsaved mutable row cannot provide acknowledgement.

Only the descriptor's closed stage and final names are considered. Missing/ambiguous names, unavailable namespaces and foreign objects are preserved. If only the final exists, verify its complete recorded fingerprint under a stable snapshot. That is a completed-name observation only; it does not manufacture a source cohort or authorize cleanup.

If the actual stage remains, reopen its native original cohort with `ReopenedRestartAcceptance`. When ordinary source reopening cannot qualify a genuine retired suffix, use the existing `RestartSourceRetirement::reopenAcceptedSuccessor` path. That path independently qualifies all durable old retirement outcomes and final acceptances. Cancellation is rethrown rather than swallowed by the fallback.

Prepare and finish the existing `RecoveredRestartPublication` with the native owner. Recheck cancellation, current root and input/publication idleness around observer boundaries and native authorization points. The original stage is renamed through its actual held capability; a foreign equal-byte object is never treated as the original. A lost post-rename reply leaves the actual final intact. A later pass observes that recorded final without a second rename.

The worker never calls Manager save, changes a producer generation, retires inventory/source records, scans filename prefixes or deletes unknown records. Native publication preparation and final IO still run under the model lease; placing the caller on a managed thread does not establish complete off-lock desktop responsiveness.

## Qualification

| Suite | Assertions |
|---|---:|
| PendingRestartPublicationTaskTests | 52 |
| ManagedModelWorkTests | 12 |
| ManagerModelWorkTests | 17 |
| ModelMaintenanceTests | 27 |
| RecoveredRestartPublicationTests | 114 |
| CatalogBoundaryTests | 43 |
| Actual current native host | 57 |
| **Current total** | **322** |

The new task passes **52 checks**. Exercise real containing acknowledgement and exact original publication under formats five, six and seven; default roots do not launch a worker. Verify background thread identity, unchanged catalog/source/job/user-file/unknown-partial contents, actual retired-parent successor recovery and cached completed observations.

Cover an unacknowledged live hint, equal-byte foreign stage replacement, competing final names, busy writers, bounded backoff and same-original recovery after fixture repair. True/unknown confirmations and an active nested media consumer defer launch. Cancellation waits for and joins the actual participant. Manager stop publishes cancellation while the worker owns the model lease, joins outside that lease and leaves the original stage intact. Lost final-publication replies converge safely on a later pass.

Four real exit-197 children cut before inspection, before publication, after the actual rename and after final pin installation. Fresh Managers/tasks converge on the exact original final and preserve the new source. These are process-loss tests, not physical power-failure qualification. The existing recovered-publication and catalog-boundary assertion sequences match 12.17 exactly.

The first actor passed eighteen assertions, including all format and retired-parent positives, then its unacknowledged fixture tried reading a still-owned stage with the production exclusive snapshot reader. Preserve the failed report, original actor and test source. Correct only the isolated verifier to read the owned fixture with explicit sharing, and clear the deliberately unsaved hint before ordinary fixture shutdown. Production sharing and acknowledgement policy remain unchanged. The corrected first eighteen assertion names/outcomes match exactly, and all 52 pass. An initial host probe also referenced a nonexistent current-area prior fixture; the final 57-check probe explicitly locates the real qualified 12.17 fixtures and asserts their presence.

## Build and evidence

Verify **468 production pins**, all current actor/product inputs, 42 linked Core objects and five output hashes. Recompile the version-dependent units Transfer, DashManifest, Bridge, the actual App translation unit and the matching SetupHelper as required by their include closures. Preserve the prior 467 source pins through unchanged inputs or six exact archives, all five prior outputs and all 42 prior Core object hashes. All 91 installed baseline hashes remain unchanged.

The last regression build initially stopped at the existing 256-MiB disk reserve. Losslessly compress eight known archived compiler/test/report files, preserving raw hashes, full file identities and write timestamps. Recover 34,898,424 stored bytes; delete no files. Then complete the deferred current-Core boundary suite. Runtime catalogs, source inventories, live fixtures, current binaries and user downloads are not compressed by this recovery.

[Sanitized qualification, exact source reconstruction, retained fixture failure and log](validation/restart-maintenance-12.18/results.json). Native test registration includes a 180-second bound. Compiler outputs and fixtures remain private/local. No installer or media-tool copy is created.

## Follow-up: actual production route and next blocking witness

Five additional checks now run the exact production GUI executable in an isolated background instance. MainWindow automatically finishes the same acknowledged original stage; the source, descriptors, retirement dispositions and raw catalog bytes remain unchanged. This closes the production maintenance-route observation, while installed rendering/Exit/browser/IDM timing remain open. The installed desktop reports 8.68; the tested build is 12.18. The 322-check qualification remains its original scoped record, with five separate observations bringing the distinct passing count to 327.

An actual current-Core ordinary Replace audit then reproduced the next gate: format seven saves the new generation with one containing write but has no acceptance preparation/artifact and retains its original source/partial. Its desired anchoring assertion fails and is not counted as passing. [Executed witness, detailed atomic integration plan and qualification matrix](enclosing-restart-integration-gate-12.18.md).

## Remaining parity execution order

1. Finish permanent saved-provenance closure and bounded acceptance/descriptor pruning. Preserve descendant evidence and never rearm an already retired deletion right. Qualify pending-intent consumer changes with explicit new authorization.
2. Complete maintenance adoption/retirement and migrate all sixteen immutable producer/current-generation caller families, including saved BEFORE capture, unacknowledged process-loss rollback and enclosing transaction fences. This maintenance publisher does not complete those producer transactions.
3. Add explicit consuming ownership before moving preparation/retirement IO off the model lock. Bound repeated ledger/cohort inspection before enabling a normal new-root workflow. Existing-root conversion remains disabled.
4. Install a fully qualified candidate and verify the actual MainWindow timer, cancellation/Exit, accessibility and browser handoff. Compare IDM through final publication, flushes, worker joins and all background work; no such installed timing result follows from these focused tests.

Default roots remain format four. The storage layouts and compatibility contracts are unchanged. The full IDM inside/outside goal remains open.


## Next enclosing restart integration gate — current 12.18 evidence

This is an implementation plan derived from the current UDM source and executed native counterexample. IDM internals have not been established by this audit. The application/extension sources remain 12.18 / 0.75.82; this follow-up changes qualification and planning, not application behavior.

## Executed gap

The private audit links the same 42 current Core objects and resource as the 12.18 build. It creates fresh, isolated format-four and format-seven roots, stages an actual unfinished original and calls the real `Manager::offerDownload` Replace path with a paused result. No network transfer or user catalog is involved.

| Observed result | Fresh format four | Fresh format seven |
|---|---:|---:|
| Same original producer selected; one saved resulting download | Yes | Yes |
| Actual containing control writes during admission | 1 | 1 |
| Live snapshot equals the actual saved catalog | Yes | Yes |
| Original partial remains | No: ordinary canonical retirement completed | Yes: bytes unchanged |
| Remaining restart source receipts | 0 | 1 |
| Acceptance preparation/stage/final | Not required by the legacy contract | **Missing** |

The desired assertion **“The immutable enclosing admission durably binds an acceptance before releasing its source creator” fails**. This is a verified missing implementation, not a passing feature test. The conservative immutable path preserves the original bytes; it cannot later recover an acceptance that was never prepared or durably bound. [Actual witness, complete phase sequence, pinned actor and source snapshot](validation/enclosing-restart-gap-12.18/results.json).

## Why a direct API call is insufficient

`CanonicalAdmission` already owns the enclosing before/after model state and its `RestartDraftScope`. `Manager::restartDuplicate` creates and pins the real original source, then transfers it into that live scope. `saveEnclosingRestartCatalog` validates final head digests, removed candidates and exact control rows, but finishes with a generic `saveControlCatalog`. It does not prepare a native acceptance owner, enroll the descriptor or retain the owner through the actual containing writer.

The current `RestartDecisionSnapshot::capture` reads a real captured catalog file and selects its complete AFTER generation. The new AFTER row is not yet in the actual primary when the enclosing admission is ready to commit. Calling Manager save first would expose an unanchored accepted generation, add an intermediate catalog publication and leave a process-loss window. An ordinary JSON projection cannot be substituted for the real file observation/fingerprint or native owner.

The snapshot type is an observation, not acknowledgement. Investigate a typed, owned serialized AFTER observation from the actual enclosing serializer, without first publishing it as the primary catalog. It must retain a genuine native observation identity if using the existing descriptor contract. Do not invent a file ID or silently reinterpret an old fingerprint as a different kind of observation. If the contract needs to change, explicitly qualify a compatibility barrier before enabling it.

## Required implementation order

1. **Inventory the complete enclosing ownership.** Bind the live scope, same Manager lifetime, admitted physical root, native original sources, actual selected producer identities and final generation/routing. Freeze source enrollment before preparing artifacts. Preserve absent/null distinctions, nested media identities, removed candidates, queue changes, captured receipts and settings deltas.
2. **Capture the exact proposed serialized image.** Use the same serializer and overlays that the actual containing writer will consume. A separate approximation of `Manager::state` can miss retained floors, admission reservations or routing changes. Share one bounded image across the enclosing operation. Measure its allocations and IO; avoid a preliminary primary-catalog save or an unnecessary flush. Scratch observations must have exact-original cleanup and preserve foreign successors on failure.
3. **Prepare all required native acceptance ownership.** Consume creator capabilities only after all fallible validation/allocation succeeds. A failed preparation keeps usable caller ownership. Handle independently accepted live/retired parents and fresh sources created inside this enclosing operation explicitly; never recreate an old creator from saved JSON.
4. **Resolve the multiple-generation case before migration.** `RestartDraftScope` supports repeated generations of one producer in a single containing transaction. Current independent-ancestor acceptance requires separately acknowledged ancestors, while intermediate generations inside an atomic admission may never have been separate top-level saved rows. Define and qualify that distinction instead of fabricating intermediate acknowledgements or silently dropping ancestry. Also handle multiple jobs/heads sharing one enclosing writer.
5. **Enroll one complete containing publication.** Bind all current native owners, all required descriptors and exact rows/routing/root deltas to the same actual writer ticket. Generic copied metadata must remain unable to enroll a new preparation. A captured/older writer must not later erase, replace or accidentally acknowledge a different owner or generation.
6. **Make acknowledgement the rollback boundary.** Resolve the exact containing publication before deciding whether to restore model state. Lost replies after acknowledgement keep the accepted AFTER state and native metadata floor. Do not throw a post-acknowledgement final-publication error into `CanonicalAdmission` while its `accepted` flag is still false. Either establish that flag before fallible final IO or defer final publication through an explicitly retained recovery outcome.
7. **Separate final publication, adoption and retirement.** The 12.18 managed publisher can finish an acknowledged original stage, including a genuine retired-parent successor. It does not authorize current input adoption or source/inventory deletion. Complete those consuming scopes and independently qualify every required ancestor before retiring any original. Unacknowledged process-loss sources need a qualified rollback path; prefix cleanup remains forbidden.
8. **Migrate and verify every caller family.** Start with ordinary canonical URL/browser fallback and retain its actual current witness. Continue direct audio/legacy synchronous capture, batches/queue choices, synchronization, explicit review, CLI and the other audited entries. Do not enable a default higher-format root or existing-root conversion based on one passing entry.

## Mandatory qualification matrix

| Scenario | Required evidence |
|---|---|
| Current ordinary counterexample | Its missing durable-acceptance assertion becomes true under the same real call. Legacy behavior remains correct. |
| First successful catalog publication | The first saved AFTER generation already contains its native acceptance binding. Later resolution/outcome writes are measured separately. |
| Unsaved progress/metadata and final routing | Capture the actual native frame; preserve full final fields and the original source BEFORE data without guessing from a stale saved row. |
| Repeated restart in one atomic batch | Complete bounded source ancestry and one containing outcome; no fictitious independently saved intermediate generation. |
| Several jobs/heads | All-or-rejected native enrollment; no omitted group, cross-job ancestry or partial source-owner transfer. |
| Equal-JSON producer replacement | Native consumer/lifetime identity does not transfer to a replacement object by value equality. |
| Callback/root/queue/receipt changes | Revalidate actual scope before artifact preparation, containing publication and handoff. |
| Writer ordering and owner abandonment | Test both earlier/later captured writer orders, caller/lease loss and exact durable floors. |
| Real process loss | Cut source creation, image capture, stage creation/flush, containing acknowledgement, final rename/pin and adoption/retirement separately. |
| Lost acknowledgement/final reply | Accepted AFTER state survives; final completion converges using the original object, without repeated deletion rights. |
| Foreign/busy/ambiguous objects and saved aliases | Preserve uncertainty, successors, shared inputs and unrelated files; qualify exact-original retry. |
| Cancellation/Exit and active media | No detached worker or join under the model lease; do not adopt or retire active/pending input owners. |
| Reader/writer compatibility | Exercise actual current/prior readers and normal writers; unchanged field shape alone is insufficient proof. |
| Performance and installed behavior | Account for observation IO, serialization, all flushes/publication, joins and background work. Run matched installed IDM comparisons separately. |

The permanent saved-provenance/pruning work and all sixteen producer/adoption lifetimes remain open. A new source binding must not rearm already retired rights or weaken the all-required-acceptances-before-retirement rule.

## Production-loop follow-up already verified

The exact qualified 12.18 production GUI executable was launched in background/silent mode against a fresh synthetic schema-seven folder and an isolated instance tag. Its actual MainWindow maintenance route automatically published the original stage. Five additional checks verify the live process, original final identity/digest, preserved source, and unchanged containing/source-retirement dispositions. Raw pre/post catalog hashes match. Together with the existing 322 focused checks, this supplies 327 distinct passing checks; the failed enclosing-admission witness above is excluded.

This was a controlled background application run, with the optional COM type library omitted to avoid global COM hosting. Only the owned test process was terminated after observation. No normal UI Exit, screenshot/rendering, installed browser behavior, physical power-failure behavior or paired IDM timing was established. The observed process-launch-to-file-detection interval uses 100-ms polling and is not a download/dialog performance benchmark. The initial catalog-byte metric incorrectly compared reserialized JSON; retain that correction and use the fresh rerun's actual raw hashes. [Production-loop evidence and executed script](validation/main-window-maintenance-12.18/results.json).

Both Windows desktop-control entry points still fail initialization with “failed to write kernel assets: The system cannot find the path specified. (os error 3)”. Resource inspection reports the installed desktop as 8.68. The isolated run used the exact 12.18 build and did not install it. These states must stay separate in future comparisons.

Lossless cleanup compressed 243 static object/library/SDK-header files, retaining raw hashes, full identities and write timestamps, with zero deletion. Compact reports a 195,203,543-byte stored reduction; drive free space is measured separately because cluster allocation and unrelated Windows activity differ. Current production inputs/programs remain byte-identical. [Compression records](validation/space-followup-12.18/results.json).

## Complete changed-file inventory

- `CHANGELOG.md`
- `browser/README.md`
- `browser/chromium/manifest.json`
- `browser/firefox/manifest.json`
- `docs/architecture.md`
- `docs/changelog-12.17-to-12.18.md`
- `docs/enclosing-restart-integration-gate-12.18.md`
- `docs/file-info-pending-admission-architecture.md`
- `docs/idm-parity-architecture-plan.md`
- `docs/idm-parity-execution-plan-20261107.md`
- `docs/next-major-release.md`
- `docs/release-v12.18.md`
- `docs/restart-acceptance-catalog-binding-plan-11.70.md`
- `docs/restart-maintenance-12.18.md`
- `docs/validation/enclosing-restart-gap-12.18/results.json`
- `docs/validation/enclosing-restart-gap-12.18/source-snapshot/AdmissionGap.cpp.txt`
- `docs/validation/main-window-maintenance-12.18/results.json`
- `docs/validation/main-window-maintenance-12.18/source-snapshot/production-check.py.txt`
- `docs/validation/release-12.18/artifacts.json`
- `docs/validation/release-12.18/package.json`
- `docs/validation/release-12.18/prepublication.json`
- `docs/validation/restart-maintenance-12.18/baseline/reconstruct-browser__chromium__manifest.json.patch`
- `docs/validation/restart-maintenance-12.18/baseline/reconstruct-browser__firefox__manifest.json.patch`
- `docs/validation/restart-maintenance-12.18/baseline/reconstruct-native__App.cpp.patch`
- `docs/validation/restart-maintenance-12.18/baseline/reconstruct-native__RetainedRestartPublication.hpp.patch`
- `docs/validation/restart-maintenance-12.18/baseline/reconstruct-native__Version.hpp.patch`
- `docs/validation/restart-maintenance-12.18/baseline/reconstruct-native__backend-tests.json.patch`
- `docs/validation/restart-maintenance-12.18/logs/initial-maintenance-run.log.txt`
- `docs/validation/restart-maintenance-12.18/results.json`
- `docs/validation/restart-maintenance-12.18/source-snapshot/Initial-maintenance-tests.cpp.txt`
- `docs/validation/space-followup-12.18/results.json`
- `native/App.cpp`
- `native/PendingRestartPublicationTask.hpp`
- `native/PendingRestartPublicationTaskTests.cpp`
- `native/README.md`
- `native/RetainedRestartPublication.hpp`
- `native/Version.hpp`
- `native/backend-tests.json`
