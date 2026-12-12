# 11.92: top-level download position in catalog acknowledgements

Implementation follow-up **11.93 / browser sources 0.75.57**: [owned identity case-alias fences](identity-alias-11.93.md) count equivalent hexadecimal ID spellings in publication graphs and ownership conflicts, without rewriting stored IDs or granting physical alias/deletion authority. The earlier records below retain their historical scope.

Native **11.92**, Chromium/Firefox source **0.75.56**. All five native programs are built. This guard is active in the built duplicate and enclosing admission/restart paths. No installation or installer was performed.

## Problem and change

A complete typed row and unique descendant IDs did not establish where the row belonged. The old generic exact matcher could find an identical generation nested beneath another record. A top-level download operation needs the stronger guarantee that its row remains directly in Downloads when its containing snapshot is acknowledged.

`PublicationCatalogProof::prepareControl` and `saveControlCatalog` now accept an optional topLevelJobs list. Every requested ID must correspond to an exact positive owned control row. Missing bindings, selective/absent rows and repeated or case-aliased requested IDs refuse before enrollment. Generic exact controls keep their existing any-position contract when this list is empty.

Capture counts declared IDs while building its existing top-level traversal work list. The existing whole-forest membership/uniqueness and complete typed-row comparisons still run. The change adds no filesystem lookup, serialization, disk write, model acquisition or second forest traversal. It does not require a particular top-level array index, freeze unrelated metadata or grant file ownership.

The direct duplicate save helper opts all surviving exact rows into this check. The enclosing save helper opts its exact positive rows in both empty and populated restart scopes. This covers enrolled canonical/batch/capture/synchronization callers using that helper. Source review also confirms the separate private Numbered/Completed Replace overlay already selects its candidate directly from Downloads; that separate protocol was not rewritten here.

## Baseline and fixture corrections

The frozen 11.91 actor uses UDM_POSITION_BASELINE to omit the new argument, because the old API cannot express the position requirement. It passes the unchanged-row capture and fails assertion two: the identical row moved under a foreign parent still captures. This demonstrates the previously missing guarantee; it is not a failure of the intentionally supported generic any-position contract. That generic contract has its own positive check in the final suite.

Two current fixture runs reached 31 successful checks, then could not create a pending duplicate choice. The original was queued, and the final producer also reused the negative duplicate-case directory. The corrections pause the original and give the producer its own directory. Both initial actors/reports and source hashes are retained. The first 31 assertions remain exactly unchanged; the final suite passes all 33. No product assertion was weakened to accommodate the fixture.

## Validation

**1,643 targeted checks pass**: 1,595 across seventeen native suites and 48 native-host checks. The new 33-check suite covers top-level, Video/Audio/deep relocation, grouped roots, invalid requirement enrollment, generic compatibility, actual pre-publication refusal, preserved durable bytes, pre/post-publication reply loss and probes inside the real duplicate/enclosing writers.

| Native suite | Checks |
| --- | ---: |
| TopLevelControlPublicationTests | 33 |
| ExactControlRowPublicationTests | 43 |
| RootControlPublicationTests | 53 |
| ControlPublicationTests | 135 |
| RestartScopeOwnershipTests | 31 |
| EnclosingRestartScopeTests | 50 |
| UnownedRestartTransactionTests | 18 |
| SynchronizationRestartGuardTests | 30 |
| RestartLiveProtectionTests | 96 |
| BatchPublicationTests | 307 |
| FallbackAdmissionTests | 364 |
| CliAdmissionPublicationTests | 137 |
| DirectAudioAdmissionTests | 25 |
| CatalogFormatTests | 52 |
| RestartDecisionSnapshotTests | 79 |
| RestartAcceptanceAnchorTests | 65 |
| RestartAcceptanceDescriptorTests | 77 |

Thirteen existing assertion sequences match prior qualifications. Batch/fallback/CLI include 26 owned process-loss cases and owned complete local-file/hash checks. The full backend registry, native UI fixtures and installed browser/media workflows were not rerun. These results do not establish an IDM speed comparison.

All five programs report **11.92.0.0**. Qualification verifies 446 source pins, 42 Core objects, all current actor/product input closures and hashes, prior artifacts and 91 unchanged installed files. Ten Core units rebuild: Core, Queue, FileWorkflows, Duplicates, Transfer, Adaptive, DashManifest, Bridge, OfflineSite and CaptureAdmission. Extension runtime and permissions are unchanged; both source manifests advance in version only.

[Full sanitized qualification, baseline and fixture records](validation/root-position-11.92/results.json).

## Storage and remaining work

Compression of 24 older direct generated outputs reclaimed **196.2 MiB**, preserving hashes, logical sizes, file identities and modification times. Recent candidate directories, source, fixtures, installed files and media tools were excluded. No temporary files were manually deleted and no media tools copied.

This binds logical top-level membership at acknowledgement. It does not bind every descendant to a containing position across separate controls, persist an immutable accepted/retired ledger, authenticate physical root/adoption/alias/namespace ownership or authorize destructive cleanup. Position is not retained forever after an acknowledged control finishes. Catalog format five remains refused, and the newer immutable acceptance prototypes remain inactive in normal recovery. Installed acceptance, complete selected-media integrity and paired IDM finishing/background-work measurements remain open.
