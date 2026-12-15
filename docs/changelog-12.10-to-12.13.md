# Detailed changelog: v12.10 → v12.13

Desktop release **12.13**; Chromium/Firefox **0.75.77**. Baseline is published v12.10 (desktop 12.10/browser 0.75.74). This release includes all accumulated local source, fixture, architecture and evidence changes. Version increments account for distinct development improvements; intermediate candidates were not independent published releases.

## Version and delivery ledger

| Desktop | Browser | Delivery and scope |
|---|---|---|
| 12.10 | 0.75.74 | Previous published release: admitted roots and original live-owner final publication. |
| 12.11 | 0.75.75 | Partial source/Core/test candidate: qualified original artifact reopening. Standalone reopening passed; full qualification exposed an existing fresh-folder publication refusal. No five-program build claimed. |
| 12.12 | 0.75.76 | Five-program local build: complete reopening qualification plus bounded original-folder publication retry. 1,386 focused assertions. |
| 12.13 | 0.75.77 | Five-program current release: recovered original acceptance publication. 1,500 focused assertions plus separate browser and installer qualification. |

## 12.11: recover exact original artifact facts

Add `ReopenedRestartAcceptance` and its narrow Manager friendship. Independently validate actual saved containing bytes, admitted physical root, origin nonce and exact descriptor; caller JSON or an unsaved enrollment is insufficient. Require exactly one ordinary stage/final acceptance and complete original source chain. Refuse ambiguous names, missing/corrupted originals, equal-byte successor objects, active writers, linked leaf namespaces and a different physical root.

Read one bounded source body at a time and then retain only small fingerprints and stable body-free pins. Support chain lengths 1, 2, 8 and 128. Retain ordinary logical/canonical ancestor pins, including write-fenced reparse ancestors, beyond Manager destruction. Permit later ordinary catalog saves without retaining a catalog handle. Expose immutable facts only: no source creator, mutable source body, publication or retirement capability.

The final registered reopening suite passes 110 checks, including nine actual process exits. The historical 12.11 candidate passed its standalone reopening work but was not a complete production build. Its stopped regression runs, diagnostics and input snapshots are retained in the 12.12 evidence. [Full candidate record](restart-artifact-reopening-12.11.md).

## 12.12: publish busy original recovery folders safely

Capture native STATUS_ACCESS_DENIED/Windows error 5 during the previously failing fresh-root rename. An owned metadata reader without delete sharing reproduces that failure class; the original uncontrolled external holder was not identified.

Retry only access-denied/sharing violations through the original directory publisher, never a reconstructed path owner. Refuse existing or uninspectable destinations immediately. First retry is immediate; subsequent short waits remain within a 100-ms grace. First-attempt success performs no retry sleep. Revalidate the original metadata child IDs, physical directory and sealed DACL after busy observations/cancellation. Preserve other native failures, competing targets and abandoned stages. This grace does not bound the duration of an individual synchronous filesystem call or callback.

Register 26 busy-publication assertions across formats four/five, including two actual process exits and an exact frozen pre-fix counterexample. Complete the five-program 12.12 build and 1,386 focused checks: 1,290 native + 39 separate root-process + 57 host. All sixteen overlapping 12.10 assertion arrays match. [Full implementation, retained failures and scope](restart-artifact-reopening-12.12.md).

## 12.13: finish recovered original stage publication

Add `RecoveredRestartPublication`, accepting only a qualified original read cohort. Validate the actual current containing descriptor and same admitted physical root. Allocate shared ownership before pin transfer; recheck callback-mutated/destroyed input before borrowing fields. Retain source/ancestor pins and consume the read cohort only after successful preparation.

Introduce a private journal publication bridge. Clone the exact held original with `ReOpenFile` before retiring the local stable read pin; never recreate a creator or grant the generic read API publication rights. Claim DELETE on that object with namespace exclusion, verify the actual named stage/full file ID/raw length and rename through the held original parent without replacement. Other independent read pins correctly block publication. Revalidate root/catalog/cancellation immediately before commit.

Keep real Prepared/Published/Pinned phases. Preserve the original bridge across stage/final successor interference, four postcommit reply-loss cuts and final-pin allocation failures. Retry finishes final binding without another rename. Cancellation after commit reports actual publication rather than inventing rollback. Already-final originals are idempotent. Retain the executing shared owner if a callback abandons the caller's last reference; reject concurrent publication before waiting on the model lock. Keep generic `Prepared::publish` one-shot.

