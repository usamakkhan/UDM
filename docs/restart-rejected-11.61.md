# Identity-bound rejected restart receipts — 11.61

Native UDM **11.61**, Chromium/Firefox source manifests **0.75.25**. Bind rejected restart receipt retirement to the file object that was inspected. Retain read-only snapshots through classification, discard parsed raw text, and require a same-object exclusive claim before handle-based retirement. Preserve foreign and identical-content replacements, blocked receipts and interrupted claims. **3561 assertions in ten focused native suites** pass, with **17 process-loss/reopen cases**. The frozen 11.60 reference has eight failures in 36 separate assertions. All five programs build at 11.61.0.0; previous artifacts and 91 installed files remain unchanged. No installer or installation; browser runtime code and permissions are unchanged.

## Confirmed pathname-retirement defect

11.60 parsed a restart record using readText, closed the read handle, classified the draft as rejected, then removed its pathname. An external rename/replacement between inspection and retirement could therefore cause the newer receipt at that name to be removed. Equal JSON content did not establish file identity. An alias byte writer could also change the inspected file after its read handle closed.

A frozen native executable linked unchanged 11.60 Core objects/resource and ran six isolated cases. Foreign-content and identical-content namespace replacements both succeeded during discovery and lost the replacement through the old pathname. A hard-link byte write was also permitted before pathname retirement. The 36-check reference report contains eight failures; held-reader and pre-cleanup interruption controls pass. Its source snapshot, executable and dependency hashes are retained in the sanitized record. Test data consists only of synthetic tiny files.

## Runtime change

Canonical restart discovery now parses RecoveryJournal read-only snapshots and retains each snapshot handle through classification. The snapshot excludes byte writers, including through hard-link aliases, while allowing namespace replacement. Parsed operation JSON stays in the existing canonical record; discardSnapshotText frees the raw string buffer while retaining the snapshot handle, original identity, original raw length and claim eligibility. It does not make an emptied text buffer available for marker serialization: canonical markers still use their parsed operation.

Only the rejected-receipt retirement branch changes authority. It requests an exclusive claim against the retained snapshot, proving matching volume/file identity and raw length. A different file at the same name fails even with identical bytes. While claimed, sharing denies concurrent namespace replacement and byte writers; retirement acts through that handle rather than fs::remove on the old name. Busy or replaced records remain for a fresh pass. Rejected draft retirement never deletes its partial-file inventory.

All return and exception paths close their snapshots/claims. An observer interruption after a claim is acquired retains the receipt for retry. No whole request cache is copied just to keep the file binding: the parsed operation already existed, and the raw body buffer is explicitly released.

## Current verification

RestartRejectedReceiptTests passes **47 assertions**. Seven actual canonical cases cover foreign rename, identical-byte replacement, hard-link byte write, a reader denying deletion sharing, a namespace replacement attempt during the exclusive claim, pre-cleanup interruption and interruption after claim acquisition. They verify original partial bytes, current/retained receipt bytes, handle release, exact disk/live catalog agreement and retry convergence. Five additional lifetime assertions verify body disposal, retained write exclusion, same-object claim and rejection of disposal on a consumed snapshot.

The surrounding suites rerun: RestartAncestryTests, RestartChainTests, RestartOwnershipTests, RestartLiveProtectionTests, RestartInputImageTests, RestartDiscoveryTests, HistoryGuardInspectionTests, RecoveryJournalTests and RecoveryDiscoveryTests. The seven suites present in 11.60 retain their prior assertion sequences. Current total: **3561 assertions**, ten native suites, **17 process-loss/reopen cases**. Reference failures are separate from passing current assertions. [Sanitized validation record](validation/restart-rejected-11.61/results.json).

Five production programs are version 11.61.0.0. All 429 production source pins, 42 Core objects, five product objects and the resource verify. Prior 11.60 artifacts and 91 installed files retain their hashes. Runtime tools/assets are shared by junction without copying FFmpeg. No setup package, installation, browser reload or manual deletion was performed.

## Remaining authority and performance work

This completes same-object claims for rejected-receipt removal, not a detached destructive cleanup protocol. Accepted marker writes, inventory deletion and accepted-receipt pathname removal are unchanged. The model lock remains held. Immutable ancestry/namespace binding, containing acceptance/restoration, native input-adoption fences, cross-process/older-writer root gates and migration of nested callers remain open in the [detachment plan](restart-recovery-detachment-plan-11.55.md).

A file-object claim is not proof of all parent-directory ancestry or of a foreign hard-link name's creation history. Those wider filesystem authority requirements are not inferred from this branch's identity check. Other canonical mutation paths must not be unlocked based on this snapshot alone.

The entire backend, previous 32-suite set and hidden MainWindow checks were not rerun. Installed UI/browser, cross-volume and paired IDM finishing comparisons including all background work remain unverified. No measured speed or overall parity claim follows from this correctness fix.
