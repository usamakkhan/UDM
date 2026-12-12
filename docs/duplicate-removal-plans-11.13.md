# UDM 11.13: bind removal prompts to current browser ownership

Native source version **11.13**, Chromium and Firefox source manifest versions **0.74.77**.

## Enabled behavior

An opened duplicate prompt now retains a projection of the candidate's historical browser identities and affected presentations. The actual native DuplicateDecisionTask rechecks this projection for Cancel and Existing while holding the model lock, before resolving removal. A newer accepted capture, changed presentation or changed ownership fingerprint makes the old removal prompt stale. It reports that the current request needs review and preserves the candidate and both captures. Reopening the prompt can accept the current ownership group. New unrelated downloads and unrelated receipt notes do not invalidate the selection.

Numbered and completed Replace retain their candidate and keep their existing persistence routes. This increment does not move the final Existing/Cancel save outside the model lock.

## Controlled native baseline

A private reconstruction of DuplicateDecisionTask.hpp is byte-for-byte verified against the qualified 11.12 header hash. The maintained `benchmarks/speed/duplicate_removal_capture_guard_probe.cpp` builds that old header with the qualified 11.12 core and resource. It opens the native prompt view, adds a second accepted capture to the same pending candidate, then invokes the actual Cancel or Existing worker. Both stale actions proceed in the control. The selected original's bytes remain intact, but candidate/presentation state changes despite the newer capture. This is native task attribution with synthetic accepted receipts, not a live browser or physical dialog measurement.

The current-source probe and registered suite check rejection before mutation and fresh-prompt success, including unchanged primary bytes, historical receipt ids, independent captures and original-file preservation.

## Immutable removal plans

DuplicateRemovalPlan is a detached catalog planner. It captures the entire selected candidate snapshot, a stable original request/destination identity for Existing, affected receipt ownership and presentation bindings, and the prior remembered policy when applicable. It keeps retired candidate data and presentation bindings protected for the Windows account. It creates a distinct Schema-2 outcome with an operation GUID, choice, candidate, original and explicit removed-candidate flag. Existing and Cancel remain distinguishable when both remove the same row.

Applying a plan returns a new catalog without changing the input, publishing or touching files. It validates candidate and original identity, rejects a newly attached capture, preserves current original progress/notes and unrelated settings/captures, and applies only the intended policy and presentation delta. A new remembered policy invalidates an unaccepted plan. Exact accepted replay requires the explicit matching outcome and presentation group; row absence alone cannot prove acceptance. Replay preserves a later native acknowledgement.

This planner grants no live job/path ownership, cleanup permission, publication authority or resume/presentation action. Owner-bound Existing retargeting and captured-response Existing originals are rejected for dedicated handling. The production Existing/Cancel coordinator is not switched to these detached plans yet.

## Native acknowledgement and retired input lifetime

The native snapshot reader retains an unacknowledged Schema-2 removal outcome even without live candidate or browser membership. Unknown future or malformed removal outcomes are retained conservatively. A bare acknowledgement flag is insufficient: acknowledgement must bind the exact expected outcome and operation GUID. The helper is internal and has no browser wire action. Future native owners must prove live installation and completion/handoff of non-GC file cleanup before acknowledging; the primitive itself grants none of those rights.

Staged POST reference discovery reads the protected retired candidate while its outcome remains pending. An input referenced only by that native record survives actual cleanup and constructor/reopen. After exact native acknowledgement, ordinary staged-input garbage collection can retire it only when no independent live request still references it. This shared-input cleanup remains separate from future parts, prefetch or retained-media retirement ownership.

The native collector's common path also skips scanning browser history when all native outcomes are already retained by live jobs or pending native acknowledgement. No natural latency improvement is claimed without measurement.

## Qualification

All five native programs build at resource version **11.13.0.0**. **639 native assertions** pass: DuplicateRemovalPlanTests (118), DuplicateDecisionTaskTests (31), DuplicateDecisionRetentionTests (38), DuplicateChoicePersistenceTests (187), DuplicateReplacementPersistenceTests (218) and StagedPostBodyRetentionTests (47). Both current probes pass. Twenty-seven owned process-loss cuts are included. The new suite covers immutable plan groups, actual native worker staleness/fresh selection, protected retired input, shared references, conservative schema handling, exact acknowledgement and four owned child exits around actual native atomic file publication. Projected-state fixture installation and writer cuts test the primitives; they do not prove that the unimplemented removal coordinator owns all production lifetimes. Existing duplicate-decision, Numbered/Replace persistence and staged form-body suites are rerun separately.

[Sanitized qualification](validation/duplicate-removal-plans-11.13/results.json) pins all 403 production inputs, 42 core objects, five retained program objects, eight native actors and five output hashes/versions. The previous qualified 11.12 artifacts and 91 installed files retain their hashes. The reconstructed baseline task header exactly matches its qualified 11.12 source hash.

The first candidate left an initially empty decision map because its common-path shortcut returned before the final empty-map cleanup. A separate native reproduction failed that new assertion. The shortcut is corrected; affected cores and programs were rebuilt/relinked and all final-source suites rerun. That failure is recorded separately from final acceptance.

No extension JavaScript or permissions change. The prior 79 browser module assertions belong to 11.11 and are not counted as rerun for this increment. Manifest increments do not activate installed extensions. No installation, installer, release or paired IDM timing acceptance is included.

## Working space

