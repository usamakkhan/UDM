# UDM 11.35: keep accepted Existing and Cancel choices

Native **11.35**, Chromium and Firefox source manifests **0.74.99**. The actual dialog worker and canonical calls now retain a physically saved Existing/Cancel choice after a failed save reply. Candidate absence, capture presentation and remembered policy are reconciled together before rollback or retained-output cleanup. This fixes acceptance integrity without claiming that the detached removal coordinator or installed IDM parity is finished.

## Reproduced failure

Existing retargeted the selected capture, called ordinary removal and granted presentation intent afterward. Cancel also used ordinary removal. If the final save wrote the catalog and then lost its reply, removal restored the old candidate and capture rows. The outer duplicate handler restored the previous preference. A later save overwrote the physically accepted decision. Cleanup and presentation therefore disagreed with the written choice.

The same maintained actor links qualified 11.34 and current core objects/resources with unchanged actual header dependencies. An independent native removal shares the real containing write, so its publication establishes the fault after physical catalog replacement. Its eventual acceptance after an initially rejected selected write cannot grant acceptance to the selected choice.

Qualified 11.34 reproduces lost accepted Existing/Cancel choices in both canonical calls and the actual `DuplicateDecisionTask`. Its **276 assertions** are counted separately. The current actor passes **298 assertions** across **24 cases**: Existing, remembered Existing and Cancel; paused/complete originals; canonical/dialog-worker execution; pre/post-publication errors.

## Implementation

A synchronous `RemovalPublicationContext` borrows the selected caller's save callback. Core invokes it only for the exact Manager and Job pointers, while holding the existing model lock. Recovery, unrelated selected records, another manager and containing catalog transactions do not inherit that witness. The previous thread-local context is restored on scope exit. Manager layout and the durable catalog schema do not change.

The selected save binds candidate absence across the root/track forest, the reused original's stable identity/destination/status, changed capture rows and only the remembered DuplicatePolicy delta. Stable keys avoid copying the original's full tracks or protected request merely to prove an unchanged target. Existing capture history retains its accepted candidate ID; its presentation points to the reused original. Cancel removes presentation without inventing a different accepted history ID.

Existing's potentially allocating runtime insertion is reserved before publication, under the model lock. Failed publication restores the prior membership of that intent as well as captures and the candidate. A lost reply after proven publication returns success, clears its own stale storage error and prevents obsolete rollback. Retained-output cleanup remains after acceptance. The original's complete file and unrelated bytes remain untouched.

Actual presentation still consumes Existing intent. A newer successful Pause in the saved-choice-to-presentation gap invalidates the earlier optional resume and clears its old presentation target. The tests therefore verify exact retargeting in the physical saved snapshot at the fault, then separately verify the later legitimate Pause effect. They do not require stale presentation state to survive a newer accepted control.

## Validation

Seven focused suites pass **1,446 current assertions**:

| Suite | Assertions |
| --- | ---: |
| Existing/Cancel publication | 298 |
| Existing intent and newer controls | 75 |
| Replace/Numbered and CLI publication | 288 |
| Detached removal persistence components | 231 |
| Owned file-retirement components | 55 |
| Browser/bare-link fallback admission | 364 |
| Canonical native controls | 135 |

The current comparison actor is counted once. The old 11.34 actor's 276 assertions are separate. The surrounding component suites include **28 process-exit/reopen cases**. The new 24-case suite uses real pre/post save errors and fresh native loads, not new process-kill boundaries.

New checks validate original/unrelated bytes, retained-output cleanup only after acceptance, exact current/historical capture identity, remembered preference, runtime presentation intent, newer Pause suppression, later-save agreement and fresh startup. The surrounding suites rerun actual authenticated Existing transfer, complete local fallback/replacement files and the retirement boundaries and their pending acknowledgement state; those component tests do not activate the detached UI coordinator.

The initial fixture expected presentation to remain after a newer accepted Pause. Actual saved state showed that Pause correctly clears it. The corrected test checks both the accepted physical presentation and the later control outcome. Failed attempts remain private and are not counted. A reference-run retry also used a fresh directory after its first source revision; a preexisting test directory was not treated as a passing run.

## Build and remaining scope

Five programs build at **11.35.0.0**. Core, Duplicates, Transfer, DashManifest and Bridge rebuild. **413 production inputs**, **42 core objects**, resources, program objects and current actors are pinned. Qualified 11.34 artifacts and **91 installed files** remain unchanged. Both source manifests advance; browser JavaScript and permissions remain unchanged from 0.74.98. Installed extensions are not activated by these source edits.

Assets and installed tools are shared through junctions with no FFmpeg copies. No manual generated-file deletion, installer creation, installation or release is part of this increment.

[Sanitized qualification and full assertion results](validation/existing-cancel-publication-11.35/results.json).

The actual worker still performs its canonical model-locked save. It is not migrated to detached removal, durable retirement outcomes or native acknowledgement. Generic unscoped history removal retains its existing protocol. This increment does not prove crash-time orphan retirement, physical power-loss durability, installed old-writer exclusion, installed GUI latency or paired IDM timing.

## Next execution order

1. Finish detached selected-removal cleanup/acknowledgement and presentation handoff, including interrupted accepted cleanup and response-file retirement.
2. Audit generic unscoped removal and remaining synchronization result/final-save ownership.
3. Run installed browser handoffs and physical File Info/completion behavior.
4. Compare actual UDM and IDM through final background work, with separate integrity and timing evidence.

## Follow-up: 11.36 detached ordinary dialog worker

[Eligible actual Existing/Cancel coordination](detached-removal-11.36.md) now composes retained off-lock inventory/save, exact file retirement and durable acknowledgement with the original intent guard. Actual old/current reader checks show disk-phase model responsiveness. Captured-response/owner-bound Existing protocols, automatic deferred recovery, older-writer exclusion and installed IDM comparison remain separate gates; earlier evidence above stays historical.
