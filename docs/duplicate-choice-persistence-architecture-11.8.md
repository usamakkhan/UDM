# Final duplicate-choice persistence: measured baseline and execution design

Status: diagnostic follow-up on unchanged native **11.8**, browser source manifests **0.74.72**. This document specifies the next runtime change; it does not claim that change is implemented. No installed browser, physical dialog or IDM comparison is included.

## Observed bottleneck

The [native diagnostic actor](../benchmarks/speed/duplicate_choice_persistence_probe.cpp) runs the actual DuplicateDecisionTask for Numbered, completed Replace, Existing, Cancel and unfinished Restart. At the first catalog temporary-file flush, each decision holds the outer model lock. A real catalog reader and independent settings writer cannot complete until that gate is released. The live model already contains the chosen changes while the primary catalog still contains the pending choice. Simply unlocking before the existing save would expose unaccepted state.

**90 diagnostic assertions pass.** Ten cases cover success and injected pre-publication failure for all five choices. The hold deliberately includes a 250 ms reader wait and 50 ms writer wait: these timings establish blocking, not natural disk latency. Ten child-process cuts cover temporary flush and accepted choice for every mode. Cancel has no presentation callback; its accepted cut is after the native task returns. Other accepted cuts occur at choice-saved before presentation. Process loss is not power-loss acceptance. Synthetic accepted browser receipts exercise persisted presentation ownership, not a live browser handoff.

[Sanitized evidence](validation/duplicate-choice-persistence-11.8/results.json) records the results and source/binary qualification separately from the prior 2,024-assertion functional qualification, which was not rerun for this diagnostic.

## Atomic state that must move together

| Choice | Catalog changes | Side effects that need separate ownership |
| --- | --- | --- |
| Numbered | Remove duplicate markers; retain candidate; optionally remember Numbered | Reserve chosen destination; present once after acceptance |
| Completed Replace | Retain candidate with original identity, verified hash and backup path; optionally remember Replace | Keep measured original pinned; reserve absent backup and destination without creating placeholder files |
| Existing | Remove candidate; retarget presentation to original; optionally remember Existing | Rebind current original request; prevent repeated resume or presentation |
| Cancel | Remove candidate and its presentation; preserve remembered policy | Clean only retired candidate-owned files after acceptance; preserve newer captures |
| Unfinished Restart | Remove candidate, reset original counters/validators, publish fresh restart generation and presentation; optionally remember Replace | Bind restart journal, old parts inventory and deferred cleanup to the same operation |

Browser receipt top-level id remains the historical accepted candidate ID, even when presentation targets another job. Retargeting presentation does not rewrite receipt history. Existing and Cancel can have identical download membership but different presentation and remembered policy: row absence cannot prove the selected decision.

## Required transaction model

1. Under the model lock, enroll a lifetime-owned operation and capture an immutable, typed intent: operation GUID, selected choice, candidate revision, original request/dependency/generation, before/after destination claims, relevant receipt presentation deltas and only the remembered-policy delta. Do not copy the complete Settings object for later replacement.
2. Keep the intent private. Introduce a dedicated native decision coordinator and versioned outcome record, or a deliberately generalized catalog mutation coordinator. Do not invent a browser receipt merely to acknowledge a native UI action. Separate durable choice acceptance from presentation/resume consumption.
3. Claim selected job and path ownership before unlocking. Define conflict handling with CatalogAdmissionRegistry and publication ownership, including same-job captures arriving while Cancel or Existing removes the candidate. A new accepted token must not be silently deleted or stranded. Unrelated metadata, progress, settings and other captures must remain writable.
4. Overlay the intent on a current snapshot under the model lock. Preserve unrelated changes and validate exact dependencies. Serialize and perform storage operations outside the model through a snapshot-bound publication ticket. The outcome proof must cover the policy and presentation changes as well as download rows.
5. Resolve containing-writer publication and ambiguous reply loss outside the model. Conditionally install the accepted result only against the matching revision/ownership. Durable acceptance must not be rolled back because a notification or reply was lost. Retain obsolete decisions for explicit review rather than forcing stale changes over new state.
6. Hand off accepted ownership to normal candidate reservations. Consume presentation/resume at most once. Join operation lifetime at shutdown and teardown; callbacks must not inherit authority to unlock arbitrary model scopes.

PublicationCatalogProof currently covers a limited download-row delta and optional publication receipt. It does not prove Settings.DuplicatePolicy or BrowserCaptures presentation deltas. Reusing that proof unchanged would be insufficient. Existing remove/restart helpers may delete or retire files, so calling them with save deferred is not a safe way to calculate a proposed delta.

## Per-mode implementation order

### A. Numbered first

Implement the private intent, outcome ledger, containing-writer proof and model-free publication for Numbered. Preserve current controls, newer candidate edits and unrelated settings. Reserve the final numbered destination without touching unrelated files. Demonstrate another catalog reader and settings writer finishing while actual persistence is gated. Add origin failure, containing-writer success, reply-loss reconciliation and process cuts before switching this path on.

### B. Completed Replace

