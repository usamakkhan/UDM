# Legacy history absence — UDM 11.43 / browser sources 0.75.7

This candidate lets history entries loaded from a catalog with an empty or relative destination folder be removed when no affected recovery operation needs reconciliation. It addresses an existing read-only discovery restriction as well as the destination requirement in the generic history proof added in 11.42.

## Proof boundaries

`PublicationCatalogProof::recoveryBinding` always validates an unchanged 32-hex selected identifier. For **control absence only**, it no longer requires a usable destination folder/name: `containsRecoveryRow` must prove that the identifier occurs zero times across all root, video and audio rows. Destination values cannot grant this proof while the selected ID remains present.

Present control rows and every recovery binding retain the previous absolute-folder and safe-filename checks. Absence grants neither a file-deletion permit nor a recovered completion. File cleanup implementations, special publication owners, containing catalog transactions and Manager layout are unchanged.

Read-only recovery discovery now uses `PublicationOwnership::discoverySelection`: retain the selected job/descendant graph and every available absolute destination, allowing discovery when legacy destination metadata is unusable. Graph exclusion, shutdown lifetime and immutable-input revalidation remain enforced. Any actual recovery operation still constructs normal destination ownership, which rejects relative paths. Discovery still parses affected journals and refuses malformed ones rather than silently discarding them.

The new `HistoryAbsenceBindingTests` uses actual saved paused/completed legacy rows, a fresh Manager load, real removal/save, an injected post-publication reply failure, and another reopen. It checks saved-file bytes independently of the malformed row destination. Direct binding checks cover invalid/changing identifiers, unsafe or empty names, retained validation for present/recovery rows, unpublished snapshots, and selected IDs nested in video/audio tracks. Discovery checks cover exact graph exclusion/release, available absolute reservations, normal publication refusal and preserving an affected malformed journal.

## Qualification

[Sanitized qualification](validation/history-absence-binding-11.43/results.json) verifies production source pins, actor dependency closures, resources, core/product objects and all five program hashes/versions (**11.43.0.0**).

| Suite | Current assertions |
| --- | ---: |
| HistoryAbsenceBindingTests | 72 |
| RecoveryDiscoveryTests | 2,795 |
| PublicationOwnershipTests | 186 |
| HistoryRemovalPublicationTests | 132 |
| ControlPublicationTests | 135 |
| ExistingCancelPublicationTests | 298 |
| PendingDuplicateRecoveryTests | 100 |
| FallbackAdmissionTests | 364 |
| Total | 4,082 |

The eight focused suites include 26 surrounding process-exit/reopen cases. The new suite passes 72 assertions. Existing read-only discovery and ownership workflows are rerun against the changed implementation, alongside history, control, duplicate and containing-admission publication checks. These are native tests, not physical power-loss, installed browser or paired IDM measurements.

The first source attempt changed the absence proof alone; the actual legacy removal test exposed the earlier discovery restriction. That restriction was then corrected and every affected object/program rebuilt. A subsequent test fixture kept its own unpublished snapshot ticket alive while waiting for that ticket to retire. Only that exact owned actor was stopped after image, command and creation-time checks; the ticket's scope was corrected before rerunning. Neither incomplete attempt counts toward the total above. Final input hashes match the passing actors.

Both browser manifests advance to **0.75.7**; JavaScript and permissions are unchanged from 0.75.6. Prior candidate artifacts and all 91 baseline installed files remain unchanged. C: holds the build/fixtures; existing asset/runtime junctions avoid another FFmpeg copy. No installer, installation, full-suite run, manual file cleanup or old full-app comparison is claimed.

## Next work

Generic post-removal orphan/response-file recovery remains open. A durable cleanup design must bind the selected metadata and accepted removal to an identity-checked inventory, retain cleanup retry/acknowledgement state, and refuse files referenced by another current owner. It must preserve final saved files, changed files and special captured-response ownership. The existing duplicate-retirement protocol is useful reference code, but its duplicate-choice receipt cannot be relabeled as a generic history removal.

The Usama Windows session remains disconnected at the current check. Reconnect/unlock it before interactive installed/browser work. No IDM latency or visual parity claim follows from these native checks.
