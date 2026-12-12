# UDM 11.10: completed replacement saving without the outer catalog hold

Native source version **11.10**; Chromium and Firefox source manifest versions **0.74.74**. The owned duplicate worker now saves a completed-file Replace choice outside the catalog lock, following the completed-file verification migration in 11.8 and Numbered persistence in 11.9. Existing, Cancel and unfinished Restart final transactions remain canonical.

## Complete replacement intent

The displayed request is revalidated after the original is hashed outside the model. A shared side-effect-free planner checks the original destination, existing replacement dependencies, provisional candidate destination and free previous-file name. It rechecks the measured file object and reuses the existing digest. Owned and canonical callers share this planner; canonical callers keep their prior lock and save behavior.

The owned worker then reserves both jobs, the provisional destination, original destination and backup name. The original read handle continues to deny writes/deletion through final acceptance. The backup reservation is virtual; no placeholder file or premature previous-file copy is created. These in-process claims do not prevent an external program from creating an absent backup file; later replacement publication must still reject a conflicting occupant rather than overwrite it.

The typed CompletedReplace intent binds the candidate's selected request, original context, actual replacement digest, final folder/name, backup path, queued/paused intent and optional remembered-policy delta. Ordinary readers still see the pending duplicate until the choice is accepted. Each catalog writer overlays the intent onto its detached current snapshot, preserving current unrelated settings, candidate/original notes and browser receipt metadata. The original row is validated but is not copied back over newer metadata.

A native DuplicateDecisions outcome record binds choice, operation GUID, candidate and original. A temporary flush, another sequence number or a row-only membership proof is insufficient. Only actual publication of a snapshot containing the owned candidate delta, original binding, outcome and applicable policy delta acknowledges the choice. A containing writer can prove acceptance when the origin fails or is superseded. Reply loss after publication never rolls the choice back.

## Lost installation reply and retained ownership

A reproduced development failure showed that durable acceptance alone was insufficient: after a lost live-install reply, the native worker could retire while its accepted backup name and jobs became available to other commands. The [focused probe](../benchmarks/speed/duplicate_replacement_orphan_probe.cpp) recorded a durable choice with all three protections false before the correction.

A first reservation-query correction passed the narrow probe, but the actual Add workflow still selected the accepted backup name because its optimized allocator used the publication destination set. The expanded native test reproduced that second gap. The final correction feeds retained claims into the shared publication destination, reservation, directory and selected-job queries, and rejects a conflicting new publisher before it claims files.

The corrected coordinator keeps virtual destination claims and selected-job busy state for an accepted but uninstalled decision. Another download cannot take its backup name, and a relocation/removal cannot alter the selected original before reconciliation. Such a retained decision has no running worker to join; it does not keep shutdown waiting forever. Manager teardown releases only its retired runtime ownership, while the catalog remains authoritative for restart.

Only a durable, quiescent intent matching the selected current context can re-enter the owned decision path. A newly captured exact view distinguishes that state from a running transfer. Reverification and typed-plan equality must match the old operation, digest, original and backup; retry does not invent a new accepted operation or consume a different choice's proof. Normal mutation commands remain blocked. Numbered uses the same retained-ownership behavior without gaining a replacement dependency.

## Native qualification

The registered DuplicateReplacementPersistenceTests actor covers remembered and once-only choices, gated actual temporary flush, private preparation failure, origin failure, containing writers, post-publication reply loss, exact installation retry, queued presentation failure, same-job native protocol-2 capture/replay, manager address reuse and joined shutdown. It also checks actual original relocation rejection and backup-name allocation while a durable installation is pending.

Ten owned process exits cover private intent, prepared snapshot, temporary flush, accepted primary publication and choice-saved, with and without Remember. Both raw primary bytes and normal restart must retain the complete accepted or unaccepted group. These are process-loss tests, not storage/power-loss acceptance.

An independent authenticated loopback download completes all **1,048,647 bytes** with the exact stored and measured SHA-256 through one accepted response while the replacement origin snapshot is held before IO. Existing duplicate-worker regression checks also exercise an actual completed replacement download and exact previous-file preservation. A held flush proves catalog availability, not natural disk or dialog latency.

**2,969 native assertions** pass across thirteen maintained actors, including **216** new replacement assertions and **185** retained Numbered assertions. The final controlled orphan probe also passes. All five native programs build at resource version 11.10.0.0; 400 production inputs, 42 core objects, five retained program objects, output hashes and 91 unchanged installed-file pins are verified. Four browser modules are unchanged from their previous passing run and were not rerun for this native-only increment.

[Sanitized qualification evidence](validation/duplicate-replacement-persistence-11.10/results.json) records final counts, source/resource/object/output pins, the pre-correction orphan observation and final probe result. Media tools and assets are shared through junctions; no FFmpeg copy is added. Compiler scratch remains on D:.

Cleanup of this turn's completed fixture files was rejected by automatic approval review as "blocked by policy" before the command started. No manual cleanup files were deleted; reports and native outputs remain present. That rejected cleanup was not retried through another method.

No installation, installer, release, physical browser/dialog comparison or paired IDM total/finishing/background-IO acceptance is claimed. Extension JavaScript and permissions are unchanged; source manifest increments do not activate installed extensions.

## Remaining execution order

Before adding removal modes, extend decision-ledger retention: current candidate-retaining modes prune records when their job leaves history. A removed candidate alone cannot prove Existing versus Cancel, and historical browser receipt IDs still refer to that candidate. Retain a versioned removed-row outcome until its native acknowledgement and relevant browser references are reconciled. Incoming captures must wait outside the model or retain their prepared request for review; a newer accepted token must never be silently consumed by an older cancellation.

Next migrate Existing and Cancel with distinct removal, presentation and outcome bindings; handle newer incoming tokens and the current original request before exposing acceptance. Unfinished Restart then needs a generation-bound immutable parts inventory, journal preparation/acceptance separation and idempotent deferred cleanup. Do not pass removed-row or journal mutations through the candidate-retaining Numbered/CompletedReplace intent.

Automatic/manual/nested callers remain separate migration targets. Other canonical writers can still hold the model while waiting on storage. Physical UI focus and first paint, installed browser handoff and media quality/container coverage, external filesystem changes, power loss and current-source paired IDM measurements remain open. See the [full duplicate-choice execution design](duplicate-choice-persistence-architecture-11.8.md).