Carry forward 11.8 completed-file verification outside the model and its physical original-file pin. Bind measured identity, current request, replacement hash, original history row, absent backup path and destination reservation into the final decision proof. File handles do not prevent history-row removal, so conflicting selected commands need explicit interlocks or a conditional obsolete outcome. Reject external destination collisions while preserving both files. Do not repeat the expensive hash under the model or lose the existing verification responsiveness improvement.

### C. Existing and Cancel

Define presentation deltas and current-target binding independently of historical receipt IDs. Preserve compatibility with older accepted receipts; do not mislabel them as a different owner type. Resolve concurrent newer tokens explicitly. Delay candidate cleanup until durable acceptance. Test reused original controls/progress, selected removal, token arrival, remembered policy and restart recovery independently, since matching download membership alone cannot distinguish these choices.

### D. Unfinished Restart

Build a lifetime-owned immutable inventory from the selected old parts generation outside the model. Restrict it to recognized partial files; reject reparse ancestry and preserve unrelated files. Revalidate request, generation, counters and current destination after discovery. Bind one operation GUID across prepared journal, accepted catalog/outcome, fresh parts folder, candidate removal, policy and presentation.

Do not retire old parts on journal preparation alone. Clean only the proven unchanged old generation after joint acceptance; changed or locked files remain for bounded, idempotent recovery. Respect the current custom temporary-folder contract. Avoid a bulk hash of multi-gigabyte partials merely to build an inventory. Use stable identity and explicit change checks where size/time alone are insufficient.

## Qualification gates and rollout

Each functional increment advances native and both source extension versions according to the project version convention, then completes the native build. Diagnostic documentation alone does not advance runtime versions. Enable each mode only after its own proof and recovery gates pass; retain canonical fallback for modes not yet migrated.

For every migrated mode, cover independent read/write progress during a held save; exact before/after primary groups; rollback and containing writer; same-job capture races; settings edits; selected removal; destination collisions; shutdown; and process loss at preparation, temporary flush, primary publication, live installation and presentation consumption. Restart adds cuts around journal preparation and old-generation cleanup. Existing 11.8 completed replacement and unfinished restart regressions remain required.

After native acceptance, separately measure physical dialog focus/first paint, installed extension handoff and paired IDM startup, total and finishing latency including all background IO. No universal speed or inside/outside parity claim follows from this diagnostic. A current, explicitly authorized recorder session is required for elevated tracing; expired approvals are not reusable.


## Implemented follow-up: 11.9 / 0.74.73

[Private numbered-copy persistence](duplicate-choice-persistence-11.9.md) implements the first typed choice migration and its snapshot-bound publication proof. The 11.8 baseline and diagnostic remain historical evidence. Completed Replace final saving, Existing/Cancel and the restart journal/inventory migration remain open; do not route them through the Numbered-only plan.


## Implemented follow-up: 11.10 / 0.74.74

[Completed replacement persistence](duplicate-replacement-persistence-11.10.md) adds the typed completed-file Replace migration, retains its verified original pin and routes pending/orphan claims through the shared publication queries. Numbered remains supported. This document preserves its earlier version scope; removed-row decisions still require extended outcome retention and incoming-capture/presentation ownership, and unfinished Restart still needs its journal/inventory migration.


## Reference-lifetime follow-up: 11.12 / 0.74.76

[Duplicate decision retention](duplicate-decision-retention-11.12.md) fixes snapshot pruning that discarded an existing Numbered/Replace outcome while its removed candidate still had a historical browser receipt or presentation reference. This supplies browser-reference lifetime, not the complete removed-row transaction or native acknowledgement protocol. Existing/Cancel still need a versioned explicit outcome independent of candidate membership and browser reference presence; do not enable their migration using row absence alone.


## Removal-plan follow-up: 11.13 / 0.74.77

[Removal ownership plans and stale-capture guard](duplicate-removal-plans-11.13.md) add immutable candidate/original/receipt/policy plans and pending Schema-2 native outcome/input retention. The actual native Cancel/Existing worker now rejects a prompt whose affected browser ownership changed since it opened. The detached plan does not grant live ownership or cleanup/resume authority, and the production final-save migration is still pending. Do not route removed rows through the candidate-retaining Numbered/Replace plan or acknowledge a removal merely because its candidate is absent.

## Follow-up: 11.14 compatibility and recovery boundary

[11.14 / browser 0.74.78](catalog-format-11.14.md) implements the conditional root-format barrier and recovery support required before enabling production native removal outcomes. A monotonic floor protects normal checkpoints; tested older fresh readers and recovery paths refuse root 2 without file changes. Pending retired external assets and retained media are included in recovery inventory. Full lifetime-owned Existing/Cancel publication, conditional cleanup and acknowledgement remain next, with old-writer exclusion and large-record cost checks required before activation. This follow-up does not revise the historical qualification above or claim installed/IDM acceptance.

## Follow-up: 11.15 validation allocation

