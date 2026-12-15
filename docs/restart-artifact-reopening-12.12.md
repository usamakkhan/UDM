# Qualified reopening and busy-root publication — 12.12

Local native **12.12**, Chromium/Firefox source **0.75.76**. Published release remains **12.10 / 0.75.74**. This milestone adds qualified, read-only reopening of an actual original acceptance stage or published final file together with its complete original source cohort after process loss. It does not reconstruct a CreatedRestartDraft, publish another acceptance or authorize retirement.

## Gap and trust boundary

12.10 could publish an original stage through its live native owner and that operation's exact containing acknowledgement. Losing the process destroyed that owner. A root-owned startup descriptor remained available, but neither descriptive JSON nor an attempt-shaped filename could safely become the original creator. A separate anchored artifact capability was required before further recovery IO could be considered.

ReopenedRestartAcceptance has a private constructor, no default/copy construction and no JSON/path-descriptor factory. The sole factory accepts a live Manager and canonical attempt ID. Under its model lock, refuse a stopped Manager and require that Manager's actual admitted format-five physical root. The descriptor comes only from an independently inspected actual containing catalog. Mutable enrollment or a live floor without a physically published containing record does not substitute. A genuine containing record can qualify during the same Manager lifetime as well as after startup.

RestartAdmissionLedger now retains the actual physical root identity supplied privately by CatalogRootOrigin. This is a small immutable in-memory observation; no catalog schema, origin/readiness layout, compatibility announcement or stored descriptor changes. The identity includes volume/directory/creation/owner data and remains associated with the same admitted root lifetime.

Pin an ordinary non-reparse root name, snapshot the actual current catalog, and independently inspect its actual root contract and catalog. Compare that physical root and origin to the Manager's immutable admission, and require the actual qualified preparation; if the immutable startup ledger already retains that attempt, require exact agreement as well. Editing Manager.root to another independently valid data folder cannot redirect this authority. This uses an actual disk observation rather than trusting mutable Manager.state as the containing catalog.

The current implementation temporarily parses the actual bounded catalog more than once for independent root verification. Reusing a typed pinned observation without weakening that verification remains an optimization gate. Readonly reopening assumes supported native writers and the existing owner/filesystem boundary, not protection against arbitrary same-owner metadata/security-policy fabrication.

## Exact names, original files and complete source chain

Pin ordinary acceptance and restart directories without permitting namespace deletion. Choose the actual recorded stage or final name only if exactly one exists. Both names present is a conflict, even if their bytes match. Neither name present is an unavailable operation, not evidence of completed retirement. Access or namespace inspection errors do not silently fall back to another filename.

Read the chosen regular non-reparse file through a snapshot that denies byte writers. Compare the actual volume, full 128-bit file ID, raw length and raw SHA-256 to the admitted original acceptance fingerprint. Independently acquire its stable final/stage name pin, excluding namespace replacement and byte writers. An equal-byte successor at the expected name is refused because its original identity differs.

Process each declared source in chain order. Open the canonical original attempt filename, decode its actual uncommitted restart record and fingerprint the original raw bytes. Require the exact job, attempt, previous-attempt and full original source fingerprint. Missing ancestors, changed contents, write-held sources and equal-byte replacements refuse the complete operation. Do not return a partial convenient subset of a source cohort.

Pin each actual source name. Read and validate one protected source body at a time, then release that temporary snapshot/parsed body before proceeding. Retain only stable read pins and their small cached fingerprints. Each source supports the existing 32-MiB bound; the complete 128-node chain is supported without retaining all source bodies together. The returned capability does not expose source text, a RecoveryJournal, claim access or an original creator.

Validate the immutable acceptance payload against the exact admitted schema/origin/job/attempt/source/chain/decision fields. Check cancellation, Manager/root path and competing acceptance name again before returning. Any failure releases the temporary pins through ordinary ownership and leaves files unchanged. No prefix cleanup, replacement, marker rewrite, tombstone inference or source rebasing occurs.