Lossless compression of completed compiler artifacts and validation files makes room for this build without deleting files. Qualified programs, objects and installed files retain their logical content; media tools/assets are shared through junctions. Older idle UI test objects are excluded from the latest build's borrowed inputs. Previously rejected cleanup is not retried. Development artifact compression must be accounted for before any natural startup or speed comparison. [Lossless compression records](validation/duplicate-removal-plans-11.13/compression.json) preserve hashes separately from app behavior; no manual deletion or previously rejected cleanup is performed. At final qualification, actual free space is approximately 788 MiB on C: and 269 MiB on D:. These are final measurements, not an attribution of every free-space change to compression.

## Remaining implementation order

1. Add a root catalog compatibility barrier before enabling production Schema-2 outcomes. The controlled 11.12 reader drops an unreferenced future outcome; an optional feature field that old readers ignore cannot protect pending state. Prefer an explicit root schema/version upgrade that old readers refuse, with new-reader upgrade/reopen coverage and verified refusal without file changes on downgrade.
2. Connect the immutable plan to lifetime-owned candidate removal and current-original binding, including a policy for original controls/progress while the save is pending.
3. Retain or defer complete incoming ordinary, legacy, media and refresh captures while a selected candidate is privately retiring. Keep presentation ownership independent of historical receipt ids.
4. Overlay the complete row/presentation/policy/outcome delta onto each current snapshot, save outside the model, reconcile containing-writer proof and lost replies, and conditionally install the accepted result.
5. Introduce an immutable, generation-bound inventory and cleanup lease for candidate parts, prefetch and retained media. Perform cleanup only after durable acceptance, preserve changed or shared files, and bind acknowledgement to that owned result. Do not call canonical remove with saving deferred as a planner.
6. Prove restart and exact retry through private preparation, flush, publication, live installation, cleanup and presentation consumption. Preserve newer user pause/resume controls and avoid repeated resume.
7. Migrate unfinished Restart with its separate parts/journal transaction. Then run installed browser/dialog and paired IDM total, finishing and background-IO acceptance.

## Concrete integration points for the next increment

- **DuplicateDecisionTask.hpp:** retain the enabled view-to-action capture check. The future detached Existing/Cancel branch must revalidate this ownership again after releasing/reacquiring the model, alongside candidate identity and Existing's current original request. Current checks under the canonical outer lock do not authorize an unlocked save.
- **DuplicateChoicePersistence.hpp:** give removed-row intents their own typed entry and complete publication proof. Candidate-retaining applyRow/install behavior cannot install an absent candidate. Retain the same operation through containing writers, failed replies and accepted-but-uninstalled reconciliation. Do not convert a later Existing choice into acknowledgement of an earlier Cancel.
- **Duplicates.cpp:** enroll candidate ownership before unlocking resolveDuplicate. Overlay a plan on a detached current snapshot; do not invoke remove with saving deferred to calculate it. Revalidate the original independently of its progress, and test a real active original completing while the selected removal save is held. Virtual job/path claims must not block the original's own final publisher.
- **CaptureAdmission.cpp, legacy entry:** a selected retiring duplicate can currently be returned by findDuplicate/offerDownload's busy-existing path. A new legacy fingerprint-only pending barrier does not retain its complete request. Before accepting that reuse, wait outside the model or adopt the complete ordinary legacy request into a protected native protocol-2 prepared envelope. The existing legacy transport identity must remain separate from native envelope identity. Prepared/review retention and staged-body references must survive a worker or browser reply failure.
- **CaptureAdmission.cpp, modern entries:** prepared ordinary, refresh and media requests already have durable envelopes. Detect a privately retiring target before staging acceptance against its candidate; retain the exact request for review rather than publishing a new accepted id that an older removal overlay would consume. Test all entry types and staged POST bodies. Pre-existing private admissions must prevent removal enrollment until their outcome is resolved.
- **Core.cpp constructor/root schema:** production removal outcomes need downgrade protection before activation. The current planner fixtures use the existing root format to exercise primitives; they are not proof that an older installed app safely refuses a future pending transaction. Keep the original catalog untouched on a refused open, and cover protected retired inputs as well as the native outcome.
- **Core.cpp saveCatalog:** admission overlays currently precede native duplicate-choice overlays. A new accepted candidate receipt arriving in that interval must be prevented/retained by admission ownership, or make the removal plan obsolete without losing the prepared request. A generic write-sequence increment is not proof of the complete removal, presentation and policy group.
- **NativeDuplicateOutcome.hpp / PostBodyReferences.hpp:** keep pending native records and their protected retired inputs through live installation and owned non-GC cleanup. Acknowledgement must match the actual accepted operation. Staged inputs use shared-reference garbage collection; parts, prefetch and retained-media paths need separate exact ownership and change checks. Unknown numeric future schemas remain retained for compatible recovery.
- **Cleanup and shutdown:** keep candidate/source lifetimes after removing the visible row. Bind an immutable parts/prefetch/media inventory to the accepted outcome; preserve external changes and unrelated files. Join storage/cleanup owners without holding the model before teardown, and leave an explicit restart record for unfinished accepted cleanup. Do not acknowledge merely to unblock shutdown.

The native stale-prompt guard is enabled now; these detached publication and cleanup connections remain future work. Keeping the two statuses explicit prevents a passing planner or atomic-writer test from being presented as complete production removal recovery.

## Follow-up: 11.14 compatibility and recovery boundary

[11.14 / browser 0.74.78](catalog-format-11.14.md) implements the conditional root-format barrier and recovery support required before enabling production native removal outcomes. A monotonic floor protects normal checkpoints; tested older fresh readers and recovery paths refuse root 2 without file changes. Pending retired external assets and retained media are included in recovery inventory. Full lifetime-owned Existing/Cancel publication, conditional cleanup and acknowledgement remain next, with old-writer exclusion and large-record cost checks required before activation. This follow-up does not revise the historical qualification above or claim installed/IDM acceptance.
