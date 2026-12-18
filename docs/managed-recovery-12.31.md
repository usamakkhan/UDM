# Managed restart recovery in UDM 12.31

Browser source 0.75.95 pairs both manifests with desktop 12.31. Browser behavior and permissions are unchanged.

## Production activation

Use `Udm.Automation.exe --create-recovery-root <new-absolute-local-folder>` for a new, sealed format-nine root. Launch UDM with `--data-dir` pointing at that folder. The existing `--create-origin-root` command still creates format four. The production executable created both types and refused to recreate either existing folder without changing its catalog. No existing catalog was converted.

On a format-nine root, the desktop idle worker now continues after publishing a staged acceptance or verifying an existing final. It releases publication pins, closes outstanding grouped inventory through the native owner, then resumes or creates a grouped retirement. The scheduler only caches completion after a durable outcome. The model worker remains cancellable through the claim and save boundaries. Pending intents reuse the durable inventory record so a missing original after interruption does not trigger a fresh inventory walk. The native owners independently check the physical root, consumer scope, final coverage and source identities. The scheduling hint cannot authorize deletion.

## Evidence for 65020ad7

- [Clean Windows build](https://github.com/usamakkhan/UDM/actions/runs/50187927837) and [program and suite records](validation/managed-recovery-12.31/results.json). All five program hashes and 1,382 input hashes verified. The 29 focused suites passed 2,565 assertions including 144 grouped recovery checks and 13 process exits. Verified native handshake and 91 unchanged installed files.
- [Desktop observations](validation/managed-recovery-12.31/desktop.json). Two isolated background launches resumed a three-source group after all claims and after one deletion. Each wrote the outcome and preserved the original final and current partial by identity and digest. A development actor linked with prior core objects seeded the interruptions. Only those two desktop instances were terminated after observation. Normal interactive Exit and installed-client behavior remain unverified.
- [JavaScript tests](validation/managed-recovery-12.31/javascript.json). All 88 passed against the clean native host after updating fixtures for the current version grammar, DASH period structure, browser state before pause, and disposal of oversized requests.
- [First full run](https://github.com/usamakkhan/UDM/actions/runs/50183627644) and [second full run](https://github.com/usamakkhan/UDM/actions/runs/50187917421). The registry was split across eight runners, with NativeSuite run once. Both ran all 314 registered cases plus NativeSuite. Media tooling, automation binaries and fixture corrections brought 13 cases back to passing. No previously passing case failed. The 29 focused suites overlap the registry and are counted separately.

## Release blockers

**280 of 315 backend cases passed.** [Per-case comparison](validation/managed-recovery-12.31/backend.json). Keep format nine opt-in. First isolate restart fixtures that open a second manager before the first releases ownership. Preserve the single-writer check. Then reconcile acknowledgment, pruning, ownership and startup receipt assertions with actual saved state, inspect the network and clock failures, and rerun the registry. Broader caller migration, default activation, conversion, installed browser acceptance and paired IDM timing remain open.

| Failed case | Observed failure |
|---|---|
| NativeSuite | A second manager tried to open a catalog that was still owned. |
| ExistingCancelPublicationTests | A second manager tried to open a catalog that was still owned. |
| AcknowledgementBindingTests | Borrowed live binding matches qualified snapshot-path interpretation |
| DuplicateRemovalPersistenceTests | A second manager tried to open a catalog that was still owned. |
| DuplicateReplacementPersistenceTests | A second manager tried to open a catalog that was still owned. |
| DuplicateChoicePersistenceTests | A second manager tried to open a catalog that was still owned. |
| PublicationAvailabilityTests | A second manager tried to open a catalog that was still owned. |
| CatalogDiskCreditTests | A second manager tried to open a catalog that was still owned. |
| PublicationPreparationTests | A second manager tried to open a catalog that was still owned. |
| EarlyPublicationRecoveryTests | A second manager tried to open a catalog that was still owned. |
| RecoveryCatalogTests | Only a snapshot-bound durable outcome acknowledges recovery |
| RecoveryByteIoTests | A second manager tried to open a catalog that was still owned. |
| RecoveryCleanupTests | A second manager tried to open a catalog that was still owned. |
| PublicationCommitTests | Unproved or deferred catalog completion preserves its file and journal without a false success |
| ReplacementCommitTests | A second manager tried to open a catalog that was still owned. |
| PublicationOwnershipTests | A second manager tried to open a catalog that was still owned. |
| GrabberRenderedTests | Test did not write a result file or report a final count. |
| PauseTransactionTests | A second manager tried to open a catalog that was still owned. |
| SyncProbeTests | A second manager tried to open a catalog that was still owned. |
| SyncRetryLiveTests | A second manager tried to open a catalog that was still owned. |
| SyncReplacementRecoveryTests | A second manager tried to open a catalog that was still owned. |
| QueueMultiSelectionTests | A second manager tried to open a catalog that was still owned. |
| SyncMembershipTests | A second manager tried to open a catalog that was still owned. |
| PeriodicSyncLiveTests | A second manager tried to open a catalog that was still owned. |
| ServerConnectionsTests | The case reported failure without a diagnostic in the summary. |
| SiteLoginProtocolsTests | The case reported failure without a diagnostic in the summary. |
| StreamingContinuationTests | A second manager tried to open a catalog that was still owned. |
| LiveSubtitleTests | A second manager tried to open a catalog that was still owned. |
| LegacyExistingCaptureTests | A second manager tried to open a catalog that was still owned. |
| ReplacementAutomaticRefreshTests | A second manager tried to open a catalog that was still owned. |
| StartupPerformanceTests | Startup left completed restart receipts behind. |
| RecoveryPruningTests | Failed, stale, deferred and accepted pruning outcomes are distinguished |
| QueueSnapshotTests | Spring clock gap wakes at the first valid minute in the scheduled window |
| RetainCaptureReviewTests | A second manager tried to open a catalog that was still owned. |
| RestartOwnershipTests | Generation, marker and cleanup observations cover exactly the expected durable path |