Register 114 assertions, eight stage/final × chain-length combinations, thirteen allocation budgets and six actual exit-197 process-loss boundaries. Verify actual identities, bytes and timestamps, unchanged containing catalog/source artifacts, cancellation, stopped/foreign Managers, reader conflicts, equal-byte successors, original restoration, lost replies, concurrency and caller/input abandonment. All eighteen overlapping 12.12 assertion arrays match exactly. [Detailed architecture and next steps](recovered-restart-publication-12.13.md).

## Current validation ledger

Counts describe the current cohort; historical candidate results are not added to the current total.

| Area | Assertions | Result |
|---|---:|---|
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
| Separate current-Core root process-loss probe | 39 | Passed; fifteen actual child exits |
| Actual isolated native host | 57 | Passed; version handshake, catalog refusal and controlled loopback DASH |
| **Current native/host/process total** | **1,500** | **Passed** |
| Separate browser fixtures | 76 | Passed; receipt errors, paused POST handoff and exact request context |
| Isolated installer lifecycle | 10 | Passed; lock refusal, safe install/uninstall and preserved separate partial-download bytes |

Five production executables report 12.13.0.0: UDM, NativeHost, Monitor, SetupHelper and Automation. Verify 460 production source pins, 42 Core objects, current product/actor input closures and resource hashes. Verify 459 prior source pins through unchanged files or six exact archived changes, eighteen prior actors, five prior programs and 91 unchanged installed content hashes. Reconstruction patches and process-probe snapshots retain exact raw bytes through Git attributes. Add one narrow LF checkout rule for the existing restart-writer lifetime fixture: the final index check caught Windows newline conversion despite unchanged fixture logic. Preserve the exact qualified test bytes without normalizing unrelated inputs.

The guarded launch refused stale source pins after coordinator review; pins were refreshed before the counted actor compiled. No stale or partial run is promoted to a pass. The release record supplies installer lifecycle results and package checks separately. These checks do not establish power-failure durability, installed browser/UI acceptance, physical accessibility/DPI or IDM speed parity.

## Browser integration and packaging

Advance both manifests together from 0.75.74 through 0.75.75/76 to **0.75.77**. Runtime browser scripts, capture algorithms and permissions are unchanged. Browser fixture results exercise the current source but do not substitute for Chrome/Firefox installed acceptance. Existing unpacked integrations require reloading after files are upgraded.

Build a fresh x64 setup from the five current production programs. Reuse hash-verified unchanged media tools, network runtime, type library and current assets; do not create another full FFmpeg copy. Supply paired Chromium/Firefox source ZIP, this detailed changelog and SHA256SUMS.txt. Setup is unsigned; Firefox is not a Mozilla-signed store release. The payload manifest and attachment hashes are tracked separately. Publishing does not install this release on the host.

## Storage and retained diagnostic history

12.12 losslessly compressed documentation and inactive historical compiler/debug files, with 1,416 verified files and 84 reported allocation decreases totalling 1,221,084,566 stored bytes. Five later intentional architecture edits are identified in its qualification record. The current second pass compressed nine inactive historical compiler objects; its individual hashes, identities, timestamps and stored-byte receipts appear in the 12.13 record. No runtime catalogs/fixtures were compressed. These are stored-byte receipts, not a promise that overall drive free space stayed constant while other work ran.

Automatic approval review rejected a prior four-root fixture deletion. That command did not run and was not retried through another route. No rejected cleanup is silently counted as completed. Temporary runtime evidence and old artifacts are retained; this release adds no claim of wholesale disk cleanup.

## Remaining IDM parity and recovery gates

Default fresh roots remain format four; existing-root conversion is disabled. Format-five recovery work is explicitly opt-in. Head publication does not prove each ancestor independently accepted. Ancestor acceptance/retirement, resolved/retired ancestry, tombstones, bounded pruning, normal immutable producers, every current-adoption/caller lifetime, off-lock fencing and typed catalog reuse remain unfinished. Broad installed browser/UI/accessibility and paired IDM completion/performance comparisons remain required. No download-speed or visible-UI improvement is claimed for this protocol release.

## Evidence and release records

- [12.11 partial candidate](restart-artifact-reopening-12.11.md)
- [12.12 implementation and qualification](restart-artifact-reopening-12.12.md)
- [12.12 sanitized reports and failures](validation/restart-artifact-reopening-12.12/results.json)
- [12.13 implementation and remaining execution order](recovered-restart-publication-12.13.md)
- [12.13 sanitized reports/input hashes](validation/recovered-restart-publication-12.13/results.json)
- [Release notes](release-v12.13.md)
- [Package payload manifest](validation/release-12.13/package.json)
- [Attachment hashes](validation/release-12.13/artifacts.json)

## Changed-file inventory

