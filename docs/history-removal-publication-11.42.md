# History removal publication — UDM 11.42 / browser sources 0.75.6

Removing an ordinary history row now recognizes its exact accepted catalog outcome even if the save reply fails. It no longer restores the live row after that removal has already been saved. Saved download files remain intact.

## Failure and implementation

`Manager::removeAfterRecovery` formerly erased the live job and browser presentation, called plain `save()`, and restored the old live inventory on any exception. A failure after replacement could therefore leave the disk catalog without the row while restoring it in memory; a later save could resurrect it. Presentation mutation also happened outside the rollback guard, allowing malformed later capture rows to leave partial live mutation.

The generic path now uses `saveControlCatalog` with the exact selected job's absence across the download/track forest and the changed or absent browser-capture rows. An unrelated accepted native outcome cannot acknowledge this removal. Snapshot mutation and presentation retirement are both inside the rollback guard. The selected identifier is retained before mutation; accepted cleanup does not re-read it through a potentially allocating accessor inside that guard.

The containing `catalogTransaction` still owns publication for transactional admission. An exact `RemovalPublicationContext` still owns its selected special removal. Neither is bypassed by the generic proof. Existing runtime offers are consumed only after acceptance. Retained-output/prefetch cleanup remains after acceptance; final saved files are not removal targets.

Malformed capture inventories refuse removal and restore the prior live view. The shared control proof still requires valid absolute destination metadata. Handling malformed legacy destination metadata is a separate migration task, not silently relaxed here.

## Qualification

[Sanitized qualification record](validation/history-removal-publication-11.42/results.json) binds current production sources, actor input closures, core/product objects, resources and executable hashes. All five native programs build at **11.42.0.0**. Both browser source manifests are **0.75.6**; runtime JavaScript and permissions are unchanged from 0.75.5.

| Suite | Current assertions |
| --- | ---: |
| HistoryRemovalPublicationTests | 132 |
| ControlPublicationTests | 135 |
| ExistingCancelPublicationTests | 298 |
| PendingDuplicateRecoveryTests | 100 |
| FallbackAdmissionTests | 364 |
| Total | 1,029 |

The new suite covers eight paused/completed × cleanup/no-cleanup × rejected/accepted-reply-failure combinations, malformed capture rows/inventories, and six actual process terminations followed by reopen. Across these five suites there are 26 process-exit/reopen cases. Saved-file bytes/hash, unrelated rows, exact browser presentation retirement, runtime offer state, parts/retained-output cleanup and later-save stability are checked.

The same new actor links separately against the actual 11.41 core objects, with unchanged Core ABI/support headers. Its **96 old-reference assertions are separate** from the current total. Four accepted-publication cases reproduce the previous live rollback. An independent real native outcome is used only to expose the old save's post-publication checkpoint; its acceptance cannot stand in for the selected removal. This is not an old full-app or IDM timing comparison.

The first fixture omitted native segment ownership metadata, and the product correctly preserved the unowned part. The fixture was corrected to declare its segment index; only the final-source/final-fixture results above count.

Prior candidate binaries/objects and all 91 baseline installed files remain unchanged. Builds and fixtures use C:. Assets and installed runtime tools are shared through junctions without another FFmpeg copy. No installer, installation, manual file cleanup or full-suite rerun is claimed.

## Remaining work and order

1. Generic cleanup after a crash between accepted removal and retained-output deletion remains open. Process-cut tests deliberately preserve that orphan; this increment does not claim recovery of it.
2. Design explicit ownership and retry evidence for generic retained artifacts and response files before deleting them. Preserve saved files and special captured-response protocols.
3. Reconnect/unlock the Usama desktop session before live input. The supported runtime can enumerate/capture windows, but the last session check reported it disconnected and typing failed with access denied. No new UI/IDM comparison is accepted here.
4. Repeat installed File Info, completion painting, focus and complete background-work timing comparisons after that gate clears. Older-writer migration and full visible/backend parity remain open.
