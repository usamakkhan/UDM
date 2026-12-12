# UDM 11.16: typed native removal publication

Native source version **11.16**, Chromium and Firefox source manifest versions **0.74.80**. This increment integrates a separate removal plan with the production catalog publication registry. The desktop Existing/Cancel worker is still canonical: incoming-capture retirement, owned file cleanup and the final presentation/resume handoff are required before switching it.

## Implemented publication lifecycle

`DuplicateChoicePersistence` now has a distinct Removal kind. Enrolment captures an immutable `DuplicateRemovalPlan`, the complete protected native receipt and its candidate/original/remembered-policy identity while the caller owns the model and candidate lifetime. It never borrows the candidate-retaining Numbered/Replace delta. Existing and Cancel remain distinguishable even after both remove the same row.

The already integrated common catalog writer overlays the complete removal onto its current detached snapshot: candidate removal, affected presentation changes, optional remembered Existing policy, pending native outcome and root Schema 2 publish together. Live state retains the candidate until a snapshot containing this exact group is durable. A writer's sequence alone is not proof. The registry's captured publication ticket records success only after the actual native atomic write completes; another containing writer can supply the same proof when the original caller fails or is superseded. A lost notification after publication does not undo acceptance.

A failure without containing publication retires the unaccepted reservation and preserves the candidate. The compatibility floor may conservatively remain at 2, as specified in 11.14; this does not invent a removal outcome. A durably accepted but uninstalled owner remains an orphan that excludes conflicting candidate commands and destination reuse. Exact retry reuses the original accepted operation and protected receipt. `sameSelection` compares the immutable candidate, original binding, capture/presentation group and remembered-policy selection rather than a new GUID or randomized protection output. A different choice cannot consume that proof.

## Live installation and original progress

Installation derives the accepted delta against the latest snapshot and prepares its row-vector change before either live swap. It preserves unrelated settings, receipt metadata, jobs and original progress. The original is not classified as busy solely because the candidate is retiring. Changed original request identity still invalidates the selected plan; mutable transfer progress and notes do not.

Live jobs remain the owners of row storage. Before swapping the projected state into the manager, installation clears its serialized Downloads array, matching normal catalog loading. Review caught that retaining this array would preserve a second, stale copy of the full history and add work to later snapshots. The final suite explicitly checks this invariant. This correction is separate from the first test-harness checkpoint failure below.

The caller must own a publication lifetime for the candidate and selected destination. The registry keeps candidate exclusion and destination reservation through a durable orphan. Its live installation only installs catalog state: it does not delete parts, prefetch or retained media, acknowledge a native retirement, automatically resume the original, or consume a browser presentation. Those rights require their own owned protocol. A pending protected retired candidate continues to retain staged POST input after its row disappears.

## Validation method and limits

The maintained `native/DuplicateRemovalPersistenceTests.cpp` supplies a controlled publication owner and calls the real production registry and `Manager::save`. This is an owned component worker, not an enabled DuplicateDecisionTask removal route. It exercises both choices and remembered Existing across held temporary flush, failed publication, containing writers, containing publication with caller failure, post-publication reply loss and exact orphan reconciliation. Readers complete while the writer is held. Live candidate privacy, path exclusion, policy conflicts, current metadata and original bytes are checked independently.

A newer capture group rejects the old private removal before it changes the primary. After the unaccepted owner retires, that complete newer capture saves normally. This is a direct state/registry concurrency test; it does not prove that every actual legacy, modern and media handoff is retained during retirement. That integration remains an activation gate.

A real authenticated loopback original completes while an Existing caller is held before disk acquisition. Its exact payload and final SHA-256 are verified, and its writer contains the full removal group. This proves independent transfer completion for that controlled schedule. It is not a natural dialog speed, installed browser or IDM comparison. A writer held while owning the serial disk gate can still delay another catalog writer; the test does not claim otherwise.

Both choices are also exercised with a staged input larger than the inline POST limit. Actual collection and reopen retain every byte through the pending native outcome. Six owned child exits cover temporary flush, the actual `duplicate-choice-catalog-written` publication notification and the point immediately before live installation. Reopen sees either the complete prior group or the complete pending removal outcome.

The first harness requested a checkpoint called `published`, which `Manager::save` does not emit. The removal had in fact reached disk, but that child returned normally rather than taking the requested exit. Its failed 168-assertion diagnostic is preserved separately. The corrected test uses the actual native publication notification. It does not reinterpret the failed run as acceptance.

## Remaining activation order