- `.gitattributes`
- `CHANGELOG.md`
- `browser/README.md`
- `browser/chromium/manifest.json`
- `browser/firefox/manifest.json`
- `docs/architecture.md`
- `docs/changelog-12.10-to-12.13.md`
- `docs/file-info-pending-admission-architecture.md`
- `docs/idm-parity-architecture-plan.md`
- `docs/idm-parity-execution-plan-20261107.md`
- `docs/next-major-release.md`
- `docs/recovered-restart-publication-12.13.md`
- `docs/release-v12.13.md`
- `docs/restart-acceptance-catalog-binding-plan-11.70.md`
- `docs/restart-artifact-reopening-12.11.md`
- `docs/restart-artifact-reopening-12.12.md`
- `docs/validation/recovered-restart-publication-12.13/baseline/reconstruct-browser__chromium__manifest.json.patch`
- `docs/validation/recovered-restart-publication-12.13/baseline/reconstruct-browser__firefox__manifest.json.patch`
- `docs/validation/recovered-restart-publication-12.13/baseline/reconstruct-native__RecoveryJournal.hpp.patch`
- `docs/validation/recovered-restart-publication-12.13/baseline/reconstruct-native__ReopenedRestartAcceptance.hpp.patch`
- `docs/validation/recovered-restart-publication-12.13/baseline/reconstruct-native__Version.hpp.patch`
- `docs/validation/recovered-restart-publication-12.13/baseline/reconstruct-native__backend-tests.json.patch`
- `docs/validation/recovered-restart-publication-12.13/results.json`
- `docs/validation/recovered-restart-publication-12.13/source-snapshot/ProtocolProcessLoss.cpp.txt`
- `docs/validation/release-12.13/artifacts.json`
- `docs/validation/release-12.13/checks.json`
- `docs/validation/release-12.13/package.json`
- `docs/validation/restart-artifact-reopening-12.12/baseline/reconstruct-browser__chromium__manifest.json.patch`
- `docs/validation/restart-artifact-reopening-12.12/baseline/reconstruct-browser__firefox__manifest.json.patch`
- `docs/validation/restart-artifact-reopening-12.12/baseline/reconstruct-native__CatalogRootOrigin.hpp.patch`
- `docs/validation/restart-artifact-reopening-12.12/baseline/reconstruct-native__Core.hpp.patch`
- `docs/validation/restart-artifact-reopening-12.12/baseline/reconstruct-native__FreshCatalogRoot.hpp.patch`
- `docs/validation/restart-artifact-reopening-12.12/baseline/reconstruct-native__RestartAdmissionLedger.hpp.patch`
- `docs/validation/restart-artifact-reopening-12.12/baseline/reconstruct-native__Version.hpp.patch`
- `docs/validation/restart-artifact-reopening-12.12/baseline/reconstruct-native__backend-tests.json.patch`
- `docs/validation/restart-artifact-reopening-12.12/results.json`
- `docs/validation/restart-artifact-reopening-12.12/source-snapshot/BlockedReaderProbe.cpp.txt`
- `docs/validation/restart-artifact-reopening-12.12/source-snapshot/FreshCatalogRootDiagnostic.hpp.txt`
- `docs/validation/restart-artifact-reopening-12.12/source-snapshot/Partial12.11-browser__chromium__manifest.json.txt`
- `docs/validation/restart-artifact-reopening-12.12/source-snapshot/Partial12.11-browser__firefox__manifest.json.txt`
- `docs/validation/restart-artifact-reopening-12.12/source-snapshot/Partial12.11-native__Version.hpp.txt`
- `docs/validation/restart-artifact-reopening-12.12/source-snapshot/Partial12.11-native__backend-tests.json.txt`
- `docs/validation/restart-artifact-reopening-12.12/source-snapshot/PreAncestry-ReopenedRestartAcceptance.hpp.txt`
- `docs/validation/restart-artifact-reopening-12.12/source-snapshot/PreAncestry-RestartArtifactReopeningTests.cpp.txt`
- `docs/validation/restart-artifact-reopening-12.12/source-snapshot/PreFixFreshCatalogRoot.hpp.txt`
- `docs/validation/restart-artifact-reopening-12.12/source-snapshot/ProtocolProcessLoss.cpp.txt`
- `native/CatalogRootOrigin.hpp`
- `native/Core.hpp`
- `native/FreshCatalogRoot.hpp`
- `native/FreshRootPublicationBusyTests.cpp`
- `native/README.md`
- `native/RecoveredRestartPublication.hpp`
- `native/RecoveredRestartPublicationTests.cpp`
- `native/RecoveryJournal.hpp`
- `native/ReopenedRestartAcceptance.hpp`
- `native/RestartAdmissionLedger.hpp`
- `native/RestartArtifactReopeningTests.cpp`
- `native/Version.hpp`
- `native/backend-tests.json`