## Result lifetime and IO scope

The readonly result records PreparedStage or PublishedFinal placement and owns the qualified root/namespace/artifact/source pins. It also retains ordinary logical and physical ancestor-directory pins, with reparse ancestors write-fenced, so namespace protection survives loss of the Manager's own root lease. Recheck the original root name identity before returning. It exposes path, immutable descriptor, acceptance fingerprint, source count and pin status. It owns no Manager pointer, mutable catalog lease, current consumer generation, source request body or inventory body. There is no method to publish or retire.

Independent readonly results can coexist. Their source/acceptance pins prevent byte/namespace replacement. They survive Manager shutdown/destruction, but the temporary catalog read handle does not escape: ordinary later Manager saves can replace the catalog while these artifact facts remain pinned. Dropping the last result releases handles and leaves every file in place.

Reopening is synchronous bounded IO under the model lock. It introduces no worker, timer, HTTP request or pacing delay. Do not use it in a UI update tick or claim a responsiveness improvement. Moving this work off the model lock requires explicit original-owner/current-adoption fences, cancellation and outside-lock joins; that integration remains unfinished.

## Original-handle busy publication — separate 12.12 fix

Qualification of 12.11 exposed repeated native fresh-folder rename refusals in both new and existing fixtures. Native diagnostics captured STATUS_ACCESS_DENIED (0xC0000022), Windows error 5. A controlled owned metadata reader without delete sharing reproduced the same failure after all creator-owned metadata writers had closed. The original external holder in the uncontrolled failures was not identified.