1. Add a native removal coordinator that owns the candidate and every relevant file/prefetch/media lifetime from preparation through accepted installation and retirement. Keep original progress/controls independent; do not let a late Existing follow-up undo a newer Pause or changed original request.
2. Retain or defer complete incoming ordinary, legacy, media and refresh captures during candidate retirement. Resolve already-durable removal with later capture/presentation changes; do not rely solely on rejecting conflicting snapshots.
3. Add immutable generation-bound cleanup inventory and leases, then conditional cleanup/recovery and a separately durable exact acknowledgement. Pending staged-input GC support alone grants no non-GC deletion permission.
4. Bind the native UI result to the actual accepted choice and current original, with exactly-once presentation/resume behavior and shutdown joining. Then route eligible actual Existing/Cancel workers to this typed path; preserve explicit handling for captured responses and owner-bound retargeting.
5. Measure and reduce complete snapshot/overlay preparation for large histories and protected payloads before activation. The immutable planner currently returns a fresh projected catalog; structural-helper allocation improvements from 11.15 do not eliminate full-catalog copying or protection costs.
6. Exclude old writers before producing advanced outcomes in the UI, then qualify real installed capture/File Info/completion behavior and paired IDM timing including all background work. Unfinished Restart remains a separate journal/inventory migration.

The broader [architecture and parity plan](idm-parity-architecture-plan.md) remains open. This increment supplies publication and reconciliation machinery; it does not establish inside/outside IDM parity.

The first final-suite compilation also detected an overlapping test-only request-counter edit through its source hash guard and stopped before executing the actor. With test source frozen, validation recompiles that actor and runs the final suites. The already completed product cohort is unchanged by the test-only edit.

## Final qualification

[Sanitized source/hash evidence](validation/removal-persistence-11.16/results.json) records **1,344 native assertions** and the passing root-format producer probe. The new removal persistence suite passes **231 assertions**, including fifteen publication schedules, exact durable-orphan retry, newer capture conflict, actual independent authenticated completion, staged POST retention and six owned process exits. The complete rerun includes the prior 1,113 assertions across removal validation (94), catalog format (52), load (112), backup (29), registry (62), reservations (189), immutable removal plans (123), Numbered persistence (187), replacement persistence (218) and staged body retention (47). There are **33 owned process-loss cuts** across these suites. Structural helper measurements still request zero allocations; the separate 11.15 allocation baseline is historical rather than rerun.

The held-caller authenticated fixture completes **1,048,647 bytes** through **1 origin request**, **1 accepted response**, and **0 authentication challenges**. Its actual final SHA-256 is `cf2d29a609c54c9cbd82ca450e908ad6b70a82f11755f49041cdb91e9a49948f`. This is an exact controlled completion/request observation, not proof of zero extra requests on every site or a paired IDM latency result.

Five native programs build at **11.16.0.0**. Evidence pins 404 build-source inputs, 42 core objects, five retained program objects, twelve final actors and all five output hashes/resource versions. Qualified 11.15 artifacts and **91 installed files** retain their hashes. Both source manifests advance to **0.74.80**, with no extension JavaScript or permission changes. The previous 79 browser module assertions belong to 11.11 and are not counted as rerun. Frozen pre-change choice/removal headers match their qualified 11.15 source hashes.

Compiler outputs use the development folder on C: and are losslessly compressed with logical hash/timestamp verification. Tools and assets use shared junctions; no FFmpeg copy, manual cleanup deletion, installation, installer, release, live browser or physical/paired-IDM timing acceptance is included. Actual final drive-space measurements are recorded separately from implementation status and do not attribute every external free-space change to this build.

## Follow-up: 11.17 capture independence

[11.17 / browser 0.74.81](retiring-capture-11.17.md) adds retirement-aware ordinary/source-video matching, including the durable-orphan window. Thirty-two actual native capture schedules preserve independent accepted identities and complete protected request input across older removal/reopen; a qualified 11.16 control reproduces the ownership failures. Automatic policy/control and additional refresh interactions, file retirement/acknowledgement and exact presentation/resume ownership still gate full native UI migration. Historical qualification above is unchanged.


## Follow-up: owned file retirement in 11.18

[11.18 / browser sources 0.74.82](retirement-files-11.18.md) adds protected immutable inventories, exact accepted/installed capabilities, identity-bound cleanup, recovery enrolment and joined cancellation. No recursive purge or premature acknowledgement occurs. The actual Existing/Cancel UI remains canonical until separately durable acknowledgement and exact original controls/presentation/resume ownership are complete.


## Follow-up: durable acknowledgement in 11.19

[11.19 / browser sources 0.74.83](removal-acknowledgement-11.19.md) consumes only completed native retirement results from the same Manager lifetime. Actual save proof, containing-writer reconciliation and exact installation precede live acknowledgement and staged-input release. Failed publication and cancellation stay pending; shared input remains referenced. The actual Existing/Cancel UI still awaits original controls and presentation/resume coordination.

## Follow-up: 11.36 detached ordinary dialog worker

[Eligible actual Existing/Cancel coordination](detached-removal-11.36.md) now composes retained off-lock inventory/save, exact file retirement and durable acknowledgement with the original intent guard. Actual old/current reader checks show disk-phase model responsiveness. Captured-response/owner-bound Existing protocols, automatic deferred recovery, older-writer exclusion and installed IDM comparison remain separate gates; earlier evidence above stays historical.
