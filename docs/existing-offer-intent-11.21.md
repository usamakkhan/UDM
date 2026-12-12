# UDM 11.21: preserve newer controls during Existing presentation

Native source version **11.21**, Chromium and Firefox source manifests **0.74.85**. The actual native Existing decision/presentation path now checks current control intent before its optional resume. Existing/Cancel final saving still uses the canonical worker; this increment does not activate the detached removal coordinator.

## Reproduced handoff race

The qualified 11.20 `presentOffer` checks `existingOffers`, active state and queue state under the model lock. It then unlocks and calls `resume`. A successful Pause in that gap removes the old offer marker and leaves the job paused, but the earlier branch has already been selected. Its unconditional resume overwrites the newer control.

The maintained reference redirects the exact qualified 11.20 function body's member access and inserts a callback at its call to Resume. That same-cohort control proves a newer Pause is followed by Queued/Progress from the older offer. It is a controlled source-body attribution, not an unmodified old-binary or IDM timing result.

## Runtime intent observation

`ExistingOfferIntent` observes the selected original only while an explicit Existing decision is in flight. Its token binds the manager lifetime and exact job object. A successful Pause, successful conditional/unconditional Resume, queue Start/Stop or selected-download queue start invalidates older observations for the affected job. A no-op Pause counts as a successful control, and Resume followed by Pause cannot revive an earlier observation merely by returning to the same visible status.

A rejected conditional Resume and a failed command save do not grant a new accepted control. An unrelated job's controls leave the original observation current. Tokens add no field to Job or the catalog. Expired/reused manager addresses cannot revive an observation, and normal RAII teardown removes its watch. With no active observations, commands return from the watch-count fast path before taking the registry lock or scanning queue jobs.

## Actual decision and resume path

The actual duplicate decision captures an observation at the explicit Existing submission after validating its displayed identity. Its native presentation context is consumed once; nested presentations cannot inherit it. At the existing unlock-to-resume boundary, `presentOffer` uses `resumeIf` with a callback that checks both the observation and the displayed original request/destination identity.

`resumeIf` checks the callback before acting and again after any publication recovery. Newer controls or changed identity therefore suppress the older optional resume without undoing the already saved duplicate choice, browser history or remembered policy. Unrelated controls and failed Pause saves preserve the original Existing action. A removed original produces a saved-choice warning rather than resuming a detached object. Completed originals continue to present completion without another download.

The direct native and automatic-policy paths without an explicit Existing context retain their existing behavior. This change does not serialize the original behind removal IO and does not treat independent progress updates as a new control. Automatic scheduling routes that do not pass through the observed control APIs, broader policy interactions and the eventual detached presentation coordinator still need their own acceptance.

Invalidation currently follows normal successful command returns. Canonical control-save failures after physical replacement, where the caller may roll live state back despite disk acceptance, still need exact publication-proof reconciliation. This increment does not claim that failure boundary is fixed.

## Focused acceptance and build scope

`ExistingOfferIntentTests` drives the actual `DuplicateDecisionTask`, holds the checked-to-resume gap and invokes real Pause/Resume and queue APIs. It covers no-op Pause, Resumeâ€“Pause, queue Stop, queue Startâ€“Stop, request changes, original removal, unrelated controls, failed Pause, completed originals, independent observers, rejected conditional Resume, manager-address reuse and nested context consumption.

Two unchanged-intent cases resume through an owned authenticated origin, compare every completed byte and the final SHA-256, and assert one accepted request without challenges. These are actual native transfers, not browser or installed dialog acceptance. The maintained duplicate-decision, captured-response resume and queue-snapshot suites are rerun with the changed native components. The entire backend suite is not rerun for this increment; unchanged 11.20 qualification remains historical evidence.

The initial queue Startâ€“Stop fixture incorrectly expected Paused. Canonical queue Stop leaves waiting members Queued with their queue disabled and no individual start. The corrected fixture checks that exact accepted state and zero requests; it does not normalize job state to satisfy the assertion. The failed diagnostic is retained separately from final acceptance.

Five programs build at resource version 11.21.0.0. **357 focused native assertions** pass across four actors, including 68 new handoff checks. All 410 production inputs, 42 core objects, five program objects and actor/output hashes are pinned. Qualified 11.20 artifacts and 91 installed files are unchanged.

Final-source build and focused acceptance are recorded in [sanitized evidence](validation/existing-offer-intent-11.21/results.json). Qualified prior artifacts and installed-file pins are checked independently. No installer, installation, paired IDM timing or physical power-loss acceptance is claimed.

## Remaining work

1. Bind the detached Existing/Cancel coordinator to original controls, exact presentations and optional resume, including automatic schedule/policy interactions and captured-response special owners.
2. Switch audited actual dialog final saving only after those gates pass. Preserve native recovery and acknowledgement as prerequisites, without replaying an accepted choice after a lost presentation reply.
3. Exclude old writers, install a reviewable candidate and validate the actual browser/dialog workflow and complete background IO against IDM.

## Disk constraint

Automatic approval review rejected an attempted cleanup of generated test payloads before the command ran. No files were deleted and the operation was not retried through another method. This build instead reuses unchanged qualified objects, places the large App object on C: and keeps native programs on D:. Shared tools/assets use junctions; no FFmpeg copy or installer is produced.


## 11.22 follow-up: accepted controls after publication reply loss

[Native control reconciliation](control-publication-11.22.md) closes the canonical lost-reply gate for audited Pause/Resume and selected queue APIs. Actual publication now retains the accepted control and invalidates older Existing intent; pre-publication failure still rolls back. The held actual Existing-task test confirms a published Pause with a failed reply issues no resume request. Outer batch transactions, automatic schedule routes and detached Existing/Cancel final-save activation remain separate gates.


## 11.23 follow-up: Site Grabber outer acceptance

[Exact project publication](project-publication-11.23.md) now reconciles the canonical Site Grabber batch and grants Existing Resume intent after its accepted outer save. Project metadata and selected new/changed job ownership are proved together, including project-only empty selection. Other batch routes and detached Existing/Cancel final saving remain separate. The 11.22 audit describes the inspected pre-fix baseline.

## Follow-up: 11.35 selected Existing/Cancel saving

[Selected canonical/dialog-worker save recovery](existing-cancel-publication-11.35.md) now reconciles actual candidate absence, capture presentation and remembered policy, while preserving newer Pause intent. This has separate current evidence. The actual worker still uses canonical model-locked IO; detached retirement/acknowledgement and installed IDM acceptance remain open.

## Follow-up: 11.36 detached ordinary dialog worker

[Eligible actual Existing/Cancel coordination](detached-removal-11.36.md) now composes retained off-lock inventory/save, exact file retirement and durable acknowledgement with the original intent guard. Actual old/current reader checks show disk-phase model responsiveness. Captured-response/owner-bound Existing protocols, automatic deferred recovery, older-writer exclusion and installed IDM comparison remain separate gates; earlier evidence above stays historical.
