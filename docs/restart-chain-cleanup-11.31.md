# UDM 11.31: preserve and retire complete restart ancestry

Native **11.31**, Chromium and Firefox source manifests **0.74.95**. This increment fixes the actual repeated-Replace partial-file leak identified in 11.30, while preserving changed files, shared generations and uncertain evidence. Installed UI/browser and IDM speed acceptance remain separate.

## Reproduced failure

Repeating Replace for the same unfinished original stages multiple restart journals inside one batch. Only the last RestartAttempt is live after acceptance. Old cleanup treated an earlier uncommitted-looking journal as rejected, deleted its inventory, then finished the last journal. Unchanged old partial bytes were left without a live parts-folder reference or a recovery journal.

A fresh run of the preserved qualified 11.30 observation executable reproduces that exact result. The identical observation source and actual header dependencies remain unchanged; linked native core objects and resources differ. The current 11.31 probe returns the same original twice, publishes a fresh generation and retires the old bytes completely. Six assertions per reference/control are recorded separately; old-reference assertions are not added to the current passing count.

## Accepted ancestry and cleanup ordering

The native cleanup first reads all recognizable restart journals and indexes them by attempt. It also indexes root jobs and nested video/audio tracks. The native Id/RestartAttempt/PartsFolder/Restarted generation contract anchors a live accepted generation; each saved Before record links its predecessor. A present inconsistent or cyclic chain remains unresolved. A missing predecessor may already have completed retirement. Unknown or malformed receipts remain available for inspection.

Every accepted member receives its flushed, atomically published Committed marker before any receipt can be removed. A marking failure defers cleanup. This ordering preserves earlier inventories even when later-generation receipts disappear, and allows recovery after a process exits with only a marker prefix published. A previously committed receipt remains independently retryable after its descendants have retired.

A live exact predecessor identifies a rejected draft. Rejection propagates to its staged descendants of the same original. Those rejected receipts can be removed without deleting their partial-file inventory. This preserves pre-publication rollback rather than mistaking rejected ancestry for accepted retirement.

## Protect current files and references

The protection graph is refreshed after cleanup callbacks, including newly registered jobs and newly attached tracks. Case-insensitive Windows parts-folder keys, existing folder equivalence, nested track references and current target paths prevent retirement of in-use files. A development regression was observed before this final refresh: a callback saved a new sharer, but the earlier protection graph missed it and its referenced old file was retired. The final actual-operation test verifies both the saved sharer and preservation of those bytes, then successful retry after its reference is removed.

Only names in the recorded partial inventory are considered. Unknown files in the directory are preserved. Reparse/symlink ancestors and ownership/access uncertainty defer cleanup. New inventory entries also record native file identity, size and write time. Cleanup opens the measured file without sharing write access, rechecks identity/metadata and deletes through that handle, avoiding deletion of a subsequently substituted path. Replacing a file while preserving size and write time is detected by its changed identity.

The journal schema remains **1**; file Identity is an additive inventory field. Existing receipts without it keep their legacy size/write-time fallback. A newly recorded but unverifiable identity deliberately defers retirement. Source path guards include reparse ancestors, but direct symlink/junction fixture creation was not run in this focused suite. Legacy metadata-only receipts cannot provide the stronger replacement detection of newly recorded identities.

## Actual validation performed

The new suite passes **218 assertions** across 25 cases. It exercises repeated chains of two, three and eight generations; mixed New/Replace selections; custom temporary folders; accepted, rejected and lost-reply batches; changed bytes; same-size/same-time replacement; case-varied shared folders; nested tracks; a newly added sharer during cleanup; protected targets; file-sharing locks; successful deferred retries; unlisted files; legacy receipts without Identity; and cyclic ancestry preservation.

Four child-process exits occur at the actual pre-publication, post-publication, first committed-marker and all-markers-before-retirement boundaries. Fresh native loads preserve rejected old bytes or finish accepted cleanup. The exact marker prefix and intact full journal chain are checked before recovery. These are process-exit/reopen checks, not physical power-loss tests.

Six focused suites pass **988 assertions**: restart chain 218, batch publication 307, batch admission 102, CLI publication 137, scheduled publication 89 and native control publication 135. The separate current observation/control adds **six**, for **994 current assertions**. There are **34 process-exit/reopen cases** across the suites. Existing batch/CLI/scheduling suites also complete local HTTP files and compare every byte and final hash. Earlier candidate totals are preserved separately, not counted as current reruns.

The initial new fixture needed separate timestamp/length declarations. The first actor-input check also caught test-registry registration after build preparation; only that noncompiled JSON input was repinned after verifying it was absent from all core/product include closures. The callback protection regression was then reproduced against the development binary, corrected in Duplicates and included in the final full focused rerun. Failed and expected-before-fix attempts are retained separately and do not contribute passing assertions.

## Build and evidence

Five native programs build at **11.31.0.0**. Duplicates, Transfer, DashManifest and Bridge core translation units are rebuilt. The final Duplicates leaf recompile refreshes post-callback protection and pins its source before/after compilation and its object hash. The preparation/current inventories account explicitly for that leaf change and the noncompiled test registry. Valid current program objects are hash/dependency checked before relinking against the final core objects; no stale native module is represented as current.

All 411 production inputs, 42 core objects, current program objects/resources and current actors are pinned. Qualified 11.30 objects/programs/resources and 91 installed files remain unchanged. Browser JavaScript and permissions are unchanged; both source manifests advance to **0.74.95**. Installed extension activation is not implied. The earlier 79 form-module assertions belong to 11.11 and were not rerun here.

[Sanitized qualification](validation/restart-chain-cleanup-11.31/results.json) includes the fresh old/current comparison and the separate development protection-regression observation. Build products and focused fixtures are on C:, with assets/media helpers shared through junctions. Lossless compression of three older generated objects recovered **53.60 MiB** on C:, preserving exact hashes and modification times. This does not repeat earlier candidates' space gains. No installer, installation, release or manual generated-file deletion occurred.

## Next steps and remaining limits

The fix prevents this leak for chains whose journal inventories remain available. It cannot safely infer old orphan-file ownership after older builds have already deleted every relevant journal. Changed, locked, referenced or unrecognized inventory remains intentionally retained, with an accepted receipt where known. Concurrent installed old-writer exclusion and physical power-loss durability remain unverified.

Next reconcile the standalone restart/automatic-overwrite save reply: its legacy catch still restores prior live state and removes its journal after a final-save exception, without the batch owner's exact acceptance witness. Bind the changed original, removed candidate membership and capture routing before any rollback or old-generation retirement. Then migrate synchronization's complete replacement/restart protocol, finish abandoned response-file retirement and detached Existing/Cancel final saving. Installed browser quality/exact-size/focus checks and paired IDM completion including final background I/O remain required before overall parity acceptance.


## 11.32 duplicate and CLI ownership follow-up

[Canonical duplicate publication](duplicate-save-publication-11.32.md) now reconciles unfinished/completed Replace, Numbered, removed-candidate absence, capture presentation and remembered policy. CLI Replace-policy offers use batch admission and preserve accepted backend work across separate final-confirmation failure. Legacy raw browser/bare-offer outer saves, synchronization and detached Existing/Cancel remain open.
