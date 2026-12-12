# UDM 11.30: reconcile complete batch publication

Native **11.30**, Chromium and Firefox source manifests **0.74.94**. Canonical batch admission now establishes which complete selection actually reached the catalog before retaining or rolling back its live state. A separately observed restart-chain cleanup defect remains open and is the next priority.

## Publication failure addressed

The batch operation stages multiple records, optional queue creation, remembered settings, capture references and Replace state. Previously, any exception from its final save restored the previous jobs/settings/queue even if the complete snapshot had already published. Later saving could overwrite accepted rows, drop a created queue or restore an older restart generation. Existing-only selections could lose their live Existing presentation.

The final save now uses one synchronous runtime publication witness. Exact acceptance retains the selected live result and clears its own failed-reply storage error. An unpublished write keeps the original rollback. Single-generation restart retirement remains after accepted publication; rejected writes cannot retire the old bytes.

## Whole-selection ownership

The witness binds complete new job snapshots, selected unchanged originals and changed Replace originals. Related originals referenced by DuplicateOf or ReplacementOf are included, preventing acceptance of a replacement/duplicate snapshot that omits its original. Video/audio child records remain part of each new serialized tree. The selected queue and completion-work epoch, changed settings values/removals and changed capture receipt values/removals belong to the same witness.

The implementation borrows the old Replace records already retained for rollback. It snapshots affected/related jobs rather than deep-copying every historical job. Record and identity vectors reserve their full capacity before reference-bearing control rows are assembled. Existing repeated selections are deduplicated for proof while their returned selection list remains unchanged. The existing model lock remains held through mutation/save; this increment does not detach work or claim faster UI.

The current batch fixtures preserve historical capture identity. Receipt collection also covers changed values/removals when the operation produces them; installed browser capture handoff is not established by those preservation fixtures. No persisted schema or browser permissions are added.

## Attributed old/current comparison

The same New-many, Existing-only, mixed, restart and new-queue actor links separately to qualified 11.29 and current 11.30 core objects. Its actual production header dependencies are pinned and unchanged; it imports no publication-proof definitions. Each batch shares a real containing snapshot with an independent native duplicate-removal operation, then loses the post-publication reply. The independent removal is resolved and installed before comparing live membership.

Thirty old-reference assertions reproduce accepted group loss or later overwrite; thirty current assertions retain the accepted group, exact returned identities, Existing presentation, queue and restart generation. Unrelated file bytes remain exact; prior partial bytes retire only for the current accepted restart. This attribution establishes the transaction difference, not installed UI or IDM timing parity.

## Passing validation scope

The new suite passes **307 assertions** across 34 pre/post-publication cases: New and multiple New files, Existing-only, repeated Existing, Ask, Numbered, mixed selections, unfinished restart, restart plus New, completed Replace, HLS, DASH, SABR, direct video/audio, new queues, one-time scheduled queues and remembered batch policy. It also rejects a late invalid entry without a partial selection.

Ten child-process exits occur at real pre/post-publication boundaries, followed by fresh native loads. Single-generation restart cleanup is checked after reopening. Two actual 32 KiB HTTP downloads complete independently with every expected byte and exact SHA-256. Admission itself makes no speculative transfer request; the accepted files are then resumed explicitly.

Six focused suites pass **1,014 assertions**: batch publication 307, existing batch admission 102, CLI publication 137, scheduled publication 89, capture review 244 and native control publication 135. Thirty current containing-save assertions bring the current total to **1,044**. Thirty old-reference assertions are separate. There are **36 process-exit/reopen cases** across the focused suites. This is not a full backend or installed browser rerun; previous candidate assertions are preserved separately, not added to the current count.

## Known remaining failure: repeated Replace cleanup

A separate actual-operation probe repeats the same unfinished original twice in one batch. Both returned entries identify that original and the catalog agrees live/on disk with a fresh restart attempt. However, the old partial file remains unchanged, no live PartsFolder references it and no restart journal remains. **Cleanup is incomplete.** This observation is recorded separately, contributes no passing assertion and prevents overall parity acceptance.

Source inspection explains the risk: both restart journals are staged before outer acceptance, but cleanup recognizes only the final live RestartAttempt. The earlier generation's journal can disappear as apparently uncommitted, losing its old-file inventory. The next change must prove accepted ancestry through the chain, preserve rejected-batch ownership and retire only unchanged unreferenced files. It must cover repeated/mixed restarts, failures, fresh process recovery and changed or still-referenced old files.

## Build and evidence

Five native programs build at **11.30.0.0**. FileWorkflows, Transfer, DashManifest and Bridge core translation units are rebuilt. A final FileWorkflows leaf recompile includes the related-original binding; the preparing/prepared input inventories confirm that no other source was silently changed during that final update. All 411 production inputs, 42 core objects, program objects, resources and current actors are pinned. Qualified 11.29 artifacts and 91 installed files remain unchanged.

[Sanitized evidence](validation/batch-publication-11.30/results.json), including the separate remaining-cleanup observation. Both source manifests advance to **0.74.94**, with browser JavaScript and permissions unchanged from 0.74.93. Installed extension activation is not implied. Assets and installed media helpers are shared through junctions; compiler products and focused fixtures are on C:. No installer, installation, release or manual generated-file deletion occurred.

After restart-chain cleanup, continue synchronization and automatic-overwrite transaction ownership, abandoned response-file retirement, detached Existing/Cancel final saving and installed exact-size/quality/focus acceptance. Paired IDM completion and final background-I/O comparisons remain required. Process termination checks do not establish physical power-loss durability.


## 11.31 restart-chain follow-up

[Accepted ancestry cleanup](restart-chain-cleanup-11.31.md) fixes the newly processed repeated-Replace leak reproduced in 11.30. All accepted markers precede retirement, rejected descendants preserve bytes and the post-callback current job graph protects shared files. Lost historical inventories are not reconstructed. Standalone automatic-overwrite save replies, synchronization and installed parity remain open.
