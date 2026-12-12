# 11.93: case aliases in owned publication identities

Native candidate **11.93**, Chromium/Firefox source manifests **0.75.57**. All five native programs are built. The alias fence is active in publication matching and live ownership checks. This candidate has not been installed or packaged.

## Reproduced gap

A controlled row and its expected child graph could remain unchanged while an additional record used the same track ID with different hexadecimal letter case. The previous case-sensitive index ignored that extra record. On Windows those identifiers can select the same job/parts namespace, so an acknowledgement could miss an owned-identity duplicate.

The frozen 11.92 actor runs the same test source and passes the first seven assertions. It then fails assertion eight when the uppercase-only track alias is placed elsewhere in the forest. Parent copies in the preceding cases also duplicated their unchanged child, which the older exact matcher already rejected. The retained baseline therefore isolates the missing case-folded track lookup rather than attributing all alias refusal to the new code.

## Runtime change

PublicationCatalogProof now uses one hexadecimal case-folding policy for relevant owned identity lookups, expected graph sets, controlled-row uniqueness, top-level identity sets, retirement-identity sets and pending-owner overlap. Ordinary completion/recovery membership checks count aliases too. Displayed and serialized IDs remain byte-for-byte unchanged; complete typed-row comparisons still require the original values and do not silently normalize an imported record.

The string-view hash/equality path folds ASCII A-F without allocating a normalized copy for each node. Only supported 32-byte IDs enter the controlled lookup. Expected graph and requested control aliases refuse before enrollment. A second pending owner cannot acquire the same descendant namespace under another case spelling. An absence proof cannot overlook an aliased live record. Releasing a live owner releases that conflict; no permanent ownership is inferred from descriptive metadata.

This adds no filesystem read/write, serializer pass, native request or model acquisition. It does not rewrite the catalog, merge aliased records or authorize cleanup. Unrelated uppercase identifiers remain unrelated. Hard links, physical directory aliases, root/adoption/namespace authority and all other ownership registries still require their own checks.

## Validation and build

**1,744 targeted checks pass**: 1,696 across 19 native suites and 48 actual native-host checks. The new alias suite passes **28**: original forest capture, parent/track aliases at multiple depths, top-level and expected-graph cases, cross-owner conflicts, absence, unrelated IDs, actual pre-publication refusal, unchanged durable bytes and pre/post-publication reply loss. The first seven check records match the baseline; the failing eighth check now passes.

All seventeen suites from 11.92 retain their exact assertion sequences and outcomes. An additional 73-check publication recovery suite passes. Two broader suites stopped at a fixture lifetime conflict: PublicationCommitTests after nine successful checks and HistoryRemovalPublicationTests after eleven. Both attempted to reopen a data folder while its first Manager still owned the writer lease. These failures are retained in the evidence and excluded from the passing total; PublicationOverlapTests was not run. The failure diagnosis is based on the fixture call sites and error, not a corrected-fixture rerun.

| Native suite | Checks |
| --- | ---: |
| PublicationIdentityAliasTests | 28 |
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
| PublicationRecoveryTests | 73 |

All five programs report **11.93.0.0**. Qualification binds 446 source pins, 42 Core objects, current test/product input closures and hashes, prior artifacts and 91 unchanged installed files. Ten affected Core units rebuild. Chromium/Firefox manifest changes are version-only; extension runtime and permissions are unchanged. The full backend registry and native UI fixtures were not rerun.

[Sanitized qualification and frozen baseline](validation/identity-alias-11.93/results.json).

## Live comparison and remaining gates

The supported desktop-control import was retried and failed before returning any windows: failed to write kernel assets; path not found (OS error 3). No desktop input, live browser selection or paired IDM timing occurred.

This closes the scoped owned-job-ID case alias gap. It does not validate every unowned catalog identity, supply physical file/root alias or adoption rights, persist immutable accepted/retired ancestry, retain decisions through later rollback or authorize destructive off-lock recovery. Higher-format activation remains disabled; Manager still refuses catalog five. Installed app/browser acceptance, complete selected-media integrity and matched IDM publication/completion/background-work timing remain independent work. No installer, installation, media helper copy or manual temporary-file deletion is included.