[Microsoft's rename documentation](https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/ntifs/ns-ntifs-_file_rename_information) describes the open-child restriction on directory renames. Do not weaken the root DACL or force another process to close its handle.

Retain the exact original directory publisher, parent and birth metadata. On access-denied or sharing-violation only, inspect the captured destination: an existing or uninspectable target refuses immediately. Continue without replacement using the same original directory handle. Other native errors fail immediately and retain their exact Windows/native codes.

The first retry follows immediately after the busy observer and verification. Subsequent attempts have short waits within a 100-ms retry grace. A successful first native call returns without any retry wait. This is a grace for transient contention, not a hard bound on a synchronous filesystem call or an observer. A sustained reader still refuses with its original stage preserved.

At each busy observation, allow cancellation, then revalidate the exact metadata-child identities, original physical directory and sealed DACL. A competing destination created during the callback remains protected by the native nonreplacement operation. No original writer is reconstructed by path; no abandoned stage is adopted or removed. The ordinary publication/readiness event order and wire records remain unchanged.

The registered busy-publication suite exercises formats four and five with controlled reader release, foreign-target creation, cancellation, sustained contention and later fresh creation that preserves the abandoned stage. It verifies actual directory/full metadata IDs, raw bytes and write timestamps. Two additional actual child exits occur at the busy boundary. A frozen exact pre-retry header fails the first identical controlled-reader convergence assertion; the current actor passes it.

The 12.11 source/Core/test candidate passed its standalone 110-check reopening suite, but full qualification stopped on the existing fresh-root refusal. It did not produce five matching production programs or a release. 12.12 accounts for this separate publication fix and completes the combined build; historical candidate status is retained explicitly.

## Current qualification

**1,386 focused native/host/process assertions pass**: 1,290 across eighteen registered native suites, 39 in the separate root process-loss probe and 57 actual-host assertions. Reopening passes **110** checks with nine actual child exits; busy publication passes **26** with two more actual child exits. All five programs report **12.12.0.0**. Current production pins: **459**.

The new registered suite covers actual stage and final reopen at chain lengths 1, 2, 8 and 128; exact descriptor/fingerprint agreement; full file IDs, raw bytes and write timestamps; coexisting readers; namespace/write exclusion; later catalog publication; result lifetime and blocked parent-folder rename after Manager destruction; and nondestructive release.

Eight refusal modes cover ambiguous/missing acceptance names, equal-byte acceptance and source successors, in-place corruption of either object, a missing middle ancestor and an already-held source writer. Restore the exact original objects or release that writer and retry. Two actual junction namespaces refuse, then succeed when their ordinary original directories are restored. Additional cases cover unpublished mutable enrollment versus actual live containing publication, format four, a different valid physical root, a root junction alias, late root-path mutation and stopped Manager refusal.

Four cancellation boundaries preserve complete original identity/bytes/timestamps and allow retry. Five actual original-owner child exits occur before publication and after rename/writer retirement/binding/final pinning. A fresh Manager reopens the exact real stage/final cohort in each case. Four more actual child exits interrupt readonly reopening itself; kernel-retired temporary handles leave the same original artifacts reusable. No stack-unwinding simulation is substituted for these nine new process-loss cases. These are not power-failure tests.

All sixteen overlapping 12.10 native assertion sequences match exactly, including original final publication, root admission and the 144-check public generic staging contract. The separate current-Core root probe adds fifteen actual process exits and 39 checks; these are reported separately. Current native-host checks cover refusal and actual controlled-loopback DASH HTTP. Historical overlapping counts are not added to the current total.

Verify all current production input pins, 42 Core objects, test/program dependencies, resource and five 12.12.0.0 binaries. Most Core objects are reused by verified dependency hashes from the 12.11 candidate; version-dependent Transfer/DASH/Bridge objects are rebuilt. Verify 458 previous production inputs through unchanged files or exact changed-source archives, sixteen previous actors, prior programs and 91 unchanged installed content hashes. Exact reconstruction patches and the process-probe source are tracked. [Sanitized qualification and reports](validation/restart-artifact-reopening-12.12/results.json).

The first syntax check rejected a test fixture that combined a string and filesystem path in one auto declaration. Correct the fixture declaration before actor compilation; retain the failed diagnostic/source privately. The production reopening header passed syntax. No production policy or assertion was weakened. Two earlier fixture runs stopped at 76/80 checks, followed by 56/18-check stops in existing suites. A diagnostic-only error-message copy completed 102 checks; subsequent production diagnostics captured access denied, and the owned reader probe reproduced that failure class. The uncontrolled external holder remains unidentified. Preserve both failures, the diagnostic record and pre-ancestry actor/input snapshots. Only the final registered actor counts toward current qualification.

Build/test metadata and temporary output remain on D: with the existing 256-MiB target-volume reserve and unchanged compiler/linker flags. Grant full-control inheritance only on this private checks parent for the existing owner-permission fixture. Automatic approval review rejected deleting completed files under four current-session fixture roots as "blocked by policy"; the command did not start and no alternate deletion was attempted. Lossless compression of tracked documentation and inactive historical debug/compiler files preserves raw hashes, full file identity and timestamps, with no runtime catalog/fixture changes. No storage deletion, installer creation, installation, commit, push or publication accompanies this local milestone. Browser scripts/permissions and installed files remain unchanged. No full backend, installed browser/UI, physical DPI/accessibility, external media or paired IDM timing acceptance is claimed.

## Next execution gates

1. Add a separate qualified recovered-stage publication transition using these anchored facts. Reopen must not mint a CreatedRestartDraft or route through an unrelated live containing lease; retain exact identities, nonreplacement publication and cancellation/reply-loss semantics.
2. Require every ancestor's independently catalog-bound preparation and matching final acceptance before retiring any inventory. A complete source chain attached to the head alone is insufficient.
3. Define durable resolved/retired ancestry, tombstones and safe bounded pruning. A missing file grants no retirement authority.
4. Integrate normal restart producers and every caller/current-adoption lifetime. Keep default fresh format four and existing-root conversion disabled until that protocol is qualified.
5. Optimize typed pinned catalog reuse and off-lock work only after ownership/current-consumer fencing is explicit. Then perform broad installed browser/UI/accessibility and paired IDM performance acceptance.

This closes readonly artifact reopening for the admitted physical-root scope. It does not complete recovery, normal protocol activation or the full IDM parity objective.