[11.15 / browser 0.74.79](removal-validation-11.15.md) removes protected-payload and boolean-key allocations from native removal inspection while preserving the tested interpretations. This addresses one large-record validation cost from the activation gates. Complete snapshot, binding, serialization and publication costs still require measurement, and the lifetime-owned Existing/Cancel coordinator and cleanup gates remain open. Historical qualification above is unchanged.

## Follow-up: 11.16 typed removal persistence

[11.16 / browser 0.74.80](removal-persistence-11.16.md) connects immutable removal plans to the production writer's exact publication proof and conditional installation, including containing writers, lost replies, durable-orphan retry and protected input retention. Controlled publication ownership and six process cuts qualify this component; the actual native Existing/Cancel UI worker is not switched yet. Complete incoming-capture retention, typed file cleanup/acknowledgement and presentation/resume ownership before activation. Historical qualification above remains unchanged.

## Follow-up: 11.17 capture independence

[11.17 / browser 0.74.81](retiring-capture-11.17.md) adds retirement-aware ordinary/source-video matching, including the durable-orphan window. Thirty-two actual native capture schedules preserve independent accepted identities and complete protected request input across older removal/reopen; a qualified 11.16 control reproduces the ownership failures. Automatic policy/control and additional refresh interactions, file retirement/acknowledgement and exact presentation/resume ownership still gate full native UI migration. Historical qualification above is unchanged.


## Follow-up: owned file retirement in 11.18

[11.18 / browser sources 0.74.82](retirement-files-11.18.md) adds protected immutable inventories, exact accepted/installed capabilities, identity-bound cleanup, recovery enrolment and joined cancellation. No recursive purge or premature acknowledgement occurs. The actual Existing/Cancel UI remains canonical until separately durable acknowledgement and exact original controls/presentation/resume ownership are complete.


## Follow-up: durable acknowledgement in 11.19

[11.19 / browser sources 0.74.83](removal-acknowledgement-11.19.md) consumes only completed native retirement results from the same Manager lifetime. Actual save proof, containing-writer reconciliation and exact installation precede live acknowledgement and staged-input release. Failed publication and cancellation stay pending; shared input remains referenced. The actual Existing/Cancel UI still awaits original controls and presentation/resume coordination.


## Follow-up: borrowed binding in 11.20

[11.20 / browser sources 0.74.84](acknowledgement-binding-11.20.md) removes acknowledgement-specific whole-model copies. Private preparation and displaced receipt destruction move outside the lock; live binding preserves snapshot/pruning semantics before a single-row swap. Common snapshot writing and staged-body collection remain separate latency gates. Actual Existing/Cancel UI activation still awaits controls and presentation/resume coordination.


## Follow-up: Existing intent in 11.21

[11.21 / browser sources 0.74.85](existing-offer-intent-11.21.md) guards the actual presentation gap against newer successful original/queue controls and changed identity. A reference control reproduces the old unconditional-resume race. Existing/Cancel final save remains canonical; detached coordinator handoff, automatic policies/scheduling and canonical control failure publication proof remain separate gates.


## 11.22 follow-up: accepted controls after publication reply loss

[Native control reconciliation](control-publication-11.22.md) closes the canonical lost-reply gate for audited Pause/Resume and selected queue APIs. Actual publication now retains the accepted control and invalidates older Existing intent; pre-publication failure still rolls back. The held actual Existing-task test confirms a published Pause with a failed reply issues no resume request. Outer batch transactions, automatic schedule routes and detached Existing/Cancel final-save activation remain separate gates.


## 11.23 follow-up: Site Grabber outer acceptance

[Exact project publication](project-publication-11.23.md) now reconciles the canonical Site Grabber batch and grants Existing Resume intent after its accepted outer save. Project metadata and selected new/changed job ownership are proved together, including project-only empty selection. Other batch routes and detached Existing/Cancel final saving remain separate. The 11.22 audit describes the inspected pre-fix baseline.


## 11.25 follow-up: canonical New/Refresh capture review

[Exact review publication](capture-review-publication-11.25.md) now binds the canonical accepted job tree and all changed capture receipts/notices. Both accepted New and Refresh survive lost save replies, including original-response refresh under admission context. Existing detached review behavior is rerun. Canonical discard, remaining outer routes and detached Existing/Cancel final saving remain separate gates; earlier audit descriptions are historical.


## 11.26 follow-up: canonical capture-store saving

[Receipt save reconciliation](capture-store-publication-11.26.md) now preserves proven preparation/release/discard/reconciliation/pruning outcomes after lost replies. Deferred saves retain outer ownership, and historical keys can be retired without weakening primary-token validation. File-backed fault and local POST checks pass. Other audited outer transactions, response-file retirement and detached Existing/Cancel final saving remain separate gates; earlier pending descriptions are historical.


## 11.27 follow-up: new download ownership

[New-record publication](new-download-publication-11.27.md) now covers redownload and standalone offline creation. Proven copies survive lost save replies; nested archives stay owned by their containing transaction. Actual rendered ZIP integration passes separately from preservation fixtures. Synchronization, scheduled/batch/CLI operations and detached Existing/Cancel final saving remain separate gates; earlier pending descriptions are historical.
