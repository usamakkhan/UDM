# Detailed changelog: 10.9 to 11.92

This push advances the source on **content-recognition-phase-a** from native **10.9 / browser 0.73.73**, base commit [`0ab13083`](https://github.com/usamakkhan/UDM/commit/0ab130830e6f913d77722559e3205677292bd15d), to native **11.92 / browser source 0.75.56**. Generated 2026-12-12T04:27:49+00:00.

It consolidates **130 documented candidate entries**, implementation/audit notes, source and tests that were local after the last push. Version gaps are retained; no missing version history is invented. Candidate entries are not 130 published or installed releases. Additional 10.9 evidence/clarifications are included where changed since the base.

## Publication scope and current delivery state

- Include native/browser source, build scripts, owned test/benchmark controls, architecture plans, sanitized validation records and inspected synthetic UI renders.
- Exclude generated native output directories, compiler intermediates, versioned installer staging and the old 10.9 setup executable. No FFmpeg/media helper copy or raw browser/user download is added.
- All five native programs are built at **11.92.0.0** in the local development area. This push does not install them, create an installer, tag a release or replace the GitHub release assets. Browser source manifests advance together; installed browser activation is not claimed.
- The newest top-level acknowledgement guard is active in the built candidate. The separate immutable restart acceptance prototypes remain inactive in normal recovery, and catalog format five remains refused.

## Main areas of change

### HTTP identity, proxy and request transport

The documented sequence adds shared HTTP browser identity and retained negotiated proxy authentication, with source/test changes across native transport and browser-to-host context handling. POST capture/replay keeps request-body identity and length separate from credentials, preserves supported redirect context and leaves unsupported/ambiguous bodies in the browser. Each version section below retains its own limits and evidence.

### Desktop responsiveness and File Info

Open/Open folder preparation, completion address reads, File Info binding/decision/prefetch work and model-task coordination move expensive preparation away from immediate UI callbacks where documented. Main-window close/exit, completion modal ownership, toolbar appearance, tooltip preparation and task shutdown receive explicit lifetime/revalidation handling. These are implementation changes with scoped tests, not a universal startup or IDM speed claim.

### Admission, catalog publication and duplicate choices

The sequence strengthens native/browser admission reservations, receipts, refresh proposals, final decision persistence, containing-writer acknowledgement and rollback/reply-loss handling. Exact typed control rows bind complete generations and descendant uniqueness. **11.92** adds an explicit top-level requirement, preventing a matching row nested under another parent from acknowledging an opted-in root operation. Direct duplicate and enclosing admission/restart save helpers opt in; generic any-position controls keep their contract.

### Recovery journals, source ownership and root contracts

Journal reads/claims, native-created source guards, restart ancestry, enclosing retention, synchronization and unowned-transaction refusal receive independent checks. New root-origin/compatibility paths and prototype descriptors distinguish missing, unavailable, conflicting and foreign state. **11.90/11.91** add descriptive current-anchor and saved-generation/routing observations; they do not independently authorize acceptance writing, retirement or cleanup. Accepted/retired ancestry, physical alias/adoption/namespace fences and durable retention remain separate work.

### Language, progress presentation and accessibility

English/Spanish selection and scoped resource binding extend through list/Scheduler statuses, progress captions/actions/menus, accessible checkbox names, values, clocks, quota/subtitle summaries, scanner results and fixed media phases. Canonical commands, resume decisions, exact counters and unknown/opaque messages remain separate from display text. Simulated-DPI fit/render evidence is retained. Wider dialog/help/browser localization, physical accessibility and installed acceptance remain open.

### Browser receipts and recovery

Changed Chromium/Firefox runtime files cover capture/handoff recovery and preserving native rejection details through receipt states. Fresh push checks verify both variants' rejection handling and automatic POST capture, plus shared request-context behavior. Unknown/unsupported requests do not silently become GET; disabled/refused/unavailable desktop handoffs release browser ownership; credential permission and nonpersistent body handling remain explicit. The test results below describe fixtures, not live websites.

## Fresh validation at the push boundary

| Verification | Result | Scope |
| --- | ---: | --- |
| Latest native suites | 1,595 checks / 17 suites | Includes the new 33-check positional regression and actual duplicate/enclosing writer probes. |
| Actual built native host | 48 checks | Version handshake, isolated preference/root refusal and owned loopback request paths. |
| Latest native/host total | **1,643 passed** | Full source/input/artifact qualification; full backend registry and UI suites were not rerun. |
| Browser receipt-error fixtures | 8 passed | Chromium/Firefox, released/accepted/uncertain/review receipt rejection details. |
| Automatic POST capture fixtures | 40 passed | Browser API/memory harness across both platform variants. |
| POST context fixtures | 28 passed | Exact bodies, limits, redirects, ambiguity, cache expiry and shared implementations. |
| Browser fixture total | **76 passed** | Three Node scripts; no installed browser or real-site acceptance. |
| Production build | 5 programs / 42 Core objects | All resource versions 11.92.0.0; 446 pinned native/production inputs. |
| Installed baseline | 91 files unchanged | No installation performed. |

[Latest native qualification](validation/root-position-11.92/results.json) · [Browser fixture record](validation/git-push-11.92/browser-checks.json) · [Latest implementation, baseline and fixture corrections](root-position-11.92.md).

Thirteen existing native assertion sequences match prior qualifications. Batch/fallback/CLI retain **26 owned process-loss cases** and complete local-file/hash checks. The missing positional gate has a frozen baseline; two failed current fixture setups are retained and explained rather than hidden. Per-version check totals below are separate cohorts and overlap heavily: **do not add historical counts together as unique test coverage**.

## Storage and repository hygiene

Native output/intermediate and versioned installer directories stay local. The latest native increment reclaimed 196.2 MiB by compressing 24 older generated files. Before this push, four older direct compiler objects on D: were losslessly compressed, reclaiming **323.1 MiB**. SHA-256, logical size, file identity and modification time were preserved. No files were manually deleted and no installed executable/media helper was changed. [D: maintenance record](validation/git-push-11.92/disk-space.json).

## Formatting review

The staged whitespace check reports retained trailing-whitespace/legacy line-ending warnings and blank EOF lines across 141 files. Many are exact diagnostic or source snapshots; some legacy native sources retain CRCRLF. No conflict-marker warning was found. Their validated bytes are preserved in this push. This formatting check is **not clean** and is separate from the passing functional tests; no code was silently reformatted after qualification.

## Remaining gates and limits

- Finish independently trusted physical-root/namespace binding, actual immutable acceptance writer/retention, complete accepted/retired ancestry, alias/adoption/cancellation/relocation fencing and safe destructive recovery before activating the higher format.
- Run installed application/browser acceptance with bound active executable, extension and helper identities. Verify selected media identity, exact pre-Start output size, prefetch reuse, body/request accounting, full file integrity and recovery per supported format/quality.
- Resume matched live IDM comparisons: first actionable dialog, first byte, publication, verification/scanning, completion paint and all background finishing work. These fixture runs establish no timing winner or zero-delay guarantee.
- Complete remaining localization, physical DPI/accessibility, packaging/signing/repair/update and release acceptance. Saved reference metadata and synthetic renders do not close those gates.

## Version-by-version candidate history

The following entries are preserved from the root changelog, in reverse chronological order, with repository-relative links adjusted for this document. Read each entry's implementation/validation links for its detailed behavior, failure records and limits.

### 11.92 / browser 0.75.56 - top-level positions in catalog acknowledgements

Require explicitly selected exact positive download rows to remain at the top level of the saved Downloads forest. Enroll surviving direct duplicate rows and enclosing admission/restart rows; refuse identical generations relocated beneath another parent. Preserve generic any-position controls, whole-forest uniqueness, exact typed values, rollback and lost-reply semantics. No new disk IO or second forest traversal.

All five programs build at 11.92.0.0. **1,643 targeted checks pass**: 1,595 across seventeen native suites and 48 host. The new suite passes 33, with a frozen missing-gate baseline and two retained fixture corrections; thirteen prior assertion sequences match. Verify 446 source pins, 42 Core objects, input/artifact hashes and 91 unchanged installed files. Reclaim 196.2 MiB by lossless compression of 24 older generated files. No installer, installation, full backend/UI rerun or paired IDM timing claim. [Details and evidence](root-position-11.92.md).

### 11.91 / browser 0.75.55 - native-created saved-generation/routing binding

Require a live native restart creator to derive a small observation from its exact top-level saved download tree and complete saved queue/capture representation. Reject duplicate/aliased identities, misplaced rows, malformed input and changed recorded fingerprints/hashes. Keep saved-byte binding separate from containing-writer acknowledgement, trusted root, retention and cleanup authority. Normal recovery and format-five refusal remain unchanged.

All five programs build at 11.91.0.0. **693 targeted checks pass** (645 across eleven native suites plus 48 host). New snapshot suite: 79. All ten prior assertion sequences/outcomes are unchanged. Current input/artifact hashes, previous products and 91 installed files were verified. No installer, installation, UI rerun or paired IDM timing. [Details and remaining protocol work](restart-decision-11.91.md).

### 11.90 / browser 0.75.54 - captured current restart-anchor observation

Add a read-only protocol classifier that can match a retained preparation after the historical catalog object is replaced. Check exact typed descriptor content, caller origin, original acceptance/source fingerprints, ordered chain and strict payload; distinguish unavailable, missing, conflicting and foreign inputs. Keep observation separate from accepted-generation, root trust, retention and cleanup authority. Normal application recovery and format-five refusal remain unchanged.

All five programs build at 11.90.0.0. **614 targeted checks pass** (566 native across ten suites plus 48 host); the new anchor suite passes 65 and existing descriptor suite 77. Source/input/artifact hashes, previous products and 91 unchanged installed files were verified. No installer, installation, UI rerun or live IDM comparison. [Details and remaining protocol work](restart-anchor-11.90.md).

### 11.89 / browser 0.75.53 - localized scanner results and media phases

Translate seven canonical scanner results, fourteen fixed media phases and the no-scan description at the Information display boundary. Preserve English compatibility, literal engine and dynamic retry messages, stored evidence and raw completion decisions.

All five programs build at 11.89.0.0. **2,497 targeted assertions pass** (1,273 native, 1,176 actual UI, 48 host). The new helper/UI suites pass 94/69 checks; existing UI names/outcomes match 11.88. Current source and artifact hashes, previous products and 91 unchanged installed files were verified. Desktop-control initialization still fails before any windows are returned. No installer, installation or live IDM speed claim. [Details and evidence](progress-diagnostics-11.89.md).

### 11.88 / browser 0.75.52 - localized progress values and Information text

Separate progress value presentation from canonical resume/transfer decisions. Localize unknown/resume wording, unit symbols, flat connection states, media/quota notes, subtitle count forms and Information labels. Preserve exact English output, counters and literal diagnostics, including long fields. Keep the existing paused ETA suppression and test an eligible ETA separately.

All five programs build at 11.88.0.0. **2,290 targeted assertions pass**: 1,135 across seven native suites, 1,107 across five actual native UI fixtures and 48 native-host checks. The new value fixtures pass 76/111; existing UI fixtures remain 469/88/26/413. Source/test/artifact hashes, previous outputs and 91 unchanged installed files were verified. The full backend registry was not rerun. No installation, installer or paired IDM timing comparison. [Details, diagnostics and renders](progress-values-11.88.md).

### 11.87 / browser 0.75.51 - localized progress captions and canonical power choices

Localize progress tabs, fixed labels, actions, worker headers and menus with explicit owned bindings. Refresh captions without reading the model; update compact checkbox accessible names separately from painted labels. Save completion actions by canonical identity, preserve an open combo selection, and defer relabeling until it closes. Shorten the Spanish Retry save caption after reproducing a fit failure.

All five programs build at 11.87.0.0. **2,009 targeted assertions pass**: 965 across six native suites, 996 across four actual native UI fixtures and 48 native-host checks. The new caption fixture passes 469, existing menu/literal-value/reference fixtures 88/26/413. Source/test/artifact hashes, previous outputs and 91 unchanged installed files were verified. Wider localization and physical acceptance remain open. The full backend registry was not rerun. No installation, installer or paired IDM timing comparison. [Details and renders](progress-captions-11.87.md).

### 11.86 / browser 0.75.50 - literal-safe localized progress messages

Format progress phases, size provenance, destinations and measured prefetch notes through bounded named-value resources. Keep filenames, paths and server/connection overrides literal, including ampersands and placeholder-like text. Preserve exact byte/rate values, transfer logic and native geometry. Static progress captions and broader localization remain open.

All five programs build at 11.86.0.0. **1,281 targeted assertions pass**: 794 across five native suites, 439 across two actual native UI fixtures and 48 native-host checks. Formatter/message fixtures pass 50/27 checks, real progress values 26, and the reference progress suite all 413. Source/test/artifact hashes, previous outputs and 91 unchanged installed files were verified. The full backend registry was not rerun. No installation, installer or paired IDM timing comparison. [Details and inspected renders](progress-status-language-11.86.md).

### 11.85 / browser 0.75.49 - localized download-list and Scheduler status captions

Translate recognized status captions and synchronization labels at the UI boundary. Refresh cached status cells when the persisted language choice is acknowledged, including while the model lock is held elsewhere. Preserve serialized states, sorting, exact English presentation, percentages, blank cells and unknown/imported text. Retain previous captions during pending or refused language saves.

All five programs build at 11.85.0.0. **1,213 targeted assertions pass**: 667 across three native suites, 498 across two actual native UI fixtures and 48 native-host checks. The new native/UI fixtures pass 194/18 checks; the complete menu fixture passes the same 480 checks as 11.84. Source/test/artifact hashes, previous outputs and 91 unchanged installed files were verified. The full backend registry was not rerun. No installation, installer or paired IDM timing comparison. [Details](download-status-language-11.85.md).

### 11.84 / browser 0.75.48 - saved toolbar images outside main-window opening

Read saved skin files on an owned worker, show usable built-in icons while pending, and reuse decoded pixels across repaint/layout. Bind late results to the current selected skin, honor explicit Reload, and raster at current DPI. Refuse cancelled completed replies, including selection A-to-B-to-A, and keep Exit responsive while pending filesystem work finishes.

All five programs build at 11.84.0.0. **358 targeted assertions pass**: 98 across four native suites, 212 across two actual native UI fixtures and 48 native-host checks. The new startup UI fixture passes 55 checks; existing toolbar settings UI passes 157. Source/test/artifact hashes, previous outputs and 91 unchanged installed files were verified. The full backend registry was not rerun. No installation, installer or paired IDM timing comparison. [Details](toolbar-skin-read-11.84.md).

Follow-up on unchanged 11.84: **903 menu/language assertions pass**, including the complete 480-check menu workflow and acknowledged Spanish/English switching. Correct only the stale one-language fixture; production code, versions and installed files remain unchanged. [Scope and remaining localization work](menu-language-audit-11.84.md).

### 11.83 / browser 0.75.47 - provisional File Info details outside opening

Decode a provisional browser offer's private address and login details on the initial-read worker. Show its loading window before those details or admission persistence finish, then build full controls in the same window. Keep Start disabled until details are prepared, allow cancellation without admission's model lock, and retry only the advisory read. Preserve receipt identity, actual accepted-job binding and POST replay rules. Keep loading Cancel inside compact media windows.

All five programs build at 11.83.0.0. **568 targeted assertions pass**: 186 across four native suites, 334 across three actual native UI fixtures and 48 native-host checks. The new light/dark GET/media fixture passes 134 checks under held metadata and native admission; existing prepared GET/POST UI suites pass 96/104. Source/test/artifact hashes and 91 unchanged installed files were verified. The full backend registry was not rerun. No installation, installer or paired IDM timing comparison. [Details](pending-file-info-details-11.83.md).

### 11.82 / browser 0.75.46 - completion opens before protected address decoding

Move protected completion-address resolution out of the UI opening path. Show saved-file details and local actions while the bounded background reader resolves its owned snapshot. Update the same read-only field on its owned wake; preserve unavailable-source semantics, immediate plain URLs and hidden-main-window behavior. Closing cancels its ticket without joining the Windows read.

All five programs build at 11.82.0.0. **394 targeted assertions pass**: 235 across five native suites, 111 across two actual native UI fixtures and 48 native-host checks. A held-read UI fixture proves visible, enabled, paintable and closable completion before release, plus same-window delivery without a timer tick. Source/test/artifact hashes, exact prior App reconstruction and 91 unchanged installed files were verified. The full backend registry and comprehensive completion UI suite were not rerun. No installation, installer or paired IDM timing. [Details](completion-address-read-11.82.md).

### 11.81 / browser 0.75.45 - refuse unowned restart transactions

Reject a containing restart transaction when no active same-Manager scope retains the actual source guard. Restore original and candidate rows and use same-object rollback for the refused draft. This prevents recovery from retiring previous partial bytes based on an unpublished replacement.

A frozen 11.80 native actor reproduces the loss with missing, foreign and closed owners; its unchanged scenario now passes 18 checks. All five programs build at 11.81.0.0. **1,548 assertions pass** across 13 affected native suites and the actual native host, including 40 process-loss/reopen cases. Production/test/artifact hashes and 91 unchanged installed files were verified. The full backend registry was not rerun. No installation, installer or live IDM timing comparison. [Details and caller audit](restart-owner-refusal-11.81.md).

### 11.80 / browser 0.75.44 - synchronization restart publication guards

Retain synchronization restart source pins until the complete replacement catalog is accepted, or until rejected state is restored. Bind exact final rows and removed-candidate absence. This prevents reentrant recovery from deleting previous partial bytes before an outer save succeeds.

The unchanged frozen-11.79 failure scenario now passes; new process-exit coverage checks both sides of durable publication. Correct two older synchronization fixtures to destroy the previous root owner before reopening, preserving their original assertions. All five programs build at 11.80.0.0. **6,014 assertions pass** across 32 focused native suites and the actual native host, including 45 process-loss/reopen cases. Production/test/artifact hashes and 91 unchanged installed files were verified. No installation, installer or new performance/live IDM comparison. [Details](synchronization-restart-guards-11.80.md).

### 11.79 / browser 0.75.43 - actual snapshot capture control witnesses

Keep a newer canonical removal accepted when an older failed browser capture resolves before the newer catalog snapshot. Receipt control registration retains its exact canonical row; actual native publication tickets witness only the requested before/after transformations produced by their own enrolled overlays. Bind the Manager lifetime, token, complete input and complete output. Keep receipt absence strict and retain actual publication requirements.

The unchanged frozen-11.78 race scenario now passes against current Core. Sixteen witness checks refuse missing, foreign, default, altered and uncaptured projection evidence. All five programs build at 11.79.0.0; 5,804 assertions pass across 28 focused native suites and the actual native host, including 43 process-loss/reopen cases. The preceding 26 sequences remain unchanged. Source, test, binary and version pins, the frozen failure baseline, previous artifacts and 91 unchanged installed files were verified. No installation, installer or new performance/live IDM comparison. [Details](capture-control-resolution-11.79.md).

### 11.78 / browser 0.75.42 - idle capture preview cost

Avoid copying the complete download history for a capture-receipt control when no eligible native reservation can change its outcome. Share the same prepared/resolving/installed selection between preview and actual publication; retain full projection for active reservations and actual save validation. Preview never grants acceptance.

Frozen 11.77 measurements show a 28.7 ms median API cost at 4,096 synthetic jobs with 64 capture rows. The new selection suite passes 12 checks; containing outcomes, reuse, refresh and registry checks still pass. All five programs build at 11.78.0.0. The 26 focused native suites and actual native host pass 5,787 assertions, including 43 process-loss/reopen cases. Paired native preview medians at 4,096 synthetic jobs improve from 28.7255 ms to 0.06295 ms, with exact receipt output retained. All production/test/artifact pins and 91 unchanged installed files were verified. No installation, installer or live app/IDM timing claim. [Details](capture-preview-cost-11.78.md).

### 11.77 / browser 0.75.41 - exact pending-capture control outcomes

Fix concurrent history removal while a captured-link reuse or refresh is waiting for its catalog write. Canonical receipt controls now validate the unchanged live input, then bind the complete native-projected accepted/review outcome instead of the temporary preparation. Preview grants no acceptance; actual publication witnesses and exact job absence remain required. Reject attempts to remove a receipt that an active reservation would reintroduce.

The previously failing reuse and refresh suites pass 62 and 130 checks. A new 40-check suite covers rejected writes, success, lost replies, unchanged partial bytes, rollback and preview-without-acceptance. All five programs build at 11.77.0.0. The 25 focused native suites and actual native host pass 5,775 assertions, including 43 process-loss/reopen cases. All 437 production pins, test/build inputs, both manifests, prior artifacts and 91 unchanged installed files were verified. No installation, installer or paired IDM timing. [Details](capture-control-outcomes-11.77.md).

### 11.76 / browser 0.75.40 - enclosing restart publication guards

Keep native-created restart source pins through enrolled batch, canonical and synchronous browser decisions. Validate selected source chains and final complete generations, and include discarded candidate absence in the actual containing proof. Release only after accepted publication or rejected-model restoration. Free cached raw source bodies after their fingerprint is captured.

A frozen 11.75 native baseline reproduced premature deletion of previous partial bytes during reentrant recovery before a rejected batch save. The new integration suite passes 50 checks, including ordinary captures and protocol-three audio; ownership tests pass 31. All five programs build at 11.76.0.0; 5,292 assertions pass across twenty native suites and native-host checks. Two expanded browser suites fail identically against frozen 11.75 and the new build, so broader qualification remains failed. Source/artifact integrity and 91 unchanged installed files are verified; no installation or IDM timing comparison. [Implementation](enclosing-restart-guards-11.76.md).

### 11.75 / browser 0.75.39 - created restart generation guards

Pair native-created restart records with a bounded digest of the complete expected job generation. Before a direct save, verify that generation and retain a same-object read-only namespace pin through publication. Ordinary readers can coexist; rollback needs a separate exclusive claim and preserves foreign, missing or reader-blocked records.

**4,336 assertions pass**: 4,288 across fourteen focused native suites and 48 native-host checks, including 37 process-loss/reopen cases. All five programs build at 11.75.0.0. The 436 production source pins, test closures, 42 Core objects, prior 11.74 artifacts and 91 installed files were verified. No installation, installer, release or paired IDM timing. No persisted original-source reference, containing-transaction retention or immutable acceptance is enabled. [Implementation](created-restart-generations-11.75.md).

### 11.74 / browser 0.75.38 - exact duplicate and batch generations

Bind complete typed serialized job rows for canonical duplicate decisions and batch admissions, including unchanged fields, nested tracks and graph identity uniqueness. Own descendant identities while those exact controls await publication. Existing selective delta controls keep their previous semantics.

**1,405 assertions pass**: 1,357 across eleven focused native suites and 48 native-host checks, including 37 process-loss/reopen cases. All five programs build at 11.74.0.0. The 435 production source pins, test closures, 42 Core objects, prior build artifacts and 91 installed files were verified. No installation, installer, release or paired IDM timing. This strengthens actual accepted-generation witnesses; it does not persist original draft fingerprints or activate immutable restart acceptance. [Implementation](exact-control-rows-11.74.md).

### 11.73 / browser 0.75.37 - original restart draft publication

Create restart drafts as new stages, flush their bytes and publish without replacing competing names. Retain the actual writer object through a verified reader handoff; refuse changed bytes or overlapping writers. Rollback claims the original object and preserves a foreign named successor instead of removing it by name.

**1,091 assertions pass**: 1,043 across seven focused native suites and 48 native-host checks, including 21 process-loss/reopen cases. All five programs build at 11.73.0.0. All 435 production source pins, test closures, 42 Core objects, previous outputs and 91 installed files were verified. Not installed; no installer, release or paired IDM timing. Durable accepted-row binding and immutable acceptance remain open. [Implementation](restart-draft-creation-11.73.md).

### 11.72 / browser 0.75.36 - raw recovery fingerprints and acceptance descriptions

Compare complete 128-bit journal identities and expose on-demand fingerprints of the original captured bytes, including BOM/length. Retain small fingerprints after body discard and same-object claims without automatically hashing legacy cleanup. Add bounded prototype acceptance/source-summary types and captured-input tuple checks; these grant no catalog acceptance, creation, namespace or cleanup authority.

**4,715 assertions pass**: 4,622 across twenty-six focused native suites, 48 native-host checks and 45 fresh-root controls; existing process-loss/reopen coverage remains **69**. The new suite passes 77 assertions, and all twenty-five prior sequences remain unchanged. All five programs build at 11.72.0.0; 435 production source pins, the prototype/test closures, previous artifacts and 91 installed files were verified. No format-five activation, acceptance writer, retention floor, installer, installation or IDM timing claim. [Contract, evidence and space recovery](restart-descriptors-11.72.md).


### 11.71 / browser 0.75.35 - exact Scheduler startup publication

Keep every selected Scheduler startup queue, job delta and completion epoch accepted when its actual catalog publication succeeds but the reply fails. Unpublished startup still rolls back and retries as one group, including empty queues. Add typed present/null/absent root outcomes, grouped queue bindings and overlapping root-owner exclusion to the exact publication proof; ordinary queue controls explicitly own their epoch.

**4,638 assertions pass**: 4,545 across twenty-five focused native suites, 48 native-host checks and 45 fresh-root controls, including **69 process-loss/reopen cases**. New suites supply 53 root-proof and 22 startup checks; the existing control suite passes 135. Frozen 11.70 Core/resource with its byte-identical proof header reproduces the accepted-startup live/disk rollback. All five programs build at 11.71.0.0; 434 production source pins, prior artifacts and 91 installed files were verified. This supplies a catalog outcome witness, not an immutable acceptance ledger or lifetime retention floor. No installer, installation or paired IDM timing result. [Implementation/evidence](root-control-publication-11.71.md).


### 11.70 / browser 0.75.34 - unambiguous restart recovery

Reject duplicate decoded fields and ill-typed or unknown restart envelopes/inventories before acceptance or deletion. Preserve refused bytes and named predecessors; normalize Windows receipt extensions/ancestry indexes without relaxing original generation checks. Explicit repair permits normal cleanup; known legacy inventories without Identity remain supported.

**4,428 assertions pass**: 4,335 across twenty-two focused native suites, 48 actual native-host checks and 45 fresh-root controls, including **61 process-loss/reopen cases**. Frozen 11.69 Core reproduces the first duplicate-schema inventory deletion counterexample; that expected failed reference is excluded from passing totals. All five programs build at 11.70.0.0; 434 production source pins, prior artifacts and 91 installed files were verified. Both source manifests advance with runtime extension JS/permissions unchanged. No installer, installation or IDM speed result. [Implementation/evidence](restart-records-11.70.md); [next acceptance protocol](restart-acceptance-catalog-binding-plan-11.70.md).


### 11.69 / browser 0.75.33 - safe opt-in fresh-folder creation

Add an explicit new-folder creator that writes and flushes the format-four catalog, physical origin and compatibility records in a private stage. Seal ordinary writes and namespace changes, verify exact child identities, and publish through the original directory handle without replacing an existing destination. The real Manager completes the recoverable initialization. The command never adopts or converts an existing root.

**4,329 assertions pass**: 4,236 across twenty-one focused native suites, 48 actual native-host checks and 45 reproducible admission/publication/namespace controls, including **61 process-loss/reopen cases**. The 45 controls include live publication overlap with frozen Managers, both admission orders, pending-root refusal and junction preservation. All five programs build at 11.69.0.0; 433 production source pins, prior artifacts and 91 installed files were verified. Both source manifests advance; extension runtime code and permissions are unchanged. Default roots remain classic format one. Existing-root migration, the immutable restart acceptance ledger and installed IDM timing remain open. No installer or installation. [Creation contract and evidence](fresh-catalog-root-11.69.md).


### 11.68 / browser 0.75.32 - origin-bound startup recovery

Bind format-four startup to the actual catalog directory, account owner and immutable origin records. Recover interrupted initialization only from recognized permissions and exact initial catalog bytes; publish readiness without replacing competing names and reject equal-byte object substitution. Preserve the format floor through saves and private history removal. Direct media-host reads validate this contract without initializing folders, and generic recovery images refuse unsupported physical-origin restoration.

**4,236 assertions pass**: 4,184 across twenty focused native suites, 48 actual native-host checks and four frozen older-reader checks, including **53 process-loss/reopen cases**. All five native programs build at 11.68.0.0; 432 source pins, prior artifacts and 91 installed files were verified. This is reader/initialization support on isolated fresh fixtures: no production root creator, existing-root migration, cached older-writer fence or new restart acceptance ledger is enabled. Default roots remain format one. No installer, installation or paired IDM speed result. [Contract, evidence and remaining gates](catalog-origin-11.68.md).


### 11.67 / browser 0.75.31 - unambiguous recovery and import boundaries

Reject conflicting catalog fields before accepted cleanup, recovery verification/restore, serialized import preparation and direct media-host preference reads. Preserve refused catalogs and inventories, permit repaired cleanup and ordinary paused imports, and reject unsupported preference/import formats before further work. **4,111 assertions** (4,085 in nineteen focused native suites plus 26 actual native-host assertions), including **46 process-loss/reopen cases** pass. The frozen 11.66 reference fails twenty of 28 matching boundary assertions. All five programs build at 11.67.0.0; previous artifacts and 91 installed files are unchanged. No installer or installation. [Implementation and evidence](catalog-boundaries-11.67.md).

Diagnostic follow-up on unchanged 11.67: [fresh-root publication research](fresh-root-publication-research-11.67.md) records 26 protocol assertions, two actual process-loss cases and a qualified same-owner access-completion prototype. The production root/format/ledger gates remain open. This is not another app release or an installed update.

### 11.66 / browser 0.75.30 - unambiguous catalog adoption

Reject repeated decoded member names before catalog backup, job adoption or recovery, including nested, escaped and equal-value duplicates. Preserve all inventoried catalog/receipt/foreign files on refusal and permit explicitly repaired reopen. **3,832 assertions in sixteen focused native suites** pass, including **18 process-loss/reopen cases**; the frozen 11.65 Core reference fails sixteen of the same 27 new assertions. All five programs build at 11.66.0.0. This protects startup adoption; proof/backup/import readers remain follow-up work. No installer or installation. [Implementation and evidence](catalog-unambiguous-11.66.md).

### 11.65 / browser 0.75.29 - announced catalog compatibility

Check optional announced compatibility before catalog adoption and publication, then recheck after the temporary flush. Refuse unsupported minima/features, malformed or ambiguous records and lower-schema snapshots; keep refusal sticky for that writer while allowing transient IO retries. **3805 assertions in fifteen focused native suites** pass, with **18 process-loss/reopen cases**. A frozen 11.64 reference has thirty failures in 52 separate assertions. All five programs build at 11.65.0.0; prior artifacts and 91 installed files remain unchanged. [Implementation and evidence](catalog-compatibility-11.65.md). No producer, migration, installer or installation is enabled.

### 11.64 / browser 0.75.28 - cooperating catalog-root ownership

Prevent cooperating updated Managers from adopting and writing the same physical local catalog root concurrently. Bind ownership to volume/directory identity across casing, lexical and junction aliases, retain it through destruction, and release it after crashes or cross-thread destruction. **3736 assertions in fourteen focused native suites** pass, with **18 process-loss/reopen cases**. The frozen 11.63 reference has 22 failures in 42 separate assertions and reproduces cached catalog overwrite. All five programs build at 11.64.0.0; prior artifacts and 91 installed files remain unchanged. [Implementation and evidence](catalog-root-owner-11.64.md). Older-writer deployment fencing remains open; no installer or installation.

### 11.63 / browser 0.75.27 - unavailable predecessor protection

Distinguish present unavailable predecessor records from genuinely absent ones. Malformed, unsupported, non-file or unreadable GUID-named receipts block dependent restart ancestry and preserve descendant inventory; unrelated chains and actually missing predecessors remain compatible. **3637 assertions in twelve focused native suites** pass, with **17 process-loss/reopen cases**. A frozen 11.62 reference reproduces four inventory-loss cases with twelve failures in 36 separate assertions. All five programs build at 11.63.0.0; previous artifacts and 91 installed files remain unchanged. [Implementation and evidence](restart-unavailable-11.63.md). No installer or installation; installed IDM timing remains unverified.

### 11.62 / browser 0.75.26 - committed restart inventory binding

Require a same-object exclusive journal claim before inventory cleanup for receipts already committed when opened. Missing, replaced or busy receipts defer before inventory deletion; successful cleanup retires the claimed receipt through its handle. **3597 assertions in eleven focused native suites** pass, with **17 process-loss/reopen cases**. A frozen 11.61 reference reproduces four inventory-loss cases with eight failures in 36 separate assertions. All five programs build at 11.62.0.0; previous artifacts and 91 installed files remain unchanged. [Implementation and evidence](restart-committed-11.62.md). No installer or installation; installed IDM timing remains unverified.

### 11.61 / browser 0.75.25 - identity-bound rejected restart receipts

Bind rejected restart receipt retirement to the file object that was inspected. Retain read-only snapshots through classification, discard parsed raw text, and require a same-object exclusive claim before handle-based retirement. Preserve foreign and identical-content replacements, blocked receipts and interrupted claims. **3561 assertions in ten focused native suites** pass, with **17 process-loss/reopen cases**. The frozen 11.60 reference has eight failures in 36 separate assertions. All five programs build at 11.61.0.0; previous artifacts and 91 installed files remain unchanged. [Implementation and evidence](restart-rejected-11.61.md). No installer or installation; installed IDM timing remains unverified.

### 11.60 / browser 0.75.24 - committed restart ancestry protection

Prevent existing Committed markers from bypassing cyclic, cross-job or invalid-generation ancestry that is still present on disk. Preserve the affected files and receipt bytes through retries and reopen; repairing the ancestry permits cleanup. **634 assertions in seven focused native suites** pass, with **17 process-loss/reopen cases**. A frozen 11.59 reference reproduces three destructive cases with 12 failures in 15 separate assertions. All five programs build at 11.60.0.0; previous artifacts and 91 installed files remain unchanged. [Implementation and evidence](restart-ancestry-11.60.md). No installer or installation; installed IDM timing remains unverified.

### 11.59 / browser 0.75.23 - bounded restart previews and cancellation

Limit read-only restart discovery previews to 64 KiB; larger receipts go directly to unchanged canonical recovery without a duplicate preview body read or parse. Poll cancellation during ancestor inspections and JSON events. **504 assertions in five focused native suites** pass, with **17 process-loss/reopen cases**. All five programs build at 11.59.0.0; prior artifacts and 91 installed files remain unchanged. [Implementation and evidence](restart-preview-11.59.md). No installer or installation; installed IDM speed remains unverified.

### 11.58 / browser 0.75.22 - detached maintenance receipt discovery

Move bounded restart receipt enumeration, snapshot reads and parsing outside the managed maintenance caller's model lock. Complete negative hints skip canonical scanning; known or uncertain hints require a fresh locked canonical reread. Revalidate caller/root/publication state and preserve current consumers, replacements, late arrivals, cancellation and shutdown. **3,130 assertions** pass (3,112 native across 32 focused suites plus 18 hidden MainWindow), with **132 process-loss/reopen cases**. All five programs build at 11.58.0.0; previous artifacts and 91 installed files remain unchanged. [Implementation and evidence](restart-discovery-11.58.md). This releases only the read-only maintenance phase; positive canonical writes/deletion still hold the model lock. Installed UI/IDM timing remains unverified. No installer or installation.

### 11.57 / browser 0.75.21 - immutable restart input image

Capture normalized restart file inputs once on demand and reuse their stored paths throughout canonical inventory checking. Retain Job identity and graph roles without copying unrelated request caches; reject relative and embedded-NUL paths during pure capture. **1,005 assertions in twelve focused native suites** pass, with **22 process-loss/reopen cases**. Twelve separate frozen protection-header comparisons agree on path decisions and observe ten per-file JobPtr traversal allocations reduced to zero in a controlled 127-owner/ten-file probe. All five programs build at 11.57.0.0; previous artifacts and 91 installed files remain unchanged. [Implementation and evidence](restart-input-image-11.57.md). This is a scoped API/allocation result; restart IO still holds the model lock and installed IDM timing remains unverified. No installer or installation.

### 11.56 / browser 0.75.20 - restart journal and recovery lifetimes

Register the actual duplicate-restart journal producer and canonical restart recovery with runtime discovery ownership. Keep the lifetime through journal creation, marker publication, cleanup and exception unwinding, and invalidate overlapping negative proofs even when the model and files remain unchanged. **963 assertions in eleven focused native suites** pass, with **22 process-loss/reopen cases**. Forty-seven separate frozen 11.55 assertions demonstrate the prior missing recovery lifetime and transient epoch. All five programs build at 11.56.0.0; previous artifacts and 91 installed files remain unchanged. [Implementation and evidence](restart-lifetime-11.56.md). R1a call-lifetime component only; restart IO remains locked and installed IDM timing remains unverified. No installer or installation.

### 11.55 / browser 0.75.19 - restart cleanup live-input protection

Protect restart-cleanup inventory against current live job file and cache references, including MediaFolder, containing directories, PreviousPath, default media storage and nested jobs. Preserve direct file identity and hard-link aliases as well as directory ancestry, and permit ordinary pruning after those references end. **882 assertions in ten focused native suites** pass, with **21 surrounding process-loss/reopen cases**. A frozen 11.54 reference reproduces premature retirement in 18 isolated tiny-file cases through 96 separate assertions. All five programs build at 11.55.0.0; previous artifacts and 91 installed files remain unchanged. [Implementation and evidence](restart-live-protection-11.55.md). This is focused native validation; the prior entire suite/UI set and installed IDM timing did not rerun. Restart IO remains locked. No installer or installation.

### 11.54 / browser 0.75.18 - Move/Rename journal ownership

Register actual Move/Rename work with publication ownership before any recovery journal can appear. Retain its job, source, destination and journal through verification, publication, cancellation and rollback. **2,831 current assertions** pass (2,813 focused native and 18 hidden MainWindow), including **131 surrounding process-loss/reopen cases**. Sixty separate frozen 11.53 assertions reproduce the missing registration in six move scenarios. All five programs build at 11.54.0.0; prior artifacts and 91 installed files remain unchanged. [Implementation and evidence](move-journal-owner-11.54.md). Final locked journal/prune-save IO and installed IDM acceptance remain open. No installer or installation.

### 11.53 / browser 0.75.17 - saved-file cache-folder alias protection

Restore direct saved-file identity protection before directory ancestry checks for PartsFolder/MediaFolder inputs. Preserve guards for file-valued cache-folder aliases, hard links, previous saved targets and nested jobs; allow pruning after the conflicting reference ends. **2,539 current assertions** pass (2,521 focused native plus 18 hidden MainWindow), with **131 surrounding process-loss/reopen cases** rerun. A frozen 11.52 reference reproduces 16 lost-provenance cases in 64 separate assertions. All five programs build at 11.53.0.0; prior binaries and 91 installed files remain unchanged. [Regression, evidence and next steps](guard-folder-alias-11.53.md). Uninstalled 11.51/11.52 guard-inspection candidates are superseded; saved-file deletion was not attempted or observed in the reproduction. Canonical prune-save/journal/recovery IO and installed IDM acceptance remain open. No installer or installation.

### 11.52 / browser 0.75.16 - scoped guard ownership snapshots

Replace both whole-catalog guard-inspection copies with detached ownership-only snapshots. Borrow browser-capture identities during duplicate normalization without copying unrelated stored requests/settings/caches, while preserving exact graph/receipt checks and legacy malformed-shape behavior. **2,459 current assertions** pass (2,441 focused native plus 18 hidden MainWindow), with **131 surrounding process-loss/reopen cases** rerun. Seventeen normalized ownership views match frozen 11.51 behavior; three prior-reference assertions are separate. All five programs build at 11.52.0.0; previous artifacts and 91 installed files remain unchanged. [Implementation, allocation evidence and next steps](guard-ownership-snapshot-11.52.md). Canonical prune-save/journal/recovery IO, owned-data batching, special protocols and installed IDM acceptance remain open. No installer or installation.

### 11.51 / browser 0.75.15 - detached history-guard inspection

Inspect acknowledged history guards outside the model lock: recover sealed inventories/reports and check saved-file identities and ancestry on detached data. Revalidate exact current ownership plus an uncontested discovery token before canonical pruning; preserve new aliases and newer settings. **2,421 current assertions** pass (2,403 focused native plus 18 hidden MainWindow), including **131 process-loss/reopen cases**; three frozen 11.50 reference assertions are separate. All five programs build at 11.51.0.0; previous artifacts and 91 installed files remain unchanged. [Implementation, evidence and next steps](history-guard-inspection-11.51.md). Canonical prune-save/final journal IO, recovery, batching, special protocols and installed IDM acceptance remain open. No installer or installation.

### 11.50 / browser 0.75.14 - private removal confirmation preferences

Publish the two requested Remove/Clean confirmation flags outside the model lock using a private settings delta. Preserve live preferences until exact acceptance, merge with current unrelated settings, recover interrupted installation and skip writes for already-saved flags. **2,346 current assertions** pass (2,328 focused native plus 18 hidden MainWindow), including **119 process-loss/reopen cases**; three actual 11.49 reference assertions are separate. All five programs build at 11.50.0.0; previous artifacts and 91 installed files remain unchanged. [Implementation, evidence and next steps](removal-preferences-11.50.md). General settings/canonical alternate UI, guard pruning/recovery IO, large caches, special protocols and installed IDM acceptance remain open. No installer or installation.

### 11.49 / browser 0.75.13 - private initial history-removal save

Move ordinary confirmed history-removal serialization and durable publication outside the model lock. Keep live rows/presentations until exact acceptance, reserve selected graphs and paths, protect saved-file aliases, and recover accepted interrupted installation without stale rollback. **2,281 current assertions** pass (2,263 focused native plus 18 hidden MainWindow), including **107 process-loss/reopen cases**; three actual 11.48 reference assertions are separate. All five programs build at 11.49.0.0; previous artifacts and 91 installed files remain unchanged. [Implementation, evidence and next steps](history-removal-save-11.49.md). Preferences/pruning/recovery IO, large caches, special protocols and installed IDM acceptance remain open. No installer or installation.

### 11.48 / browser 0.75.12 - private off-lock history acknowledgement

Save retained history-maintenance acknowledgement outside the model lock using a private serialized-snapshot delta and atomic writer-ticket enrollment. Keep live pending/input ownership until exact acceptance, recover interrupted live installation, forget inactive owners on teardown and preserve newer writer errors until an actual successful current save. **2,194 current assertions** pass (2,176 focused native plus 18 hidden MainWindow), including **95 process-loss/reopen cases**; four actual-prior and five pre-review prototype assertions are separate. Five programs build at 11.48.0.0; prior artifacts and 91 installed files remain unchanged. [Implementation, evidence and next steps](history-acknowledgement-11.48.md). Initial removal publication, pruning/recovery IO, large caches, special protocols and installed IDM acceptance remain open. No installer or installation.

### 11.47 / browser 0.75.11 - asynchronous history removal

Run confirmed main-window Remove/Clean in an owned background command, capture ordinary temporary-file inventories outside the model lock, revalidate exact selection before canonical publication, and defer retirement to durable maintenance. Preserve partial results, saved files, current preferences and joined Exit; prioritize completion before quitting gates. **1,704 current assertions** pass (1,686 focused native plus 18 actual hidden MainWindow), including **67 process-loss/reopen cases**; three prior-Core and seven pre-review prototype assertions are separate. Five programs build at 11.47.0.0; prior artifacts and 91 installed files remain unchanged. [Implementation, evidence and next steps](history-selection-11.47.md). Remaining canonical save/recovery IO, large caches, special protocols and installed IDM acceptance stay open. No installer or installation.

### 11.46 / browser 0.75.10 - responsive history maintenance

Move retained history-maintenance inventory recovery, accepted catalog reading and identity-checked file retirement outside the model lock. Keep declared paths reserved and revalidate exact pending ownership before acknowledgement, preserving newer unrelated settings and cancellation recovery. Fourteen focused suites pass **1,623 current assertions**, including **57 surrounding process-loss/reopen cases**; the actual prior 11.45 implementation has 12 separate comparison assertions. All five programs build at 11.46.0.0; prior artifacts and 91 installed files remain unchanged. [Implementation, evidence and next steps](history-retirement-detached-11.46.md). Initial removal capture, immediate canonical cleanup, acknowledgement/pruning IO, large caches and installed IDM acceptance remain open. No installer or installation.

### 11.45 / browser 0.75.9 - recoverable ordinary history cleanup

Activate ordinary bounded history cleanup with exact accepted version-2 receipts, identity-checked retirement, acknowledgement and managed restart retry. Protect saved-file provenance across legacy cleanup and inactive temporary aliases. Thirteen focused suites plus the current-reader comparison pass **1,583 current assertions**, with **58 actual process-loss/reopen cases**; two prior-reader and two pre-review prototype assertions are separate. All five programs build at 11.45.0.0; prior artifacts and 91 installed files remain unchanged. [Implementation, evidence and next steps](history-retirement-11.45.md). Canonical model-lock IO, large-cache batching, special/containing owners, migration and installed IDM acceptance remain open. No installer or installation.

### 11.44 / browser 0.75.8 - history cleanup compatibility guard

Prepare a distinct format-3 history inventory contract and atomic maximum format floor. Preserve supported duplicate removal/acknowledgement, declared retired backup and sealed inputs, and files referenced by pending history during duplicate inventory retirement. Five suites pass 540 current assertions, including 9 surrounding process-exit/reopen cases; four actual-prior-Core refusal checks are separate. Five programs build; prior artifacts and 91 installed files remain unchanged. [Implementation and activation plan](history-cleanup-format-11.44.md). Normal inventory generation, generic file retirement and automatic retry remain incomplete and disabled. No installer or installation.

### 11.43 / browser 0.75.7 - legacy history removal

Permit read-only discovery and exact history absence for saved entries with unusable legacy destinations. Retain graph/path reservations where available, actual recovery destination validation and affected-journal refusal; preserve saved files. Eight focused suites pass 4,082 current assertions, including 26 process-exit/reopen cases. All five programs build; prior artifacts and 91 installed files remain unchanged. [Implementation and evidence](history-absence-binding-11.43.md). Generic orphan cleanup and installed IDM acceptance remain open. No installer or installation.

### 11.42 / browser 0.75.6 - history removal publication

Prevent accepted history removal from rolling back in memory when its save reply fails. Bind exact row absence and browser presentation retirement, protect partial mutation rollback and preserve containing/special publication owners and saved download files. Five suites pass 1,029 current assertions, including 26 process-exit/reopen cases; a separate actual-prior-core reference reproduces four old rollbacks. Five programs build; prior artifacts and 91 installed files remain unchanged. [Implementation and evidence](history-removal-publication-11.42.md). Generic orphan cleanup, installed/browser comparison and full parity remain open. No installer or installation.

### 11.41 / browser 0.75.5 - completion file-type icon readiness

Start the shared type-icon request during completion construction, reuse warm cache entries and post a weak owned task wake on publication. Add scoped extension/generation subscriptions with deduplication, invalidation and safe advisory retirement; avoid stranding a control after queue refusal or cache eviction. Keep Shell lookup asynchronous and the existing timer fallback. Five suites pass 150 current assertions; all five programs build and installed files remain unchanged. [Implementation and evidence](completion-icon-wake-11.41.md). No current physical render/IDM timing, installer or installation is claimed.

#### 2026-12-10 verification update

Recovered the supported JavaScript runtime by restoring two verified missing owned temporary directories. Desktop inventory/capture and the actual 11.41 address dialog work; typing remains denied in the disconnected Usama session. Zero test downloads started, owned fixtures were stopped, and IDM was untouched. [Evidence and next action](desktop-runtime-recovery-11.41.md). No application source, build, version or installed-state change.

### 11.40 / browser 0.75.4 - preserve initial File Info output sizes

Keep already recorded saved/final/assembled output bytes in the initial loading view instead of downgrading them to selected-track totals. Capture current prefetch context, invalidate retired ownership/assembly caches, preserve recorded qualifications, and show completed-media size. 456 current checks pass, with three old-reference assertions separate; the real 4 KiB prefetch matches pre-Start size and final bytes/hash with one GET and no HEAD. Five programs build; prior artifacts and installed files remain unchanged. [Implementation and evidence](file-info-initial-size-11.40.md). Supported desktop control failed before initialization, so no current physical IDM comparison is claimed. No installer or installation.

### 11.39 / browser 0.75.3 - desktop and recovery data-folder ownership

Add an exclusive ordinary owner-file handle and directory rename/delete protection to desktop/recovery entry while retaining the legacy local mutex. Refuse recursive/current competing owners without truncating or deleting the owner file. Kernel closure permits reuse after normal or abrupt exit; actual recovery keeps ownership through catalog replacement. 174 current checks pass, including 13 actual-program startup checks and one abrupt child exit. Five programs build; prior artifacts and installed files remain unchanged. [Implementation and evidence](catalog-directory-lease-11.39.md). Unpatched older migration, physical second-session and installed IDM parity remain open. No installer or installation.

### 11.38 / browser 0.75.2 - final synchronization result publication

Bind final synchronization metadata, cleared ownership and paired previous-version history to exact catalog publication. Recognize accepted lost replies without a redundant error; retain rejected results and actual downloaded bytes for periodic saving without an extra request. Keep completion notifications tied to actual files. Five focused suites pass 400 current assertions, including eight final-result scenarios and six surrounding process-exit/reopen cases; all five native programs build. Prior candidate artifacts and installed files remain unchanged. [Implementation and evidence](synchronization-result-11.38.md). No installer or installation; full IDM parity remains open.

### 11.37 / browser 0.75.1 - recover pending duplicate cleanup automatically

Pulse retained ordinary cleanup and accepted native orphan recovery from desktop maintenance without new choices, presentation or resume. Preserve exact file/input ownership, newer settings and original bytes. Add round-robin selection, per-outcome backoff, meaningful report harvesting and special-protocol/active-work admission. Nine suites pass 1,590 current assertions, including 30 process-exit/reopen cases, staged input, joined shutdown, reused lifetimes and a complete real foreground file. Five programs build; prior artifacts and 91 installed files remain unchanged. [Architecture and evidence](pending-duplicate-recovery-11.37.md). Older-writer exclusion, special-owner integration and installed IDM acceptance remain open. No installer or installation.

### 11.36 / browser 0.75.0 - detach ordinary duplicate disk work

Move eligible actual Existing/Cancel inventory, saving, exact retirement and native acknowledgement off the outer model lock. Preserve accepted lost-reply/install retry, newer Pause, capture ownership, joined shutdown and recoverable pending outcomes. Fix the extra inventory pin that blocked orphan retry cleanup. Qualified 11.35 model readers block at a held save; current readers complete before release. Eight suites and one current reader actor pass 1,499 assertions, with 24 surrounding process-exit/reopen cases; old eight-check reference is separate. Five programs build; prior artifacts and 91 installed files are unchanged. Special-owner canonical paths, automatic pending recovery, older-writer exclusion and installed IDM acceptance remain open. [Implementation and evidence](detached-removal-11.36.md). No installer or installation.

### 11.35 / browser 0.74.99 - retain accepted Existing and Cancel choices

Resolve selected candidate absence, capture presentation and remembered policy before rollback and retained-output cleanup. Reserve fallible Existing intent before saving; retain newer Pause suppression. Actual dialog and canonical old/current comparisons reproduce the 11.34 rollback and validate current acceptance. Seven suites pass 1,446 current assertions, including 28 surrounding process-exit/reopen cases; 276 old-reference checks remain separate. Five programs build; prior artifacts and 91 installed files remain unchanged. [Implementation and remaining gates](existing-cancel-publication-11.35.md). Detached cleanup/acknowledgement, installed UI and IDM timing remain open. No installer or installation.

### 11.34 / browser 0.74.98 - preserve accepted synchronization reservations

Bind complete replacement/restoration records and changed capture presentation before acknowledging a save. Lost replies retain accepted worker ownership and metadata; rejected writes preserve the old file/partials. Qualified 11.33 execution reproduces reservation loss. Six focused suites pass 1,032 current assertions, including exact local transfer bytes/hash, previous-file preservation and 22 surrounding process-exit/reopen cases. The current comparison is counted once; 38 old-reference checks remain separate. Five programs build; prior artifacts and 91 installed files remain unchanged. Lossless compression recovers 55.72 MiB without changing file hashes/timestamps. [Implementation and remaining gates](synchronization-publication-11.34.md). No installer, installation or IDM timing acceptance.

### 11.33 / browser 0.74.97 - preserve complete raw browser and bare-link admission

Publish complete canonical requests before acknowledging them. Retain accepted tracks, metadata, POST bytes, refresh intent and duplicate state after lost replies; restore unpublished changes and original bytes. Lazy snapshots preserve nested/token authority without changing Manager layout or durable schema. Qualified 11.32 controls reproduce incomplete acceptance and later overwrite. Five programs build; 1,730 current assertions and 51 process-exit/reopen cases pass. Prior artifacts and 91 installed files remain unchanged. Recover 41.79 MiB through lossless compression, with unchanged hashes/timestamps. [Implementation and remaining gates](fallback-admission-11.33.md). No installer, installation or IDM timing acceptance.

### 11.32 / browser 0.74.96 - preserve accepted duplicate choices and CLI confirmation

Retain saved unfinished/completed Replace and canonical Numbered outcomes after lost replies. Bind changed originals, removed candidate absence, capture presentation and remembered policy. Preserve capture history, skip unchanged-history scans and separate CLI initial batch ownership from final confirmation. Qualified 11.31 controls reproduce accepted-state overwrite and false final CLI failure. Five programs build; 1,454 current assertions and 46 process-exit/reopen cases pass, including actual replacement bytes/hash and previous-file backup checks. Prior 11.31 artifacts and 91 installed files remain unchanged. Losslessly recover 41.79 MiB on C: with unchanged object hashes/timestamps. [Implementation and remaining gates](duplicate-save-publication-11.32.md). No installer, installation or IDM timing acceptance.

### 11.31 / browser 0.74.95 - retire complete accepted restart chains

Fix the repeated-Replace leak by tracing saved predecessors and publishing every accepted marker before retiring any receipt. Preserve rejected old bytes, changed file identity, shared folders/tracks, newly added callback sharers, protected targets, locked files, unlisted files and uncertain cycles. Fresh qualified 11.30 execution reproduces the old leak; current execution cleans it. Five programs build; 994 current assertions and 34 process-exit/reopen cases pass. Prior 11.30 artifacts and 91 installed files are unchanged. Losslessly recover 53.60 MiB on C: from older generated objects with unchanged hashes/timestamps. [Implementation and next work](restart-chain-cleanup-11.31.md). Old orphans with lost inventories, automatic-overwrite/synchronization ownership and installed IDM acceptance remain separate. No installer or installation.

### 11.30 / browser 0.74.94 - preserve accepted batch groups

Reconcile selected new/existing/changed jobs, related originals, queue and changed preferences/receipts before rollback or single-generation restart retirement. Qualified 11.29 cores reproduce accepted group loss. Five programs build; 1,044 current assertions and 36 process-exit/reopen cases pass, including complete local files. A separate repeated-Replace probe confirms old unreferenced partial bytes remain without a recovery journal; this cleanup defect is the next fix and is not counted as passing validation. Prior 11.29 artifacts and 91 installed files are unchanged. [Implementation and remaining gates](batch-publication-11.30.md). No installer, installation or IDM timing acceptance.

### 11.29 / browser 0.74.93 - preserve accepted command-line handoffs

Retain accepted New/Ask downloads and live Existing presentation after lost save replies. Reconcile exact row publication before rollback; preserve nested ownership, silent/paused/duplicate statuses and post-acceptance hangup ordering. Automatic Replace remains under its separate restart journal. Qualified 11.28 cores reproduce the old loss. Five programs build; 748 current assertions across six focused suites/current containing checks and 28 process-exit/reopen cases pass, including a complete 32 KiB local transfer. Prior 11.28 artifacts and 91 installed files are unchanged. [Implementation and remaining gates](cli-admission-publication-11.29.md). No installation, installer or paired-IDM timing acceptance.

### 11.28 / browser 0.74.92 - retain accepted scheduled downloads

Bind a new scheduled job, its exact one-time queue and changed destination preferences to the same actual catalog publication. Retain an accepted group after lost save replies; preserve full rollback for unpublished writes. Exclude overlapping unresolved preference fields while allowing disjoint changes. Qualified 11.27 objects reproduce accepted-group overwrite. Five programs build; 4,041 current assertions and 59 process-exit/reopen cases pass, including a complete 32 KiB scheduled local transfer with no early request. Prior 11.27 artifacts and 91 installed files are unchanged. [Implementation and limits](scheduled-admission-publication-11.28.md). No installation, installer or paired-IDM timing acceptance.

### 11.27 / browser 0.74.91 - preserve published new downloads

Keep redownload and standalone offline records when the actual catalog save succeeds but its reply fails. Bind complete created records, preserve nested transaction authority, original bytes, POST input/fresh attempts and rendered tickets. Qualified 11.26 core objects reproduce lost-copy overwrite. Actual ZIP contents, rewritten resources, pause/reopen and captured-archive redownload pass through the local integration harness. Five programs build; 3,958 current assertions and 53 process-exit/reopen cases pass. Qualified 11.26 artifacts and 91 installed files are unchanged. Build outputs/bulk fixtures use D: to preserve C: space. [Implementation and remaining gates](new-download-publication-11.27.md). No installation, installer, release or paired-IDM timing acceptance.

### 11.26 / browser 0.74.90 - preserve published capture receipts

Keep canonical capture journal changes that reached disk after a failed save reply. Cover preparation, release, discard, reconciliation and historical pruning; preserve undecided input, primary-token validation and outer transaction staging. Qualified 11.25 core objects reproduce discarded-outcome overwrite. File-backed fault cases preserve or retire input only at the appropriate ownership boundary, and exactly one local POST carries all 4,194,321 original bytes. Five programs build; 3,748 current assertions and 41 process-exit/reopen cases pass. Qualified 11.25 artifacts and 91 installed files are unchanged. Losslessly compress five older generated objects on D:, preserving contents/timestamps and saving 403.01 MiB without manual deletion. [Implementation and remaining gates](capture-store-publication-11.26.md). No installation, installer, release or paired-IDM timing acceptance.

### 11.25 / browser 0.74.89 - preserve accepted captured-link review

Bind canonical New/Refresh job trees, exact capture receipts and superseded notices to the same actual catalog publication. Keep accepted choices after lost save replies; retain previous rollback for rejected writes. Qualified 11.24 binaries reproduce accepted-notice overwrite in real containing saves. Cover ordinary/POST, HLS/DASH/SABR, direct/audio and original-response fallback inputs while preserving partial bytes and unstarted File Info offers. Five programs build; 3,524 current assertions and 28 process-exit/reopen cases pass. Qualified 11.24 artifacts and 91 installed files are unchanged. Losslessly compress five older generated objects, preserving contents/timestamps and saving 277.03 MiB without deletion. [Implementation and remaining gates](capture-review-publication-11.25.md). No installation, installer, release or paired-IDM timing acceptance.

### 11.24 / browser 0.74.88 - retain published response reservations

Preserve the saved original-response job and exact pinned body/receipt files when catalog publication succeeds but its reply fails. Pre-publication failure still rolls back and cleans its own new files; a later lost delivery acknowledgement remains recoverable. Qualified 11.23 binaries reproduce the old deletion in a containing snapshot. Current known/unknown-length handles complete and publish all 8,193 fixture bytes with exact size/hash. Five programs build; 963 current assertions pass with 22 process-exit/reopen cases. Qualified 11.23 artifacts and 91 installed files are unchanged. [Implementation and remaining gates](response-reservation-11.24.md). No installation, installer, release or paired-IDM timing acceptance.

### 11.23 / browser 0.74.87 - preserve accepted Site Grabber selections

Keep the exact project and selected jobs when catalog publication succeeds but its reply fails. Reconcile empty/new/existing/mixed/duplicate-link/offline selections and grant newer Existing Resume intent only after outer acceptance. Unaccepted writes still restore the prior batch. A qualified 11.22 native reference reproduces the old rollback and later overwrite; the same current containing-save check preserves acceptance. Five programs build; 663 focused native assertions pass across eight suites, with fourteen process-exit/reopen cases and five additional current containing-publication checks. Qualified 11.22 artifacts and 91 installed files are unchanged. Losslessly compress four old generated object files, preserving hashes/timestamps and saving 327.14 MiB without deletion. [Implementation and remaining gates](project-publication-11.23.md). No installation, installer, release or paired-IDM timing acceptance.

### 11.22 / browser 0.74.86 - preserve controls after a lost save reply

Keep Pause/Resume and selected queue changes that reached the actual catalog even when the save reply fails. Bind exact row changes, queue state and completion epoch; retain written-only progress credit and reject stale snapshots. A newer published Pause suppresses an older Existing optional resume. Pre-publication failures retain canonical rollback; internal batch staging remains deferred. Five programs build and 560 focused native assertions pass across seven suites, including six process-exit/reopen cases. Qualified 11.21 artifacts and 91 installed files are unchanged. [Implementation and remaining gates](control-publication-11.22.md). No complete backend rerun, installation, installer, release or paired-IDM timing acceptance.

### 11.21 / browser 0.74.85 - preserve newer controls during Existing handoff

Fix the actual presentation unlock-to-resume race with runtime manager/job intent and conditional Resume. Newer successful Pause/Resume and observed queue controls win, including a no-op Pause or Resume-Pause sequence. Unrelated controls and failed pre-publication Pause saves do not cancel an unchanged selected action. Preserve request identity, historical captures and remembered policy. Two native authenticated files complete exactly through one request each. Five programs build; 357 focused native assertions pass across four actors. Qualified 11.20 artifacts and 91 installed files are unchanged. [Implementation, reference control and remaining gates](existing-offer-intent-11.21.md). Existing/Cancel final save remains canonical; no full backend rerun, installation, installer, release or paired-IDM timing claim.

### 11.20 / browser 0.74.84 - remove acknowledgement model copies

Replace whole-model acknowledgement validation with borrowed live binding. Prepare private receipts outside the catalog lock, revalidate exact current ownership, swap one decision and destroy the old receipt after unlocking. Preserve qualified 11.19 snapshot/pruning interpretations across 22 cases; six measured bindings request zero ordinary allocations, removing up to 18,696,766 requested reference bytes. Held actual preparation leaves readers responsive and preserves newer unrelated state. Five programs build; 2,030 native assertions pass across sixteen actors. Qualified 11.19 artifacts and 91 installed files are unchanged. [Implementation, attribution and remaining activation gates](acknowledgement-binding-11.20.md). Actual Existing/Cancel UI remains canonical pending original controls and presentation/resume coordination. No installation, installer, release or paired-IDM speed claim.

### 11.19 / browser 0.74.83 - durably acknowledge completed duplicate retirement

Bind native acknowledgement to the same manager lifetime, completed cleanup result and exact removal receipt. Publish through the existing catalog writer; reconcile containing saves, failed writes and lost publication/installation replies without early live acknowledgement. Retain every staged request byte until exact durable installation; preserve independently referenced input afterward. Join the worker through shutdown. Five programs build; 1,972 native assertions pass across fifteen actors. Qualified 11.18 artifacts and 91 installed files are unchanged. [Implementation, crash boundaries and remaining activation gates](removal-acknowledgement-11.19.md). Actual Existing/Cancel UI remains canonical pending original controls and presentation/resume coordination. No installation, installer, release or paired-IDM speed claim.

### 11.18 / browser 0.74.82 - retire exact owned duplicate files

Add account-protected finite file/directory identity inventories, manager-lifetime cleanup capabilities after actual removal publication/installation, recovery enrolment and joined cleanup outside the model lock. Preserve shared/changed/linked/open-reader files, user targets and unknown storage; keep staged request input until separately durable acknowledgement. Fix the discovery sharing-handle failures exposed by the initial diagnostics. Five programs build; 1,785 native assertions pass across fourteen actors. Qualified 11.17 artifacts and 91 installed files are unchanged. [Implementation, corrected diagnostic evidence and remaining gates](retirement-files-11.18.md). Actual Existing/Cancel UI migration and durable acknowledgement remain pending. No installation, installer, release or paired-IDM speed claim.

### 11.17 / browser 0.74.81 - preserve independent captures during duplicate retirement

Skip typed retiring candidates and durable uninstalled orphans when matching ordinary duplicates or source-video reuse. Actual modern, detached/canonical legacy, direct-audio and source-video entry points keep independently accepted rows/receipts, including credentials and inline/staged form input. All 32 current schedules succeed against the qualified 11.16 ownership-failure control. Keep ownership lookups behind existing matching filters. Five programs build; 1,730 native assertions, the root-format probe and 34 paired checks pass. [Implementation, corrected fixture attribution and remaining gates](retiring-capture-11.17.md). The actual Existing/Cancel UI route still awaits owned cleanup, acknowledgement and presentation/resume handoff. Qualified 11.16 artifacts and installed files are unchanged. No installation, installer, release or paired-IDM speed claim.

### 11.16 / browser 0.74.80 - add typed removal publication and exact reconciliation

Integrate immutable Existing/Cancel removal deltas with the production catalog publication registry, containing-writer proof, exact accepted orphan retry and conditional live installation. Preserve original progress, current receipt metadata and live-job row ownership; retain protected staged input until owned retirement can acknowledge it. Five programs build; 1,344 native assertions and the root-format producer probe pass, including 231 new component assertions, six owned process exits and complete authenticated transfer through one accepted response while the removal caller is held. [Implementation, corrected harness and remaining activation gates](removal-persistence-11.16.md). The actual Existing/Cancel UI route remains canonical pending capture retention, file cleanup and presentation/resume handoff. Qualified 11.15 artifacts and installed files are unchanged. No installation, installer, release or paired-IDM speed claim.

### 11.15 / browser 0.74.79 - avoid copying large protected requests during validation

Validate native removal ownership and exact acknowledgement by reference, including boolean lookups, instead of allocating copies of protected retired requests and presentation/original bindings. Against qualified 11.14, all 76 recorded interpretations agree and nine current measurements request zero allocations. Five native programs build; 1,113 native assertions, the current producer probe and 14 paired allocation/interpretation checks pass. Recovery, external retired assets and ordinary duplicate workflows retain their behavior. Qualified 11.14 artifacts and installed files are unchanged. [Implementation, failed provisional diagnostic and final evidence](removal-validation-11.15.md). Full detached Existing/Cancel remains pending; no installation, installer, release or paired-IDM speed claim.

### 11.14 / browser 0.74.78 - protect recoverable removal data from unsupported readers

Keep ordinary catalogs at root Schema 1; promote to Schema 2 when native removal ownership requires it, with a monotonic manager-lifetime floor and final-save overlay validation. Older tested readers/recovery refuse the new format before changes. Include pending retired external parts/media and live or retired retained mux outputs in recovery images; refuse unreadable ownership rather than omit files. Five native programs build; 1,019 native assertions, a current producer probe and 13 compatibility checks pass, including exact staged-input and external retired-asset restore. Qualified 11.13 artifacts and installed files retain their hashes. [Implementation, evidence and remaining activation gates](catalog-format-11.14.md). Full detached Existing/Cancel remains pending; no installation, installer, release or paired-IDM timing claim.

### 11.13 / browser 0.74.77 — reject stale removal of newer browser captures

Actual native Cancel/Existing workers now verify the affected capture ownership shown when the prompt opened. A newer accepted capture or changed presentation requires fresh review before removing the candidate; unrelated captures and notes remain writable. Add immutable detached removal plans and pending native outcome/input-retention primitives for the remaining transaction migration. Five native programs build; 639 focused native assertions and both current probes pass, including 27 process-loss cuts. Qualified 11.12 artifacts and installed files retain their hashes. The empty-map shortcut regression was reproduced and corrected before final qualification. [Implementation, native baseline and remaining coordinator work](duplicate-removal-plans-11.13.md). No installer, installation, release or paired-IDM speed acceptance.

### 11.12 / browser 0.74.76 — retain duplicate decisions referenced by browser history

Preserve a native duplicate choice after its candidate leaves history when a retained browser receipt or presentation still references it. Keep historical accepted ids unchanged, reclaim outcomes after their last reference is released, and retain decisions conservatively when reference discovery is incomplete. The actual 11.11 control reproduces lost outcome history; the final 11.12 control preserves the outcome. Five native programs build; 443 focused native assertions pass, including twenty process-loss cases. Installed files and qualified 11.11 artifacts remain unchanged. Browser JavaScript is unchanged; prior browser module results are not counted as rerun. [Details and remaining removal transactions](duplicate-decision-retention-11.12.md). No installer, installation, release or paired-IDM speed acceptance.

### 11.11 / browser 0.74.75 — complete staged form-body retention

Protect staged POST inputs through native preparation, Review, private admission, sealing and exact retry. Use complete protected-reference discovery and publication-bound lease handoff; reject missing input before taking ownership and preserve authoritative accepted replay after input retirement. Five native programs build; 825 focused native assertions and 79 browser module checks pass. Installed files remain unchanged. [Design, reproduced loss and remaining work](staged-post-body-retention-11.11.md). No installer, installation, release or paired-IDM timing acceptance.

### 11.10 / browser 0.74.74: completed replacement persistence

Save an explicit completed-file Replace choice outside the catalog lock while preserving the measured original, backup reservation, current metadata and remembered-policy delta. Keep accepted but uninstalled jobs and destinations protected, including the optimized filename allocator, and reconcile an exact retry with the original operation GUID. Five native programs build; 2,969 native assertions pass, including 216 replacement assertions and retained Numbered, synchronization, recovery, admission and publication checks. Installed files remain unchanged. [Qualification, reproduced ownership/allocation gaps and remaining work](duplicate-replacement-persistence-11.10.md). No installer, installation, release or paired-IDM speed acceptance.

### 11.9 / browser 0.74.73 — private numbered-copy persistence

Save an explicit Numbered duplicate choice outside the catalog lock without exposing unaccepted changes. Bind the candidate delta, remembered policy and native operation to actual snapshot publication, preserve current settings/receipt metadata, reconcile containing writers and lost replies, and retire abandoned ownership at manager teardown. Five native programs build; 2,460 native assertions and four browser module tests pass, including 185 new assertions, twelve persistence cases, ten process exits, exact incoming native capture/replay and independent authenticated transfer completion. Installed files remain unchanged. [Qualification, retained failure evidence and remaining choice/journal work](duplicate-choice-persistence-11.9.md). No installer, installation, release or paired-IDM speed acceptance.

### 11.8 / browser 0.74.72 — completed duplicate verification outside the catalog

Hash an explicit completed-file replacement on the actual duplicate worker without holding the catalog. Pin the measured original against writes, reuse its digest/object identity and revalidate the displayed choice before saving. Bind late proxy/generation/response identity and preserve current settings on failed verification or publication. Five native programs build; 2,024 native assertions and four browser module tests pass, including 39 new verification cases, four process-loss boundaries, exact independent authenticated transfer completion and six canonical unfinished-restart regressions. Installed files remain unchanged. [Qualification, scope and remaining final-save/journal work](duplicate-verification-11.8.md). No installer, installation, release or paired-IDM speed acceptance.

### 11.7 / browser 0.74.71 — captured-link Review retention without the outer catalog hold

Persist audited ordinary/page/adopted-legacy pre-admission Review and media retry Review outside the catalog lock under typed receipt-only ownership. Preserve the protected request, current original and legacy identity; reserve no original job or destination. Resolve containing proof, keep failed preparations retryable, join exact retries and drain shutdown before exposing actionable Review. Five native programs build; 6,185 native assertions, ten controlled attribution assertions and four browser module tests pass. The new retention suite covers 96 cases and sixteen process exits. An authenticated original completes every byte and SHA-256 through one response while Review is held before IO. Installed files remain unchanged. [Qualification, pinned 11.6 comparison and remaining gates](review-retention-11.7.md). No installer, installation, release or paired-IDM speed acceptance.

### 11.6 / browser 0.74.70 — recoverable legacy ordinary-refresh admission

Retain the complete protected legacy replacement request before reusing the native protocol-2 transaction. Preserve separate legacy replay identity through acceptance and native New/Refresh/Discard; bind the original target, prior proposal and refresh arm. Publish the complete proposal and accepted receipt together outside the catalog, replacing three final saves with one for the eligible success route. Preserve newer controls/proposals for explicit review and recover interrupted requests after restart. Five native programs build; 5,107 focused native assertions and four browser test modules pass, including actual native Retry/Close/review workers and four new process-loss boundaries. Installed files remain unchanged. [Qualification, reproduced proposal race and remaining gates](legacy-refresh-capture-11.6.md). No installer, installation or release.

### 11.5 / browser 0.74.69 — legacy existing-download receipt ownership

Persist eligible legacy Existing-policy handoffs outside the catalog while retaining the original job, current progress and newer controls. Allow independent receipt-only owners and prevent an older retired capture from replacing the newer cancellation context in legacy and modern reuse. Five native programs build; 987 focused native assertions and eight browser receipt cases pass, including forty metadata cases, concurrent ownership, four new process-loss boundaries and complete authenticated transfer reuse through one response. Installed files remain unchanged. [Qualification, retained failure evidence and remaining routes](legacy-existing-capture-11.5.md). No installer, installation or release.

### 11.4 / browser 0.74.68 — legacy browser ownership and new-download admission

Move owned legacy pending-receipt publication and eligible confirmation-only new-job acceptance outside the catalog lock as distinct durability proofs. Block Add/reconcile/manual-release races, preserve pending uncertainty and historical identity-only receipts, bind new accepted requests, protect destinations/newer writes and join shutdown. Keep impure/non-append admission canonical. Five native programs build; 1,724 native assertions and eight browser receipt cases pass, including five real process-loss boundaries and exact authenticated File Info completion through one response. Installed files remain unchanged. [Qualification, real process-loss boundaries and remaining legacy routes](legacy-capture-admission-11.4.md). No installer, installation or release.

### 11.3 / browser 0.74.67 — automatic pending-replacement refresh

Persist automatic matching ordinary/media address proposals for pending replacements outside the catalog lock. Bind replacement dependency, original-file hash and backup path; preserve newer state and original/staged files. Retain conflicting captures for review, use containing publication proof, keep retry and token-only cancellation, and retire only exact older presentations. Five native programs build; 3,184 native assertions and eight browser receipt cases pass, including 72 automatic proposal cases and 84 explicit replacement Review regressions. Installed files remain unchanged. [Qualification, supported matrix and remaining legacy handoff design](replacement-automatic-refresh-11.3.md). No installer, installation or release.

### 11.2 / browser 0.74.66 — stopped File Info response preparation

Release the catalog during the owned File Info worker's interrupted-response prefix hashing, copying, verification and flushing. Keep its draft private, reserve current/proposed destinations, honor Pause/shutdown, reject newer job/session edits and recompute final settings against current state. Revalidate destination/queue/category conflicts and preserve newer settings on failed queue persistence. Five native programs build; 776 native assertions and eight browser receipt cases pass, including complete authenticated command-worker download and exact SHA-256. Installed files remain unchanged. [Qualification, actual command-worker download and remaining gates](stopped-file-info-response-11.2.md). No installer, installation or release.

### 11.1 / browser 0.74.65 — captured-response resume preparation

Move selected interrupted-response prefix hashing, copying, verification and flushing outside the catalog lock. Retain job/destination ownership, honor Pause and shutdown, reject stale requests, preserve newer notes/rate limits and durably adopt only the prepared seed fields. Final part verification and flush share an exclusive handle. Five native products build; 606 native assertions, fourteen loopback cases and eight browser receipt cases pass. Installed files remain unchanged. [Qualification, exact request accounting and remaining callers](original-response-resume-11.1.md). No installer, installation or release.

### 11.0 / browser 0.74.64 - native toolbar tooltips on demand

Remove eager toolbar tooltip creation from startup. Apply its existing theme on real native information requests before the first display; refresh already-created owned tooltips on appearance/system-color changes and keep acknowledged captions available during pending saves. Five native programs build; 899 focused current assertions, 284 reference assertions and eight browser receipt cases pass. Thirty-two native tooltip states match 10.99 exactly. Two constructor cohorts favor 11.0 (combined 326.54 to 291.87 ms), with overlap/slower samples retained; universal and installed/IDM speed acceptance remain open. [Implementation, first-use scope, source admission and evidence](lazy-toolbar-tooltip-11.0.md). Version rollover honors the two-digit part limit. Not installed or released.

### 10.99 / browser 0.74.63 - single-pass tray registration

Remove redundant startup Shell notifications while preserving icon preference, recovery, activation and cleanup. Five native programs build; 483 focused native assertions and eight browser receipt cases pass. Visible startup registers once and hidden startup never registers a transient icon. Timing cohorts overlap and reverse, so a startup speed benefit and performance acceptance remain unestablished. [Implementation, samples and remaining gates](tray-registration-10.99.md). Not installed or released.

### 10.98 / browser 0.74.62 — faster default category image loading

Use generated native category pixels while preserving external PNG overrides and exact scaled artwork. Five native programs build; 895 focused native assertions and eight browser receipt cases pass. Balanced hidden-window fixtures measure median construction 491.83→303.54 ms and image-list rebuild 199.31→10.97 ms; installed and IDM timing remain unverified. Source browser versions advance without JavaScript or permission changes. [Implementation, pixel proof, individual samples and remaining gates](category-pixels-10.98.md). Not installed or released.

### 10.97 / browser 0.74.61 — responsive pending replacement address review

Save explicit captured-link Refresh decisions for pending file replacements outside the main model lock. Bind the original-file hash and backup destination alongside replacement identity; retain newer request/control changes and preserve the completed original and partial bytes. Five native programs build; 25,926 targeted native assertions and eight browser receipt cases pass, including 84 replacement scenarios. Browser JavaScript and nine installed files are unchanged. [Qualification and remaining gates](replacement-review-refresh-10.97.md). Not installed or released.

### 10.96 / browser 0.74.60 — temporary-file lock recovery and mixed groups

Retry only transient sharing/lock failures while opening an atomic temporary file; preserve exclusive access and primary/backup durability, and report terminal Windows error codes. Normal opens have no retry backoff. Five native programs build; 26,519 native assertions pass, including 87 real file-lock checks, 432 mixed decision groups and 216 mixed abrupt exits with real move/rollback accounting. Eight unchanged-JavaScript browser receipt cases pass; nine installed files are unchanged. The earlier spontaneous 10.95 open error remains unattributed because its code was not recorded. [Qualification and remaining gates](temporary-open-retry-10.96.md). Not installed or released.

### 10.95 / browser 0.74.59 — conditional captured-link Refresh persistence

Release the model during eligible native Review replacement saves. Bind the full displayed child revision and exact original request/proposal/control intent; preserve newer state and keep conflicts open for another explicit choice. Containing writers can prove acceptance or supersede an earlier acceptance with protected review. Five native programs build; 5,492 native assertions pass, including 100 actual review cases, sixteen MainWindow Exit cases and 77 New/Discard/Refresh abrupt exits. Eight unchanged-JavaScript browser receipt cases pass; nine installed files are unchanged. [Qualification and remaining gates](review-refresh-persistence-10.95.md). Not installed or released.

### 10.94 / browser 0.74.58 — captured-link New persistence

Stage explicit New as an exact confirmation-owned job/receipt and release the model during its durable save. Reserve the output, preserve newer edits/removals/refresh arms and accept a containing writer's proof after owner failure. Browser replay returns the accepted identity; cancellation removes only the new unconfirmed job. Five native programs build; 3,284 native assertions pass, including 82 actual review cases, ten MainWindow Exit cases and 39 New/Discard abrupt exits. Eight unchanged-JavaScript browser receipt cases pass; nine installed files are unchanged. Verified compiler compression reclaimed 1.33 GiB without deletion. [Qualification and remaining gates](review-new-persistence-10.94.md). Not installed or released.

### 10.93 / browser 0.74.57 — receipt-only captured-link Discard

Release the model during captured-link Discard persistence on the owned worker. Bind the exact retained request and explicit choice; exclude competing decisions, accept a containing writer's durable proof even after owner failure, and install only the terminal receipt without rolling back newer jobs. Five native programs build; 1,887 native assertions pass, including 82 actual review cases and twelve abrupt Discard exits. Eight unchanged-JavaScript browser receipt cases pass; nine installed files are unchanged. New/Refresh decision persistence remains the next boundary. [Qualification and remaining gates](review-discard-persistence-10.93.md). Not installed or released.

### 10.92 / browser 0.74.56 — responsive captured-link review

Build the native review shell before reading the model; move exact displayed New/Refresh/Discard decisions and saved-outcome classification to one joined worker. Keep Later/Enter responsive during a held read, drain accepted saves through Close/Exit, preserve errors for acknowledgement and fix the malformed status separator. Five native programs build; 1,305 current native assertions pass, including 66 real dialog cases and six actual MainWindow Exit cases. Eight browser receipt outcome cases pass on unchanged JavaScript; installed files are unchanged. [Qualification and remaining model/installed gates](capture-review-task-10.92.md). Not installed or released.

### 10.91 / browser 0.74.55 — early native media refresh controls

Render immutable saved format/output/page details before a media-refresh catalog write finishes; keep Save/Resume disabled until the accepted receipt and original target bind. Preserve failed captures for explicit worker Retry, refuse changed target/proposal/streaming marker or foreign arm, restore temporary routing, and settle pending cancellation without altering original track bytes. Existing forms receive pending media and Close-to-review states. Five native programs build; 1,354 native assertions pass, including 32 real light/dark media-dialog cases, plus eight browser receipt outcome cases. Browser JavaScript and nine installed files are unchanged. [Qualification and remaining gates](pending-media-refresh-10.91.md). Not installed or released.

Qualification follow-up on unchanged 10.91: [98 abrupt media-exit cases and 1,749 additional assertions](media-refresh-crash-10.91.md) pass, with raw-primary inspection before restart and unchanged product/installed hashes. A separate controlled native diagnostic reproduces the retained-review dialog's model-dependent opening delay; [the next worker/lifecycle plan](captured-link-review-ownership-10.91.md) records the required fix. The opt-in no-symbol backend build guard is corrected without generating another installer or changing production binaries.

### 10.90 / browser 0.74.54 — conditional media refresh and retained-session review

Persist matched adaptive, direct-video and SABR session proposals outside the model lease while preserving current parent/child identity and progress. Retain conflicting captures as protected protocol-three review; revalidate explicit New/Refresh/Discard decisions and retire only exact known superseded prompts. Media-refresh cancellation is token-only. Both extension families retain review receipts across restart without resending media and can open native captured-link review. Five native programs build; 779 focused native assertions and eight browser receipt outcome cases pass. Nine installed files are unchanged. [Qualification and remaining gates](media-refresh-proposal-10.90.md). Not installed or released.

### 10.89 / browser 0.74.53 — early captured-address refresh

Show the exact pending captured address in the native refresh form before its catalog write completes, without acquiring the model for preview metadata. Keep Apply/Resume disabled until accepted receipt/target validation, preserve drafts through retry, retain superseded captures for review, and settle cancellation on the worker. Existing forms also receive pending previews. Five native programs build; 533 focused assertions pass, including light/dark native controls and the timer-free main-window wake under model contention. Installed files and browser JavaScript are unchanged. [Qualification and remaining gates](pending-refresh-10.89.md). Not installed or released.

### 10.88 / browser 0.74.52 — conditional captured-address proposals

Persist ordinary protocol-2 refresh proposals outside the model lease. Bind the exact original request and previous proposal; preserve current progress and newer controls, deferring conflicts to protected review. Retire only exact known superseded dialog tokens, preserve the original partial file, and make accepted refresh cancellation token-only. Five native programs build; 702 focused assertions pass and installed files are unchanged. [Qualification and remaining gates](refresh-proposal-admission-10.88.md). Not installed or released.

Qualification follow-up on unchanged 10.88: [115 additional assertions across nine abrupt refresh publication boundaries](refresh-crash-qualification-10.88.md) pass, including containing publication before live acceptance. [Lossless compression](compiler-compaction-10.88.md) reclaims 1.36 GiB from 32 inactive compiler objects without deleting files. No production version, installation or release changes.

### 10.87 / browser 0.74.51 — owned existing-download routing

Prepare accepted browser duplicate/context inputs and canonical existing-download recovery/Resume on a worker. Render the prepared native route without rereading duplicate state; finish cancellation accounting off-thread before exact-token acknowledgement. Retain accepted work through modals and drain Exit safely. Five native programs build; 251 focused assertions pass and installed files are unchanged. [Qualification and remaining parity gates](browser-route-preparation-10.87.md). Not installed or released.

### 10.86 / browser 0.74.50 — owned accepted-browser restoration

Validate exact saved browser offers and protected target bindings on a cancellable worker. Coalesce matching handoffs, retain/revalidate results through modals, surface Retry/Close errors and drain true Exit safely. Preserve the existing native route and exact acknowledgement tokens. Five programs build; 167 focused assertions pass and installed files are unchanged. [Qualification and remaining route work](browser-restore-worker-10.86.md). Not installed or released.

### 10.85 / browser 0.74.49 — receipt-only existing-download acceptance

Release the model during ordinary Existing-policy receipt persistence. Bind request/destination identity, preserve live progress and newer canonical controls, and never replace or resurrect the original job. Cancel retires only its capture; target binding prevents stale routing. Five programs build; 1,239 assertions pass and installed files are unchanged. [Qualification and remaining UI/refresh work](existing-receipt-admission-10.85.md). Not installed or released.

### 10.84 / browser 0.74.48 — responsive prepared form File Info

Present pure-new prepared POST captures before final persistence with exact receipt, retry and cancellation ownership. Keep fresh form preview/prefetch unavailable and the body out of rendered data. An owned loopback transfer sends zero requests before Start, then one POST with the original binary body and an exact complete 8 KiB response. Five programs build; 1,144 assertions pass and installed files are unchanged. [Qualification and limits](prepared-post-admission-10.84.md). Not installed or released.

Diagnostic follow-up: [existing/refresh handoff research](existing-refresh-handoff-architecture-10.84.md) reproduces synchronous existing-offer UI waiting under a controlled model hold and specifies the remaining ownership/worker/recovery work. Product acceptance remains false for those branches; this research changes no production version or installation.

### 10.83 / browser 0.74.47 — early File Info for prepared ordinary GET

Present pure-new prepared GET captures before their final save, reserving the exact prepared-to-accepted receipt transition. Bind by protocol/fingerprint, keep active status/release uncertain, and join retry/cancellation ownership. Retain full transactions for POST, duplicates, refresh and legacy callers. Five programs build; 999 assertions pass and installed files are unchanged. [Real-pipe/dialog qualification and limits](prepared-get-admission-10.83.md). Not installed or released.

### 10.82 / browser 0.74.46 — consistent detached media receipt cleanup

Apply the same conditional expired-receipt cleanup to persistence overlays and accepted live history, preserving newer receipt changes and early File Info. Bound merged snapshots to reader capacity; retain rollback, replay and containing-write acceptance. Five native programs build; 618 assertions pass and installed files are unchanged. [Reproduction and qualification](media-receipt-cleanup-10.82.md). Not installed or released.

### 10.81 / browser 0.74.45 — direct M4A early File Info

Present pure-append YouTube M4A captures before catalog persistence finishes, retaining durable acceptance, Retry and cancellation ownership. Keep job-dependent controls unavailable until binding and preserve expanded login captions. Duplicates, receipt cleanup and legacy contexts retain synchronous fallback. Five native programs build; 4,965 assertions pass and nine installed-file hashes remain unchanged. [Qualification and limits](direct-audio-admission-10.81.md). Not installed or released.

### 10.80 / browser 0.74.44 — consistent queued File Info drafts

Freeze advanced queue/login fields, More/Less and conflicting commands along with the basic fields while Start/Later waits. Keep Cancel available, preserve original disabled states through recovery, and retain the freeze when admission binds or asynchronous details settle. Preserve explicit admission Retry. All five native programs build; 4,822 assertions pass and nine installed-file hashes remain unchanged. [Baseline, qualification and limits](file-info-draft-freeze-10.80.md). Not installed or released.

### 10.79 / browser 0.74.43 — owned toolbar skin discovery

Remove folder scans and descriptor parsing from toolbar menu construction. Warm a read-only catalog on startup, refresh it on a worker, preserve displayed command-to-path bindings, retain cached entries on failure and defer normal close asynchronously through worker retirement. Preserve discovery order, descriptor fallbacks and the 64-row cap. All five native programs build; 4,695 assertions pass and nine installed-file hashes are unchanged. [Qualification and limits](toolbar-catalog-10.79.md), including next-opening refresh semantics and pending installed timing. Not installed or released.

Research follow-up: [current 10.79 finishing-path qualification](current-flush-observer-10.79.md) rebuilds the diagnostic observer against unchanged App/core inputs, binds native reports by hash, classifies ordinary PublishedWriteback and checks admission/refusal controls. A 4 KiB integrity/normal-exit control passes; live kernel recording and IDM speed acceptance remain unverified. This adds no production version or installed-file change.

### 10.78 / browser 0.74.42 — responsive owned tray menu

Construct the tray menu from its displayed queue snapshot immediately and move catalog/settings preparation to a cancellable worker. Keep visible queue identities fixed, apply owned availability, invalidate caches by tree/locale, defer normal maintenance while tracking, and retire readers safely through popup/window close. Add original English/Spanish tray captions. All five native programs build; 4,645 assertions pass and nine installed-file hashes are unchanged. [Qualification, intermediate failures and remaining scope](tray-menu-reader-10.78.md). Not installed or released.

### 10.77 / browser 0.74.41 — complete download context-menu captions

Add scoped resources for all remaining download context-menu captions. Preserve command IDs/availability, double-click preference keys, schedule branches, captured queue identities and Ctrl-M. Verify literal custom queue names stay unmodified. Reviewed compaction also reclaims 1.71 GiB from inactive compiler objects without deletion or current-build changes. All five native programs build; 4,457 assertions pass and installed files are unchanged. Qualification and remaining scope: [implementation record](download-context-language-10.77.md). Not installed or released.


### 10.76 / browser 0.74.40 — indexed queue labels and dynamic-menu language binding

Replace repeated prior-label scans with a cached UTF-16 ordinal index while retaining the exact alias maps. Bind Start/Stop and download-context queue choices to localized full-catalog labels without changing saved identities, enablement or command bounds. Localize membership/overflow captions. All five native programs build and 1,436 assertions pass; nine installed-file hashes are unchanged. Controlled scale evidence, UI qualification and remaining scope: [implementation record](queue-menu-language-10.76.md). Not installed or released.


### 10.75 / browser 0.74.39 — main-window language binding and leaner startup

Translate toolbar captions/full action infotips, column headings, category/search controls and navigation labels through the compiled English/Spanish resources. Keep custom identities, selection and layout intact, with display-only collision aliases. Initialize the locale from the existing constructor snapshot and construct the startup menu once. Correct toolbar popup ownership during language replacement. All five native programs build and 1213 assertions pass; installed files remain unchanged. Qualification and remaining scope: [implementation record](main-shell-language-10.75.md). Not installed or released.


### 10.74 / browser 0.74.38 — persisted language switching and resources

Replace the no-op English command with acknowledged English/Spanish selection. Add 97 compiled resources, translate the static main menus and complete Tip of the Day workflow, preserve command IDs and assign unique Spanish accelerators. Keep unsupported locales on English fallback and retain user data/model keys unchanged. All five native programs build; 765 assertions pass, including theme-preserving menu switching, durable restart and both-language tip workflows. Qualification, intentionally untranslated workflows and remaining F088 work: [implementation record](localization-10.74.md). Not installed or released.


### 10.73 / browser 0.74.37 — responsive Tip of the Day; built, uninstalled

Move tip settings reads and saves off the UI thread. Open the existing dialog while the catalog is busy, keep loading Close cancellable, retain accepted saves through acknowledgement and merge only the two tip preferences. Preserve rotation, checkbox choice, failure retry and catalog durability. All five native programs build; 106 task/dialog assertions pass, including eight cases in both themes. Nine installed-file hashes remain unchanged. Evidence and limits: [implementation record](tip-ui-10.73.md). Installation, live comparison and finishing-delay attribution remain pending.


### 10.72 / browser 0.74.36 — refresh prepared video qualities after capture; built, uninstalled

Let a fresh capture update an existing or in-flight format catalog once per player scope. Retain known rows during background refresh so opening does not wait for new metadata; preserve source binding, pointer deferral, keyboard focus and exact selected-key handoff. Both content bundles change. All five native programs build; 68 browser workflow checks, 12 frozen controls, 62 readiness/context checks and 28 native HTTP identity assertions pass. Installed browser/video acceptance, IDM speed and final writeback attribution remain open. [Implementation, corrected fixture history and scoped evidence](capture-catalog-refresh-10.72.md).

### 10.71 / browser 0.74.35 — resume prefetch on decision completion; built, uninstalled

Retain the same owned prefetch-admission attempt while a File Info decision is pending, then resume on its completion without a UI timer retry. Make model/decision waits cancellable before admission, while joining accepted work and retaining capacity, durable admission and selected-request safeguards. All five native programs build; 235 current assertions and two frozen controls pass across prefetch, ZIP restoration, display and both theme workflows. Installed/browser acceptance, paired IDM speed and final writeback attribution remain open. [Implementation and scoped qualification](file-info-prefetch-decision-10.71.md).

### 10.70 / browser 0.74.34 — retain File Info size updates across decisions; built, uninstalled

Preserve a one-shot metadata notification when a File Info decision is pending. The background reader waits outside the model lock and resumes on decision completion instead of relying on another UI timer request. Revalidate membership before displaying size and cancel/join the wait on dialog teardown. All five native programs build; 91 current assertions and four frozen controls pass. Both theme workflows display 4,096 bytes before Start and save that exact complete file with one GET. Installed/browser acceptance, IDM speed and final writeback attribution remain open. [Cause, implementation and scoped evidence](file-info-decision-display-10.70.md).

### 10.69 / browser 0.74.33 — retire unused HTTP response tails; built, uninstalled

Begin closing a Windows HTTP response once its current range has received all assigned bytes, before saving the final buffer and updating progress. Preserve callback ownership through `HANDLE_CLOSING`; defer retirement while a pending helper could return its tail, and reserve eligible retirement under the download model lock. Fully consumed responses retain their EOF checks and connection reuse. All five native programs build; 242 focused assertions and a normal-executable download smoke pass. Installed/browser acceptance, IDM timing and the separate final writeback delay remain open. [Implementation, scoped traffic controls, retained failures and validation](http-tail-retirement-10.69.md).

### 10.15 / browser 0.73.79 — immediate free-catalog Open snapshot; built, uninstalled

Use an immediate nonblocking snapshot when the catalog is free and retain the owned worker under contention, including a lock acquired after snapshot preparation. Restore warm Open/Open-with medians to about 0.09/0.12 ms in the final controlled comparison, while preserving queue, scanner, target and modal checks. Sixty-eight current and 52 frozen UI assertions pass; all five native products build. Raw timing tails remain visible and do not prove every-sample or IDM parity. Physical-file/Windows launch work and D: capacity remain open. [Implementation, final timing table, limits and next work](listed-open-fast-10.15.md).


### 10.14 / browser 0.73.78 — preserve distinct pending Open actions; built, uninstalled

Keep up to 64 distinct waiting download/action intents in FIFO order while collapsing duplicate pending pairs. Preserve per-action revalidation and cancel all unlaunched work on Exit. The frozen 10.13 route drops two of three distinct intents; current dispatch retains all three in order. Fifty-two current assertions and 46 scoped frozen-control assertions pass across light/dark configurations. All five native products build. Uncontended timing, physical-file/Windows launch work and the D: reserve gate remain open. [Implementation, exact evidence and next work](listed-open-queue-10.14.md).


### 10.13 / browser 0.73.77 — listed Open preparation avoids catalog waits; built, uninstalled

Prepare Open/Open with through an owned reader, then revalidate current target, membership and scanner eligibility without waiting on the UI thread for catalog ownership. Frozen command dispatch waits 515–516 ms for a held catalog; current samples fall below the timer tick. Forty-two current UI assertions and ten frozen controls pass. All five native products build; file-presence and Windows helpers remain unchanged. Distinct pending-action admission, uncontended timing and physical-file/Windows launch work remain open, as does the D: reserve gate. [Implementation, exact evidence and ordered next work](listed-open-10.13.md).


### 10.12 / browser 0.73.76 — listed Open folder stays responsive; built, uninstalled

Resolve a selected download’s current folder on an owned background reader, preserving catalog membership checks, FIFO handoff, modal/error deferral and shutdown ownership. The frozen route waits 500 ms for a held catalog; current light/dark command dispatch returns in 0–16 ms and later opens the updated Unicode destination once. Ten reader and 32 UI assertions pass, plus 16 frozen-control assertions and current HTTP identity checks. All five native products build. D: still fails its workspace reserve, so delivery qualification remains false. [Implementation, exact evidence, preserved failures and remaining gates](listed-folder-10.12.md).


### 10.11 / browser 0.73.75 — retain negotiated proxy authentication; built, uninstalled

Retain bounded, exclusively owned curl handles after fully consumed authenticated proxy GETs, preserving curl negotiation and exact transport/request identity. Frozen/current controls reduce six sequential authentication challenges to two, six during Basic-to-Digest rotation to three, and 16 across three actual concurrent tracks to four. Wrong credentials remain rejected; all 35 successful resources match bytes/hashes. All five native products build, 18 new policy assertions and existing protocol/media regressions pass. D: still fails the workspace reserve, so delivery qualification remains false. [Implementation, exact evidence, pilot corrections and next gates](proxy-auth-reuse-10.11.md).


### 10.10 / browser 0.73.74 — shared HTTP identity; built, uninstalled

Both HTTP backends now advertise the current native version and preserve explicit/captured identity overrides. Case-insensitive captured-header replacement fixes a reproduced Windows send failure and duplicate curl fields. All five native programs build; 14 wire cases, 28 identity assertions, eight browser-session policy assertions and the existing protocol/media regressions pass. Fifteen core objects were recompiled. C: passes its build reserve; D: fails the unchanged workspace reserve, so delivery qualification remains false. [Implementation, frozen failures, exact evidence and next work](http-user-agent-10.10.md).

## Implementation and audit document index

| Document | Recorded title |
| --- | --- |
| [docs/acknowledgement-binding-11.20.md](acknowledgement-binding-11.20.md) | UDM 11.20: borrowed live acknowledgement binding |
| [docs/appearance-startup-attribution-10.99.md](appearance-startup-attribution-10.99.md) | Cold appearance startup attribution — 10.99 |
| [docs/architecture.md](architecture.md) | Native UDM architecture |
| [docs/batch-publication-11.30.md](batch-publication-11.30.md) | UDM 11.30: reconcile complete batch publication |
| [docs/batch-publication-audit-11.22.md](batch-publication-audit-11.22.md) | Outer batch publication audit at UDM 11.22 |
| [docs/browser-restore-worker-10.86.md](browser-restore-worker-10.86.md) | Accepted browser-request restoration — UDM 10.86 |
| [docs/browser-route-preparation-10.87.md](browser-route-preparation-10.87.md) | Accepted browser-route preparation — UDM 10.87 |
| [docs/capture-catalog-refresh-10.72.md](capture-catalog-refresh-10.72.md) | Fresh captured formats without discarding ready choices — UDM 10.72 |
| [docs/capture-control-outcomes-11.77.md](capture-control-outcomes-11.77.md) | 11.77: exact control outcomes for pending browser captures |
| [docs/capture-control-resolution-11.79.md](capture-control-resolution-11.79.md) | 11.79: actual-snapshot capture control witnesses |
| [docs/capture-preview-cost-11.78.md](capture-preview-cost-11.78.md) | 11.78: avoid whole-history copies for idle capture controls |
| [docs/capture-review-publication-11.25.md](capture-review-publication-11.25.md) | UDM 11.25: reconcile canonical captured-link review |
| [docs/capture-review-task-10.92.md](capture-review-task-10.92.md) | Responsive captured-link review — UDM 10.92 |
| [docs/capture-store-publication-11.26.md](capture-store-publication-11.26.md) | UDM 11.26: reconcile canonical capture-store saves |
| [docs/captured-link-review-ownership-10.91.md](captured-link-review-ownership-10.91.md) | Captured-link review ownership — execution plan from 10.91 |
| [docs/catalog-boundaries-11.67.md](catalog-boundaries-11.67.md) | Unambiguous cleanup, recovery and import boundaries — UDM 11.67 |
| [docs/catalog-compatibility-11.65.md](catalog-compatibility-11.65.md) | Announced catalog compatibility — 11.65 |
| [docs/catalog-directory-lease-11.39.md](catalog-directory-lease-11.39.md) | UDM 11.39: desktop and recovery data-folder ownership |
| [docs/catalog-format-11.14.md](catalog-format-11.14.md) | UDM 11.14: recoverable removal catalog format |
| [docs/catalog-origin-11.68.md](catalog-origin-11.68.md) | Origin-bound startup and recoverable initialization — 11.68 |
| [docs/catalog-root-owner-11.64.md](catalog-root-owner-11.64.md) | Cooperating catalog-root ownership — 11.64 |
| [docs/catalog-unambiguous-11.66.md](catalog-unambiguous-11.66.md) | Unambiguous catalog adoption — UDM 11.66 |
| [docs/category-pixels-10.98.md](category-pixels-10.98.md) | Built-in category pixels — 10.98 |
| [docs/cli-admission-publication-11.29.md](cli-admission-publication-11.29.md) | UDM 11.29: retain accepted command-line handoffs |
| [docs/compiler-compaction-10.76.md](compiler-compaction-10.76.md) | Reclaim inactive compiler-object storage — December 8, 2026 |
| [docs/compiler-compaction-10.88.md](compiler-compaction-10.88.md) | Inactive compiler-file compression — 10.88 follow-up |
| [docs/completion-address-read-11.82.md](completion-address-read-11.82.md) | 11.82: completion opens before protected address resolution |
| [docs/completion-icon-wake-11.41.md](completion-icon-wake-11.41.md) | UDM 11.41: completion file-type icon wake-up |
| [docs/control-publication-11.22.md](control-publication-11.22.md) | UDM 11.22: preserve published native controls |
| [docs/created-restart-generations-11.75.md](created-restart-generations-11.75.md) | Created restart generation guards — 11.75 |
| [docs/current-finishing-attribution-10.97.md](current-finishing-attribution-10.97.md) | Current finishing and startup attribution — 10.97 |
| [docs/current-flush-observer-10.72.md](current-flush-observer-10.72.md) | Current finishing-path attribution — UDM 10.72 |
| [docs/current-flush-observer-10.79.md](current-flush-observer-10.79.md) | Current finishing-path qualification — UDM 10.79 |
| [docs/dash-proxy-observation-10.10.md](dash-proxy-observation-10.10.md) | DASH proxy and untrusted TLS observations — 10.10 |
| [docs/dash-resource-transport-10.9.md](dash-resource-transport-10.9.md) | Recording-owned DASH resource transport — 10.9 |
| [docs/desktop-runtime-recovery-11.41.md](desktop-runtime-recovery-11.41.md) | UDM 11.41 live QA: runtime recovery and Windows-session gate |
| [docs/detached-removal-11.36.md](detached-removal-11.36.md) | UDM 11.36: detached ordinary duplicate decisions |
| [docs/development-compression-20261210.md](development-compression-20261210.md) | Development storage compression — 2026-12-10 |
| [docs/diagnostic-session-10.96.md](diagnostic-session-10.96.md) | Diagnostic session, 10.96 |
| [docs/direct-audio-admission-10.81.md](direct-audio-admission-10.81.md) | Direct M4A File Info before catalog persistence — 10.81 |
| [docs/download-context-language-10.77.md](download-context-language-10.77.md) | Complete download context-menu captions — 10.77 |
| [docs/download-status-language-11.85.md](download-status-language-11.85.md) | 11.85: localized download-list and Scheduler status captions |
| [docs/duplicate-choice-persistence-11.9.md](duplicate-choice-persistence-11.9.md) | UDM 11.9: private numbered-copy persistence |
| [docs/duplicate-choice-persistence-architecture-11.8.md](duplicate-choice-persistence-architecture-11.8.md) | Final duplicate-choice persistence: measured baseline and execution design |
| [docs/duplicate-decision-retention-11.12.md](duplicate-decision-retention-11.12.md) | UDM 11.12: retain native choices while browser history still references them |
| [docs/duplicate-removal-plans-11.13.md](duplicate-removal-plans-11.13.md) | UDM 11.13: bind removal prompts to current browser ownership |
| [docs/duplicate-replacement-persistence-11.10.md](duplicate-replacement-persistence-11.10.md) | UDM 11.10: completed replacement saving without the outer catalog hold |
| [docs/duplicate-save-publication-11.32.md](duplicate-save-publication-11.32.md) | UDM 11.32: retain accepted duplicate decisions and CLI confirmation |
| [docs/duplicate-verification-11.8.md](duplicate-verification-11.8.md) | Completed duplicate-file verification outside the catalog — 11.8 |
| [docs/enclosing-restart-guards-11.76.md](enclosing-restart-guards-11.76.md) | Enclosing restart publication guards — 11.76 |
| [docs/exact-control-rows-11.74.md](exact-control-rows-11.74.md) | Exact duplicate and batch generations — 11.74 |
| [docs/existing-cancel-publication-11.35.md](existing-cancel-publication-11.35.md) | UDM 11.35: keep accepted Existing and Cancel choices |
| [docs/existing-offer-intent-11.21.md](existing-offer-intent-11.21.md) | UDM 11.21: preserve newer controls during Existing presentation |
| [docs/existing-receipt-admission-10.85.md](existing-receipt-admission-10.85.md) | Receipt-only acceptance for existing downloads — 10.85 |
| [docs/existing-refresh-handoff-architecture-10.84.md](existing-refresh-handoff-architecture-10.84.md) | Existing-download and address-refresh handoff architecture |
| [docs/fallback-admission-11.33.md](fallback-admission-11.33.md) | UDM 11.33: complete browser and bare-link admission recovery |
| [docs/file-info-decision-display-10.70.md](file-info-decision-display-10.70.md) | File Info size delivery after decisions — UDM 10.70 |
| [docs/file-info-draft-freeze-10.80.md](file-info-draft-freeze-10.80.md) | Keep queued File Info decisions on one frozen draft — 10.80 |
| [docs/file-info-initial-size-11.40.md](file-info-initial-size-11.40.md) | UDM 11.40: preserve known output sizes in the initial File Info view |
| [docs/file-info-pending-admission-architecture.md](file-info-pending-admission-architecture.md) | File Info presentation independent of admission persistence |
| [docs/file-info-prefetch-decision-10.71.md](file-info-prefetch-decision-10.71.md) | Event-driven prefetch admission — UDM 10.71 |
| [docs/fresh-catalog-root-11.69.md](fresh-catalog-root-11.69.md) | Safe opt-in fresh-folder creation — 11.69 |
| [docs/fresh-root-publication-research-11.67.md](fresh-root-publication-research-11.67.md) | Fresh-root publication research and implementation contract — 11.67 |
| [docs/guard-folder-alias-11.53.md](guard-folder-alias-11.53.md) | Cache-folder saved-file identity protection — 11.53 |
| [docs/guard-ownership-snapshot-11.52.md](guard-ownership-snapshot-11.52.md) | Scoped guard ownership snapshots — 11.52 |
| [docs/history-absence-binding-11.43.md](history-absence-binding-11.43.md) | Legacy history absence — UDM 11.43 / browser sources 0.75.7 |
| [docs/history-acknowledgement-11.48.md](history-acknowledgement-11.48.md) | Private history acknowledgement publication — 11.48 |
| [docs/history-cleanup-format-11.44.md](history-cleanup-format-11.44.md) | History cleanup compatibility barrier — 11.44 / browser sources 0.75.8 |
| [docs/history-guard-inspection-11.51.md](history-guard-inspection-11.51.md) | Detached history-guard inspection — 11.51 |
| [docs/history-removal-publication-11.42.md](history-removal-publication-11.42.md) | History removal publication — UDM 11.42 / browser sources 0.75.6 |
| [docs/history-removal-save-11.49.md](history-removal-save-11.49.md) | Private initial history-removal publication — 11.49 |
| [docs/history-retirement-11.45.md](history-retirement-11.45.md) | Recoverable ordinary history cleanup — 11.45 |
| [docs/history-retirement-detached-11.46.md](history-retirement-detached-11.46.md) | History maintenance disk work outside the model lock — 11.46 |
| [docs/history-selection-11.47.md](history-selection-11.47.md) | Asynchronous Remove/Clean and detached inventory capture — 11.47 |
| [docs/http-tail-retirement-10.69.md](http-tail-retirement-10.69.md) | HTTP response retirement — UDM 10.69 |
| [docs/http-user-agent-10.10.md](http-user-agent-10.10.md) | Shared HTTP identity — 10.10 / browser 0.73.74 |
| [docs/idm-parity-architecture-plan.md](idm-parity-architecture-plan.md) | UDM architecture and IDM parity execution plan |
| [docs/idm-parity-execution-plan-20261107.md](idm-parity-execution-plan-20261107.md) | UDM versus IDM 6.43 build 10 — parity execution plan |
| [docs/lazy-toolbar-tooltip-11.0.md](lazy-toolbar-tooltip-11.0.md) | Native toolbar tooltips on demand — 11.0 |
| [docs/legacy-capture-admission-11.4.md](legacy-capture-admission-11.4.md) | Legacy browser ownership and new-download admission — 11.4 |
| [docs/legacy-existing-capture-11.5.md](legacy-existing-capture-11.5.md) | Legacy existing-download receipt ownership — 11.5 |
| [docs/legacy-refresh-admission-architecture-11.5.md](legacy-refresh-admission-architecture-11.5.md) | Legacy ordinary-refresh admission: measured gaps and implementation order |
| [docs/legacy-refresh-capture-11.6.md](legacy-refresh-capture-11.6.md) | Recoverable legacy ordinary-refresh admission — 11.6 |
| [docs/listed-folder-10.12.md](listed-folder-10.12.md) | Responsive listed-download folder command — 10.12 / browser 0.73.76 |
| [docs/listed-folder-lifecycle-10.12.md](listed-folder-lifecycle-10.12.md) | Listed-folder queue and Exit lifecycle — 10.12 |
| [docs/listed-open-10.13.md](listed-open-10.13.md) | Nonblocking listed Open preparation — 10.13 / browser 0.73.77 |
| [docs/listed-open-fast-10.15.md](listed-open-fast-10.15.md) | Keep the free-catalog Open path fast — 10.15 / browser 0.73.79 |
| [docs/listed-open-invalid-queue-10.15.md](listed-open-invalid-queue-10.15.md) | Changed queued download followed by a valid action — 10.15 |
| [docs/listed-open-queue-10.14.md](listed-open-queue-10.14.md) | Preserve distinct pending file actions — 10.14 / browser 0.73.78 |
| [docs/localization-10.74.md](localization-10.74.md) | Language resources and switching — 10.74 |
| [docs/main-shell-language-10.75.md](main-shell-language-10.75.md) | Main-window language binding and single-pass menu startup — 10.75 |
| [docs/media-receipt-cleanup-10.82.md](media-receipt-cleanup-10.82.md) | Keep detached media receipt cleanup consistent — 10.82 |
| [docs/media-refresh-crash-10.91.md](media-refresh-crash-10.91.md) | Abrupt media refresh qualification — UDM 10.91 |
| [docs/media-refresh-proposal-10.90.md](media-refresh-proposal-10.90.md) | Conditional media refresh proposals — UDM 10.90 |
| [docs/menu-language-audit-11.84.md](menu-language-audit-11.84.md) | Menu and language workflow audit on 11.84 |
| [docs/move-journal-owner-11.54.md](move-journal-owner-11.54.md) | Move/Rename journal ownership — 11.54 |
| [docs/new-download-publication-11.27.md](new-download-publication-11.27.md) | UDM 11.27: retain published new downloads |
| [docs/next-major-release.md](next-major-release.md) | Next major release preparation |
| [docs/original-response-resume-11.1.md](original-response-resume-11.1.md) | Captured-response resume preparation — 11.1 |
| [docs/parity-current-10.69.md](parity-current-10.69.md) | Current IDM parity work — UDM 11.8 |
| [docs/pending-duplicate-recovery-11.37.md](pending-duplicate-recovery-11.37.md) | UDM 11.37: automatic pending duplicate recovery |
| [docs/pending-file-info-details-11.83.md](pending-file-info-details-11.83.md) | 11.83: provisional File Info private details outside opening |
| [docs/pending-media-refresh-10.91.md](pending-media-refresh-10.91.md) | Early media session refresh — UDM 10.91 |
| [docs/pending-refresh-10.89.md](pending-refresh-10.89.md) | Early captured-address refresh — UDM 10.89 |
| [docs/prepared-get-admission-10.83.md](prepared-get-admission-10.83.md) | Early File Info for prepared ordinary GET captures — 10.83 |
| [docs/prepared-post-admission-10.84.md](prepared-post-admission-10.84.md) | Responsive File Info for prepared forms — 10.84 |
| [docs/progress-captions-11.87.md](progress-captions-11.87.md) | 11.87: progress captions and canonical completion choices |
| [docs/progress-diagnostics-11.89.md](progress-diagnostics-11.89.md) | 11.89: scanner-result and media-phase presentation |
| [docs/progress-status-language-11.86.md](progress-status-language-11.86.md) | 11.86: literal-safe localized progress messages |
| [docs/progress-values-11.88.md](progress-values-11.88.md) | 11.88: progress values, clocks and Information text |
| [docs/project-publication-11.23.md](project-publication-11.23.md) | UDM 11.23: reconcile Site Grabber batch publication |
| [docs/proxy-auth-interruption-10.11.md](proxy-auth-interruption-10.11.md) | Authenticated interruption and identity isolation — 10.11 |
| [docs/proxy-auth-reuse-10.11.md](proxy-auth-reuse-10.11.md) | Retain negotiated proxy authentication — 10.11 / browser 0.73.75 |
| [docs/queue-menu-language-10.76.md](queue-menu-language-10.76.md) | Indexed queue labels and dynamic-menu language binding — 10.76 |
| [docs/reference-ui-audit-11.83.md](reference-ui-audit-11.83.md) | Current parity and reference UI audit after 11.83 |
| [docs/refresh-crash-qualification-10.88.md](refresh-crash-qualification-10.88.md) | Ordinary refresh publication crash checks — UDM 10.88 |
| [docs/refresh-proposal-admission-10.88.md](refresh-proposal-admission-10.88.md) | Conditional captured-address proposals — UDM 10.88 |
| [docs/removal-acknowledgement-11.19.md](removal-acknowledgement-11.19.md) | UDM 11.19: durable duplicate-removal acknowledgement |
| [docs/removal-persistence-11.16.md](removal-persistence-11.16.md) | UDM 11.16: typed native removal publication |
| [docs/removal-preferences-11.50.md](removal-preferences-11.50.md) | Private removal confirmation preferences — 11.50 |
| [docs/removal-validation-11.15.md](removal-validation-11.15.md) | UDM 11.15: remove protected-request copies from catalog validation |
| [docs/replacement-automatic-refresh-11.3.md](replacement-automatic-refresh-11.3.md) | Automatic pending-replacement refresh — 11.3 |
| [docs/replacement-review-refresh-10.97.md](replacement-review-refresh-10.97.md) | Pending replacement address review, 10.97 |
| [docs/response-reservation-11.24.md](response-reservation-11.24.md) | UDM 11.24: retain published original-response reservations |
| [docs/restart-acceptance-catalog-binding-plan-11.70.md](restart-acceptance-catalog-binding-plan-11.70.md) | Restart acceptance: catalog-bound publication plan — 11.70 |
| [docs/restart-ancestry-11.60.md](restart-ancestry-11.60.md) | Committed restart ancestry protection — 11.60 |
| [docs/restart-anchor-11.90.md](restart-anchor-11.90.md) | 11.90: captured current restart-anchor classifier |
| [docs/restart-caller-audit-11.89.md](restart-caller-audit-11.89.md) | Restart caller and admission qualification on 11.89 |
| [docs/restart-chain-cleanup-11.31.md](restart-chain-cleanup-11.31.md) | UDM 11.31: preserve and retire complete restart ancestry |
| [docs/restart-committed-11.62.md](restart-committed-11.62.md) | Previously committed restart inventory binding — 11.62 |
| [docs/restart-decision-11.91.md](restart-decision-11.91.md) | 11.91: native-created saved-generation and routing binding |
| [docs/restart-descriptors-11.72.md](restart-descriptors-11.72.md) | Raw journal fingerprints and acceptance descriptions — 11.72 |
| [docs/restart-discovery-11.58.md](restart-discovery-11.58.md) | Detached restart receipt discovery — 11.58 |
| [docs/restart-draft-creation-11.73.md](restart-draft-creation-11.73.md) | Original restart draft publication — 11.73 |
| [docs/restart-input-image-11.57.md](restart-input-image-11.57.md) | Immutable restart input image — 11.57 |
| [docs/restart-lifetime-11.56.md](restart-lifetime-11.56.md) | Restart generation and recovery lifetime — 11.56 |
| [docs/restart-live-protection-11.55.md](restart-live-protection-11.55.md) | Restart cleanup live-input protection — 11.55 |
| [docs/restart-marker-authority-plan-11.63.md](restart-marker-authority-plan-11.63.md) | Fresh restart marker authority — implementation sequence after 11.63 |
| [docs/restart-owner-refusal-11.81.md](restart-owner-refusal-11.81.md) | 11.81: reject restart transactions without a retaining owner |
| [docs/restart-preview-11.59.md](restart-preview-11.59.md) | Bounded restart previews and cancellation — 11.59 |
| [docs/restart-records-11.70.md](restart-records-11.70.md) | Unambiguous restart recovery — 11.70 |
| [docs/restart-recovery-detachment-plan-11.55.md](restart-recovery-detachment-plan-11.55.md) | Restart recovery: explicit lock handoff and detachment plan |
| [docs/restart-rejected-11.61.md](restart-rejected-11.61.md) | Identity-bound rejected restart receipts — 11.61 |
| [docs/restart-unavailable-11.63.md](restart-unavailable-11.63.md) | Unavailable restart predecessor protection — 11.63 |
| [docs/retirement-files-11.18.md](retirement-files-11.18.md) | UDM 11.18: owned file retirement after duplicate removal |
| [docs/retiring-capture-11.17.md](retiring-capture-11.17.md) | UDM 11.17: independent captures during duplicate retirement |
| [docs/review-discard-persistence-10.93.md](review-discard-persistence-10.93.md) | Captured-link Discard persistence — UDM 10.93 |
| [docs/review-new-persistence-10.94.md](review-new-persistence-10.94.md) | Captured-link New download persistence — UDM 10.94 |
| [docs/review-refresh-persistence-10.95.md](review-refresh-persistence-10.95.md) | Captured-link Refresh persistence — UDM 10.95 |
| [docs/review-retention-11.7.md](review-retention-11.7.md) | Captured-link Review persistence without the outer catalog hold — 11.7 |
| [docs/root-control-publication-11.71.md](root-control-publication-11.71.md) | Exact root outcomes and Scheduler startup — 11.71 |
| [docs/root-position-11.92.md](root-position-11.92.md) | 11.92: top-level download position in catalog acknowledgements |
| [docs/scheduled-admission-publication-11.28.md](scheduled-admission-publication-11.28.md) | UDM 11.28: keep accepted scheduled downloads together |
| [docs/staged-post-body-retention-11.11.md](staged-post-body-retention-11.11.md) | UDM 11.11: retain complete staged form downloads through native admission |
| [docs/stopped-file-info-response-11.2.md](stopped-file-info-response-11.2.md) | Stopped File Info response preparation — 11.2 |
| [docs/synchronization-publication-11.34.md](synchronization-publication-11.34.md) | UDM 11.34: preserve accepted synchronization reservations |
| [docs/synchronization-restart-guards-11.80.md](synchronization-restart-guards-11.80.md) | 11.80: synchronization restart publication guards |
| [docs/synchronization-result-11.38.md](synchronization-result-11.38.md) | UDM 11.38: final synchronization result publication |
| [docs/temporary-open-retry-10.96.md](temporary-open-retry-10.96.md) | Temporary-file lock recovery and mixed decisions — UDM 10.96 |
| [docs/tip-ui-10.73.md](tip-ui-10.73.md) | Tip of the Day without catalog work on the UI thread — 10.73 |
| [docs/toolbar-catalog-10.79.md](toolbar-catalog-10.79.md) | Owned toolbar skin discovery — 10.79 |
| [docs/toolbar-skin-read-11.84.md](toolbar-skin-read-11.84.md) | 11.84: saved toolbar images outside main-window opening |
| [docs/tray-menu-reader-10.78.md](tray-menu-reader-10.78.md) | Responsive owned tray menu — 10.78 |
| [docs/tray-registration-10.99.md](tray-registration-10.99.md) | Single-pass tray registration — 10.99 |
| [docs/ui-parity-observation-10.9.md](ui-parity-observation-10.9.md) | Current interface observation — UDM 10.9 |

## Complete changed-file inventory

This snapshot lists all publishable pending files before this detailed changelog and its inventory JSON were written. Those two generated documentation files are additional. Sizes and SHA-256 values in the linked machine-readable inventory describe workspace bytes, not normalized Git blob IDs.

| Area | Files | Workspace bytes |
| --- | ---: | ---: |
| .gitignore | 1 | 1,389 |
| CHANGELOG.md | 1 | 644,789 |
| benchmarks | 72 | 396,805 |
| browser | 13 | 531,038 |
| docs | 917 | 160,756,417 |
| native | 449 | 6,055,157 |
| tests | 13 | 91,635 |
| tools | 1 | 4,160 |

[Machine-readable per-file hashes](validation/git-push-11.92/change-inventory.json).

| File | Change | Bytes | Role |
| --- | --- | ---: | --- |
| [.gitignore](../.gitignore) | Modified | 1,389 | Repository source/configuration |
| [CHANGELOG.md](../CHANGELOG.md) | Modified | 644,789 | Repository source/configuration |
| [benchmarks/speed/analyze_app_finishing.py](../benchmarks/speed/analyze_app_finishing.py) | Modified | 18,218 | Owned measurement or diagnostic control source |
| [benchmarks/speed/analyze_app_flush_stacks.py](../benchmarks/speed/analyze_app_flush_stacks.py) | Added | 8,245 | Owned measurement or diagnostic control source |
| [benchmarks/speed/analyze_iat_app_finishing.py](../benchmarks/speed/analyze_iat_app_finishing.py) | Added | 7,980 | Owned measurement or diagnostic control source |
| [benchmarks/speed/appearance_startup_probe.cpp](../benchmarks/speed/appearance_startup_probe.cpp) | Added | 4,029 | Owned measurement or diagnostic control source |
| [benchmarks/speed/batch_publication_11_29_probe.cpp](../benchmarks/speed/batch_publication_11_29_probe.cpp) | Added | 5,986 | Owned measurement or diagnostic control source |
| [benchmarks/speed/batch_restart_chain_probe.cpp](../benchmarks/speed/batch_restart_chain_probe.cpp) | Added | 1,776 | Owned measurement or diagnostic control source |
| [benchmarks/speed/browser_identity_checks.cpp](../benchmarks/speed/browser_identity_checks.cpp) | Added | 2,886 | Owned measurement or diagnostic control source |
| [benchmarks/speed/capture_control_preview_cost.cpp](../benchmarks/speed/capture_control_preview_cost.cpp) | Added | 2,822 | Owned measurement or diagnostic control source |
| [benchmarks/speed/capture_iat_app_finishing.py](../benchmarks/speed/capture_iat_app_finishing.py) | Added | 15,369 | Owned measurement or diagnostic control source |
| [benchmarks/speed/capture_review_11_24_probe.cpp](../benchmarks/speed/capture_review_11_24_probe.cpp) | Added | 4,299 | Owned measurement or diagnostic control source |
| [benchmarks/speed/capture_store_11_25_probe.cpp](../benchmarks/speed/capture_store_11_25_probe.cpp) | Added | 4,142 | Owned measurement or diagnostic control source |
| [benchmarks/speed/catalog_format_fixture.cpp](../benchmarks/speed/catalog_format_fixture.cpp) | Added | 4,559 | Owned measurement or diagnostic control source |
| [benchmarks/speed/catalog_format_open_probe.cpp](../benchmarks/speed/catalog_format_open_probe.cpp) | Added | 447 | Owned measurement or diagnostic control source |
| [benchmarks/speed/catalog_format_recovery_probe.cpp](../benchmarks/speed/catalog_format_recovery_probe.cpp) | Added | 648 | Owned measurement or diagnostic control source |
| [benchmarks/speed/check_current_flush_admission.py](../benchmarks/speed/check_current_flush_admission.py) | Added | 6,812 | Owned measurement or diagnostic control source |
| [benchmarks/speed/check_root_publication.py](../benchmarks/speed/check_root_publication.py) | Added | 8,816 | Owned measurement or diagnostic control source |
| [benchmarks/speed/cli_admission_11_28_probe.cpp](../benchmarks/speed/cli_admission_11_28_probe.cpp) | Added | 4,429 | Owned measurement or diagnostic control source |
| [benchmarks/speed/close_policy_release_workflow.cpp](../benchmarks/speed/close_policy_release_workflow.cpp) | Added | 3,061 | Owned measurement or diagnostic control source |
| [benchmarks/speed/compare_capture_preview.py](../benchmarks/speed/compare_capture_preview.py) | Added | 3,561 | Owned measurement or diagnostic control source |
| [benchmarks/speed/completion_readiness_release_workflow.cpp](../benchmarks/speed/completion_readiness_release_workflow.cpp) | Added | 3,062 | Owned measurement or diagnostic control source |
| [benchmarks/speed/control_publication_11_21_probe.cpp](../benchmarks/speed/control_publication_11_21_probe.cpp) | Added | 3,371 | Owned measurement or diagnostic control source |
| [benchmarks/speed/curl_proxy_interruption_workflow.cpp](../benchmarks/speed/curl_proxy_interruption_workflow.cpp) | Added | 2,474 | Owned measurement or diagnostic control source |
| [benchmarks/speed/curl_request_reuse_checks.cpp](../benchmarks/speed/curl_request_reuse_checks.cpp) | Added | 2,996 | Owned measurement or diagnostic control source |
| [benchmarks/speed/duplicate_choice_persistence_probe.cpp](../benchmarks/speed/duplicate_choice_persistence_probe.cpp) | Added | 11,046 | Owned measurement or diagnostic control source |
| [benchmarks/speed/duplicate_decision_retention_probe.cpp](../benchmarks/speed/duplicate_decision_retention_probe.cpp) | Added | 1,296 | Owned measurement or diagnostic control source |
| [benchmarks/speed/duplicate_removal_capture_guard_probe.cpp](../benchmarks/speed/duplicate_removal_capture_guard_probe.cpp) | Added | 2,543 | Owned measurement or diagnostic control source |
| [benchmarks/speed/duplicate_removal_responsiveness_11_35.cpp](../benchmarks/speed/duplicate_removal_responsiveness_11_35.cpp) | Added | 4,697 | Owned measurement or diagnostic control source |
| [benchmarks/speed/duplicate_replacement_orphan_probe.cpp](../benchmarks/speed/duplicate_replacement_orphan_probe.cpp) | Added | 2,289 | Owned measurement or diagnostic control source |
| [benchmarks/speed/duplicate_save_11_31_probe.cpp](../benchmarks/speed/duplicate_save_11_31_probe.cpp) | Added | 9,618 | Owned measurement or diagnostic control source |
| [benchmarks/speed/fallback_admission_11_32_probe.cpp](../benchmarks/speed/fallback_admission_11_32_probe.cpp) | Added | 6,282 | Owned measurement or diagnostic control source |
| [benchmarks/speed/file_info_decision_display_checks.cpp](../benchmarks/speed/file_info_decision_display_checks.cpp) | Added | 3,835 | Owned measurement or diagnostic control source |
| [benchmarks/speed/file_info_prefetch_decision_checks.cpp](../benchmarks/speed/file_info_prefetch_decision_checks.cpp) | Added | 3,961 | Owned measurement or diagnostic control source |
| [benchmarks/speed/finish_app_flush_observer.cpp](../benchmarks/speed/finish_app_flush_observer.cpp) | Added | 7,433 | Owned measurement or diagnostic control source |
| [benchmarks/speed/http_tail_retirement_checks.cpp](../benchmarks/speed/http_tail_retirement_checks.cpp) | Added | 9,220 | Owned measurement or diagnostic control source |
| [benchmarks/speed/http_tail_transfer_workflow.cpp](../benchmarks/speed/http_tail_transfer_workflow.cpp) | Added | 3,063 | Owned measurement or diagnostic control source |
| [benchmarks/speed/http_user_agent_workflow.cpp](../benchmarks/speed/http_user_agent_workflow.cpp) | Added | 2,253 | Owned measurement or diagnostic control source |
| [benchmarks/speed/legacy_capture_compatibility_checks.cpp](../benchmarks/speed/legacy_capture_compatibility_checks.cpp) | Added | 969 | Owned measurement or diagnostic control source |
| [benchmarks/speed/legacy_refresh_admission_probe.cpp](../benchmarks/speed/legacy_refresh_admission_probe.cpp) | Added | 11,406 | Owned measurement or diagnostic control source |
| [benchmarks/speed/listed_file_phase_workflow.cpp](../benchmarks/speed/listed_file_phase_workflow.cpp) | Added | 9,530 | Owned measurement or diagnostic control source |
| [benchmarks/speed/listed_file_receipt_checks.cpp](../benchmarks/speed/listed_file_receipt_checks.cpp) | Added | 1,123 | Owned measurement or diagnostic control source |
| [benchmarks/speed/listed_file_ui_workflow.cpp](../benchmarks/speed/listed_file_ui_workflow.cpp) | Added | 20,056 | Owned measurement or diagnostic control source |
| [benchmarks/speed/listed_file_warm_workflow.cpp](../benchmarks/speed/listed_file_warm_workflow.cpp) | Added | 5,100 | Owned measurement or diagnostic control source |
| [benchmarks/speed/listed_folder_lifecycle_workflow.cpp](../benchmarks/speed/listed_folder_lifecycle_workflow.cpp) | Added | 11,065 | Owned measurement or diagnostic control source |
| [benchmarks/speed/listed_open_invalid_queue_workflow.cpp](../benchmarks/speed/listed_open_invalid_queue_workflow.cpp) | Added | 6,371 | Owned measurement or diagnostic control source |
| [benchmarks/speed/listed_open_ui_workflow.cpp](../benchmarks/speed/listed_open_ui_workflow.cpp) | Added | 12,859 | Owned measurement or diagnostic control source |
| [benchmarks/speed/listed_open_warm_workflow.cpp](../benchmarks/speed/listed_open_warm_workflow.cpp) | Added | 4,385 | Owned measurement or diagnostic control source |
| [benchmarks/speed/menu_revalidation_wake.cpp](../benchmarks/speed/menu_revalidation_wake.cpp) | Added | 5,878 | Owned measurement or diagnostic control source |
| [benchmarks/speed/native_removal_outcome_probe.cpp](../benchmarks/speed/native_removal_outcome_probe.cpp) | Added | 1,488 | Owned measurement or diagnostic control source |
| [benchmarks/speed/new_download_11_26_probe.cpp](../benchmarks/speed/new_download_11_26_probe.cpp) | Added | 4,103 | Owned measurement or diagnostic control source |
| [benchmarks/speed/pre_admission_review_probe.cpp](../benchmarks/speed/pre_admission_review_probe.cpp) | Added | 4,473 | Owned measurement or diagnostic control source |
| [benchmarks/speed/preflight_app_flush_capture.py](../benchmarks/speed/preflight_app_flush_capture.py) | Added | 13,544 | Owned measurement or diagnostic control source |
| [benchmarks/speed/prepare_appearance_startup_probe.py](../benchmarks/speed/prepare_appearance_startup_probe.py) | Added | 9,283 | Owned measurement or diagnostic control source |
| [benchmarks/speed/prepared_post_body_cleanup_probe.cpp](../benchmarks/speed/prepared_post_body_cleanup_probe.cpp) | Added | 1,747 | Owned measurement or diagnostic control source |
| [benchmarks/speed/project_publication_11_22_probe.cpp](../benchmarks/speed/project_publication_11_22_probe.cpp) | Added | 3,732 | Owned measurement or diagnostic control source |
| [benchmarks/speed/queue_label_scale_checks.cpp](../benchmarks/speed/queue_label_scale_checks.cpp) | Added | 4,089 | Owned measurement or diagnostic control source |
| [benchmarks/speed/recovery_cleanup_control.cpp](../benchmarks/speed/recovery_cleanup_control.cpp) | Modified | 3,324 | Owned measurement or diagnostic control source |
| [benchmarks/speed/recovery_discovery_control.cpp](../benchmarks/speed/recovery_discovery_control.cpp) | Modified | 3,331 | Owned measurement or diagnostic control source |
| [benchmarks/speed/recovery_lock_probe.cpp](../benchmarks/speed/recovery_lock_probe.cpp) | Modified | 4,585 | Owned measurement or diagnostic control source |
| [benchmarks/speed/recovery_pruning_control.cpp](../benchmarks/speed/recovery_pruning_control.cpp) | Modified | 3,759 | Owned measurement or diagnostic control source |
| [benchmarks/speed/reference/queue_labels_10_75.hpp](../benchmarks/speed/reference/queue_labels_10_75.hpp) | Added | 2,032 | Owned measurement or diagnostic control source |
| [benchmarks/speed/response_reservation_11_23_probe.cpp](../benchmarks/speed/response_reservation_11_23_probe.cpp) | Added | 3,526 | Owned measurement or diagnostic control source |
| [benchmarks/speed/retained_review_active_transfer.cpp](../benchmarks/speed/retained_review_active_transfer.cpp) | Added | 5,083 | Owned measurement or diagnostic control source |
| [benchmarks/speed/root_publication_probe.cpp](../benchmarks/speed/root_publication_probe.cpp) | Added | 12,911 | Owned measurement or diagnostic control source |
| [benchmarks/speed/scheduled_admission_11_27_probe.cpp](../benchmarks/speed/scheduled_admission_11_27_probe.cpp) | Added | 4,573 | Owned measurement or diagnostic control source |
| [benchmarks/speed/test_analyze_iat_app_finishing.py](../benchmarks/speed/test_analyze_iat_app_finishing.py) | Added | 6,386 | Owned measurement or diagnostic control source |
| [benchmarks/speed/test_current_flush_fixture_request.py](../benchmarks/speed/test_current_flush_fixture_request.py) | Added | 2,644 | Owned measurement or diagnostic control source |
| [benchmarks/speed/test_prepare_appearance_startup_probe.py](../benchmarks/speed/test_prepare_appearance_startup_probe.py) | Added | 2,972 | Owned measurement or diagnostic control source |
| [benchmarks/speed/toolbar_tooltip_font_probe.cpp](../benchmarks/speed/toolbar_tooltip_font_probe.cpp) | Added | 4,546 | Owned measurement or diagnostic control source |
| [benchmarks/speed/toolbar_tooltip_notification_probe.cpp](../benchmarks/speed/toolbar_tooltip_notification_probe.cpp) | Added | 6,279 | Owned measurement or diagnostic control source |
| [benchmarks/speed/tooltip_initialization_probe.cpp](../benchmarks/speed/tooltip_initialization_probe.cpp) | Added | 5,440 | Owned measurement or diagnostic control source |
| [benchmarks/speed/udm_ui_comparison.cpp](../benchmarks/speed/udm_ui_comparison.cpp) | Added | 1,330 | Owned measurement or diagnostic control source |
| [benchmarks/speed/unfinished_duplicate_restart_checks.cpp](../benchmarks/speed/unfinished_duplicate_restart_checks.cpp) | Added | 5,359 | Owned measurement or diagnostic control source |
| [browser/README.md](../browser/README.md) | Modified | 31,978 | Browser integration source, manifest or documentation |
| [browser/chromium/background.js](../browser/chromium/background.js) | Modified | 94,148 | Browser integration source, manifest or documentation |
| [browser/chromium/content.js](../browser/chromium/content.js) | Modified | 62,249 | Browser integration source, manifest or documentation |
| [browser/chromium/manifest.json](../browser/chromium/manifest.json) | Modified | 2,251 | Browser integration source, manifest or documentation |
| [browser/chromium/media-receipts.js](../browser/chromium/media-receipts.js) | Modified | 11,170 | Browser integration source, manifest or documentation |
| [browser/chromium/media-recovery.js](../browser/chromium/media-recovery.js) | Modified | 3,118 | Browser integration source, manifest or documentation |
| [browser/chromium/sites.js](../browser/chromium/sites.js) | Modified | 76,477 | Browser integration source, manifest or documentation |
| [browser/firefox/background.js](../browser/firefox/background.js) | Modified | 94,148 | Browser integration source, manifest or documentation |
| [browser/firefox/content.js](../browser/firefox/content.js) | Modified | 62,249 | Browser integration source, manifest or documentation |
| [browser/firefox/manifest.json](../browser/firefox/manifest.json) | Modified | 2,485 | Browser integration source, manifest or documentation |
| [browser/firefox/media-receipts.js](../browser/firefox/media-receipts.js) | Modified | 11,170 | Browser integration source, manifest or documentation |
| [browser/firefox/media-recovery.js](../browser/firefox/media-recovery.js) | Modified | 3,118 | Browser integration source, manifest or documentation |
| [browser/firefox/sites.js](../browser/firefox/sites.js) | Modified | 76,477 | Browser integration source, manifest or documentation |
| [docs/acknowledgement-binding-11.20.md](../docs/acknowledgement-binding-11.20.md) | Added | 7,128 | Implementation, architectural or validation documentation |
| [docs/appearance-startup-attribution-10.99.md](../docs/appearance-startup-attribution-10.99.md) | Added | 9,779 | Implementation, architectural or validation documentation |
| [docs/architecture.md](../docs/architecture.md) | Modified | 138,187 | Implementation, architectural or validation documentation |
| [docs/batch-publication-11.30.md](../docs/batch-publication-11.30.md) | Added | 7,651 | Implementation, architectural or validation documentation |
| [docs/batch-publication-audit-11.22.md](../docs/batch-publication-audit-11.22.md) | Added | 9,924 | Implementation, architectural or validation documentation |
| [docs/browser-restore-worker-10.86.md](../docs/browser-restore-worker-10.86.md) | Added | 4,658 | Implementation, architectural or validation documentation |
| [docs/browser-route-preparation-10.87.md](../docs/browser-route-preparation-10.87.md) | Added | 6,001 | Implementation, architectural or validation documentation |
| [docs/capture-catalog-refresh-10.72.md](../docs/capture-catalog-refresh-10.72.md) | Added | 3,511 | Implementation, architectural or validation documentation |
| [docs/capture-control-outcomes-11.77.md](../docs/capture-control-outcomes-11.77.md) | Added | 6,590 | Implementation, architectural or validation documentation |
| [docs/capture-control-resolution-11.79.md](../docs/capture-control-resolution-11.79.md) | Added | 6,043 | Implementation, architectural or validation documentation |
| [docs/capture-preview-cost-11.78.md](../docs/capture-preview-cost-11.78.md) | Added | 6,989 | Implementation, architectural or validation documentation |
| [docs/capture-review-publication-11.25.md](../docs/capture-review-publication-11.25.md) | Added | 7,608 | Implementation, architectural or validation documentation |
| [docs/capture-review-task-10.92.md](../docs/capture-review-task-10.92.md) | Added | 8,898 | Implementation, architectural or validation documentation |
| [docs/capture-store-publication-11.26.md](../docs/capture-store-publication-11.26.md) | Added | 8,239 | Implementation, architectural or validation documentation |
| [docs/captured-link-review-ownership-10.91.md](../docs/captured-link-review-ownership-10.91.md) | Added | 12,335 | Implementation, architectural or validation documentation |
| [docs/catalog-boundaries-11.67.md](../docs/catalog-boundaries-11.67.md) | Added | 5,563 | Implementation, architectural or validation documentation |
| [docs/catalog-compatibility-11.65.md](../docs/catalog-compatibility-11.65.md) | Added | 5,825 | Implementation, architectural or validation documentation |
| [docs/catalog-directory-lease-11.39.md](../docs/catalog-directory-lease-11.39.md) | Added | 5,599 | Implementation, architectural or validation documentation |
| [docs/catalog-format-11.14.md](../docs/catalog-format-11.14.md) | Added | 10,846 | Implementation, architectural or validation documentation |
| [docs/catalog-origin-11.68.md](../docs/catalog-origin-11.68.md) | Added | 9,217 | Implementation, architectural or validation documentation |
| [docs/catalog-root-owner-11.64.md](../docs/catalog-root-owner-11.64.md) | Added | 7,673 | Implementation, architectural or validation documentation |
| [docs/catalog-unambiguous-11.66.md](../docs/catalog-unambiguous-11.66.md) | Added | 3,626 | Implementation, architectural or validation documentation |
| [docs/category-pixels-10.98.md](../docs/category-pixels-10.98.md) | Added | 5,507 | Implementation, architectural or validation documentation |
| [docs/cli-admission-publication-11.29.md](../docs/cli-admission-publication-11.29.md) | Added | 7,260 | Implementation, architectural or validation documentation |
| [docs/compiler-compaction-10.76.md](../docs/compiler-compaction-10.76.md) | Added | 1,680 | Implementation, architectural or validation documentation |
| [docs/compiler-compaction-10.88.md](../docs/compiler-compaction-10.88.md) | Added | 1,362 | Implementation, architectural or validation documentation |
| [docs/completion-address-read-11.82.md](../docs/completion-address-read-11.82.md) | Added | 5,664 | Implementation, architectural or validation documentation |
| [docs/completion-icon-wake-11.41.md](../docs/completion-icon-wake-11.41.md) | Added | 5,807 | Implementation, architectural or validation documentation |
| [docs/control-publication-11.22.md](../docs/control-publication-11.22.md) | Added | 10,639 | Implementation, architectural or validation documentation |
| [docs/created-restart-generations-11.75.md](../docs/created-restart-generations-11.75.md) | Added | 6,790 | Implementation, architectural or validation documentation |
| [docs/current-finishing-attribution-10.97.md](../docs/current-finishing-attribution-10.97.md) | Added | 8,285 | Implementation, architectural or validation documentation |
| [docs/current-flush-observer-10.72.md](../docs/current-flush-observer-10.72.md) | Added | 9,490 | Implementation, architectural or validation documentation |
| [docs/current-flush-observer-10.79.md](../docs/current-flush-observer-10.79.md) | Added | 6,669 | Implementation, architectural or validation documentation |
| [docs/dash-proxy-observation-10.10.md](../docs/dash-proxy-observation-10.10.md) | Added | 4,924 | Implementation, architectural or validation documentation |
| [docs/dash-resource-transport-10.9.md](../docs/dash-resource-transport-10.9.md) | Modified | 8,691 | Implementation, architectural or validation documentation |
| [docs/desktop-runtime-recovery-11.41.md](../docs/desktop-runtime-recovery-11.41.md) | Added | 6,245 | Implementation, architectural or validation documentation |
| [docs/detached-removal-11.36.md](../docs/detached-removal-11.36.md) | Added | 11,274 | Implementation, architectural or validation documentation |
| [docs/development-compression-20261210.md](../docs/development-compression-20261210.md) | Added | 1,393 | Implementation, architectural or validation documentation |
| [docs/diagnostic-session-10.96.md](../docs/diagnostic-session-10.96.md) | Added | 1,553 | Implementation, architectural or validation documentation |
| [docs/direct-audio-admission-10.81.md](../docs/direct-audio-admission-10.81.md) | Added | 4,167 | Implementation, architectural or validation documentation |
| [docs/download-context-language-10.77.md](../docs/download-context-language-10.77.md) | Added | 4,150 | Implementation, architectural or validation documentation |
| [docs/download-status-language-11.85.md](../docs/download-status-language-11.85.md) | Added | 6,982 | Implementation, architectural or validation documentation |
| [docs/duplicate-choice-persistence-11.9.md](../docs/duplicate-choice-persistence-11.9.md) | Added | 6,125 | Implementation, architectural or validation documentation |
| [docs/duplicate-choice-persistence-architecture-11.8.md](../docs/duplicate-choice-persistence-architecture-11.8.md) | Added | 18,822 | Implementation, architectural or validation documentation |
| [docs/duplicate-decision-retention-11.12.md](../docs/duplicate-decision-retention-11.12.md) | Added | 5,853 | Implementation, architectural or validation documentation |
| [docs/duplicate-removal-plans-11.13.md](../docs/duplicate-removal-plans-11.13.md) | Added | 14,244 | Implementation, architectural or validation documentation |
| [docs/duplicate-replacement-persistence-11.10.md](../docs/duplicate-replacement-persistence-11.10.md) | Added | 8,438 | Implementation, architectural or validation documentation |
| [docs/duplicate-save-publication-11.32.md](../docs/duplicate-save-publication-11.32.md) | Added | 9,891 | Implementation, architectural or validation documentation |
| [docs/duplicate-verification-11.8.md](../docs/duplicate-verification-11.8.md) | Added | 10,984 | Implementation, architectural or validation documentation |
| [docs/enclosing-restart-guards-11.76.md](../docs/enclosing-restart-guards-11.76.md) | Added | 9,169 | Implementation, architectural or validation documentation |
| [docs/exact-control-rows-11.74.md](../docs/exact-control-rows-11.74.md) | Added | 6,030 | Implementation, architectural or validation documentation |
| [docs/existing-cancel-publication-11.35.md](../docs/existing-cancel-publication-11.35.md) | Added | 7,395 | Implementation, architectural or validation documentation |
| [docs/existing-offer-intent-11.21.md](../docs/existing-offer-intent-11.21.md) | Added | 8,772 | Implementation, architectural or validation documentation |
| [docs/existing-receipt-admission-10.85.md](../docs/existing-receipt-admission-10.85.md) | Added | 6,866 | Implementation, architectural or validation documentation |
| [docs/existing-refresh-handoff-architecture-10.84.md](../docs/existing-refresh-handoff-architecture-10.84.md) | Added | 30,712 | Implementation, architectural or validation documentation |
| [docs/fallback-admission-11.33.md](../docs/fallback-admission-11.33.md) | Added | 6,500 | Implementation, architectural or validation documentation |
| [docs/file-info-decision-display-10.70.md](../docs/file-info-decision-display-10.70.md) | Added | 3,147 | Implementation, architectural or validation documentation |
| [docs/file-info-draft-freeze-10.80.md](../docs/file-info-draft-freeze-10.80.md) | Added | 4,545 | Implementation, architectural or validation documentation |
| [docs/file-info-initial-size-11.40.md](../docs/file-info-initial-size-11.40.md) | Added | 5,508 | Implementation, architectural or validation documentation |
| [docs/file-info-pending-admission-architecture.md](../docs/file-info-pending-admission-architecture.md) | Modified | 342,216 | Implementation, architectural or validation documentation |
| [docs/file-info-prefetch-decision-10.71.md](../docs/file-info-prefetch-decision-10.71.md) | Added | 3,409 | Implementation, architectural or validation documentation |
| [docs/fresh-catalog-root-11.69.md](../docs/fresh-catalog-root-11.69.md) | Added | 9,307 | Implementation, architectural or validation documentation |
| [docs/fresh-root-publication-research-11.67.md](../docs/fresh-root-publication-research-11.67.md) | Added | 18,045 | Implementation, architectural or validation documentation |
| [docs/guard-folder-alias-11.53.md](../docs/guard-folder-alias-11.53.md) | Added | 6,241 | Implementation, architectural or validation documentation |
| [docs/guard-ownership-snapshot-11.52.md](../docs/guard-ownership-snapshot-11.52.md) | Added | 7,544 | Implementation, architectural or validation documentation |
| [docs/history-absence-binding-11.43.md](../docs/history-absence-binding-11.43.md) | Added | 4,956 | Implementation, architectural or validation documentation |
| [docs/history-acknowledgement-11.48.md](../docs/history-acknowledgement-11.48.md) | Added | 9,124 | Implementation, architectural or validation documentation |
| [docs/history-cleanup-format-11.44.md](../docs/history-cleanup-format-11.44.md) | Added | 10,200 | Implementation, architectural or validation documentation |
| [docs/history-guard-inspection-11.51.md](../docs/history-guard-inspection-11.51.md) | Added | 8,594 | Implementation, architectural or validation documentation |
| [docs/history-removal-publication-11.42.md](../docs/history-removal-publication-11.42.md) | Added | 4,798 | Implementation, architectural or validation documentation |
| [docs/history-removal-save-11.49.md](../docs/history-removal-save-11.49.md) | Added | 6,436 | Implementation, architectural or validation documentation |
| [docs/history-retirement-11.45.md](../docs/history-retirement-11.45.md) | Added | 6,504 | Implementation, architectural or validation documentation |
| [docs/history-retirement-detached-11.46.md](../docs/history-retirement-detached-11.46.md) | Added | 7,117 | Implementation, architectural or validation documentation |
| [docs/history-selection-11.47.md](../docs/history-selection-11.47.md) | Added | 9,052 | Implementation, architectural or validation documentation |
| [docs/http-tail-retirement-10.69.md](../docs/http-tail-retirement-10.69.md) | Added | 5,271 | Implementation, architectural or validation documentation |
| [docs/http-user-agent-10.10.md](../docs/http-user-agent-10.10.md) | Added | 5,922 | Implementation, architectural or validation documentation |
| [docs/idm-parity-architecture-plan.md](../docs/idm-parity-architecture-plan.md) | Modified | 178,018 | Implementation, architectural or validation documentation |
| [docs/idm-parity-execution-plan-20261107.md](../docs/idm-parity-execution-plan-20261107.md) | Modified | 413,643 | Implementation, architectural or validation documentation |
| [docs/lazy-toolbar-tooltip-11.0.md](../docs/lazy-toolbar-tooltip-11.0.md) | Added | 9,703 | Implementation, architectural or validation documentation |
| [docs/legacy-capture-admission-11.4.md](../docs/legacy-capture-admission-11.4.md) | Added | 8,552 | Implementation, architectural or validation documentation |
| [docs/legacy-existing-capture-11.5.md](../docs/legacy-existing-capture-11.5.md) | Added | 7,131 | Implementation, architectural or validation documentation |
| [docs/legacy-refresh-admission-architecture-11.5.md](../docs/legacy-refresh-admission-architecture-11.5.md) | Added | 14,319 | Implementation, architectural or validation documentation |
| [docs/legacy-refresh-capture-11.6.md](../docs/legacy-refresh-capture-11.6.md) | Added | 9,216 | Implementation, architectural or validation documentation |
| [docs/listed-folder-10.12.md](../docs/listed-folder-10.12.md) | Added | 5,023 | Implementation, architectural or validation documentation |
| [docs/listed-folder-lifecycle-10.12.md](../docs/listed-folder-lifecycle-10.12.md) | Added | 2,962 | Implementation, architectural or validation documentation |
| [docs/listed-open-10.13.md](../docs/listed-open-10.13.md) | Added | 5,205 | Implementation, architectural or validation documentation |
| [docs/listed-open-fast-10.15.md](../docs/listed-open-fast-10.15.md) | Added | 5,506 | Implementation, architectural or validation documentation |
| [docs/listed-open-invalid-queue-10.15.md](../docs/listed-open-invalid-queue-10.15.md) | Added | 3,941 | Implementation, architectural or validation documentation |
| [docs/listed-open-queue-10.14.md](../docs/listed-open-queue-10.14.md) | Added | 4,841 | Implementation, architectural or validation documentation |
| [docs/localization-10.74.md](../docs/localization-10.74.md) | Added | 6,025 | Implementation, architectural or validation documentation |
| [docs/main-shell-language-10.75.md](../docs/main-shell-language-10.75.md) | Added | 5,744 | Implementation, architectural or validation documentation |
| [docs/media-receipt-cleanup-10.82.md](../docs/media-receipt-cleanup-10.82.md) | Added | 4,446 | Implementation, architectural or validation documentation |
| [docs/media-refresh-crash-10.91.md](../docs/media-refresh-crash-10.91.md) | Added | 7,433 | Implementation, architectural or validation documentation |
| [docs/media-refresh-proposal-10.90.md](../docs/media-refresh-proposal-10.90.md) | Added | 7,517 | Implementation, architectural or validation documentation |
| [docs/menu-language-audit-11.84.md](../docs/menu-language-audit-11.84.md) | Added | 7,474 | Implementation, architectural or validation documentation |
| [docs/move-journal-owner-11.54.md](../docs/move-journal-owner-11.54.md) | Added | 7,053 | Implementation, architectural or validation documentation |
| [docs/new-download-publication-11.27.md](../docs/new-download-publication-11.27.md) | Added | 6,842 | Implementation, architectural or validation documentation |
| [docs/next-major-release.md](../docs/next-major-release.md) | Modified | 510,460 | Implementation, architectural or validation documentation |
| [docs/original-response-resume-11.1.md](../docs/original-response-resume-11.1.md) | Added | 5,514 | Implementation, architectural or validation documentation |
| [docs/parity-current-10.69.md](../docs/parity-current-10.69.md) | Added | 33,597 | Implementation, architectural or validation documentation |
| [docs/parity-inventory-11.83.json](../docs/parity-inventory-11.83.json) | Added | 95,731 | Implementation, architectural or validation documentation |
| [docs/pending-duplicate-recovery-11.37.md](../docs/pending-duplicate-recovery-11.37.md) | Added | 9,610 | Implementation, architectural or validation documentation |
| [docs/pending-file-info-details-11.83.md](../docs/pending-file-info-details-11.83.md) | Added | 5,293 | Implementation, architectural or validation documentation |
| [docs/pending-media-refresh-10.91.md](../docs/pending-media-refresh-10.91.md) | Added | 10,009 | Implementation, architectural or validation documentation |
| [docs/pending-refresh-10.89.md](../docs/pending-refresh-10.89.md) | Added | 5,680 | Implementation, architectural or validation documentation |
| [docs/prepared-get-admission-10.83.md](../docs/prepared-get-admission-10.83.md) | Added | 5,590 | Implementation, architectural or validation documentation |
| [docs/prepared-post-admission-10.84.md](../docs/prepared-post-admission-10.84.md) | Added | 4,722 | Implementation, architectural or validation documentation |
| [docs/progress-captions-11.87.md](../docs/progress-captions-11.87.md) | Added | 6,703 | Implementation, architectural or validation documentation |
| [docs/progress-diagnostics-11.89.md](../docs/progress-diagnostics-11.89.md) | Added | 3,884 | Implementation, architectural or validation documentation |
| [docs/progress-status-language-11.86.md](../docs/progress-status-language-11.86.md) | Added | 6,937 | Implementation, architectural or validation documentation |
| [docs/progress-values-11.88.md](../docs/progress-values-11.88.md) | Added | 6,988 | Implementation, architectural or validation documentation |
| [docs/project-publication-11.23.md](../docs/project-publication-11.23.md) | Added | 7,519 | Implementation, architectural or validation documentation |
| [docs/proxy-auth-interruption-10.11.md](../docs/proxy-auth-interruption-10.11.md) | Added | 3,454 | Implementation, architectural or validation documentation |
| [docs/proxy-auth-reuse-10.11.md](../docs/proxy-auth-reuse-10.11.md) | Added | 8,124 | Implementation, architectural or validation documentation |
| [docs/queue-menu-language-10.76.md](../docs/queue-menu-language-10.76.md) | Added | 4,659 | Implementation, architectural or validation documentation |
| [docs/reference-ui-audit-11.83.md](../docs/reference-ui-audit-11.83.md) | Added | 10,772 | Implementation, architectural or validation documentation |
| [docs/refresh-crash-qualification-10.88.md](../docs/refresh-crash-qualification-10.88.md) | Added | 4,370 | Implementation, architectural or validation documentation |
| [docs/refresh-proposal-admission-10.88.md](../docs/refresh-proposal-admission-10.88.md) | Added | 7,091 | Implementation, architectural or validation documentation |
| [docs/removal-acknowledgement-11.19.md](../docs/removal-acknowledgement-11.19.md) | Added | 9,060 | Implementation, architectural or validation documentation |
| [docs/removal-persistence-11.16.md](../docs/removal-persistence-11.16.md) | Added | 12,637 | Implementation, architectural or validation documentation |
| [docs/removal-preferences-11.50.md](../docs/removal-preferences-11.50.md) | Added | 7,114 | Implementation, architectural or validation documentation |
| [docs/removal-validation-11.15.md](../docs/removal-validation-11.15.md) | Added | 7,646 | Implementation, architectural or validation documentation |
| [docs/replacement-automatic-refresh-11.3.md](../docs/replacement-automatic-refresh-11.3.md) | Added | 7,780 | Implementation, architectural or validation documentation |
| [docs/replacement-review-refresh-10.97.md](../docs/replacement-review-refresh-10.97.md) | Added | 2,976 | Implementation, architectural or validation documentation |
| [docs/response-reservation-11.24.md](../docs/response-reservation-11.24.md) | Added | 6,542 | Implementation, architectural or validation documentation |
| [docs/restart-acceptance-catalog-binding-plan-11.70.md](../docs/restart-acceptance-catalog-binding-plan-11.70.md) | Added | 18,301 | Implementation, architectural or validation documentation |
| [docs/restart-ancestry-11.60.md](../docs/restart-ancestry-11.60.md) | Added | 5,224 | Implementation, architectural or validation documentation |
| [docs/restart-anchor-11.90.md](../docs/restart-anchor-11.90.md) | Added | 6,731 | Implementation, architectural or validation documentation |
| [docs/restart-caller-audit-11.89.md](../docs/restart-caller-audit-11.89.md) | Added | 8,918 | Implementation, architectural or validation documentation |
| [docs/restart-chain-cleanup-11.31.md](../docs/restart-chain-cleanup-11.31.md) | Added | 9,305 | Implementation, architectural or validation documentation |
| [docs/restart-committed-11.62.md](../docs/restart-committed-11.62.md) | Added | 6,115 | Implementation, architectural or validation documentation |
| [docs/restart-decision-11.91.md](../docs/restart-decision-11.91.md) | Added | 8,264 | Implementation, architectural or validation documentation |
| [docs/restart-descriptors-11.72.md](../docs/restart-descriptors-11.72.md) | Added | 8,866 | Implementation, architectural or validation documentation |
| [docs/restart-discovery-11.58.md](../docs/restart-discovery-11.58.md) | Added | 8,405 | Implementation, architectural or validation documentation |
| [docs/restart-draft-creation-11.73.md](../docs/restart-draft-creation-11.73.md) | Added | 4,863 | Implementation, architectural or validation documentation |
| [docs/restart-input-image-11.57.md](../docs/restart-input-image-11.57.md) | Added | 8,238 | Implementation, architectural or validation documentation |
| [docs/restart-lifetime-11.56.md](../docs/restart-lifetime-11.56.md) | Added | 7,010 | Implementation, architectural or validation documentation |
| [docs/restart-live-protection-11.55.md](../docs/restart-live-protection-11.55.md) | Added | 6,973 | Implementation, architectural or validation documentation |
| [docs/restart-marker-authority-plan-11.63.md](../docs/restart-marker-authority-plan-11.63.md) | Added | 19,036 | Implementation, architectural or validation documentation |
| [docs/restart-owner-refusal-11.81.md](../docs/restart-owner-refusal-11.81.md) | Added | 4,629 | Implementation, architectural or validation documentation |
| [docs/restart-preview-11.59.md](../docs/restart-preview-11.59.md) | Added | 3,637 | Implementation, architectural or validation documentation |
| [docs/restart-records-11.70.md](../docs/restart-records-11.70.md) | Added | 5,731 | Implementation, architectural or validation documentation |
| [docs/restart-recovery-detachment-plan-11.55.md](../docs/restart-recovery-detachment-plan-11.55.md) | Added | 19,862 | Implementation, architectural or validation documentation |
| [docs/restart-rejected-11.61.md](../docs/restart-rejected-11.61.md) | Added | 5,924 | Implementation, architectural or validation documentation |
| [docs/restart-unavailable-11.63.md](../docs/restart-unavailable-11.63.md) | Added | 5,487 | Implementation, architectural or validation documentation |
| [docs/retirement-files-11.18.md](../docs/retirement-files-11.18.md) | Added | 8,542 | Implementation, architectural or validation documentation |
| [docs/retiring-capture-11.17.md](../docs/retiring-capture-11.17.md) | Added | 9,731 | Implementation, architectural or validation documentation |
| [docs/review-discard-persistence-10.93.md](../docs/review-discard-persistence-10.93.md) | Added | 5,958 | Implementation, architectural or validation documentation |
| [docs/review-new-persistence-10.94.md](../docs/review-new-persistence-10.94.md) | Added | 8,899 | Implementation, architectural or validation documentation |
| [docs/review-refresh-persistence-10.95.md](../docs/review-refresh-persistence-10.95.md) | Added | 9,907 | Implementation, architectural or validation documentation |
| [docs/review-retention-11.7.md](../docs/review-retention-11.7.md) | Added | 9,564 | Implementation, architectural or validation documentation |
| [docs/root-control-publication-11.71.md](../docs/root-control-publication-11.71.md) | Added | 7,056 | Implementation, architectural or validation documentation |
| [docs/root-position-11.92.md](../docs/root-position-11.92.md) | Added | 5,800 | Implementation, architectural or validation documentation |
| [docs/scheduled-admission-publication-11.28.md](../docs/scheduled-admission-publication-11.28.md) | Added | 5,861 | Implementation, architectural or validation documentation |
| [docs/staged-post-body-retention-11.11.md](../docs/staged-post-body-retention-11.11.md) | Added | 7,045 | Implementation, architectural or validation documentation |
| [docs/stopped-file-info-response-11.2.md](../docs/stopped-file-info-response-11.2.md) | Added | 5,480 | Implementation, architectural or validation documentation |
| [docs/synchronization-publication-11.34.md](../docs/synchronization-publication-11.34.md) | Added | 7,403 | Implementation, architectural or validation documentation |
| [docs/synchronization-restart-guards-11.80.md](../docs/synchronization-restart-guards-11.80.md) | Added | 5,871 | Implementation, architectural or validation documentation |
| [docs/synchronization-result-11.38.md](../docs/synchronization-result-11.38.md) | Added | 3,621 | Implementation, architectural or validation documentation |
| [docs/temporary-open-retry-10.96.md](../docs/temporary-open-retry-10.96.md) | Added | 8,739 | Implementation, architectural or validation documentation |
| [docs/tip-ui-10.73.md](../docs/tip-ui-10.73.md) | Added | 2,870 | Implementation, architectural or validation documentation |
| [docs/toolbar-catalog-10.79.md](../docs/toolbar-catalog-10.79.md) | Added | 4,537 | Implementation, architectural or validation documentation |
| [docs/toolbar-skin-read-11.84.md](../docs/toolbar-skin-read-11.84.md) | Added | 5,319 | Implementation, architectural or validation documentation |
| [docs/tray-menu-reader-10.78.md](../docs/tray-menu-reader-10.78.md) | Added | 4,669 | Implementation, architectural or validation documentation |
| [docs/tray-registration-10.99.md](../docs/tray-registration-10.99.md) | Added | 5,786 | Implementation, architectural or validation documentation |
| [docs/ui-parity-observation-10.9.md](../docs/ui-parity-observation-10.9.md) | Added | 4,866 | Implementation, architectural or validation documentation |
| [docs/validation/acknowledgement-binding-11.20/results.json](../docs/validation/acknowledgement-binding-11.20/results.json) | Added | 1,529,697 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/appearance-startup-attribution-10.99/results.json](../docs/validation/appearance-startup-attribution-10.99/results.json) | Added | 662,245 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/batch-publication-11.30/results.json](../docs/validation/batch-publication-11.30/results.json) | Added | 793,219 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/batch-publication-audit-11.22/source-inventory.json](../docs/validation/batch-publication-audit-11.22/source-inventory.json) | Added | 18,901 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/browser-restore-worker-10.86/results.json](../docs/validation/browser-restore-worker-10.86/results.json) | Added | 25,065 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/browser-route-preparation-10.87/results.json](../docs/validation/browser-route-preparation-10.87/results.json) | Added | 38,078 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/capture-catalog-refresh-10.72/results.json](../docs/validation/capture-catalog-refresh-10.72/results.json) | Added | 16,579 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/capture-control-outcomes-11.77/results.json](../docs/validation/capture-control-outcomes-11.77/results.json) | Added | 2,980,192 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/capture-control-resolution-11.79/results.json](../docs/validation/capture-control-resolution-11.79/results.json) | Added | 3,113,298 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/capture-preview-cost-11.78/results.json](../docs/validation/capture-preview-cost-11.78/results.json) | Added | 3,052,987 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/capture-review-blocking-10.91/results.json](../docs/validation/capture-review-blocking-10.91/results.json) | Added | 2,933 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/capture-review-publication-11.25/results.json](../docs/validation/capture-review-publication-11.25/results.json) | Added | 1,516,912 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/capture-review-task-10.92/results.json](../docs/validation/capture-review-task-10.92/results.json) | Added | 199,860 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/capture-store-publication-11.26/results.json](../docs/validation/capture-store-publication-11.26/results.json) | Added | 1,690,465 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/catalog-boundaries-11.67/results.json](../docs/validation/catalog-boundaries-11.67/results.json) | Added | 2,242,822 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/catalog-compatibility-11.65/results.json](../docs/validation/catalog-compatibility-11.65/results.json) | Added | 1,904,957 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/catalog-directory-lease-11.39/results.json](../docs/validation/catalog-directory-lease-11.39/results.json) | Added | 422,315 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/catalog-format-11.14/results.json](../docs/validation/catalog-format-11.14/results.json) | Added | 1,165,112 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/catalog-origin-11.68/results.json](../docs/validation/catalog-origin-11.68/results.json) | Added | 2,288,521 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/catalog-root-owner-11.64/results.json](../docs/validation/catalog-root-owner-11.64/results.json) | Added | 2,131,131 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/catalog-unambiguous-11.66/results.json](../docs/validation/catalog-unambiguous-11.66/results.json) | Added | 1,917,008 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/category-pixels-10.98/results.json](../docs/validation/category-pixels-10.98/results.json) | Added | 153,831 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/cli-admission-publication-11.29/results.json](../docs/validation/cli-admission-publication-11.29/results.json) | Added | 678,316 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/compiler-compaction-10.76/results.json](../docs/validation/compiler-compaction-10.76/results.json) | Added | 13,878 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/compiler-compaction-10.88/results.json](../docs/validation/compiler-compaction-10.88/results.json) | Added | 11,789 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/compiler-compaction-10.94/results.json](../docs/validation/compiler-compaction-10.94/results.json) | Added | 1,039 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/compiler-compaction-10.96/results.json](../docs/validation/compiler-compaction-10.96/results.json) | Added | 719 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/completion-address-read-11.82/results.json](../docs/validation/completion-address-read-11.82/results.json) | Added | 961,293 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/completion-icon-wake-11.41/results.json](../docs/validation/completion-icon-wake-11.41/results.json) | Added | 493,932 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/control-publication-11.22/results.json](../docs/validation/control-publication-11.22/results.json) | Added | 802,195 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/created-restart-generations-11.75/results.json](../docs/validation/created-restart-generations-11.75/results.json) | Added | 1,878,159 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/current-finishing-attribution-10.97/results.json](../docs/validation/current-finishing-attribution-10.97/results.json) | Added | 94,421 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/current-flush-observer-10.72/results.json](../docs/validation/current-flush-observer-10.72/results.json) | Added | 12,991 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/current-flush-observer-10.79/results.json](../docs/validation/current-flush-observer-10.79/results.json) | Added | 11,133 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/current-flush-preflight-10.72/results.json](../docs/validation/current-flush-preflight-10.72/results.json) | Added | 3,087 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/DashMetadataTransportTests.json](../docs/validation/dash-resource-transport-10.9/DashMetadataTransportTests.json) | Added | 2,652 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/DashPendingVersionTests.json](../docs/validation/dash-resource-transport-10.9/DashPendingVersionTests.json) | Added | 2,338 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/DashResourceTransportTests.json](../docs/validation/dash-resource-transport-10.9/DashResourceTransportTests.json) | Added | 2,665 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/GaplessAacTailTests.json](../docs/validation/dash-resource-transport-10.9/GaplessAacTailTests.json) | Added | 2,185 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/HttpAdmissionTests.json](../docs/validation/dash-resource-transport-10.9/HttpAdmissionTests.json) | Added | 12,048 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/HttpGzipDecoderTests.json](../docs/validation/dash-resource-transport-10.9/HttpGzipDecoderTests.json) | Added | 1,448 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/HttpReadReservationTests.json](../docs/validation/dash-resource-transport-10.9/HttpReadReservationTests.json) | Added | 1,730 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/HttpRouteRetentionTests.json](../docs/validation/dash-resource-transport-10.9/HttpRouteRetentionTests.json) | Added | 1,125 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/RetiredDashBoundaryTests.json](../docs/validation/dash-resource-transport-10.9/RetiredDashBoundaryTests.json) | Added | 4,593 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/alias-build.json](../docs/validation/dash-resource-transport-10.9/alias-build.json) | Added | 359 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/build.json](../docs/validation/dash-resource-transport-10.9/build.json) | Added | 122,489 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/caption-qualification.json](../docs/validation/dash-resource-transport-10.9/caption-qualification.json) | Added | 1,976 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/caption-results.json](../docs/validation/dash-resource-transport-10.9/caption-results.json) | Added | 7,889 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/compile-Bridge.log](../docs/validation/dash-resource-transport-10.9/compile-Bridge.log) | Added | 895 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/compile-Transfer.log](../docs/validation/dash-resource-transport-10.9/compile-Transfer.log) | Added | 964 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/connections-qualification.json](../docs/validation/dash-resource-transport-10.9/connections-qualification.json) | Added | 1,142 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/connections-requests.json](../docs/validation/dash-resource-transport-10.9/connections-requests.json) | Added | 5,840 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/continuous-case-results.json](../docs/validation/dash-resource-transport-10.9/continuous-case-results.json) | Added | 189,783 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/continuous-qualification.json](../docs/validation/dash-resource-transport-10.9/continuous-qualification.json) | Added | 261 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/continuous-terminal.json](../docs/validation/dash-resource-transport-10.9/continuous-terminal.json) | Added | 1,835 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/continuous.log](../docs/validation/dash-resource-transport-10.9/continuous.log) | Added | 2,801 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/crash-qualification.json](../docs/validation/dash-resource-transport-10.9/crash-qualification.json) | Added | 2,153 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/curl-connections-qualification.json](../docs/validation/dash-resource-transport-10.9/curl-connections-qualification.json) | Added | 760 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/curl-connections-requests.json](../docs/validation/dash-resource-transport-10.9/curl-connections-requests.json) | Added | 1,700 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/desktop-reference-observation.json](../docs/validation/dash-resource-transport-10.9/desktop-reference-observation.json) | Added | 720 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/direct-qualification.json](../docs/validation/dash-resource-transport-10.9/direct-qualification.json) | Added | 1,976 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/direct-results.json](../docs/validation/dash-resource-transport-10.9/direct-results.json) | Added | 8,759 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/freshness-clock-qualification.json](../docs/validation/dash-resource-transport-10.9/freshness-clock-qualification.json) | Added | 226 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/freshness-qualification.json](../docs/validation/dash-resource-transport-10.9/freshness-qualification.json) | Added | 140 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/frozen-connections-qualification.json](../docs/validation/dash-resource-transport-10.9/frozen-connections-qualification.json) | Added | 1,141 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/frozen-connections-requests.json](../docs/validation/dash-resource-transport-10.9/frozen-connections-requests.json) | Added | 5,840 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/frozen-curl-connections-qualification.json](../docs/validation/dash-resource-transport-10.9/frozen-curl-connections-qualification.json) | Added | 759 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/frozen-parallel-qualification.json](../docs/validation/dash-resource-transport-10.9/frozen-parallel-qualification.json) | Added | 5,395 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/host-protection.json](../docs/validation/dash-resource-transport-10.9/host-protection.json) | Added | 1,656 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/http-unit-build.json](../docs/validation/dash-resource-transport-10.9/http-unit-build.json) | Added | 805 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/identity-actor-results.json](../docs/validation/dash-resource-transport-10.9/identity-actor-results.json) | Added | 6,077 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/identity-qualification.json](../docs/validation/dash-resource-transport-10.9/identity-qualification.json) | Added | 372 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/identity-requests.json](../docs/validation/dash-resource-transport-10.9/identity-requests.json) | Added | 3,429 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/initial-parallel-fixture-error.json](../docs/validation/dash-resource-transport-10.9/initial-parallel-fixture-error.json) | Added | 258 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/initial-parallel-resource-link-failure.log](../docs/validation/dash-resource-transport-10.9/initial-parallel-resource-link-failure.log) | Added | 293 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/initial-resource-cancellation-link-failure.log](../docs/validation/dash-resource-transport-10.9/initial-resource-cancellation-link-failure.log) | Added | 118 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/initialization-alias-qualification.json](../docs/validation/dash-resource-transport-10.9/initialization-alias-qualification.json) | Added | 1,133 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/manifest.json](../docs/validation/dash-resource-transport-10.9/manifest.json) | Added | 16,049 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/media-runtime-source-pins.json](../docs/validation/dash-resource-transport-10.9/media-runtime-source-pins.json) | Added | 437 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/metadata-cancellation-qualification.json](../docs/validation/dash-resource-transport-10.9/metadata-cancellation-qualification.json) | Added | 405 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/metadata-runtime-source-pins.json](../docs/validation/dash-resource-transport-10.9/metadata-runtime-source-pins.json) | Added | 593 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/metadata-wire-qualification.json](../docs/validation/dash-resource-transport-10.9/metadata-wire-qualification.json) | Added | 1,327 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/metadata-wire-requests.json](../docs/validation/dash-resource-transport-10.9/metadata-wire-requests.json) | Added | 2,188 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/parallel-qualification.json](../docs/validation/dash-resource-transport-10.9/parallel-qualification.json) | Added | 5,394 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/parallel-requests.json](../docs/validation/dash-resource-transport-10.9/parallel-requests.json) | Added | 9,015 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/post-requests.json](../docs/validation/dash-resource-transport-10.9/post-requests.json) | Added | 3,007 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/post-results.json](../docs/validation/dash-resource-transport-10.9/post-results.json) | Added | 6,759 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/post.log](../docs/validation/dash-resource-transport-10.9/post.log) | Added | 108 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/raw-runtime-source-pins.json](../docs/validation/dash-resource-transport-10.9/raw-runtime-source-pins.json) | Added | 884 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/resource-cancellation-build.json](../docs/validation/dash-resource-transport-10.9/resource-cancellation-build.json) | Added | 359 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/resource-cancellation-qualification.json](../docs/validation/dash-resource-transport-10.9/resource-cancellation-qualification.json) | Added | 1,331 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/resource-cancellation-requests.json](../docs/validation/dash-resource-transport-10.9/resource-cancellation-requests.json) | Added | 60 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/segment-alias-current.json](../docs/validation/dash-resource-transport-10.9/segment-alias-current.json) | Added | 527 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/single-pass-qualification.json](../docs/validation/dash-resource-transport-10.9/single-pass-qualification.json) | Added | 36,633 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-provenance.json](../docs/validation/dash-resource-transport-10.9/source-provenance.json) | Added | 7,549 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/benchmarks__speed__dash_parallel_admission_workflow.cpp.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/benchmarks__speed__dash_parallel_admission_workflow.cpp.txt) | Added | 3,966 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/benchmarks__speed__dash_resource_cancellation.cpp.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/benchmarks__speed__dash_resource_cancellation.cpp.txt) | Added | 3,532 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/benchmarks__speed__http_identity_workflow.cpp.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/benchmarks__speed__http_identity_workflow.cpp.txt) | Added | 2,623 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/browser__chromium__manifest.json.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/browser__chromium__manifest.json.txt) | Added | 2,251 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/browser__firefox__manifest.json.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/browser__firefox__manifest.json.txt) | Added | 2,485 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/build-alias.py.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/build-alias.py.txt) | Added | 1,412 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/build-cancellation.py.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/build-cancellation.py.txt) | Added | 1,417 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/build-extra.py.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/build-extra.py.txt) | Added | 235 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/build-http-units.py.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/build-http-units.py.txt) | Added | 1,406 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/build.py.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/build.py.txt) | Added | 6,637 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/export.py.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/export.py.txt) | Added | 7,967 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/frozen-10.8-DashManifest.cpp.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/frozen-10.8-DashManifest.cpp.txt) | Added | 209,832 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/frozen-10.8-LiveDash.hpp.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/frozen-10.8-LiveDash.hpp.txt) | Added | 46,136 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/frozen-10.8-Transfer.cpp.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/frozen-10.8-Transfer.cpp.txt) | Added | 210,454 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/link-cancellation.py.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/link-cancellation.py.txt) | Added | 1,389 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/media-validation.py.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/media-validation.py.txt) | Added | 1,943 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/metadata-validation.py.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/metadata-validation.py.txt) | Added | 1,455 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/native__DashManifest.cpp.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/native__DashManifest.cpp.txt) | Added | 212,235 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/native__DashResourceTransport.hpp.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/native__DashResourceTransport.hpp.txt) | Added | 1,806 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/native__DashResourceTransportTests.cpp.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/native__DashResourceTransportTests.cpp.txt) | Added | 5,513 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/native__HttpRouteRetention.hpp.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/native__HttpRouteRetention.hpp.txt) | Added | 620 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/native__HttpRouteRetentionTests.cpp.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/native__HttpRouteRetentionTests.cpp.txt) | Added | 2,639 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/native__LiveDash.hpp.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/native__LiveDash.hpp.txt) | Added | 46,222 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/native__Transfer.cpp.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/native__Transfer.cpp.txt) | Added | 210,557 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/native__Version.hpp.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/native__Version.hpp.txt) | Added | 122 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/native__backend-tests.json.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/native__backend-tests.json.txt) | Added | 14,195 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/raw-validation.py.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/raw-validation.py.txt) | Added | 2,263 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/tests__dash-parallel-admission.native-live.py.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/tests__dash-parallel-admission.native-live.py.txt) | Added | 9,543 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/tests__dash-resource-cancellation.native-live.py.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/tests__dash-resource-cancellation.native-live.py.txt) | Added | 3,152 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/tests__dash-resource-connections.native-live.py.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/tests__dash-resource-connections.native-live.py.txt) | Added | 4,504 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/tests__dash-resource-curl-connections.native-live.py.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/tests__dash-resource-curl-connections.native-live.py.txt) | Added | 4,018 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/tests__http-identity.native-live.py.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/tests__http-identity.native-live.py.txt) | Added | 3,277 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/source-snapshot/verify.py.txt](../docs/validation/dash-resource-transport-10.9/source-snapshot/verify.py.txt) | Added | 11,623 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/dash-resource-transport-10.9/verification.json](../docs/validation/dash-resource-transport-10.9/verification.json) | Added | 4,062 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/desktop-runtime-recovery-11.41/results.json](../docs/validation/desktop-runtime-recovery-11.41/results.json) | Added | 4,603 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/detached-removal-11.36/results.json](../docs/validation/detached-removal-11.36/results.json) | Added | 1,106,720 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/development-compression-20261210/results.json](../docs/validation/development-compression-20261210/results.json) | Added | 1,384 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/diagnostic-session-10.96/fixture-af1bef00-cleanup.json](../docs/validation/diagnostic-session-10.96/fixture-af1bef00-cleanup.json) | Added | 171 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/diagnostic-session-10.96/fixture-af1bef00-inventory-validation.json](../docs/validation/diagnostic-session-10.96/fixture-af1bef00-inventory-validation.json) | Added | 226 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/diagnostic-session-10.96/fixture-af1bef00-native.json](../docs/validation/diagnostic-session-10.96/fixture-af1bef00-native.json) | Added | 399 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/diagnostic-session-10.96/fixture-af1bef00-prefix-validation.json](../docs/validation/diagnostic-session-10.96/fixture-af1bef00-prefix-validation.json) | Added | 3,793 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/diagnostic-session-10.96/fixture-af1bef00-trace.json](../docs/validation/diagnostic-session-10.96/fixture-af1bef00-trace.json) | Added | 21,159 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/diagnostic-session-10.96/fixture-af1bef00-validation.json](../docs/validation/diagnostic-session-10.96/fixture-af1bef00-validation.json) | Added | 377 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/diagnostic-session-10.96/session.json](../docs/validation/diagnostic-session-10.96/session.json) | Added | 994 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/direct-audio-admission-10.81/results.json](../docs/validation/direct-audio-admission-10.81/results.json) | Added | 711,728 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/download-context-language-10.77/results.json](../docs/validation/download-context-language-10.77/results.json) | Added | 678,076 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/download-status-language-11.85/results.json](../docs/validation/download-status-language-11.85/results.json) | Added | 753,032 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/duplicate-choice-persistence-11.8/results.json](../docs/validation/duplicate-choice-persistence-11.8/results.json) | Added | 140,805 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/duplicate-choice-persistence-11.9/results.json](../docs/validation/duplicate-choice-persistence-11.9/results.json) | Added | 520,240 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/duplicate-decision-retention-11.12/compression.json](../docs/validation/duplicate-decision-retention-11.12/compression.json) | Added | 9,754 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/duplicate-decision-retention-11.12/results.json](../docs/validation/duplicate-decision-retention-11.12/results.json) | Added | 466,597 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/duplicate-removal-plans-11.13/compression.json](../docs/validation/duplicate-removal-plans-11.13/compression.json) | Added | 28,463 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/duplicate-removal-plans-11.13/results.json](../docs/validation/duplicate-removal-plans-11.13/results.json) | Added | 771,900 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/duplicate-replacement-persistence-11.10/results.json](../docs/validation/duplicate-replacement-persistence-11.10/results.json) | Added | 574,767 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/duplicate-save-publication-11.32/results.json](../docs/validation/duplicate-save-publication-11.32/results.json) | Added | 868,415 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/duplicate-verification-11.8/results.json](../docs/validation/duplicate-verification-11.8/results.json) | Added | 393,909 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/enclosing-restart-guards-11.76/results.json](../docs/validation/enclosing-restart-guards-11.76/results.json) | Added | 3,185,673 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/exact-control-rows-11.74/results.json](../docs/validation/exact-control-rows-11.74/results.json) | Added | 1,230,881 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/existing-cancel-publication-11.35/results.json](../docs/validation/existing-cancel-publication-11.35/results.json) | Added | 1,017,234 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/existing-offer-intent-11.21/results.json](../docs/validation/existing-offer-intent-11.21/results.json) | Added | 455,007 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/existing-receipt-admission-10.85/results.json](../docs/validation/existing-receipt-admission-10.85/results.json) | Added | 186,361 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/existing-refresh-audit-10.84/results.json](../docs/validation/existing-refresh-audit-10.84/results.json) | Added | 2,712 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/fallback-admission-11.33/results.json](../docs/validation/fallback-admission-11.33/results.json) | Added | 975,985 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/file-info-decision-display-10.70/results.json](../docs/validation/file-info-decision-display-10.70/results.json) | Added | 2,826 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/file-info-draft-freeze-10.80/results.json](../docs/validation/file-info-draft-freeze-10.80/results.json) | Added | 729,710 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/file-info-initial-size-11.40/results.json](../docs/validation/file-info-initial-size-11.40/results.json) | Added | 738,171 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/file-info-prefetch-decision-10.71/results.json](../docs/validation/file-info-prefetch-decision-10.71/results.json) | Added | 4,918 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/fresh-catalog-root-11.69/results.json](../docs/validation/fresh-catalog-root-11.69/results.json) | Added | 2,422,847 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/fresh-root-publication-research-11.67/results.json](../docs/validation/fresh-root-publication-research-11.67/results.json) | Added | 32,123 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/git-push-11.92/browser-checks.json](../docs/validation/git-push-11.92/browser-checks.json) | Added | 786 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/git-push-11.92/disk-space.json](../docs/validation/git-push-11.92/disk-space.json) | Added | 1,642 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/guard-folder-alias-11.53/results.json](../docs/validation/guard-folder-alias-11.53/results.json) | Added | 2,428,288 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/guard-ownership-snapshot-11.52/results.json](../docs/validation/guard-ownership-snapshot-11.52/results.json) | Added | 2,333,848 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/history-absence-binding-11.43/results.json](../docs/validation/history-absence-binding-11.43/results.json) | Added | 1,333,889 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/history-acknowledgement-11.48/results.json](../docs/validation/history-acknowledgement-11.48/results.json) | Added | 1,995,315 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/history-cleanup-format-11.44/results.json](../docs/validation/history-cleanup-format-11.44/results.json) | Added | 569,088 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/history-guard-inspection-11.51/results.json](../docs/validation/history-guard-inspection-11.51/results.json) | Added | 2,236,938 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/history-removal-publication-11.42/results.json](../docs/validation/history-removal-publication-11.42/results.json) | Added | 660,314 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/history-removal-save-11.49/results.json](../docs/validation/history-removal-save-11.49/results.json) | Added | 2,063,504 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/history-retirement-11.45/results.json](../docs/validation/history-retirement-11.45/results.json) | Added | 1,436,480 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/history-retirement-detached-11.46/results.json](../docs/validation/history-retirement-detached-11.46/results.json) | Added | 1,399,765 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/history-selection-11.47/results.json](../docs/validation/history-selection-11.47/results.json) | Added | 1,597,271 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-tail-retirement-10.69/current-plan-review.json](../docs/validation/http-tail-retirement-10.69/current-plan-review.json) | Added | 848 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-tail-retirement-10.69/results.json](../docs/validation/http-tail-retirement-10.69/results.json) | Added | 9,848 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/Udm.BrowserIdentityChecks.log](../docs/validation/http-user-agent-10.10/Udm.BrowserIdentityChecks.log) | Added | 29 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/alias-build.json](../docs/validation/http-user-agent-10.10/alias-build.json) | Added | 371 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/anonymous-qualified-final/qualification.json](../docs/validation/http-user-agent-10.10/anonymous-qualified-final/qualification.json) | Added | 1,372 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/anonymous-qualified-final/requests.json](../docs/validation/http-user-agent-10.10/anonymous-qualified-final/requests.json) | Added | 3,097 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/anonymous-qualified/requests.json](../docs/validation/http-user-agent-10.10/anonymous-qualified/requests.json) | Added | 140 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/anonymous-qualified/winhttp-0/capture-results.json](../docs/validation/http-user-agent-10.10/anonymous-qualified/winhttp-0/capture-results.json) | Added | 178 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/baseline-complete/actor/results.json](../docs/validation/http-user-agent-10.10/baseline-complete/actor/results.json) | Added | 4,577 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/baseline-complete/qualification.json](../docs/validation/http-user-agent-10.10/baseline-complete/qualification.json) | Added | 1,672 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/baseline-complete/requests.json](../docs/validation/http-user-agent-10.10/baseline-complete/requests.json) | Added | 2,595 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/baseline/actor/results.json](../docs/validation/http-user-agent-10.10/baseline/actor/results.json) | Added | 1,424 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/baseline/requests.json](../docs/validation/http-user-agent-10.10/baseline/requests.json) | Added | 682 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/browser-identity-build.json](../docs/validation/http-user-agent-10.10/browser-identity-build.json) | Added | 368 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/build-result.json](../docs/validation/http-user-agent-10.10/build-result.json) | Added | 126,033 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/cancellation-build.json](../docs/validation/http-user-agent-10.10/cancellation-build.json) | Added | 371 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/cancellation-qualified/actor/results.json](../docs/validation/http-user-agent-10.10/cancellation-qualified/actor/results.json) | Added | 153 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/cancellation-qualified/qualification.json](../docs/validation/http-user-agent-10.10/cancellation-qualified/qualification.json) | Added | 421 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/caption-qualified/passed.json](../docs/validation/http-user-agent-10.10/caption-qualified/passed.json) | Added | 2,048 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/caption-qualified/requests.json](../docs/validation/http-user-agent-10.10/caption-qualified/requests.json) | Added | 739 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/caption-qualified/results.json](../docs/validation/http-user-agent-10.10/caption-qualified/results.json) | Added | 8,163 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/compile-Bridge.log](../docs/validation/http-user-agent-10.10/compile-Bridge.log) | Added | 904 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/compile-Transfer.log](../docs/validation/http-user-agent-10.10/compile-Transfer.log) | Added | 980 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/connections-qualified/qualification.json](../docs/validation/http-user-agent-10.10/connections-qualified/qualification.json) | Added | 1,184 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/connections-qualified/requests.json](../docs/validation/http-user-agent-10.10/connections-qualified/requests.json) | Added | 6,143 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/continuous-qualified.log](../docs/validation/http-user-agent-10.10/continuous-qualified.log) | Added | 2,843 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/continuous-qualified/candidate-terminal.json](../docs/validation/http-user-agent-10.10/continuous-qualified/candidate-terminal.json) | Added | 1,891 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/continuous-qualified/qualification.json](../docs/validation/http-user-agent-10.10/continuous-qualified/qualification.json) | Added | 271 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/control-build.json](../docs/validation/http-user-agent-10.10/control-build.json) | Added | 442 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/crash-qualified/qualification.json](../docs/validation/http-user-agent-10.10/crash-qualified/qualification.json) | Added | 2,221 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/crash-qualified/requests.json](../docs/validation/http-user-agent-10.10/crash-qualified/requests.json) | Added | 2,599 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/curl-connections-qualified/qualification.json](../docs/validation/http-user-agent-10.10/curl-connections-qualified/qualification.json) | Added | 790 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/curl-connections-qualified/requests.json](../docs/validation/http-user-agent-10.10/curl-connections-qualified/requests.json) | Added | 1,787 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/dependency-audit.json](../docs/validation/http-user-agent-10.10/dependency-audit.json) | Added | 5,342 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/direct-qualified/passed.json](../docs/validation/http-user-agent-10.10/direct-qualified/passed.json) | Added | 2,048 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/direct-qualified/requests.json](../docs/validation/http-user-agent-10.10/direct-qualified/requests.json) | Added | 584 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/direct-qualified/results.json](../docs/validation/http-user-agent-10.10/direct-qualified/results.json) | Added | 9,067 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/freshness-clock-qualified/qualification.json](../docs/validation/http-user-agent-10.10/freshness-clock-qualified/qualification.json) | Added | 234 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/freshness-clock-qualified/requests.json](../docs/validation/http-user-agent-10.10/freshness-clock-qualified/requests.json) | Added | 1,373 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/freshness-clock-qualified/results.json](../docs/validation/http-user-agent-10.10/freshness-clock-qualified/results.json) | Added | 4,385 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/freshness-qualified/qualification.json](../docs/validation/http-user-agent-10.10/freshness-qualified/qualification.json) | Added | 147 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/freshness-qualified/requests.json](../docs/validation/http-user-agent-10.10/freshness-qualified/requests.json) | Added | 2,695 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/freshness-qualified/results.json](../docs/validation/http-user-agent-10.10/freshness-qualified/results.json) | Added | 7,216 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/http-unit-build.json](../docs/validation/http-user-agent-10.10/http-unit-build.json) | Added | 827 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/identity-qualified/actor/results.json](../docs/validation/http-user-agent-10.10/identity-qualified/actor/results.json) | Added | 6,342 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/identity-qualified/qualification.json](../docs/validation/http-user-agent-10.10/identity-qualified/qualification.json) | Added | 387 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/identity-qualified/requests.json](../docs/validation/http-user-agent-10.10/identity-qualified/requests.json) | Added | 3,624 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/initial-control-build.json](../docs/validation/http-user-agent-10.10/initial-control-build.json) | Added | 442 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/initialization-alias-qualified/qualification.json](../docs/validation/http-user-agent-10.10/initialization-alias-qualified/qualification.json) | Added | 1,173 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/initialization-alias-qualified/requests.json](../docs/validation/http-user-agent-10.10/initialization-alias-qualified/requests.json) | Added | 580 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/manifest.json](../docs/validation/http-user-agent-10.10/manifest.json) | Added | 21,292 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/media-runtime-source-pins.json](../docs/validation/http-user-agent-10.10/media-runtime-source-pins.json) | Added | 452 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/metadata-runtime-source-pins.json](../docs/validation/http-user-agent-10.10/metadata-runtime-source-pins.json) | Added | 612 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/parallel-qualified/qualification.json](../docs/validation/http-user-agent-10.10/parallel-qualified/qualification.json) | Added | 5,575 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/parallel-qualified/requests.json](../docs/validation/http-user-agent-10.10/parallel-qualified/requests.json) | Added | 9,691 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/post-qualified/native/results.json](../docs/validation/http-user-agent-10.10/post-qualified/native/results.json) | Added | 6,981 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/post-qualified/requests.json](../docs/validation/http-user-agent-10.10/post-qualified/requests.json) | Added | 3,117 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/proxy-qualified-final/qualification.json](../docs/validation/http-user-agent-10.10/proxy-qualified-final/qualification.json) | Added | 1,221 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/proxy-qualified-final/requests.json](../docs/validation/http-user-agent-10.10/proxy-qualified-final/requests.json) | Added | 6,729 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/proxy-qualified/curl-auth/capture-results.json](../docs/validation/http-user-agent-10.10/proxy-qualified/curl-auth/capture-results.json) | Added | 6,520 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/proxy-qualified/curl-loopback/capture-results.json](../docs/validation/http-user-agent-10.10/proxy-qualified/curl-loopback/capture-results.json) | Added | 6,490 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/proxy-qualified/requests.json](../docs/validation/http-user-agent-10.10/proxy-qualified/requests.json) | Added | 5,069 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/proxy-qualified/winhttp/capture-results.json](../docs/validation/http-user-agent-10.10/proxy-qualified/winhttp/capture-results.json) | Added | 6,500 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/qualified-BrowserIdentityChecks/results.json](../docs/validation/http-user-agent-10.10/qualified-BrowserIdentityChecks/results.json) | Added | 995 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/qualified-DashMetadataTransportTests/results.json](../docs/validation/http-user-agent-10.10/qualified-DashMetadataTransportTests/results.json) | Added | 2,751 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/qualified-DashPendingVersionTests/results.json](../docs/validation/http-user-agent-10.10/qualified-DashPendingVersionTests/results.json) | Added | 2,433 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/qualified-DashResourceTransportTests/results.json](../docs/validation/http-user-agent-10.10/qualified-DashResourceTransportTests/results.json) | Added | 2,768 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/qualified-GaplessAacTailTests/results.json](../docs/validation/http-user-agent-10.10/qualified-GaplessAacTailTests/results.json) | Added | 2,272 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/qualified-HttpAdmissionTests/results.json](../docs/validation/http-user-agent-10.10/qualified-HttpAdmissionTests/results.json) | Added | 12,474 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/qualified-HttpGzipDecoderTests/results.json](../docs/validation/http-user-agent-10.10/qualified-HttpGzipDecoderTests/results.json) | Added | 1,523 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/qualified-HttpReadReservationTests/results.json](../docs/validation/http-user-agent-10.10/qualified-HttpReadReservationTests/results.json) | Added | 1,793 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/qualified-HttpRouteRetentionTests/results.json](../docs/validation/http-user-agent-10.10/qualified-HttpRouteRetentionTests/results.json) | Added | 1,172 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/qualified-RetiredDashBoundaryTests/results.json](../docs/validation/http-user-agent-10.10/qualified-RetiredDashBoundaryTests/results.json) | Added | 4,768 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/raw-runtime-source-pins.json](../docs/validation/http-user-agent-10.10/raw-runtime-source-pins.json) | Added | 911 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/resource-cancellation-qualified/actor/results.json](../docs/validation/http-user-agent-10.10/resource-cancellation-qualified/actor/results.json) | Added | 997 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/resource-cancellation-qualified/qualification.json](../docs/validation/http-user-agent-10.10/resource-cancellation-qualified/qualification.json) | Added | 1,376 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/resource-cancellation-qualified/requests.json](../docs/validation/http-user-agent-10.10/resource-cancellation-qualified/requests.json) | Added | 67 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/shared-url-qualified/diagnosis.json](../docs/validation/http-user-agent-10.10/shared-url-qualified/diagnosis.json) | Added | 540 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/shared-url-qualified/requests.json](../docs/validation/http-user-agent-10.10/shared-url-qualified/requests.json) | Added | 319 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/single-pass-qualified/qualification.json](../docs/validation/http-user-agent-10.10/single-pass-qualified/qualification.json) | Added | 37,839 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/single-pass-qualified/requests.json](../docs/validation/http-user-agent-10.10/single-pass-qualified/requests.json) | Added | 4,186 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-provenance.json](../docs/validation/http-user-agent-10.10/source-provenance.json) | Added | 6,505 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/benchmarks__speed__browser_identity_checks.cpp.txt](../docs/validation/http-user-agent-10.10/source-snapshot/benchmarks__speed__browser_identity_checks.cpp.txt) | Added | 2,886 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/benchmarks__speed__http_user_agent_workflow.cpp.txt](../docs/validation/http-user-agent-10.10/source-snapshot/benchmarks__speed__http_user_agent_workflow.cpp.txt) | Added | 2,253 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/browser__chromium__manifest.json.txt](../docs/validation/http-user-agent-10.10/source-snapshot/browser__chromium__manifest.json.txt) | Added | 2,251 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/browser__firefox__manifest.json.txt](../docs/validation/http-user-agent-10.10/source-snapshot/browser__firefox__manifest.json.txt) | Added | 2,485 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/build-alias.py.txt](../docs/validation/http-user-agent-10.10/source-snapshot/build-alias.py.txt) | Added | 1,412 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/build-browser-identity.py.txt](../docs/validation/http-user-agent-10.10/source-snapshot/build-browser-identity.py.txt) | Added | 1,412 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/build-cancellation.py.txt](../docs/validation/http-user-agent-10.10/source-snapshot/build-cancellation.py.txt) | Added | 1,417 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/build-control.py.txt](../docs/validation/http-user-agent-10.10/source-snapshot/build-control.py.txt) | Added | 1,579 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/build-extra.py.txt](../docs/validation/http-user-agent-10.10/source-snapshot/build-extra.py.txt) | Added | 267 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/build-http-units.py.txt](../docs/validation/http-user-agent-10.10/source-snapshot/build-http-units.py.txt) | Added | 1,406 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/build.py.txt](../docs/validation/http-user-agent-10.10/source-snapshot/build.py.txt) | Added | 7,144 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/export.py.txt](../docs/validation/http-user-agent-10.10/source-snapshot/export.py.txt) | Added | 4,148 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/finish-validation.py.txt](../docs/validation/http-user-agent-10.10/source-snapshot/finish-validation.py.txt) | Added | 817 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/frozen-10.9-BrowserSession.hpp.txt](../docs/validation/http-user-agent-10.10/source-snapshot/frozen-10.9-BrowserSession.hpp.txt) | Added | 6,997 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/frozen-10.9-CurlHttp.hpp.txt](../docs/validation/http-user-agent-10.10/source-snapshot/frozen-10.9-CurlHttp.hpp.txt) | Added | 21,869 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/frozen-10.9-Transfer.cpp.txt](../docs/validation/http-user-agent-10.10/source-snapshot/frozen-10.9-Transfer.cpp.txt) | Added | 210,557 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/initial-user-agent-workflow.cpp.txt](../docs/validation/http-user-agent-10.10/source-snapshot/initial-user-agent-workflow.cpp.txt) | Added | 1,956 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/media-validation.py.txt](../docs/validation/http-user-agent-10.10/source-snapshot/media-validation.py.txt) | Added | 2,034 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/metadata-validation.py.txt](../docs/validation/http-user-agent-10.10/source-snapshot/metadata-validation.py.txt) | Added | 1,455 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/native__BrowserSession.hpp.txt](../docs/validation/http-user-agent-10.10/source-snapshot/native__BrowserSession.hpp.txt) | Added | 7,007 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/native__CurlHttp.hpp.txt](../docs/validation/http-user-agent-10.10/source-snapshot/native__CurlHttp.hpp.txt) | Added | 22,018 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/native__Transfer.cpp.txt](../docs/validation/http-user-agent-10.10/source-snapshot/native__Transfer.cpp.txt) | Added | 210,683 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/native__Version.hpp.txt](../docs/validation/http-user-agent-10.10/source-snapshot/native__Version.hpp.txt) | Added | 125 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/raw-validation.py.txt](../docs/validation/http-user-agent-10.10/source-snapshot/raw-validation.py.txt) | Added | 2,263 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/tests__dash-resource-anonymous.native-live.py.txt](../docs/validation/http-user-agent-10.10/source-snapshot/tests__dash-resource-anonymous.native-live.py.txt) | Added | 5,008 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/tests__dash-resource-proxy.native-live.py.txt](../docs/validation/http-user-agent-10.10/source-snapshot/tests__dash-resource-proxy.native-live.py.txt) | Added | 6,280 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/tests__dash-resource-untrusted-tls.native-live.py.txt](../docs/validation/http-user-agent-10.10/source-snapshot/tests__dash-resource-untrusted-tls.native-live.py.txt) | Added | 5,161 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/tests__http-user-agent.native-live.py.txt](../docs/validation/http-user-agent-10.10/source-snapshot/tests__http-user-agent.native-live.py.txt) | Added | 3,006 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/source-snapshot/verify.py.txt](../docs/validation/http-user-agent-10.10/source-snapshot/verify.py.txt) | Added | 13,719 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/untrusted-tls-qualified/curl/capture-results.json](../docs/validation/http-user-agent-10.10/untrusted-tls-qualified/curl/capture-results.json) | Added | 312 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/untrusted-tls-qualified/qualification.json](../docs/validation/http-user-agent-10.10/untrusted-tls-qualified/qualification.json) | Added | 852 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/untrusted-tls-qualified/requests.json](../docs/validation/http-user-agent-10.10/untrusted-tls-qualified/requests.json) | Added | 120 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/untrusted-tls-qualified/winhttp/capture-results.json](../docs/validation/http-user-agent-10.10/untrusted-tls-qualified/winhttp/capture-results.json) | Added | 274 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/user-agent-qualified/actor/results.json](../docs/validation/http-user-agent-10.10/user-agent-qualified/actor/results.json) | Added | 4,759 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/user-agent-qualified/qualification.json](../docs/validation/http-user-agent-10.10/user-agent-qualified/qualification.json) | Added | 429 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/user-agent-qualified/requests.json](../docs/validation/http-user-agent-10.10/user-agent-qualified/requests.json) | Added | 2,772 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/verification.json](../docs/validation/http-user-agent-10.10/verification.json) | Added | 4,704 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/wire-qualified/actor/results.json](../docs/validation/http-user-agent-10.10/wire-qualified/actor/results.json) | Added | 1,027 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/wire-qualified/qualification.json](../docs/validation/http-user-agent-10.10/wire-qualified/qualification.json) | Added | 1,372 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/http-user-agent-10.10/wire-qualified/requests.json](../docs/validation/http-user-agent-10.10/wire-qualified/requests.json) | Added | 2,303 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/lazy-toolbar-tooltip-11.0/results.json](../docs/validation/lazy-toolbar-tooltip-11.0/results.json) | Added | 1,221,639 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/legacy-capture-admission-11.4/results.json](../docs/validation/legacy-capture-admission-11.4/results.json) | Added | 845,731 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/legacy-existing-capture-11.5/post-address-fixture-rejection.log](../docs/validation/legacy-existing-capture-11.5/post-address-fixture-rejection.log) | Added | 96 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/legacy-existing-capture-11.5/results.json](../docs/validation/legacy-existing-capture-11.5/results.json) | Added | 601,604 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/legacy-existing-capture-11.5/retired-context-failure.log](../docs/validation/legacy-existing-capture-11.5/retired-context-failure.log) | Added | 101 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/legacy-refresh-attribution-11.5/results.json](../docs/validation/legacy-refresh-attribution-11.5/results.json) | Added | 75,627 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/legacy-refresh-capture-11.6/proposal-context-failure.log](../docs/validation/legacy-refresh-capture-11.6/proposal-context-failure.log) | Added | 99 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/legacy-refresh-capture-11.6/results.json](../docs/validation/legacy-refresh-capture-11.6/results.json) | Added | 868,429 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/legacy-refresh-capture-11.6/shutdown-replay-fixture-failure.log](../docs/validation/legacy-refresh-capture-11.6/shutdown-replay-fixture-failure.log) | Added | 53 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/build.json](../docs/validation/listed-folder-10.12/build.json) | Added | 127,352 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/core-build.json](../docs/validation/listed-folder-10.12/core-build.json) | Added | 8,789 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/current-ui-build.json](../docs/validation/listed-folder-10.12/current-ui-build.json) | Added | 365 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/current-ui.json](../docs/validation/listed-folder-10.12/current-ui.json) | Added | 4,859 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/dependency-audit.json](../docs/validation/listed-folder-10.12/dependency-audit.json) | Added | 4,492 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/frozen-ui-build.json](../docs/validation/listed-folder-10.12/frozen-ui-build.json) | Added | 427 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/frozen-ui.json](../docs/validation/listed-folder-10.12/frozen-ui.json) | Added | 2,501 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/header-qualification.json](../docs/validation/listed-folder-10.12/header-qualification.json) | Added | 387 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/initial-build-terminal.json](../docs/validation/listed-folder-10.12/initial-build-terminal.json) | Added | 249 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/initial-invalid-fixture.json](../docs/validation/listed-folder-10.12/initial-invalid-fixture.json) | Added | 809 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/initial-read-task-compile-failure.log](../docs/validation/listed-folder-10.12/initial-read-task-compile-failure.log) | Added | 1,472 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/initial-source-inputs.json](../docs/validation/listed-folder-10.12/initial-source-inputs.json) | Added | 113,341 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/manifest.json](../docs/validation/listed-folder-10.12/manifest.json) | Added | 6,359 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/read-task-build.json](../docs/validation/listed-folder-10.12/read-task-build.json) | Added | 371 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/read-task-scratch-collision.log](../docs/validation/listed-folder-10.12/read-task-scratch-collision.log) | Added | 200 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/read-task.json](../docs/validation/listed-folder-10.12/read-task.json) | Added | 1,097 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/source-provenance.json](../docs/validation/listed-folder-10.12/source-provenance.json) | Added | 3,894 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/source-snapshot/before-App.cpp.txt](../docs/validation/listed-folder-10.12/source-snapshot/before-App.cpp.txt) | Added | 192,844 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/source-snapshot/browser__chromium__manifest.json.txt](../docs/validation/listed-folder-10.12/source-snapshot/browser__chromium__manifest.json.txt) | Added | 2,251 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/source-snapshot/browser__firefox__manifest.json.txt](../docs/validation/listed-folder-10.12/source-snapshot/browser__firefox__manifest.json.txt) | Added | 2,485 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/source-snapshot/build-current-ui.py.txt](../docs/validation/listed-folder-10.12/source-snapshot/build-current-ui.py.txt) | Added | 1,447 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/source-snapshot/build-frozen-ui.py.txt](../docs/validation/listed-folder-10.12/source-snapshot/build-frozen-ui.py.txt) | Added | 1,644 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/source-snapshot/build-read-task.py.txt](../docs/validation/listed-folder-10.12/source-snapshot/build-read-task.py.txt) | Added | 1,429 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/source-snapshot/build.py.txt](../docs/validation/listed-folder-10.12/source-snapshot/build.py.txt) | Added | 7,172 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/source-snapshot/initial-ShellFolderReadTaskTests.cpp.txt](../docs/validation/listed-folder-10.12/source-snapshot/initial-ShellFolderReadTaskTests.cpp.txt) | Added | 2,640 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/source-snapshot/invalid-fixture-ShellFolderReadTaskTests.cpp.txt](../docs/validation/listed-folder-10.12/source-snapshot/invalid-fixture-ShellFolderReadTaskTests.cpp.txt) | Added | 2,683 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/source-snapshot/native__App.cpp.txt](../docs/validation/listed-folder-10.12/source-snapshot/native__App.cpp.txt) | Added | 194,172 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/source-snapshot/native__ShellFolderReadTask.hpp.txt](../docs/validation/listed-folder-10.12/source-snapshot/native__ShellFolderReadTask.hpp.txt) | Added | 2,494 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/source-snapshot/native__ShellFolderReadTaskTests.cpp.txt](../docs/validation/listed-folder-10.12/source-snapshot/native__ShellFolderReadTaskTests.cpp.txt) | Added | 2,695 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/source-snapshot/native__ShellFolderUiTests.cpp.txt](../docs/validation/listed-folder-10.12/source-snapshot/native__ShellFolderUiTests.cpp.txt) | Added | 12,235 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/source-snapshot/native__Version.hpp.txt](../docs/validation/listed-folder-10.12/source-snapshot/native__Version.hpp.txt) | Added | 125 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/source-snapshot/native__backend-tests.json.txt](../docs/validation/listed-folder-10.12/source-snapshot/native__backend-tests.json.txt) | Added | 14,425 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/source-snapshot/resume-build.py.txt](../docs/validation/listed-folder-10.12/source-snapshot/resume-build.py.txt) | Added | 7,232 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/source-snapshot/verify-export.py.txt](../docs/validation/listed-folder-10.12/source-snapshot/verify-export.py.txt) | Added | 7,896 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/test-only-source-correction.json](../docs/validation/listed-folder-10.12/test-only-source-correction.json) | Added | 437 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/user-agent-qualification.json](../docs/validation/listed-folder-10.12/user-agent-qualification.json) | Added | 429 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-10.12/verification.json](../docs/validation/listed-folder-10.12/verification.json) | Added | 1,117 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-lifecycle-10.12/actor-build.json](../docs/validation/listed-folder-lifecycle-10.12/actor-build.json) | Added | 421 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-lifecycle-10.12/initial-actor-build.json](../docs/validation/listed-folder-lifecycle-10.12/initial-actor-build.json) | Added | 421 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-lifecycle-10.12/initial-results.json](../docs/validation/listed-folder-lifecycle-10.12/initial-results.json) | Added | 3,283 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-lifecycle-10.12/manifest.json](../docs/validation/listed-folder-lifecycle-10.12/manifest.json) | Added | 2,731 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-lifecycle-10.12/results.json](../docs/validation/listed-folder-lifecycle-10.12/results.json) | Added | 3,283 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-lifecycle-10.12/run.json](../docs/validation/listed-folder-lifecycle-10.12/run.json) | Added | 309 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-lifecycle-10.12/source-provenance.json](../docs/validation/listed-folder-lifecycle-10.12/source-provenance.json) | Added | 1,919 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-lifecycle-10.12/source-snapshot/benchmarks__speed__listed_folder_lifecycle_workflow.cpp.txt](../docs/validation/listed-folder-lifecycle-10.12/source-snapshot/benchmarks__speed__listed_folder_lifecycle_workflow.cpp.txt) | Added | 7,507 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-lifecycle-10.12/source-snapshot/build.py.txt](../docs/validation/listed-folder-lifecycle-10.12/source-snapshot/build.py.txt) | Added | 1,591 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-lifecycle-10.12/source-snapshot/initial-listed_folder_lifecycle_workflow.cpp.txt](../docs/validation/listed-folder-lifecycle-10.12/source-snapshot/initial-listed_folder_lifecycle_workflow.cpp.txt) | Added | 7,293 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-lifecycle-10.12/source-snapshot/native__App.cpp.txt](../docs/validation/listed-folder-lifecycle-10.12/source-snapshot/native__App.cpp.txt) | Added | 194,172 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-lifecycle-10.12/source-snapshot/native__ShellFolderReadTask.hpp.txt](../docs/validation/listed-folder-lifecycle-10.12/source-snapshot/native__ShellFolderReadTask.hpp.txt) | Added | 2,494 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-lifecycle-10.12/source-snapshot/native__ShellFolderTask.hpp.txt](../docs/validation/listed-folder-lifecycle-10.12/source-snapshot/native__ShellFolderTask.hpp.txt) | Added | 2,810 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-lifecycle-10.12/source-snapshot/run-final.py.txt](../docs/validation/listed-folder-lifecycle-10.12/source-snapshot/run-final.py.txt) | Added | 993 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-lifecycle-10.12/source-snapshot/verify-export.py.txt](../docs/validation/listed-folder-lifecycle-10.12/source-snapshot/verify-export.py.txt) | Added | 4,609 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-folder-lifecycle-10.12/verification.json](../docs/validation/listed-folder-lifecycle-10.12/verification.json) | Added | 784 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/build.json](../docs/validation/listed-open-10.13/build.json) | Added | 127,344 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/core-build.json](../docs/validation/listed-open-10.13/core-build.json) | Added | 8,821 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/current-ui-build.json](../docs/validation/listed-open-10.13/current-ui-build.json) | Added | 359 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/current-ui.json](../docs/validation/listed-open-10.13/current-ui.json) | Added | 5,550 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/dependency-audit.json](../docs/validation/listed-open-10.13/dependency-audit.json) | Added | 4,492 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/frozen-ui-build.json](../docs/validation/listed-open-10.13/frozen-ui-build.json) | Added | 418 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/frozen-ui.json](../docs/validation/listed-open-10.13/frozen-ui.json) | Added | 1,898 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/header-qualification.json](../docs/validation/listed-open-10.13/header-qualification.json) | Added | 387 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/interrupted-build.json](../docs/validation/listed-open-10.13/interrupted-build.json) | Added | 244 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/manifest.json](../docs/validation/listed-open-10.13/manifest.json) | Added | 4,609 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/source-provenance.json](../docs/validation/listed-open-10.13/source-provenance.json) | Added | 3,159 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/source-snapshot/before-App.cpp.txt](../docs/validation/listed-open-10.13/source-snapshot/before-App.cpp.txt) | Added | 194,172 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/source-snapshot/benchmarks__speed__listed_open_ui_workflow.cpp.txt](../docs/validation/listed-open-10.13/source-snapshot/benchmarks__speed__listed_open_ui_workflow.cpp.txt) | Added | 7,863 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/source-snapshot/browser__chromium__manifest.json.txt](../docs/validation/listed-open-10.13/source-snapshot/browser__chromium__manifest.json.txt) | Added | 2,251 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/source-snapshot/browser__firefox__manifest.json.txt](../docs/validation/listed-open-10.13/source-snapshot/browser__firefox__manifest.json.txt) | Added | 2,485 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/source-snapshot/build-current-ui.py.txt](../docs/validation/listed-open-10.13/source-snapshot/build-current-ui.py.txt) | Added | 1,419 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/source-snapshot/build-frozen-ui.py.txt](../docs/validation/listed-open-10.13/source-snapshot/build-frozen-ui.py.txt) | Added | 1,631 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/source-snapshot/build.py.txt](../docs/validation/listed-open-10.13/source-snapshot/build.py.txt) | Added | 7,169 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/source-snapshot/initial-listed_open_ui_workflow.cpp.txt](../docs/validation/listed-open-10.13/source-snapshot/initial-listed_open_ui_workflow.cpp.txt) | Added | 7,640 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/source-snapshot/native__App.cpp.txt](../docs/validation/listed-open-10.13/source-snapshot/native__App.cpp.txt) | Added | 196,651 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/source-snapshot/native__DownloadMenuTask.hpp.txt](../docs/validation/listed-open-10.13/source-snapshot/native__DownloadMenuTask.hpp.txt) | Added | 2,653 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/source-snapshot/native__Ui.hpp.txt](../docs/validation/listed-open-10.13/source-snapshot/native__Ui.hpp.txt) | Added | 65,985 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/source-snapshot/native__Version.hpp.txt](../docs/validation/listed-open-10.13/source-snapshot/native__Version.hpp.txt) | Added | 125 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/source-snapshot/resume-build.py.txt](../docs/validation/listed-open-10.13/source-snapshot/resume-build.py.txt) | Added | 7,220 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/source-snapshot/verify-export.py.txt](../docs/validation/listed-open-10.13/source-snapshot/verify-export.py.txt) | Added | 6,930 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/user-agent-qualification.json](../docs/validation/listed-open-10.13/user-agent-qualification.json) | Added | 429 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-10.13/verification.json](../docs/validation/listed-open-10.13/verification.json) | Added | 1,373 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/build.json](../docs/validation/listed-open-fast-10.15/build.json) | Added | 127,261 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/core-build.json](../docs/validation/listed-open-fast-10.15/core-build.json) | Added | 8,797 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/current-ui-build.json](../docs/validation/listed-open-fast-10.15/current-ui-build.json) | Added | 363 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/current-ui.json](../docs/validation/listed-open-fast-10.15/current-ui.json) | Added | 9,175 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/dependency-audit.json](../docs/validation/listed-open-fast-10.15/dependency-audit.json) | Added | 4,492 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/frozen-ui-build.json](../docs/validation/listed-open-fast-10.15/frozen-ui-build.json) | Added | 426 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/frozen-ui.json](../docs/validation/listed-open-fast-10.15/frozen-ui.json) | Added | 7,275 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/header-qualification.json](../docs/validation/listed-open-fast-10.15/header-qualification.json) | Added | 387 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/initial-async-regression.json](../docs/validation/listed-open-fast-10.15/initial-async-regression.json) | Added | 3,359 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/initial-overlapped-warm-pilot.json](../docs/validation/listed-open-fast-10.15/initial-overlapped-warm-pilot.json) | Added | 4,396 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/manifest.json](../docs/validation/listed-open-fast-10.15/manifest.json) | Added | 8,153 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/source-provenance.json](../docs/validation/listed-open-fast-10.15/source-provenance.json) | Added | 4,479 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/source-snapshot/before-App.cpp.txt](../docs/validation/listed-open-fast-10.15/source-snapshot/before-App.cpp.txt) | Added | 197,721 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/source-snapshot/benchmarks__speed__listed_open_ui_workflow.cpp.txt](../docs/validation/listed-open-fast-10.15/source-snapshot/benchmarks__speed__listed_open_ui_workflow.cpp.txt) | Added | 12,859 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/source-snapshot/benchmarks__speed__listed_open_warm_workflow.cpp.txt](../docs/validation/listed-open-fast-10.15/source-snapshot/benchmarks__speed__listed_open_warm_workflow.cpp.txt) | Added | 4,385 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/source-snapshot/browser__chromium__manifest.json.txt](../docs/validation/listed-open-fast-10.15/source-snapshot/browser__chromium__manifest.json.txt) | Added | 2,251 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/source-snapshot/browser__firefox__manifest.json.txt](../docs/validation/listed-open-fast-10.15/source-snapshot/browser__firefox__manifest.json.txt) | Added | 2,485 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/source-snapshot/build-current-ui.py.txt](../docs/validation/listed-open-fast-10.15/source-snapshot/build-current-ui.py.txt) | Added | 1,423 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/source-snapshot/build-frozen-ui.py.txt](../docs/validation/listed-open-fast-10.15/source-snapshot/build-frozen-ui.py.txt) | Added | 1,643 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/source-snapshot/build-warm.py.txt](../docs/validation/listed-open-fast-10.15/source-snapshot/build-warm.py.txt) | Added | 1,411 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/source-snapshot/build.py.txt](../docs/validation/listed-open-fast-10.15/source-snapshot/build.py.txt) | Added | 7,173 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/source-snapshot/compare-warm-final.py.txt](../docs/validation/listed-open-fast-10.15/source-snapshot/compare-warm-final.py.txt) | Added | 2,598 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/source-snapshot/compare-warm.py.txt](../docs/validation/listed-open-fast-10.15/source-snapshot/compare-warm.py.txt) | Added | 2,486 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/source-snapshot/historical-build-Current.py.txt](../docs/validation/listed-open-fast-10.15/source-snapshot/historical-build-Current.py.txt) | Added | 1,572 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/source-snapshot/historical-build-Frozen12.py.txt](../docs/validation/listed-open-fast-10.15/source-snapshot/historical-build-Frozen12.py.txt) | Added | 1,692 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/source-snapshot/historical-compare.py.txt](../docs/validation/listed-open-fast-10.15/source-snapshot/historical-compare.py.txt) | Added | 2,138 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/source-snapshot/native__App.cpp.txt](../docs/validation/listed-open-fast-10.15/source-snapshot/native__App.cpp.txt) | Added | 198,458 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/source-snapshot/native__DownloadMenuTask.hpp.txt](../docs/validation/listed-open-fast-10.15/source-snapshot/native__DownloadMenuTask.hpp.txt) | Added | 2,653 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/source-snapshot/native__Ui.hpp.txt](../docs/validation/listed-open-fast-10.15/source-snapshot/native__Ui.hpp.txt) | Added | 65,985 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/source-snapshot/native__Version.hpp.txt](../docs/validation/listed-open-fast-10.15/source-snapshot/native__Version.hpp.txt) | Added | 125 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/source-snapshot/original-12-App.cpp.txt](../docs/validation/listed-open-fast-10.15/source-snapshot/original-12-App.cpp.txt) | Added | 194,172 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/source-snapshot/verify-export.py.txt](../docs/validation/listed-open-fast-10.15/source-snapshot/verify-export.py.txt) | Added | 10,471 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/user-agent-qualification.json](../docs/validation/listed-open-fast-10.15/user-agent-qualification.json) | Added | 429 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/verification.json](../docs/validation/listed-open-fast-10.15/verification.json) | Added | 3,081 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/warm-0-Original12.json](../docs/validation/listed-open-fast-10.15/warm-0-Original12.json) | Added | 27,825 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/warm-1-Hybrid15.json](../docs/validation/listed-open-fast-10.15/warm-1-Hybrid15.json) | Added | 27,820 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/warm-2-Async14.json](../docs/validation/listed-open-fast-10.15/warm-2-Async14.json) | Added | 27,822 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/warm-3-Async14.json](../docs/validation/listed-open-fast-10.15/warm-3-Async14.json) | Added | 27,825 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/warm-4-Hybrid15.json](../docs/validation/listed-open-fast-10.15/warm-4-Hybrid15.json) | Added | 27,819 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/warm-5-Original12.json](../docs/validation/listed-open-fast-10.15/warm-5-Original12.json) | Added | 27,820 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/warm-6-Original12.json](../docs/validation/listed-open-fast-10.15/warm-6-Original12.json) | Added | 27,826 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/warm-7-Async14.json](../docs/validation/listed-open-fast-10.15/warm-7-Async14.json) | Added | 27,825 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/warm-8-Hybrid15.json](../docs/validation/listed-open-fast-10.15/warm-8-Hybrid15.json) | Added | 27,818 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/warm-actor-Async14.json](../docs/validation/listed-open-fast-10.15/warm-actor-Async14.json) | Added | 483 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/warm-actor-Hybrid15.json](../docs/validation/listed-open-fast-10.15/warm-actor-Hybrid15.json) | Added | 359 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/warm-actor-Original12.json](../docs/validation/listed-open-fast-10.15/warm-actor-Original12.json) | Added | 480 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/warm-build.json](../docs/validation/listed-open-fast-10.15/warm-build.json) | Added | 359 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-fast-10.15/warm-comparison.json](../docs/validation/listed-open-fast-10.15/warm-comparison.json) | Added | 4,508 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-invalid-queue-10.15/actor-build.json](../docs/validation/listed-open-invalid-queue-10.15/actor-build.json) | Added | 425 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-invalid-queue-10.15/manifest.json](../docs/validation/listed-open-invalid-queue-10.15/manifest.json) | Added | 1,873 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-invalid-queue-10.15/results.json](../docs/validation/listed-open-invalid-queue-10.15/results.json) | Added | 6,596 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-invalid-queue-10.15/source-provenance.json](../docs/validation/listed-open-invalid-queue-10.15/source-provenance.json) | Added | 1,397 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-invalid-queue-10.15/source-snapshot/benchmarks__speed__listed_open_invalid_queue_workflow.cpp.txt](../docs/validation/listed-open-invalid-queue-10.15/source-snapshot/benchmarks__speed__listed_open_invalid_queue_workflow.cpp.txt) | Added | 6,371 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-invalid-queue-10.15/source-snapshot/build.py.txt](../docs/validation/listed-open-invalid-queue-10.15/source-snapshot/build.py.txt) | Added | 1,596 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-invalid-queue-10.15/source-snapshot/native__App.cpp.txt](../docs/validation/listed-open-invalid-queue-10.15/source-snapshot/native__App.cpp.txt) | Added | 198,458 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-invalid-queue-10.15/source-snapshot/native__DownloadMenuTask.hpp.txt](../docs/validation/listed-open-invalid-queue-10.15/source-snapshot/native__DownloadMenuTask.hpp.txt) | Added | 2,653 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-invalid-queue-10.15/source-snapshot/native__Ui.hpp.txt](../docs/validation/listed-open-invalid-queue-10.15/source-snapshot/native__Ui.hpp.txt) | Added | 65,985 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-invalid-queue-10.15/source-snapshot/verify-export.py.txt](../docs/validation/listed-open-invalid-queue-10.15/source-snapshot/verify-export.py.txt) | Added | 4,188 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-invalid-queue-10.15/verification.json](../docs/validation/listed-open-invalid-queue-10.15/verification.json) | Added | 881 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-queue-10.14/build.json](../docs/validation/listed-open-queue-10.14/build.json) | Added | 127,261 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-queue-10.14/core-build.json](../docs/validation/listed-open-queue-10.14/core-build.json) | Added | 8,797 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-queue-10.14/current-ui-build.json](../docs/validation/listed-open-queue-10.14/current-ui-build.json) | Added | 364 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-queue-10.14/current-ui.json](../docs/validation/listed-open-queue-10.14/current-ui.json) | Added | 7,275 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-queue-10.14/dependency-audit.json](../docs/validation/listed-open-queue-10.14/dependency-audit.json) | Added | 4,492 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-queue-10.14/frozen-ui-build.json](../docs/validation/listed-open-queue-10.14/frozen-ui-build.json) | Added | 421 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-queue-10.14/frozen-ui.json](../docs/validation/listed-open-queue-10.14/frozen-ui.json) | Added | 6,395 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-queue-10.14/header-qualification.json](../docs/validation/listed-open-queue-10.14/header-qualification.json) | Added | 387 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-queue-10.14/manifest.json](../docs/validation/listed-open-queue-10.14/manifest.json) | Added | 4,079 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-queue-10.14/source-provenance.json](../docs/validation/listed-open-queue-10.14/source-provenance.json) | Added | 2,697 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-queue-10.14/source-snapshot/before-App.cpp.txt](../docs/validation/listed-open-queue-10.14/source-snapshot/before-App.cpp.txt) | Added | 196,651 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-queue-10.14/source-snapshot/benchmarks__speed__listed_open_ui_workflow.cpp.txt](../docs/validation/listed-open-queue-10.14/source-snapshot/benchmarks__speed__listed_open_ui_workflow.cpp.txt) | Added | 10,541 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-queue-10.14/source-snapshot/browser__chromium__manifest.json.txt](../docs/validation/listed-open-queue-10.14/source-snapshot/browser__chromium__manifest.json.txt) | Added | 2,251 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-queue-10.14/source-snapshot/browser__firefox__manifest.json.txt](../docs/validation/listed-open-queue-10.14/source-snapshot/browser__firefox__manifest.json.txt) | Added | 2,485 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-queue-10.14/source-snapshot/build-current-ui.py.txt](../docs/validation/listed-open-queue-10.14/source-snapshot/build-current-ui.py.txt) | Added | 1,424 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-queue-10.14/source-snapshot/build-frozen-ui.py.txt](../docs/validation/listed-open-queue-10.14/source-snapshot/build-frozen-ui.py.txt) | Added | 1,632 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-queue-10.14/source-snapshot/build.py.txt](../docs/validation/listed-open-queue-10.14/source-snapshot/build.py.txt) | Added | 7,167 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-queue-10.14/source-snapshot/native__App.cpp.txt](../docs/validation/listed-open-queue-10.14/source-snapshot/native__App.cpp.txt) | Added | 197,721 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-queue-10.14/source-snapshot/native__DownloadMenuTask.hpp.txt](../docs/validation/listed-open-queue-10.14/source-snapshot/native__DownloadMenuTask.hpp.txt) | Added | 2,653 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-queue-10.14/source-snapshot/native__Ui.hpp.txt](../docs/validation/listed-open-queue-10.14/source-snapshot/native__Ui.hpp.txt) | Added | 65,985 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-queue-10.14/source-snapshot/native__Version.hpp.txt](../docs/validation/listed-open-queue-10.14/source-snapshot/native__Version.hpp.txt) | Added | 125 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-queue-10.14/source-snapshot/verify-export.py.txt](../docs/validation/listed-open-queue-10.14/source-snapshot/verify-export.py.txt) | Added | 7,619 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-queue-10.14/user-agent-qualification.json](../docs/validation/listed-open-queue-10.14/user-agent-qualification.json) | Added | 429 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/listed-open-queue-10.14/verification.json](../docs/validation/listed-open-queue-10.14/verification.json) | Added | 1,598 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/localization-10.74/initial-build-failure.log](../docs/validation/localization-10.74/initial-build-failure.log) | Added | 4,673 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/localization-10.74/results.json](../docs/validation/localization-10.74/results.json) | Added | 160,167 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/main-shell-language-10.75/results.json](../docs/validation/main-shell-language-10.75/results.json) | Added | 238,947 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/media-receipt-cleanup-10.82/results.json](../docs/validation/media-receipt-cleanup-10.82/results.json) | Added | 105,246 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/media-refresh-crash-10.91/results.json](../docs/validation/media-refresh-crash-10.91/results.json) | Added | 275,664 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/media-refresh-proposal-10.90/results.json](../docs/validation/media-refresh-proposal-10.90/results.json) | Added | 120,041 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/media-refresh-proposal-10.90/superseded-review-supersession.json](../docs/validation/media-refresh-proposal-10.90/superseded-review-supersession.json) | Added | 15,691 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/menu-language-audit-11.84/results.json](../docs/validation/menu-language-audit-11.84/results.json) | Added | 419,711 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/move-journal-owner-11.54/results.json](../docs/validation/move-journal-owner-11.54/results.json) | Added | 2,672,596 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/new-download-publication-11.27/results.json](../docs/validation/new-download-publication-11.27/results.json) | Added | 1,847,770 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/original-response-resume-11.1/OriginalResponseTests-old-oracle-failure.log](../docs/validation/original-response-resume-11.1/OriginalResponseTests-old-oracle-failure.log) | Added | 14,469 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/original-response-resume-11.1/OriginalResponseTests-old-quota-oracle-failure.log](../docs/validation/original-response-resume-11.1/OriginalResponseTests-old-quota-oracle-failure.log) | Added | 22,199 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/original-response-resume-11.1/OriginalResponseTests-rate-boundary-failure.log](../docs/validation/original-response-resume-11.1/OriginalResponseTests-rate-boundary-failure.log) | Added | 22,460 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/original-response-resume-11.1/OriginalResponseTests-run.log](../docs/validation/original-response-resume-11.1/OriginalResponseTests-run.log) | Added | 22,687 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/original-response-resume-11.1/results.json](../docs/validation/original-response-resume-11.1/results.json) | Added | 305,163 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/pending-duplicate-recovery-11.37/results.json](../docs/validation/pending-duplicate-recovery-11.37/results.json) | Added | 1,000,211 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/pending-file-info-details-11.83/results.json](../docs/validation/pending-file-info-details-11.83/results.json) | Added | 810,763 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/pending-media-refresh-10.91/results.json](../docs/validation/pending-media-refresh-10.91/results.json) | Added | 197,945 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/pending-refresh-10.89/results.json](../docs/validation/pending-refresh-10.89/results.json) | Added | 78,238 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/prepared-get-admission-10.83/results.json](../docs/validation/prepared-get-admission-10.83/results.json) | Added | 152,588 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/prepared-post-admission-10.84/results.json](../docs/validation/prepared-post-admission-10.84/results.json) | Added | 174,244 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/progress-captions-11.87/results.json](../docs/validation/progress-captions-11.87/results.json) | Added | 1,237,529 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/progress-captions-11.87/spanish-144.png](../docs/validation/progress-captions-11.87/spanish-144.png) | Added | 25,860 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/progress-captions-11.87/spanish-192.png](../docs/validation/progress-captions-11.87/spanish-192.png) | Added | 37,149 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/progress-captions-11.87/spanish-96.png](../docs/validation/progress-captions-11.87/spanish-96.png) | Added | 17,473 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/progress-diagnostics-11.89/results.json](../docs/validation/progress-diagnostics-11.89/results.json) | Added | 1,507,657 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/progress-status-language-11.86/english-tracks.png](../docs/validation/progress-status-language-11.86/english-tracks.png) | Added | 22,227 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/progress-status-language-11.86/results.json](../docs/validation/progress-status-language-11.86/results.json) | Added | 832,439 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/progress-status-language-11.86/spanish-tracks.png](../docs/validation/progress-status-language-11.86/spanish-tracks.png) | Added | 22,342 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/progress-values-11.88/initial-native-dependency.log](../docs/validation/progress-values-11.88/initial-native-dependency.log) | Added | 10,779 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/progress-values-11.88/initial-ui-dependency.log](../docs/validation/progress-values-11.88/initial-ui-dependency.log) | Added | 14,289 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/progress-values-11.88/results.json](../docs/validation/progress-values-11.88/results.json) | Added | 1,424,200 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/progress-values-11.88/spanish-values-144.png](../docs/validation/progress-values-11.88/spanish-values-144.png) | Added | 29,867 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/progress-values-11.88/spanish-values-192.png](../docs/validation/progress-values-11.88/spanish-values-192.png) | Added | 43,292 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/progress-values-11.88/spanish-values-96.png](../docs/validation/progress-values-11.88/spanish-values-96.png) | Added | 20,024 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/progress-values-11.88/stopped-initial-app-build.log](../docs/validation/progress-values-11.88/stopped-initial-app-build.log) | Added | 4,464 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/project-publication-11.23/results.json](../docs/validation/project-publication-11.23/results.json) | Added | 795,141 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-interruption-10.11/Udm.CurlProxyInterruptionWorkflow.log](../docs/validation/proxy-auth-interruption-10.11/Udm.CurlProxyInterruptionWorkflow.log) | Added | 220 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-interruption-10.11/actor-build.json](../docs/validation/proxy-auth-interruption-10.11/actor-build.json) | Added | 432 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-interruption-10.11/initial-compile-failure.log](../docs/validation/proxy-auth-interruption-10.11/initial-compile-failure.log) | Added | 335 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-interruption-10.11/manifest.json](../docs/validation/proxy-auth-interruption-10.11/manifest.json) | Added | 2,889 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-interruption-10.11/native-results.json](../docs/validation/proxy-auth-interruption-10.11/native-results.json) | Added | 92,436 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-interruption-10.11/pilot/qualification.json](../docs/validation/proxy-auth-interruption-10.11/pilot/qualification.json) | Added | 4,943 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-interruption-10.11/pilot/requests.json](../docs/validation/proxy-auth-interruption-10.11/pilot/requests.json) | Added | 7,975 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-interruption-10.11/qualification.json](../docs/validation/proxy-auth-interruption-10.11/qualification.json) | Added | 5,576 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-interruption-10.11/requests.json](../docs/validation/proxy-auth-interruption-10.11/requests.json) | Added | 8,911 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-interruption-10.11/source-provenance.json](../docs/validation/proxy-auth-interruption-10.11/source-provenance.json) | Added | 1,504 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-interruption-10.11/source-snapshot/benchmarks__speed__curl_proxy_interruption_workflow.cpp.txt](../docs/validation/proxy-auth-interruption-10.11/source-snapshot/benchmarks__speed__curl_proxy_interruption_workflow.cpp.txt) | Added | 2,474 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-interruption-10.11/source-snapshot/build.py.txt](../docs/validation/proxy-auth-interruption-10.11/source-snapshot/build.py.txt) | Added | 1,577 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-interruption-10.11/source-snapshot/native__CurlHttp.hpp.txt](../docs/validation/proxy-auth-interruption-10.11/source-snapshot/native__CurlHttp.hpp.txt) | Added | 23,667 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-interruption-10.11/source-snapshot/native__CurlRequestReuse.hpp.txt](../docs/validation/proxy-auth-interruption-10.11/source-snapshot/native__CurlRequestReuse.hpp.txt) | Added | 1,327 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-interruption-10.11/source-snapshot/tests__curl-proxy-interruption.native-live.py.txt](../docs/validation/proxy-auth-interruption-10.11/source-snapshot/tests__curl-proxy-interruption.native-live.py.txt) | Added | 7,572 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-interruption-10.11/source-snapshot/verify-export.py.txt](../docs/validation/proxy-auth-interruption-10.11/source-snapshot/verify-export.py.txt) | Added | 4,664 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-interruption-10.11/verification.json](../docs/validation/proxy-auth-interruption-10.11/verification.json) | Added | 704 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/alias-build.json](../docs/validation/proxy-auth-reuse-10.11/alias-build.json) | Added | 371 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/browser-identity-build.json](../docs/validation/proxy-auth-reuse-10.11/browser-identity-build.json) | Added | 368 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/build-result.json](../docs/validation/proxy-auth-reuse-10.11/build-result.json) | Added | 126,838 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/cancellation-build.json](../docs/validation/proxy-auth-reuse-10.11/cancellation-build.json) | Added | 371 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/compile-Adaptive.log](../docs/validation/proxy-auth-reuse-10.11/compile-Adaptive.log) | Added | 753 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/compile-Bridge.log](../docs/validation/proxy-auth-reuse-10.11/compile-Bridge.log) | Added | 904 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/compile-Streaming.log](../docs/validation/proxy-auth-reuse-10.11/compile-Streaming.log) | Added | 197 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/compile-Transfer.log](../docs/validation/proxy-auth-reuse-10.11/compile-Transfer.log) | Added | 980 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/curl-reuse-build.json](../docs/validation/proxy-auth-reuse-10.11/curl-reuse-build.json) | Added | 369 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/anonymous-qualified-final/qualification.json](../docs/validation/proxy-auth-reuse-10.11/current/anonymous-qualified-final/qualification.json) | Added | 1,372 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/anonymous-qualified-final/requests.json](../docs/validation/proxy-auth-reuse-10.11/current/anonymous-qualified-final/requests.json) | Added | 3,097 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/cancellation-qualified-final/actor/results.json](../docs/validation/proxy-auth-reuse-10.11/current/cancellation-qualified-final/actor/results.json) | Added | 153 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/cancellation-qualified-final/qualification.json](../docs/validation/proxy-auth-reuse-10.11/current/cancellation-qualified-final/qualification.json) | Added | 421 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/cancellation-qualified/actor/results.json](../docs/validation/proxy-auth-reuse-10.11/current/cancellation-qualified/actor/results.json) | Added | 153 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/cancellation-qualified/qualification.json](../docs/validation/proxy-auth-reuse-10.11/current/cancellation-qualified/qualification.json) | Added | 421 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/caption-qualified/passed.json](../docs/validation/proxy-auth-reuse-10.11/current/caption-qualified/passed.json) | Added | 2,048 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/caption-qualified/requests.json](../docs/validation/proxy-auth-reuse-10.11/current/caption-qualified/requests.json) | Added | 739 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/caption-qualified/results.json](../docs/validation/proxy-auth-reuse-10.11/current/caption-qualified/results.json) | Added | 8,307 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/connections-qualified/qualification.json](../docs/validation/proxy-auth-reuse-10.11/current/connections-qualified/qualification.json) | Added | 1,184 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/connections-qualified/requests.json](../docs/validation/proxy-auth-reuse-10.11/current/connections-qualified/requests.json) | Added | 6,143 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/continuous-qualified/candidate-terminal.json](../docs/validation/proxy-auth-reuse-10.11/current/continuous-qualified/candidate-terminal.json) | Added | 2,017 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/continuous-qualified/qualification.json](../docs/validation/proxy-auth-reuse-10.11/current/continuous-qualified/qualification.json) | Added | 271 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/crash-qualified/qualification.json](../docs/validation/proxy-auth-reuse-10.11/current/crash-qualified/qualification.json) | Added | 2,220 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/crash-qualified/requests.json](../docs/validation/proxy-auth-reuse-10.11/current/crash-qualified/requests.json) | Added | 2,599 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/curl-connections-qualified/qualification.json](../docs/validation/proxy-auth-reuse-10.11/current/curl-connections-qualified/qualification.json) | Added | 790 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/curl-connections-qualified/requests.json](../docs/validation/proxy-auth-reuse-10.11/current/curl-connections-qualified/requests.json) | Added | 1,787 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/direct-qualified/passed.json](../docs/validation/proxy-auth-reuse-10.11/current/direct-qualified/passed.json) | Added | 2,048 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/direct-qualified/requests.json](../docs/validation/proxy-auth-reuse-10.11/current/direct-qualified/requests.json) | Added | 584 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/direct-qualified/results.json](../docs/validation/proxy-auth-reuse-10.11/current/direct-qualified/results.json) | Added | 9,247 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/freshness-clock-qualified-final/qualification.json](../docs/validation/proxy-auth-reuse-10.11/current/freshness-clock-qualified-final/qualification.json) | Added | 234 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/freshness-clock-qualified-final/requests.json](../docs/validation/proxy-auth-reuse-10.11/current/freshness-clock-qualified-final/requests.json) | Added | 1,374 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/freshness-clock-qualified-final/results.json](../docs/validation/proxy-auth-reuse-10.11/current/freshness-clock-qualified-final/results.json) | Added | 4,386 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/freshness-clock-qualified/qualification.json](../docs/validation/proxy-auth-reuse-10.11/current/freshness-clock-qualified/qualification.json) | Added | 234 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/freshness-clock-qualified/requests.json](../docs/validation/proxy-auth-reuse-10.11/current/freshness-clock-qualified/requests.json) | Added | 1,377 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/freshness-clock-qualified/results.json](../docs/validation/proxy-auth-reuse-10.11/current/freshness-clock-qualified/results.json) | Added | 4,391 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/freshness-qualified-final/qualification.json](../docs/validation/proxy-auth-reuse-10.11/current/freshness-qualified-final/qualification.json) | Added | 147 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/freshness-qualified-final/requests.json](../docs/validation/proxy-auth-reuse-10.11/current/freshness-qualified-final/requests.json) | Added | 2,699 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/freshness-qualified-final/results.json](../docs/validation/proxy-auth-reuse-10.11/current/freshness-qualified-final/results.json) | Added | 7,217 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/freshness-qualified/qualification.json](../docs/validation/proxy-auth-reuse-10.11/current/freshness-qualified/qualification.json) | Added | 147 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/freshness-qualified/requests.json](../docs/validation/proxy-auth-reuse-10.11/current/freshness-qualified/requests.json) | Added | 2,699 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/freshness-qualified/results.json](../docs/validation/proxy-auth-reuse-10.11/current/freshness-qualified/results.json) | Added | 7,218 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/identity-qualified/actor/results.json](../docs/validation/proxy-auth-reuse-10.11/current/identity-qualified/actor/results.json) | Added | 6,342 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/identity-qualified/qualification.json](../docs/validation/proxy-auth-reuse-10.11/current/identity-qualified/qualification.json) | Added | 387 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/identity-qualified/requests.json](../docs/validation/proxy-auth-reuse-10.11/current/identity-qualified/requests.json) | Added | 3,624 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/initialization-alias-qualified/qualification.json](../docs/validation/proxy-auth-reuse-10.11/current/initialization-alias-qualified/qualification.json) | Added | 1,173 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/initialization-alias-qualified/requests.json](../docs/validation/proxy-auth-reuse-10.11/current/initialization-alias-qualified/requests.json) | Added | 580 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/media-runtime-source-pins.json](../docs/validation/proxy-auth-reuse-10.11/current/media-runtime-source-pins.json) | Added | 452 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/metadata-runtime-source-pins.json](../docs/validation/proxy-auth-reuse-10.11/current/metadata-runtime-source-pins.json) | Added | 612 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/parallel-qualified/qualification.json](../docs/validation/proxy-auth-reuse-10.11/current/parallel-qualified/qualification.json) | Added | 5,575 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/parallel-qualified/requests.json](../docs/validation/proxy-auth-reuse-10.11/current/parallel-qualified/requests.json) | Added | 9,691 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/post-qualified/native/results.json](../docs/validation/proxy-auth-reuse-10.11/current/post-qualified/native/results.json) | Added | 6,981 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/post-qualified/requests.json](../docs/validation/proxy-auth-reuse-10.11/current/post-qualified/requests.json) | Added | 3,117 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/proxy-qualified/qualification.json](../docs/validation/proxy-auth-reuse-10.11/current/proxy-qualified/qualification.json) | Added | 2,337 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/proxy-qualified/requests.json](../docs/validation/proxy-auth-reuse-10.11/current/proxy-qualified/requests.json) | Added | 15,626 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/qualified-BrowserIdentityChecks/results.json](../docs/validation/proxy-auth-reuse-10.11/current/qualified-BrowserIdentityChecks/results.json) | Added | 995 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/qualified-CurlRequestReuseChecks/results.json](../docs/validation/proxy-auth-reuse-10.11/current/qualified-CurlRequestReuseChecks/results.json) | Added | 1,766 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/qualified-DashMetadataTransportTests/results.json](../docs/validation/proxy-auth-reuse-10.11/current/qualified-DashMetadataTransportTests/results.json) | Added | 2,751 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/qualified-DashPendingVersionTests/results.json](../docs/validation/proxy-auth-reuse-10.11/current/qualified-DashPendingVersionTests/results.json) | Added | 2,433 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/qualified-DashResourceTransportTests/results.json](../docs/validation/proxy-auth-reuse-10.11/current/qualified-DashResourceTransportTests/results.json) | Added | 2,768 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/qualified-GaplessAacTailTests/results.json](../docs/validation/proxy-auth-reuse-10.11/current/qualified-GaplessAacTailTests/results.json) | Added | 2,272 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/qualified-HttpAdmissionTests/results.json](../docs/validation/proxy-auth-reuse-10.11/current/qualified-HttpAdmissionTests/results.json) | Added | 12,474 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/qualified-HttpGzipDecoderTests/results.json](../docs/validation/proxy-auth-reuse-10.11/current/qualified-HttpGzipDecoderTests/results.json) | Added | 1,523 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/qualified-HttpReadReservationTests/results.json](../docs/validation/proxy-auth-reuse-10.11/current/qualified-HttpReadReservationTests/results.json) | Added | 1,793 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/qualified-HttpRouteRetentionTests/results.json](../docs/validation/proxy-auth-reuse-10.11/current/qualified-HttpRouteRetentionTests/results.json) | Added | 1,172 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/qualified-RetiredDashBoundaryTests/results.json](../docs/validation/proxy-auth-reuse-10.11/current/qualified-RetiredDashBoundaryTests/results.json) | Added | 4,768 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/raw-runtime-source-pins.json](../docs/validation/proxy-auth-reuse-10.11/current/raw-runtime-source-pins.json) | Added | 911 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/resource-cancellation-qualified/actor/results.json](../docs/validation/proxy-auth-reuse-10.11/current/resource-cancellation-qualified/actor/results.json) | Added | 999 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/resource-cancellation-qualified/qualification.json](../docs/validation/proxy-auth-reuse-10.11/current/resource-cancellation-qualified/qualification.json) | Added | 1,378 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/resource-cancellation-qualified/requests.json](../docs/validation/proxy-auth-reuse-10.11/current/resource-cancellation-qualified/requests.json) | Added | 67 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/shared-url-qualified/diagnosis.json](../docs/validation/proxy-auth-reuse-10.11/current/shared-url-qualified/diagnosis.json) | Added | 540 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/shared-url-qualified/requests.json](../docs/validation/proxy-auth-reuse-10.11/current/shared-url-qualified/requests.json) | Added | 319 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/single-pass-qualified/qualification.json](../docs/validation/proxy-auth-reuse-10.11/current/single-pass-qualified/qualification.json) | Added | 37,839 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/single-pass-qualified/requests.json](../docs/validation/proxy-auth-reuse-10.11/current/single-pass-qualified/requests.json) | Added | 4,186 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/untrusted-tls-qualified/qualification.json](../docs/validation/proxy-auth-reuse-10.11/current/untrusted-tls-qualified/qualification.json) | Added | 852 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/untrusted-tls-qualified/requests.json](../docs/validation/proxy-auth-reuse-10.11/current/untrusted-tls-qualified/requests.json) | Added | 120 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/user-agent-qualified-final/actor/results.json](../docs/validation/proxy-auth-reuse-10.11/current/user-agent-qualified-final/actor/results.json) | Added | 4,759 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/user-agent-qualified-final/qualification.json](../docs/validation/proxy-auth-reuse-10.11/current/user-agent-qualified-final/qualification.json) | Added | 429 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/user-agent-qualified-final/requests.json](../docs/validation/proxy-auth-reuse-10.11/current/user-agent-qualified-final/requests.json) | Added | 2,772 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/wire-qualified-final/actor/results.json](../docs/validation/proxy-auth-reuse-10.11/current/wire-qualified-final/actor/results.json) | Added | 1,027 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/wire-qualified-final/qualification.json](../docs/validation/proxy-auth-reuse-10.11/current/wire-qualified-final/qualification.json) | Added | 1,372 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/wire-qualified-final/requests.json](../docs/validation/proxy-auth-reuse-10.11/current/wire-qualified-final/requests.json) | Added | 2,303 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/wire-qualified/actor/results.json](../docs/validation/proxy-auth-reuse-10.11/current/wire-qualified/actor/results.json) | Added | 1,027 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/wire-qualified/qualification.json](../docs/validation/proxy-auth-reuse-10.11/current/wire-qualified/qualification.json) | Added | 1,372 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/current/wire-qualified/requests.json](../docs/validation/proxy-auth-reuse-10.11/current/wire-qualified/requests.json) | Added | 2,303 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/dependency-audit.json](../docs/validation/proxy-auth-reuse-10.11/dependency-audit.json) | Added | 4,720 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/early-core-record.json](../docs/validation/proxy-auth-reuse-10.11/early-core-record.json) | Added | 8,682 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/http-unit-build.json](../docs/validation/proxy-auth-reuse-10.11/http-unit-build.json) | Added | 827 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/initial-build-result.json](../docs/validation/proxy-auth-reuse-10.11/initial-build-result.json) | Added | 126,838 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/manifest.json](../docs/validation/proxy-auth-reuse-10.11/manifest.json) | Added | 30,510 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-expanded/curl-auth/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-expanded/curl-auth/capture-results.json) | Added | 6,726 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-expanded/curl-loopback/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-expanded/curl-loopback/capture-results.json) | Added | 6,696 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-expanded/curl-parallel/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-expanded/curl-parallel/capture-results.json) | Added | 6,766 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-expanded/curl-rejected/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-expanded/curl-rejected/capture-results.json) | Added | 254 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-expanded/curl-rotate/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-expanded/curl-rotate/capture-results.json) | Added | 6,746 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-expanded/qualification.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-expanded/qualification.json) | Added | 2,109 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-expanded/requests.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-expanded/requests.json) | Added | 15,002 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-expanded/winhttp/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-expanded/winhttp/capture-results.json) | Added | 6,706 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-final/curl-auth/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-final/curl-auth/capture-results.json) | Added | 6,726 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-final/curl-loopback/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-final/curl-loopback/capture-results.json) | Added | 6,696 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-final/curl-rejected/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-final/curl-rejected/capture-results.json) | Added | 254 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-final/curl-rotate/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-final/curl-rotate/capture-results.json) | Added | 6,746 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-final/qualification.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-final/qualification.json) | Added | 1,821 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-final/requests.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-final/requests.json) | Added | 11,472 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-final/winhttp/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-final/winhttp/capture-results.json) | Added | 6,706 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-three-workers/curl-auth/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-three-workers/curl-auth/capture-results.json) | Added | 6,728 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-three-workers/curl-loopback/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-three-workers/curl-loopback/capture-results.json) | Added | 6,698 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-three-workers/curl-parallel/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-three-workers/curl-parallel/capture-results.json) | Added | 19,329 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-three-workers/curl-rejected/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-three-workers/curl-rejected/capture-results.json) | Added | 254 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-three-workers/curl-rotate/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-three-workers/curl-rotate/capture-results.json) | Added | 6,748 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-three-workers/qualification.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-three-workers/qualification.json) | Added | 2,337 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-three-workers/requests.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-three-workers/requests.json) | Added | 20,968 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-three-workers/winhttp/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy-three-workers/winhttp/capture-results.json) | Added | 6,708 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy/curl-auth/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy/curl-auth/capture-results.json) | Added | 6,726 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy/curl-loopback/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy/curl-loopback/capture-results.json) | Added | 6,696 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy/curl-rotate/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy/curl-rotate/capture-results.json) | Added | 594 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy/requests.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy/requests.json) | Added | 9,277 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy/winhttp/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/frozen-proxy/winhttp/capture-results.json) | Added | 6,706 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified-expanded/curl-auth/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified-expanded/curl-auth/capture-results.json) | Added | 6,726 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified-expanded/curl-loopback/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified-expanded/curl-loopback/capture-results.json) | Added | 6,696 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified-expanded/curl-parallel/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified-expanded/curl-parallel/capture-results.json) | Added | 6,766 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified-expanded/curl-rejected/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified-expanded/curl-rejected/capture-results.json) | Added | 254 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified-expanded/curl-rotate/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified-expanded/curl-rotate/capture-results.json) | Added | 6,746 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified-expanded/qualification.json](../docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified-expanded/qualification.json) | Added | 2,110 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified-expanded/requests.json](../docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified-expanded/requests.json) | Added | 11,964 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified-expanded/winhttp/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified-expanded/winhttp/capture-results.json) | Added | 6,706 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified/curl-auth/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified/curl-auth/capture-results.json) | Added | 6,726 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified/curl-loopback/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified/curl-loopback/capture-results.json) | Added | 6,696 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified/curl-rejected/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified/curl-rejected/capture-results.json) | Added | 254 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified/curl-rotate/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified/curl-rotate/capture-results.json) | Added | 6,746 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified/qualification.json](../docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified/qualification.json) | Added | 1,822 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified/requests.json](../docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified/requests.json) | Added | 9,562 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified/winhttp/capture-results.json](../docs/validation/proxy-auth-reuse-10.11/pilots/proxy-qualified/winhttp/capture-results.json) | Added | 6,706 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/pilots/user-agent-qualified/requests.json](../docs/validation/proxy-auth-reuse-10.11/pilots/user-agent-qualified/requests.json) | Added | 2,776 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-provenance.json](../docs/validation/proxy-auth-reuse-10.11/source-provenance.json) | Added | 6,512 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/benchmarks__speed__curl_request_reuse_checks.cpp.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/benchmarks__speed__curl_request_reuse_checks.cpp.txt) | Added | 2,996 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/browser__chromium__manifest.json.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/browser__chromium__manifest.json.txt) | Added | 2,251 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/browser__firefox__manifest.json.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/browser__firefox__manifest.json.txt) | Added | 2,485 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/build-alias.py.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/build-alias.py.txt) | Added | 1,412 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/build-browser-identity.py.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/build-browser-identity.py.txt) | Added | 1,412 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/build-cancellation.py.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/build-cancellation.py.txt) | Added | 1,417 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/build-curl-reuse.py.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/build-curl-reuse.py.txt) | Added | 1,411 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/build-extra.py.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/build-extra.py.txt) | Added | 267 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/build-final.py.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/build-final.py.txt) | Added | 7,099 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/build-http-units.py.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/build-http-units.py.txt) | Added | 1,406 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/build.py.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/build.py.txt) | Added | 7,122 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/export.py.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/export.py.txt) | Added | 5,177 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/final-additional-validation.py.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/final-additional-validation.py.txt) | Added | 1,256 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/final-finish-validation.py.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/final-finish-validation.py.txt) | Added | 824 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/final-media-validation.py.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/final-media-validation.py.txt) | Added | 2,034 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/final-metadata-validation-final.py.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/final-metadata-validation-final.py.txt) | Added | 1,489 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/final-metadata-validation.py.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/final-metadata-validation.py.txt) | Added | 1,465 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/final-raw-validation.py.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/final-raw-validation.py.txt) | Added | 2,263 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/frozen-10.10-CurlHttp.hpp.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/frozen-10.10-CurlHttp.hpp.txt) | Added | 22,018 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/initial-10.11-CurlHttp.hpp.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/initial-10.11-CurlHttp.hpp.txt) | Added | 23,476 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/native__CurlHttp.hpp.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/native__CurlHttp.hpp.txt) | Added | 23,667 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/native__CurlRequestReuse.hpp.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/native__CurlRequestReuse.hpp.txt) | Added | 1,327 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/native__Transfer.cpp.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/native__Transfer.cpp.txt) | Added | 210,683 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/native__Version.hpp.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/native__Version.hpp.txt) | Added | 125 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/tests__dash-resource-anonymous.native-live.py.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/tests__dash-resource-anonymous.native-live.py.txt) | Added | 5,008 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/tests__dash-resource-proxy.native-live.py.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/tests__dash-resource-proxy.native-live.py.txt) | Added | 9,533 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/tests__dash-resource-untrusted-tls.native-live.py.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/tests__dash-resource-untrusted-tls.native-live.py.txt) | Added | 5,161 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/source-snapshot/verify.py.txt](../docs/validation/proxy-auth-reuse-10.11/source-snapshot/verify.py.txt) | Added | 16,326 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/user-agent-qualified.log](../docs/validation/proxy-auth-reuse-10.11/user-agent-qualified.log) | Added | 799 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/proxy-auth-reuse-10.11/verification.json](../docs/validation/proxy-auth-reuse-10.11/verification.json) | Added | 4,874 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/queue-menu-language-10.76/results.json](../docs/validation/queue-menu-language-10.76/results.json) | Added | 254,339 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/reference-ui-audit-11.83/progress-96.png](../docs/validation/reference-ui-audit-11.83/progress-96.png) | Added | 17,861 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/reference-ui-audit-11.83/progress-panel-365-192.png](../docs/validation/reference-ui-audit-11.83/progress-panel-365-192.png) | Added | 36,858 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/reference-ui-audit-11.83/results.json](../docs/validation/reference-ui-audit-11.83/results.json) | Added | 506,563 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/refresh-crash-qualification-10.88/results.json](../docs/validation/refresh-crash-qualification-10.88/results.json) | Added | 18,752 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/refresh-proposal-admission-10.88/results.json](../docs/validation/refresh-proposal-admission-10.88/results.json) | Added | 103,049 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/removal-acknowledgement-11.19/results.json](../docs/validation/removal-acknowledgement-11.19/results.json) | Added | 1,466,277 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/removal-persistence-11.16/results.json](../docs/validation/removal-persistence-11.16/results.json) | Added | 1,156,762 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/removal-preferences-11.50/results.json](../docs/validation/removal-preferences-11.50/results.json) | Added | 2,149,611 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/removal-validation-11.15/results.json](../docs/validation/removal-validation-11.15/results.json) | Added | 1,077,373 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/replacement-automatic-refresh-11.3/results.json](../docs/validation/replacement-automatic-refresh-11.3/results.json) | Added | 999,055 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/replacement-review-refresh-10.97/results.json](../docs/validation/replacement-review-refresh-10.97/results.json) | Added | 3,906,369 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/response-reservation-11.24/results.json](../docs/validation/response-reservation-11.24/results.json) | Added | 943,037 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/restart-ancestry-11.60/results.json](../docs/validation/restart-ancestry-11.60/results.json) | Added | 804,688 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/restart-anchor-11.90/results.json](../docs/validation/restart-anchor-11.90/results.json) | Added | 983,998 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/restart-caller-audit-11.89/results.json](../docs/validation/restart-caller-audit-11.89/results.json) | Added | 1,023,432 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/restart-chain-cleanup-11.31/results.json](../docs/validation/restart-chain-cleanup-11.31/results.json) | Added | 939,882 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/restart-committed-11.62/results.json](../docs/validation/restart-committed-11.62/results.json) | Added | 1,579,312 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/restart-decision-11.91/results.json](../docs/validation/restart-decision-11.91/results.json) | Added | 1,081,698 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/restart-descriptors-11.72/results.json](../docs/validation/restart-descriptors-11.72/results.json) | Added | 3,077,433 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/restart-discovery-11.58/results.json](../docs/validation/restart-discovery-11.58/results.json) | Added | 2,995,340 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/restart-draft-creation-11.73/results.json](../docs/validation/restart-draft-creation-11.73/results.json) | Added | 841,596 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/restart-input-image-11.57/results.json](../docs/validation/restart-input-image-11.57/results.json) | Added | 1,161,011 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/restart-lifetime-11.56/results.json](../docs/validation/restart-lifetime-11.56/results.json) | Added | 1,084,863 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/restart-live-protection-11.55/results.json](../docs/validation/restart-live-protection-11.55/results.json) | Added | 1,007,629 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/restart-lock-audit-11.55/results.json](../docs/validation/restart-lock-audit-11.55/results.json) | Added | 133,438 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/restart-owner-refusal-11.81/results.json](../docs/validation/restart-owner-refusal-11.81/results.json) | Added | 1,435,453 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/restart-preview-11.59/results.json](../docs/validation/restart-preview-11.59/results.json) | Added | 567,392 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/restart-records-11.70/results.json](../docs/validation/restart-records-11.70/results.json) | Added | 2,467,211 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/restart-rejected-11.61/results.json](../docs/validation/restart-rejected-11.61/results.json) | Added | 1,502,601 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/restart-unavailable-11.63/results.json](../docs/validation/restart-unavailable-11.63/results.json) | Added | 1,657,222 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/retirement-files-11.18/results.json](../docs/validation/retirement-files-11.18/results.json) | Added | 1,357,890 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/retiring-capture-11.17/results.json](../docs/validation/retiring-capture-11.17/results.json) | Added | 1,309,810 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/review-discard-persistence-10.93/results.json](../docs/validation/review-discard-persistence-10.93/results.json) | Added | 285,833 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/review-new-persistence-10.94/results.json](../docs/validation/review-new-persistence-10.94/results.json) | Added | 497,636 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/review-refresh-persistence-10.95/results.json](../docs/validation/review-refresh-persistence-10.95/results.json) | Added | 853,857 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/review-retention-11.7/results.json](../docs/validation/review-retention-11.7/results.json) | Added | 1,045,960 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/root-control-11.71/results.json](../docs/validation/root-control-11.71/results.json) | Added | 2,716,838 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/root-position-11.92/results.json](../docs/validation/root-position-11.92/results.json) | Added | 2,062,948 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/scheduled-admission-publication-11.28/results.json](../docs/validation/scheduled-admission-publication-11.28/results.json) | Added | 1,928,778 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/staged-post-body-retention-11.11/browser-final.log](../docs/validation/staged-post-body-retention-11.11/browser-final.log) | Added | 5,908 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/staged-post-body-retention-11.11/browser-fixture-failure.log](../docs/validation/staged-post-body-retention-11.11/browser-fixture-failure.log) | Added | 4,584 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/staged-post-body-retention-11.11/results.json](../docs/validation/staged-post-body-retention-11.11/results.json) | Added | 766,808 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/stopped-file-info-response-11.2/results.json](../docs/validation/stopped-file-info-response-11.2/results.json) | Added | 445,516 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/synchronization-publication-11.34/results.json](../docs/validation/synchronization-publication-11.34/results.json) | Added | 797,080 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/synchronization-restart-guards-11.80/results.json](../docs/validation/synchronization-restart-guards-11.80/results.json) | Added | 3,619,166 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/synchronization-result-11.38/results.json](../docs/validation/synchronization-result-11.38/results.json) | Added | 532,511 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/temporary-open-retry-10.96/results.json](../docs/validation/temporary-open-retry-10.96/results.json) | Added | 3,999,304 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/tip-ui-10.73/results.json](../docs/validation/tip-ui-10.73/results.json) | Added | 68,006 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/toolbar-catalog-10.79/results.json](../docs/validation/toolbar-catalog-10.79/results.json) | Added | 692,169 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/toolbar-skin-read-11.84/results.json](../docs/validation/toolbar-skin-read-11.84/results.json) | Added | 794,538 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/tray-menu-reader-10.78/results.json](../docs/validation/tray-menu-reader-10.78/results.json) | Added | 706,487 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/tray-registration-10.99/results.json](../docs/validation/tray-registration-10.99/results.json) | Added | 1,335,213 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/ui-parity-10.9/asset-provenance.json](../docs/validation/ui-parity-10.9/asset-provenance.json) | Added | 4,480 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/ui-parity-10.9/build.json](../docs/validation/ui-parity-10.9/build.json) | Added | 9,100 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/ui-parity-10.9/build.log](../docs/validation/ui-parity-10.9/build.log) | Added | 3,037 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/ui-parity-10.9/manifest.json](../docs/validation/ui-parity-10.9/manifest.json) | Added | 1,446 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/ui-parity-10.9/observation.json](../docs/validation/ui-parity-10.9/observation.json) | Added | 2,222 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/ui-parity-10.9/source-provenance.json](../docs/validation/ui-parity-10.9/source-provenance.json) | Added | 947 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/ui-parity-10.9/source-snapshot/build.py.txt](../docs/validation/ui-parity-10.9/source-snapshot/build.py.txt) | Added | 1,946 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/ui-parity-10.9/source-snapshot/production-App.cpp.txt](../docs/validation/ui-parity-10.9/source-snapshot/production-App.cpp.txt) | Added | 192,844 | Sanitized evidence / diagnostic log / owned render |
| [docs/validation/ui-parity-10.9/source-snapshot/udm_ui_comparison.cpp.txt](../docs/validation/ui-parity-10.9/source-snapshot/udm_ui_comparison.cpp.txt) | Added | 1,330 | Sanitized evidence / diagnostic log / owned render |
| [native/AboutUi.hpp](../native/AboutUi.hpp) | Modified | 4,503 | Native implementation/interface or build configuration |
| [native/AcknowledgementBindingTests.cpp](../native/AcknowledgementBindingTests.cpp) | Added | 7,352 | Native test/fixture |
| [native/AddAddressDownloadUiTests.cpp](../native/AddAddressDownloadUiTests.cpp) | Added | 9,437 | Native test/fixture |
| [native/AddAddressHistoryTask.hpp](../native/AddAddressHistoryTask.hpp) | Added | 3,649 | Native implementation/interface or build configuration |
| [native/AddAddressHistoryTaskTests.cpp](../native/AddAddressHistoryTaskTests.cpp) | Added | 4,881 | Native test/fixture |
| [native/AddAddressUiTests.cpp](../native/AddAddressUiTests.cpp) | Added | 13,914 | Native test/fixture |
| [native/App.cpp](../native/App.cpp) | Modified | 240,872 | Native implementation/interface or build configuration |
| [native/AppearanceCommandUi.hpp](../native/AppearanceCommandUi.hpp) | Modified | 3,805 | Native implementation/interface or build configuration |
| [native/AppearanceSettingsTask.hpp](../native/AppearanceSettingsTask.hpp) | Modified | 6,645 | Native implementation/interface or build configuration |
| [native/AsyncFileIconWakeTests.cpp](../native/AsyncFileIconWakeTests.cpp) | Added | 10,161 | Native test/fixture |
| [native/AsyncFileIcons.hpp](../native/AsyncFileIcons.hpp) | Modified | 8,891 | Native implementation/interface or build configuration |
| [native/AtomicTemporaryOpenTests.cpp](../native/AtomicTemporaryOpenTests.cpp) | Added | 9,637 | Native test/fixture |
| [native/AutomationMain.cpp](../native/AutomationMain.cpp) | Modified | 3,780 | Native implementation/interface or build configuration |
| [native/Backup.hpp](../native/Backup.hpp) | Modified | 12,004 | Native implementation/interface or build configuration |
| [native/BatchAdmissionTask.hpp](../native/BatchAdmissionTask.hpp) | Modified | 4,771 | Native implementation/interface or build configuration |
| [native/BatchAdmissionTests.cpp](../native/BatchAdmissionTests.cpp) | Modified | 13,316 | Native test/fixture |
| [native/BatchInitialTask.hpp](../native/BatchInitialTask.hpp) | Modified | 5,346 | Native implementation/interface or build configuration |
| [native/BatchInitialTaskTests.cpp](../native/BatchInitialTaskTests.cpp) | Modified | 6,052 | Native test/fixture |
| [native/BatchPublicationFixture.hpp](../native/BatchPublicationFixture.hpp) | Added | 3,590 | Native test/fixture |
| [native/BatchPublicationTests.cpp](../native/BatchPublicationTests.cpp) | Added | 11,182 | Native test/fixture |
| [native/Bridge.cpp](../native/Bridge.cpp) | Modified | 51,518 | Native implementation/interface or build configuration |
| [native/BrowserIntegrationTask.hpp](../native/BrowserIntegrationTask.hpp) | Modified | 9,240 | Native implementation/interface or build configuration |
| [native/BrowserIntegrationTaskTests.cpp](../native/BrowserIntegrationTaskTests.cpp) | Modified | 9,838 | Native test/fixture |
| [native/BrowserPreparedRouteUiTests.cpp](../native/BrowserPreparedRouteUiTests.cpp) | Added | 3,884 | Native test/fixture |
| [native/BrowserPresentationRestoreTask.hpp](../native/BrowserPresentationRestoreTask.hpp) | Added | 2,810 | Native implementation/interface or build configuration |
| [native/BrowserPresentationRestoreTests.cpp](../native/BrowserPresentationRestoreTests.cpp) | Added | 4,686 | Native test/fixture |
| [native/BrowserPresentationRestoreUiTests.cpp](../native/BrowserPresentationRestoreUiTests.cpp) | Added | 9,274 | Native test/fixture |
| [native/BrowserRoutePreparationTask.hpp](../native/BrowserRoutePreparationTask.hpp) | Added | 4,538 | Native implementation/interface or build configuration |
| [native/BrowserRoutePreparationTests.cpp](../native/BrowserRoutePreparationTests.cpp) | Added | 10,004 | Native test/fixture |
| [native/BrowserSession.hpp](../native/BrowserSession.hpp) | Modified | 7,007 | Native implementation/interface or build configuration |
| [native/CanonicalAdmission.hpp](../native/CanonicalAdmission.hpp) | Added | 5,902 | Native implementation/interface or build configuration |
| [native/CaptureAdmission.cpp](../native/CaptureAdmission.cpp) | Modified | 123,861 | Native implementation/interface or build configuration |
| [native/CaptureControlOutcomeTests.cpp](../native/CaptureControlOutcomeTests.cpp) | Added | 5,672 | Native test/fixture |
| [native/CaptureControlResolutionTests.cpp](../native/CaptureControlResolutionTests.cpp) | Added | 4,519 | Native test/fixture |
| [native/CapturePreviewSelectionTests.cpp](../native/CapturePreviewSelectionTests.cpp) | Added | 4,925 | Native test/fixture |
| [native/CaptureProjectionWitnessTests.cpp](../native/CaptureProjectionWitnessTests.cpp) | Added | 7,425 | Native test/fixture |
| [native/CaptureReceipts.hpp](../native/CaptureReceipts.hpp) | Modified | 7,122 | Native implementation/interface or build configuration |
| [native/CaptureReviewBlockingUiProbe.cpp](../native/CaptureReviewBlockingUiProbe.cpp) | Added | 5,537 | Native implementation/interface or build configuration |
| [native/CaptureReviewDiscardCrashTests.cpp](../native/CaptureReviewDiscardCrashTests.cpp) | Added | 5,938 | Native test/fixture |
| [native/CaptureReviewExitUiTests.cpp](../native/CaptureReviewExitUiTests.cpp) | Added | 8,941 | Native test/fixture |
| [native/CaptureReviewFixture.hpp](../native/CaptureReviewFixture.hpp) | Added | 5,355 | Native test/fixture |
| [native/CaptureReviewMixedCrashTests.cpp](../native/CaptureReviewMixedCrashTests.cpp) | Added | 14,446 | Native test/fixture |
| [native/CaptureReviewMixedTests.cpp](../native/CaptureReviewMixedTests.cpp) | Added | 12,860 | Native test/fixture |
| [native/CaptureReviewNewCrashTests.cpp](../native/CaptureReviewNewCrashTests.cpp) | Added | 6,866 | Native test/fixture |
| [native/CaptureReviewNewTests.cpp](../native/CaptureReviewNewTests.cpp) | Added | 12,191 | Native test/fixture |
| [native/CaptureReviewPublicationTests.cpp](../native/CaptureReviewPublicationTests.cpp) | Added | 10,954 | Native test/fixture |
| [native/CaptureReviewRefreshCrashTests.cpp](../native/CaptureReviewRefreshCrashTests.cpp) | Added | 8,849 | Native test/fixture |
| [native/CaptureReviewRefreshTests.cpp](../native/CaptureReviewRefreshTests.cpp) | Added | 13,063 | Native test/fixture |
| [native/CaptureReviewTask.hpp](../native/CaptureReviewTask.hpp) | Added | 5,686 | Native implementation/interface or build configuration |
| [native/CaptureReviewTaskTests.cpp](../native/CaptureReviewTaskTests.cpp) | Added | 12,246 | Native test/fixture |
| [native/CaptureReviewUi.hpp](../native/CaptureReviewUi.hpp) | Modified | 5,722 | Native implementation/interface or build configuration |
| [native/CaptureReviewUiTests.cpp](../native/CaptureReviewUiTests.cpp) | Added | 11,812 | Native test/fixture |
| [native/CaptureStorePublicationTests.cpp](../native/CaptureStorePublicationTests.cpp) | Added | 14,864 | Native test/fixture |
| [native/CaptureTransactions.hpp](../native/CaptureTransactions.hpp) | Modified | 5,020 | Native implementation/interface or build configuration |
| [native/CapturedResponseTestAccess.hpp](../native/CapturedResponseTestAccess.hpp) | Modified | 435 | Native test/fixture |
| [native/Catalog.hpp](../native/Catalog.hpp) | Modified | 11,808 | Native implementation/interface or build configuration |
| [native/CatalogAdmissionRegistry.hpp](../native/CatalogAdmissionRegistry.hpp) | Modified | 18,777 | Native implementation/interface or build configuration |
| [native/CatalogAdmissionRegistryTests.cpp](../native/CatalogAdmissionRegistryTests.cpp) | Modified | 13,610 | Native test/fixture |
| [native/CatalogAdmissionReservation.hpp](../native/CatalogAdmissionReservation.hpp) | Modified | 19,009 | Native implementation/interface or build configuration |
| [native/CatalogAdmissionReservationTests.cpp](../native/CatalogAdmissionReservationTests.cpp) | Modified | 15,593 | Native test/fixture |
| [native/CatalogAmbiguityTests.cpp](../native/CatalogAmbiguityTests.cpp) | Added | 3,747 | Native test/fixture |
| [native/CatalogBoundaryTests.cpp](../native/CatalogBoundaryTests.cpp) | Added | 9,252 | Native test/fixture |
| [native/CatalogCompatibility.hpp](../native/CatalogCompatibility.hpp) | Added | 4,349 | Native implementation/interface or build configuration |
| [native/CatalogCompatibilityTests.cpp](../native/CatalogCompatibilityTests.cpp) | Added | 8,664 | Native test/fixture |
| [native/CatalogDirectoryLease.hpp](../native/CatalogDirectoryLease.hpp) | Added | 1,902 | Native implementation/interface or build configuration |
| [native/CatalogDirectoryLeaseTests.cpp](../native/CatalogDirectoryLeaseTests.cpp) | Added | 9,178 | Native test/fixture |
| [native/CatalogFormat.hpp](../native/CatalogFormat.hpp) | Added | 4,325 | Native implementation/interface or build configuration |
| [native/CatalogFormatTests.cpp](../native/CatalogFormatTests.cpp) | Added | 16,971 | Native test/fixture |
| [native/CatalogOriginTests.cpp](../native/CatalogOriginTests.cpp) | Added | 21,131 | Native test/fixture |
| [native/CatalogRootLease.hpp](../native/CatalogRootLease.hpp) | Added | 5,352 | Native implementation/interface or build configuration |
| [native/CatalogRootOrigin.hpp](../native/CatalogRootOrigin.hpp) | Added | 18,320 | Native implementation/interface or build configuration |
| [native/CatalogRootOwnershipTests.cpp](../native/CatalogRootOwnershipTests.cpp) | Added | 8,602 | Native test/fixture |
| [native/CategoryImageData.hpp](../native/CategoryImageData.hpp) | Added | 164,024 | Native implementation/interface or build configuration |
| [native/CategoryImageStartupUiTests.cpp](../native/CategoryImageStartupUiTests.cpp) | Added | 4,741 | Native test/fixture |
| [native/CategoryImageTests.cpp](../native/CategoryImageTests.cpp) | Added | 6,787 | Native test/fixture |
| [native/CategoryImages.hpp](../native/CategoryImages.hpp) | Added | 2,788 | Native implementation/interface or build configuration |
| [native/CategoryPropertiesTask.hpp](../native/CategoryPropertiesTask.hpp) | Modified | 4,397 | Native implementation/interface or build configuration |
| [native/CategoryPropertiesTaskTests.cpp](../native/CategoryPropertiesTaskTests.cpp) | Modified | 6,990 | Native test/fixture |
| [native/CliAdmissionPublicationTests.cpp](../native/CliAdmissionPublicationTests.cpp) | Added | 9,142 | Native test/fixture |
| [native/ColumnSettingsTask.hpp](../native/ColumnSettingsTask.hpp) | Modified | 5,692 | Native implementation/interface or build configuration |
| [native/ColumnSettingsTaskTests.cpp](../native/ColumnSettingsTaskTests.cpp) | Modified | 9,133 | Native test/fixture |
| [native/CompletedCheckpointTests.cpp](../native/CompletedCheckpointTests.cpp) | Modified | 25,240 | Native test/fixture |
| [native/CompletionActionContentionUiTests.cpp](../native/CompletionActionContentionUiTests.cpp) | Modified | 9,673 | Native test/fixture |
| [native/CompletionAddressReader.hpp](../native/CompletionAddressReader.hpp) | Added | 4,657 | Native implementation/interface or build configuration |
| [native/CompletionAddressReaderTests.cpp](../native/CompletionAddressReaderTests.cpp) | Added | 4,884 | Native test/fixture |
| [native/CompletionAddressUiTests.cpp](../native/CompletionAddressUiTests.cpp) | Added | 5,991 | Native test/fixture |
| [native/CompletionCatalogUiTests.cpp](../native/CompletionCatalogUiTests.cpp) | Added | 14,370 | Native test/fixture |
| [native/CompletionClaimTask.hpp](../native/CompletionClaimTask.hpp) | Modified | 2,601 | Native implementation/interface or build configuration |
| [native/CompletionClaimTaskTests.cpp](../native/CompletionClaimTaskTests.cpp) | Modified | 7,414 | Native test/fixture |
| [native/CompletionCountdown.hpp](../native/CompletionCountdown.hpp) | Modified | 4,218 | Native implementation/interface or build configuration |
| [native/CompletionDialogUiTests.cpp](../native/CompletionDialogUiTests.cpp) | Modified | 44,777 | Native test/fixture |
| [native/CompletionModalFence.hpp](../native/CompletionModalFence.hpp) | Modified | 5,113 | Native implementation/interface or build configuration |
| [native/CompletionModalFenceTests.cpp](../native/CompletionModalFenceTests.cpp) | Modified | 7,288 | Native test/fixture |
| [native/CompletionPhysicalUiTests.cpp](../native/CompletionPhysicalUiTests.cpp) | Added | 10,775 | Native test/fixture |
| [native/CompletionPreparationUiTests.cpp](../native/CompletionPreparationUiTests.cpp) | Added | 10,081 | Native test/fixture |
| [native/CompletionReadinessTask.hpp](../native/CompletionReadinessTask.hpp) | Modified | 3,138 | Native implementation/interface or build configuration |
| [native/CompletionReadinessTaskTests.cpp](../native/CompletionReadinessTaskTests.cpp) | Modified | 6,044 | Native test/fixture |
| [native/ControlCatalogSave.hpp](../native/ControlCatalogSave.hpp) | Added | 1,267 | Native implementation/interface or build configuration |
| [native/ControlPublicationTests.cpp](../native/ControlPublicationTests.cpp) | Added | 16,737 | Native test/fixture |
| [native/Core.cpp](../native/Core.cpp) | Modified | 133,196 | Native implementation/interface or build configuration |
| [native/Core.hpp](../native/Core.hpp) | Modified | 36,603 | Native implementation/interface or build configuration |
| [native/CreatedRestartDraft.hpp](../native/CreatedRestartDraft.hpp) | Added | 6,645 | Native implementation/interface or build configuration |
| [native/CreatedRestartGenerationTests.cpp](../native/CreatedRestartGenerationTests.cpp) | Added | 12,657 | Native test/fixture |
| [native/CurlHttp.hpp](../native/CurlHttp.hpp) | Modified | 23,667 | Native implementation/interface or build configuration |
| [native/CurlRequestReuse.hpp](../native/CurlRequestReuse.hpp) | Added | 1,327 | Native implementation/interface or build configuration |
| [native/DesktopUi.hpp](../native/DesktopUi.hpp) | Modified | 13,868 | Native implementation/interface or build configuration |
| [native/DetachedMediaAdmissionTests.cpp](../native/DetachedMediaAdmissionTests.cpp) | Modified | 23,650 | Native test/fixture |
| [native/DetachedRemovalCoordinatorTests.cpp](../native/DetachedRemovalCoordinatorTests.cpp) | Added | 13,949 | Native test/fixture |
| [native/DirectAudioAdmissionTests.cpp](../native/DirectAudioAdmissionTests.cpp) | Added | 13,547 | Native test/fixture |
| [native/DirectAudioAdmissionUiTests.cpp](../native/DirectAudioAdmissionUiTests.cpp) | Added | 9,860 | Native test/fixture |
| [native/DownloadInfoUi.hpp](../native/DownloadInfoUi.hpp) | Modified | 83,727 | Native implementation/interface or build configuration |
| [native/DownloadMenuTask.hpp](../native/DownloadMenuTask.hpp) | Modified | 2,926 | Native implementation/interface or build configuration |
| [native/DownloadMenuTaskTests.cpp](../native/DownloadMenuTaskTests.cpp) | Modified | 5,789 | Native test/fixture |
| [native/DownloadRefreshTask.hpp](../native/DownloadRefreshTask.hpp) | Modified | 15,207 | Native implementation/interface or build configuration |
| [native/DownloadRefreshTaskTests.cpp](../native/DownloadRefreshTaskTests.cpp) | Modified | 15,427 | Native test/fixture |
| [native/DownloadRefreshUi.hpp](../native/DownloadRefreshUi.hpp) | Modified | 14,667 | Native implementation/interface or build configuration |
| [native/DownloadStatusLanguageUiTests.cpp](../native/DownloadStatusLanguageUiTests.cpp) | Added | 9,764 | Native test/fixture |
| [native/DownloadStatusText.hpp](../native/DownloadStatusText.hpp) | Added | 2,952 | Native implementation/interface or build configuration |
| [native/DownloadStatusTextTests.cpp](../native/DownloadStatusTextTests.cpp) | Added | 5,637 | Native test/fixture |
| [native/DownloadedFileTask.hpp](../native/DownloadedFileTask.hpp) | Added | 2,033 | Native implementation/interface or build configuration |
| [native/DragUi.hpp](../native/DragUi.hpp) | Modified | 4,920 | Native implementation/interface or build configuration |
| [native/DropdownReferenceUiTests.cpp](../native/DropdownReferenceUiTests.cpp) | Added | 9,902 | Native test/fixture |
| [native/DuplicateAcknowledgement.hpp](../native/DuplicateAcknowledgement.hpp) | Added | 1,502 | Native implementation/interface or build configuration |
| [native/DuplicateAcknowledgementTests.cpp](../native/DuplicateAcknowledgementTests.cpp) | Added | 21,476 | Native test/fixture |
| [native/DuplicateChoiceBinding.hpp](../native/DuplicateChoiceBinding.hpp) | Added | 1,179 | Native implementation/interface or build configuration |
| [native/DuplicateChoicePersistence.hpp](../native/DuplicateChoicePersistence.hpp) | Added | 26,243 | Native implementation/interface or build configuration |
| [native/DuplicateChoicePersistenceTests.cpp](../native/DuplicateChoicePersistenceTests.cpp) | Added | 22,398 | Native test/fixture |
| [native/DuplicateDecisionRetentionTests.cpp](../native/DuplicateDecisionRetentionTests.cpp) | Added | 6,809 | Native test/fixture |
| [native/DuplicateDecisionTask.hpp](../native/DuplicateDecisionTask.hpp) | Modified | 9,803 | Native implementation/interface or build configuration |
| [native/DuplicateRemovalCoordinator.hpp](../native/DuplicateRemovalCoordinator.hpp) | Added | 3,984 | Native implementation/interface or build configuration |
| [native/DuplicateRemovalPersistenceTests.cpp](../native/DuplicateRemovalPersistenceTests.cpp) | Added | 17,579 | Native test/fixture |
| [native/DuplicateRemovalPlan.hpp](../native/DuplicateRemovalPlan.hpp) | Added | 8,726 | Native implementation/interface or build configuration |
| [native/DuplicateRemovalPlanTests.cpp](../native/DuplicateRemovalPlanTests.cpp) | Added | 18,208 | Native test/fixture |
| [native/DuplicateReplacementContext.hpp](../native/DuplicateReplacementContext.hpp) | Added | 1,819 | Native implementation/interface or build configuration |
| [native/DuplicateReplacementPersistenceTests.cpp](../native/DuplicateReplacementPersistenceTests.cpp) | Added | 26,685 | Native test/fixture |
| [native/DuplicateRetirement.hpp](../native/DuplicateRetirement.hpp) | Added | 2,243 | Native implementation/interface or build configuration |
| [native/DuplicateRetirementInventory.hpp](../native/DuplicateRetirementInventory.hpp) | Added | 25,491 | Native implementation/interface or build configuration |
| [native/DuplicateRetirementTests.cpp](../native/DuplicateRetirementTests.cpp) | Added | 18,923 | Native test/fixture |
| [native/DuplicateSavePublicationTests.cpp](../native/DuplicateSavePublicationTests.cpp) | Added | 16,042 | Native test/fixture |
| [native/DuplicateVerificationTests.cpp](../native/DuplicateVerificationTests.cpp) | Added | 13,179 | Native test/fixture |
| [native/Duplicates.cpp](../native/Duplicates.cpp) | Modified | 106,841 | Native implementation/interface or build configuration |
| [native/EnclosingRestartScopeTests.cpp](../native/EnclosingRestartScopeTests.cpp) | Added | 7,607 | Native test/fixture |
| [native/ExactControlRowPublicationTests.cpp](../native/ExactControlRowPublicationTests.cpp) | Added | 9,023 | Native test/fixture |
| [native/ExistingCancelPublicationTests.cpp](../native/ExistingCancelPublicationTests.cpp) | Added | 8,695 | Native test/fixture |
| [native/ExistingCaptureAdmissionTests.cpp](../native/ExistingCaptureAdmissionTests.cpp) | Added | 14,020 | Native test/fixture |
| [native/ExistingCaptureTarget.hpp](../native/ExistingCaptureTarget.hpp) | Added | 2,925 | Native implementation/interface or build configuration |
| [native/ExistingCaptureTargetTests.cpp](../native/ExistingCaptureTargetTests.cpp) | Added | 7,490 | Native test/fixture |
| [native/ExistingHandoffProbe.cpp](../native/ExistingHandoffProbe.cpp) | Added | 3,954 | Native implementation/interface or build configuration |
| [native/ExistingOfferIntent.hpp](../native/ExistingOfferIntent.hpp) | Added | 4,934 | Native implementation/interface or build configuration |
| [native/ExistingOfferIntentTests.cpp](../native/ExistingOfferIntentTests.cpp) | Added | 10,580 | Native test/fixture |
| [native/FallbackAdmissionTests.cpp](../native/FallbackAdmissionTests.cpp) | Added | 14,636 | Native test/fixture |
| [native/FileCompletionFileTask.hpp](../native/FileCompletionFileTask.hpp) | Added | 1,977 | Native implementation/interface or build configuration |
| [native/FileCompletionFileTaskTests.cpp](../native/FileCompletionFileTaskTests.cpp) | Added | 7,572 | Native test/fixture |
| [native/FileCompletionFileUiTests.cpp](../native/FileCompletionFileUiTests.cpp) | Added | 15,331 | Native test/fixture |
| [native/FileInfoActionTask.hpp](../native/FileInfoActionTask.hpp) | Modified | 4,055 | Native implementation/interface or build configuration |
| [native/FileInfoActionTaskTests.cpp](../native/FileInfoActionTaskTests.cpp) | Modified | 7,984 | Native test/fixture |
| [native/FileInfoBindingTask.hpp](../native/FileInfoBindingTask.hpp) | Modified | 6,772 | Native implementation/interface or build configuration |
| [native/FileInfoBindingTaskTests.cpp](../native/FileInfoBindingTaskTests.cpp) | Modified | 12,997 | Native test/fixture |
| [native/FileInfoCategoryTask.hpp](../native/FileInfoCategoryTask.hpp) | Modified | 6,692 | Native implementation/interface or build configuration |
| [native/FileInfoCategoryTaskTests.cpp](../native/FileInfoCategoryTaskTests.cpp) | Modified | 9,330 | Native test/fixture |
| [native/FileInfoConstructionUiTests.cpp](../native/FileInfoConstructionUiTests.cpp) | Added | 10,438 | Native test/fixture |
| [native/FileInfoDecision.hpp](../native/FileInfoDecision.hpp) | Modified | 3,936 | Native implementation/interface or build configuration |
| [native/FileInfoDisplaySignalTests.cpp](../native/FileInfoDisplaySignalTests.cpp) | Added | 8,569 | Native test/fixture |
| [native/FileInfoDisplayTask.hpp](../native/FileInfoDisplayTask.hpp) | Modified | 7,368 | Native implementation/interface or build configuration |
| [native/FileInfoDisplayTaskTests.cpp](../native/FileInfoDisplayTaskTests.cpp) | Modified | 8,705 | Native test/fixture |
| [native/FileInfoDraftFreezeUiTests.cpp](../native/FileInfoDraftFreezeUiTests.cpp) | Added | 8,459 | Native test/fixture |
| [native/FileInfoInitialTask.hpp](../native/FileInfoInitialTask.hpp) | Modified | 5,765 | Native implementation/interface or build configuration |
| [native/FileInfoInitialTaskTests.cpp](../native/FileInfoInitialTaskTests.cpp) | Modified | 8,804 | Native test/fixture |
| [native/FileInfoInitialView.hpp](../native/FileInfoInitialView.hpp) | Modified | 7,070 | Native implementation/interface or build configuration |
| [native/FileInfoLoadingView.hpp](../native/FileInfoLoadingView.hpp) | Modified | 3,187 | Native implementation/interface or build configuration |
| [native/FileInfoLoadingViewTests.cpp](../native/FileInfoLoadingViewTests.cpp) | Modified | 12,728 | Native test/fixture |
| [native/FileInfoNameTask.hpp](../native/FileInfoNameTask.hpp) | Modified | 8,771 | Native implementation/interface or build configuration |
| [native/FileInfoNameTaskTests.cpp](../native/FileInfoNameTaskTests.cpp) | Modified | 12,856 | Native test/fixture |
| [native/FileInfoPrefetchTask.hpp](../native/FileInfoPrefetchTask.hpp) | Modified | 4,614 | Native implementation/interface or build configuration |
| [native/FileInfoPrefetchTaskTests.cpp](../native/FileInfoPrefetchTaskTests.cpp) | Modified | 13,500 | Native test/fixture |
| [native/FileInfoPreviewTask.hpp](../native/FileInfoPreviewTask.hpp) | Modified | 7,661 | Native implementation/interface or build configuration |
| [native/FileInfoPreviewTaskTests.cpp](../native/FileInfoPreviewTaskTests.cpp) | Modified | 10,778 | Native test/fixture |
| [native/FileInfoRefreshTask.hpp](../native/FileInfoRefreshTask.hpp) | Modified | 5,352 | Native implementation/interface or build configuration |
| [native/FileInfoRefreshTaskTests.cpp](../native/FileInfoRefreshTaskTests.cpp) | Modified | 11,509 | Native test/fixture |
| [native/FileInfoSizeFixture.hpp](../native/FileInfoSizeFixture.hpp) | Added | 2,806 | Native test/fixture |
| [native/FileInfoSizeSignalUiTests.cpp](../native/FileInfoSizeSignalUiTests.cpp) | Added | 6,656 | Native test/fixture |
| [native/FileInfoZipTask.hpp](../native/FileInfoZipTask.hpp) | Modified | 7,459 | Native implementation/interface or build configuration |
| [native/FileInfoZipTaskTests.cpp](../native/FileInfoZipTaskTests.cpp) | Modified | 12,997 | Native test/fixture |
| [native/FileWorkflows.cpp](../native/FileWorkflows.cpp) | Modified | 70,400 | Native implementation/interface or build configuration |
| [native/FreshCatalogRoot.hpp](../native/FreshCatalogRoot.hpp) | Added | 11,118 | Native implementation/interface or build configuration |
| [native/FreshCatalogRootTests.cpp](../native/FreshCatalogRootTests.cpp) | Added | 9,197 | Native test/fixture |
| [native/GaplessAacTailTests.cpp](../native/GaplessAacTailTests.cpp) | Modified | 6,741 | Native test/fixture |
| [native/GlobalLimitSettingsTask.hpp](../native/GlobalLimitSettingsTask.hpp) | Modified | 5,106 | Native implementation/interface or build configuration |
| [native/GlobalLimitSettingsTaskTests.cpp](../native/GlobalLimitSettingsTaskTests.cpp) | Modified | 9,709 | Native test/fixture |
| [native/HistoryAbsenceBindingTests.cpp](../native/HistoryAbsenceBindingTests.cpp) | Added | 7,178 | Native test/fixture |
| [native/HistoryAcknowledgementErrorTests.cpp](../native/HistoryAcknowledgementErrorTests.cpp) | Added | 5,403 | Native test/fixture |
| [native/HistoryAcknowledgementTests.cpp](../native/HistoryAcknowledgementTests.cpp) | Added | 17,398 | Native test/fixture |
| [native/HistoryCleanupFormatTests.cpp](../native/HistoryCleanupFormatTests.cpp) | Added | 12,205 | Native test/fixture |
| [native/HistoryFileProtection.hpp](../native/HistoryFileProtection.hpp) | Added | 3,308 | Native implementation/interface or build configuration |
| [native/HistoryGuardFolderAliasTests.cpp](../native/HistoryGuardFolderAliasTests.cpp) | Added | 5,918 | Native test/fixture |
| [native/HistoryGuardInspection.hpp](../native/HistoryGuardInspection.hpp) | Added | 5,093 | Native implementation/interface or build configuration |
| [native/HistoryGuardInspectionTests.cpp](../native/HistoryGuardInspectionTests.cpp) | Added | 12,022 | Native test/fixture |
| [native/HistoryGuardOwnership.hpp](../native/HistoryGuardOwnership.hpp) | Added | 798 | Native implementation/interface or build configuration |
| [native/HistoryGuardOwnershipTests.cpp](../native/HistoryGuardOwnershipTests.cpp) | Added | 9,830 | Native test/fixture |
| [native/HistoryLegacyProtectionTests.cpp](../native/HistoryLegacyProtectionTests.cpp) | Added | 4,427 | Native test/fixture |
| [native/HistoryMaintenanceResponsivenessTests.cpp](../native/HistoryMaintenanceResponsivenessTests.cpp) | Added | 8,168 | Native test/fixture |
| [native/HistoryRemovalDetachedTests.cpp](../native/HistoryRemovalDetachedTests.cpp) | Added | 12,502 | Native test/fixture |
| [native/HistoryRemovalPersistence.hpp](../native/HistoryRemovalPersistence.hpp) | Added | 18,948 | Native implementation/interface or build configuration |
| [native/HistoryRemovalPlan.hpp](../native/HistoryRemovalPlan.hpp) | Added | 5,526 | Native implementation/interface or build configuration |
| [native/HistoryRemovalPublicationTests.cpp](../native/HistoryRemovalPublicationTests.cpp) | Added | 11,134 | Native test/fixture |
| [native/HistoryRemovalReceipt.hpp](../native/HistoryRemovalReceipt.hpp) | Added | 2,097 | Native implementation/interface or build configuration |
| [native/HistoryRetirementTests.cpp](../native/HistoryRetirementTests.cpp) | Added | 16,901 | Native test/fixture |
| [native/LegacyCaptureAdmissionTests.cpp](../native/LegacyCaptureAdmissionTests.cpp) | Added | 16,555 | Native test/fixture |
| [native/LegacyExistingCaptureTests.cpp](../native/LegacyExistingCaptureTests.cpp) | Added | 18,564 | Native test/fixture |
| [native/LegacyRefreshCaptureTests.cpp](../native/LegacyRefreshCaptureTests.cpp) | Added | 16,890 | Native test/fixture |
| [native/LegacyRefreshTransport.hpp](../native/LegacyRefreshTransport.hpp) | Added | 843 | Native implementation/interface or build configuration |
| [native/ListedFileTask.hpp](../native/ListedFileTask.hpp) | Added | 5,634 | Native implementation/interface or build configuration |
| [native/ListedFileTaskTests.cpp](../native/ListedFileTaskTests.cpp) | Added | 5,539 | Native test/fixture |
| [native/Localization.hpp](../native/Localization.hpp) | Added | 28,803 | Native implementation/interface or build configuration |
| [native/LocalizationTaskTests.cpp](../native/LocalizationTaskTests.cpp) | Added | 5,818 | Native test/fixture |
| [native/LocalizedMenu.hpp](../native/LocalizedMenu.hpp) | Added | 1,919 | Native implementation/interface or build configuration |
| [native/MainClosePolicyTask.hpp](../native/MainClosePolicyTask.hpp) | Modified | 2,814 | Native implementation/interface or build configuration |
| [native/MainClosePolicyTests.cpp](../native/MainClosePolicyTests.cpp) | Modified | 5,298 | Native test/fixture |
| [native/MainClosePolicyUiTests.cpp](../native/MainClosePolicyUiTests.cpp) | Modified | 6,039 | Native test/fixture |
| [native/MainExitLayoutTask.hpp](../native/MainExitLayoutTask.hpp) | Modified | 4,332 | Native implementation/interface or build configuration |
| [native/MainExitLayoutTaskTests.cpp](../native/MainExitLayoutTaskTests.cpp) | Modified | 7,730 | Native test/fixture |
| [native/MainExitLayoutUiTests.cpp](../native/MainExitLayoutUiTests.cpp) | Modified | 8,408 | Native test/fixture |
| [native/MainFeatures.hpp](../native/MainFeatures.hpp) | Modified | 20,609 | Native implementation/interface or build configuration |
| [native/MainMenuUi.hpp](../native/MainMenuUi.hpp) | Added | 7,068 | Native implementation/interface or build configuration |
| [native/MainOptionsUi.hpp](../native/MainOptionsUi.hpp) | Modified | 2,865 | Native implementation/interface or build configuration |
| [native/MainOptionsUiChecks.hpp](../native/MainOptionsUiChecks.hpp) | Modified | 10,552 | Native implementation/interface or build configuration |
| [native/MainProductLinkUiTests.cpp](../native/MainProductLinkUiTests.cpp) | Added | 11,286 | Native test/fixture |
| [native/MainShellText.hpp](../native/MainShellText.hpp) | Added | 2,872 | Native implementation/interface or build configuration |
| [native/MainShellTextTests.cpp](../native/MainShellTextTests.cpp) | Added | 4,269 | Native test/fixture |
| [native/MainShellUi.hpp](../native/MainShellUi.hpp) | Added | 3,567 | Native implementation/interface or build configuration |
| [native/MainTrayUiTests.cpp](../native/MainTrayUiTests.cpp) | Modified | 5,185 | Native test/fixture |
| [native/ManagedModelWork.hpp](../native/ManagedModelWork.hpp) | Modified | 2,833 | Native implementation/interface or build configuration |
| [native/ManagedModelWorkTests.cpp](../native/ManagedModelWorkTests.cpp) | Modified | 3,671 | Native test/fixture |
| [native/MediaAdmission.hpp](../native/MediaAdmission.hpp) | Modified | 2,356 | Native implementation/interface or build configuration |
| [native/MediaPublication.hpp](../native/MediaPublication.hpp) | Modified | 13,164 | Native implementation/interface or build configuration |
| [native/MediaReceiptCleanupTests.cpp](../native/MediaReceiptCleanupTests.cpp) | Added | 6,645 | Native test/fixture |
| [native/MediaRefreshKindsTests.cpp](../native/MediaRefreshKindsTests.cpp) | Added | 5,812 | Native test/fixture |
| [native/MediaRefreshProposalTests.cpp](../native/MediaRefreshProposalTests.cpp) | Added | 10,535 | Native test/fixture |
| [native/MenuStateTests.cpp](../native/MenuStateTests.cpp) | Modified | 86,348 | Native test/fixture |
| [native/ModalSizeUiTests.cpp](../native/ModalSizeUiTests.cpp) | Modified | 206,975 | Native test/fixture |
| [native/ModelMutex.hpp](../native/ModelMutex.hpp) | Added | 3,285 | Native implementation/interface or build configuration |
| [native/ModelMutexTests.cpp](../native/ModelMutexTests.cpp) | Added | 5,241 | Native test/fixture |
| [native/MoveJournalOwnershipTests.cpp](../native/MoveJournalOwnershipTests.cpp) | Added | 9,393 | Native test/fixture |
| [native/NativeAcknowledgementBinding.hpp](../native/NativeAcknowledgementBinding.hpp) | Added | 2,747 | Native implementation/interface or build configuration |
| [native/NativeDuplicateOutcome.hpp](../native/NativeDuplicateOutcome.hpp) | Added | 3,205 | Native implementation/interface or build configuration |
| [native/NativeRemovalValidationTests.cpp](../native/NativeRemovalValidationTests.cpp) | Added | 8,621 | Native test/fixture |
| [native/NavigationTreeSnapshot.hpp](../native/NavigationTreeSnapshot.hpp) | Modified | 1,967 | Native implementation/interface or build configuration |
| [native/NewDownloadPublicationTests.cpp](../native/NewDownloadPublicationTests.cpp) | Added | 10,226 | Native test/fixture |
| [native/OfflineSite.cpp](../native/OfflineSite.cpp) | Modified | 41,030 | Native implementation/interface or build configuration |
| [native/OptionsExternalChecks.hpp](../native/OptionsExternalChecks.hpp) | Modified | 11,105 | Native implementation/interface or build configuration |
| [native/OptionsSoundChecks.hpp](../native/OptionsSoundChecks.hpp) | Modified | 14,326 | Native implementation/interface or build configuration |
| [native/OptionsUi.hpp](../native/OptionsUi.hpp) | Modified | 32,994 | Native implementation/interface or build configuration |
| [native/OriginalResponseResumeContext.hpp](../native/OriginalResponseResumeContext.hpp) | Added | 1,424 | Native implementation/interface or build configuration |
| [native/OriginalResponseResumeSeed.hpp](../native/OriginalResponseResumeSeed.hpp) | Added | 4,966 | Native implementation/interface or build configuration |
| [native/OriginalResponseResumeTests.cpp](../native/OriginalResponseResumeTests.cpp) | Added | 10,099 | Native test/fixture |
| [native/OriginalResponseTests.cpp](../native/OriginalResponseTests.cpp) | Modified | 48,059 | Native test/fixture |
| [native/PendingDuplicateRecoveryTask.hpp](../native/PendingDuplicateRecoveryTask.hpp) | Added | 9,559 | Native implementation/interface or build configuration |
| [native/PendingDuplicateRecoveryTests.cpp](../native/PendingDuplicateRecoveryTests.cpp) | Added | 22,598 | Native test/fixture |
| [native/PendingFileInfoInbox.hpp](../native/PendingFileInfoInbox.hpp) | Modified | 22,945 | Native implementation/interface or build configuration |
| [native/PendingFileInfoMetadataUiTests.cpp](../native/PendingFileInfoMetadataUiTests.cpp) | Added | 11,194 | Native test/fixture |
| [native/PendingFileInfoUiTests.cpp](../native/PendingFileInfoUiTests.cpp) | Modified | 34,226 | Native test/fixture |
| [native/PendingHistoryRemovalTask.hpp](../native/PendingHistoryRemovalTask.hpp) | Added | 8,405 | Native implementation/interface or build configuration |
| [native/PendingMediaRefreshCrashTests.cpp](../native/PendingMediaRefreshCrashTests.cpp) | Added | 20,960 | Native test/fixture |
| [native/PendingMediaRefreshFixture.hpp](../native/PendingMediaRefreshFixture.hpp) | Added | 1,562 | Native test/fixture |
| [native/PendingMediaRefreshRetryGuardsTests.cpp](../native/PendingMediaRefreshRetryGuardsTests.cpp) | Added | 5,198 | Native test/fixture |
| [native/PendingMediaRefreshTaskTests.cpp](../native/PendingMediaRefreshTaskTests.cpp) | Added | 9,267 | Native test/fixture |
| [native/PendingMediaRefreshUiTests.cpp](../native/PendingMediaRefreshUiTests.cpp) | Added | 8,869 | Native test/fixture |
| [native/PendingMediaRefreshWakeUiTests.cpp](../native/PendingMediaRefreshWakeUiTests.cpp) | Added | 4,954 | Native test/fixture |
| [native/PendingRefreshTaskTests.cpp](../native/PendingRefreshTaskTests.cpp) | Added | 9,721 | Native test/fixture |
| [native/PendingRefreshUiTests.cpp](../native/PendingRefreshUiTests.cpp) | Added | 7,288 | Native test/fixture |
| [native/PendingRefreshWakeUiTests.cpp](../native/PendingRefreshWakeUiTests.cpp) | Added | 4,969 | Native test/fixture |
| [native/PostAdmissionFixture.hpp](../native/PostAdmissionFixture.hpp) | Added | 3,431 | Native test/fixture |
| [native/PostBodyReferences.hpp](../native/PostBodyReferences.hpp) | Added | 3,780 | Native implementation/interface or build configuration |
| [native/PostBodyStore.hpp](../native/PostBodyStore.hpp) | Modified | 18,554 | Native implementation/interface or build configuration |
| [native/PrefetchedZipReadTask.hpp](../native/PrefetchedZipReadTask.hpp) | Modified | 5,095 | Native implementation/interface or build configuration |
| [native/PrefetchedZipReadTaskTests.cpp](../native/PrefetchedZipReadTaskTests.cpp) | Modified | 14,241 | Native test/fixture |
| [native/PreparedCaptureAdmissionTests.cpp](../native/PreparedCaptureAdmissionTests.cpp) | Added | 15,225 | Native test/fixture |
| [native/PreparedCaptureAdmissionUiTests.cpp](../native/PreparedCaptureAdmissionUiTests.cpp) | Added | 10,320 | Native test/fixture |
| [native/PreparedFileInfoDetailsTests.cpp](../native/PreparedFileInfoDetailsTests.cpp) | Added | 5,218 | Native test/fixture |
| [native/PreparedHistoryRemovalContext.hpp](../native/PreparedHistoryRemovalContext.hpp) | Added | 1,148 | Native implementation/interface or build configuration |
| [native/PreparedPostAdmissionTests.cpp](../native/PreparedPostAdmissionTests.cpp) | Added | 17,111 | Native test/fixture |
| [native/PreparedPostAdmissionUiTests.cpp](../native/PreparedPostAdmissionUiTests.cpp) | Added | 10,468 | Native test/fixture |
| [native/PreparedRefreshView.hpp](../native/PreparedRefreshView.hpp) | Added | 1,346 | Native implementation/interface or build configuration |
| [native/ProductLinkTask.hpp](../native/ProductLinkTask.hpp) | Added | 2,692 | Native implementation/interface or build configuration |
| [native/ProductLinkTaskTests.cpp](../native/ProductLinkTaskTests.cpp) | Added | 3,638 | Native test/fixture |
| [native/ProductLinkUiTests.cpp](../native/ProductLinkUiTests.cpp) | Added | 8,184 | Native test/fixture |
| [native/ProductLinks.hpp](../native/ProductLinks.hpp) | Modified | 1,613 | Native implementation/interface or build configuration |
| [native/ProgressCaptionLanguageUiTests.cpp](../native/ProgressCaptionLanguageUiTests.cpp) | Added | 12,477 | Native test/fixture |
| [native/ProgressCaptionText.hpp](../native/ProgressCaptionText.hpp) | Added | 1,560 | Native implementation/interface or build configuration |
| [native/ProgressCaptionTextTests.cpp](../native/ProgressCaptionTextTests.cpp) | Added | 2,699 | Native test/fixture |
| [native/ProgressCloseTask.hpp](../native/ProgressCloseTask.hpp) | Added | 3,295 | Native implementation/interface or build configuration |
| [native/ProgressCloseTaskTests.cpp](../native/ProgressCloseTaskTests.cpp) | Added | 5,714 | Native test/fixture |
| [native/ProgressCloseUiTests.cpp](../native/ProgressCloseUiTests.cpp) | Added | 7,963 | Native test/fixture |
| [native/ProgressDiagnosticLanguageUiTests.cpp](../native/ProgressDiagnosticLanguageUiTests.cpp) | Added | 5,726 | Native test/fixture |
| [native/ProgressDiagnosticTextTests.cpp](../native/ProgressDiagnosticTextTests.cpp) | Added | 4,613 | Native test/fixture |
| [native/ProgressDialogUiTests.cpp](../native/ProgressDialogUiTests.cpp) | Modified | 58,717 | Native test/fixture |
| [native/ProgressFileUiTests.cpp](../native/ProgressFileUiTests.cpp) | Added | 15,185 | Native test/fixture |
| [native/ProgressFolderUiTests.cpp](../native/ProgressFolderUiTests.cpp) | Added | 10,783 | Native test/fixture |
| [native/ProgressLoginUiTests.cpp](../native/ProgressLoginUiTests.cpp) | Added | 9,387 | Native test/fixture |
| [native/ProgressMenuUi.hpp](../native/ProgressMenuUi.hpp) | Modified | 2,128 | Native implementation/interface or build configuration |
| [native/ProgressOpeningTask.hpp](../native/ProgressOpeningTask.hpp) | Added | 5,880 | Native implementation/interface or build configuration |
| [native/ProgressOpeningTaskTests.cpp](../native/ProgressOpeningTaskTests.cpp) | Added | 7,099 | Native test/fixture |
| [native/ProgressOpeningUiTests.cpp](../native/ProgressOpeningUiTests.cpp) | Added | 17,829 | Native test/fixture |
| [native/ProgressStatusLanguageUiTests.cpp](../native/ProgressStatusLanguageUiTests.cpp) | Added | 6,893 | Native test/fixture |
| [native/ProgressStatusText.hpp](../native/ProgressStatusText.hpp) | Added | 1,198 | Native implementation/interface or build configuration |
| [native/ProgressStatusTextTests.cpp](../native/ProgressStatusTextTests.cpp) | Added | 4,127 | Native test/fixture |
| [native/ProgressTabUiTests.cpp](../native/ProgressTabUiTests.cpp) | Added | 10,527 | Native test/fixture |
| [native/ProgressUi.hpp](../native/ProgressUi.hpp) | Modified | 68,433 | Native implementation/interface or build configuration |
| [native/ProgressValueLanguageUiTests.cpp](../native/ProgressValueLanguageUiTests.cpp) | Added | 7,299 | Native test/fixture |
| [native/ProgressValueText.hpp](../native/ProgressValueText.hpp) | Added | 7,902 | Native implementation/interface or build configuration |
| [native/ProgressValueTextTests.cpp](../native/ProgressValueTextTests.cpp) | Added | 8,238 | Native test/fixture |
| [native/ProjectPublicationTests.cpp](../native/ProjectPublicationTests.cpp) | Added | 9,750 | Native test/fixture |
| [native/PropertiesOpenUiTests.cpp](../native/PropertiesOpenUiTests.cpp) | Added | 14,522 | Native test/fixture |
| [native/PropertiesPageUiTests.cpp](../native/PropertiesPageUiTests.cpp) | Added | 12,880 | Native test/fixture |
| [native/PropertiesUi.hpp](../native/PropertiesUi.hpp) | Modified | 25,613 | Native implementation/interface or build configuration |
| [native/PublicationCatalogProof.hpp](../native/PublicationCatalogProof.hpp) | Modified | 52,851 | Native implementation/interface or build configuration |
| [native/PublicationCommitTests.cpp](../native/PublicationCommitTests.cpp) | Modified | 27,306 | Native test/fixture |
| [native/PublicationOwnership.hpp](../native/PublicationOwnership.hpp) | Modified | 12,988 | Native implementation/interface or build configuration |
| [native/PublicationOwnershipTests.cpp](../native/PublicationOwnershipTests.cpp) | Modified | 35,468 | Native test/fixture |
| [native/PublicationPreparationTests.cpp](../native/PublicationPreparationTests.cpp) | Modified | 10,710 | Native test/fixture |
| [native/PublishedReleaseTask.hpp](../native/PublishedReleaseTask.hpp) | Added | 2,445 | Native implementation/interface or build configuration |
| [native/PublishedReleaseTaskTests.cpp](../native/PublishedReleaseTaskTests.cpp) | Added | 4,900 | Native test/fixture |
| [native/Queue.cpp](../native/Queue.cpp) | Modified | 52,184 | Native implementation/interface or build configuration |
| [native/QueueChoiceTask.hpp](../native/QueueChoiceTask.hpp) | Modified | 3,494 | Native implementation/interface or build configuration |
| [native/QueueChoiceTaskTests.cpp](../native/QueueChoiceTaskTests.cpp) | Modified | 6,123 | Native test/fixture |
| [native/QueueCompletionFileTask.hpp](../native/QueueCompletionFileTask.hpp) | Added | 1,324 | Native implementation/interface or build configuration |
| [native/QueueCompletionFileUiTests.cpp](../native/QueueCompletionFileUiTests.cpp) | Added | 9,624 | Native test/fixture |
| [native/QueueMenus.hpp](../native/QueueMenus.hpp) | Modified | 4,116 | Native implementation/interface or build configuration |
| [native/README.md](../native/README.md) | Modified | 320,319 | Native implementation/interface or build configuration |
| [native/RecoveryByteIoTests.cpp](../native/RecoveryByteIoTests.cpp) | Modified | 12,345 | Native test/fixture |
| [native/RecoveryCatalogTests.cpp](../native/RecoveryCatalogTests.cpp) | Modified | 18,576 | Native test/fixture |
| [native/RecoveryCleanupTests.cpp](../native/RecoveryCleanupTests.cpp) | Modified | 13,419 | Native test/fixture |
| [native/RecoveryCommandTests.cpp](../native/RecoveryCommandTests.cpp) | Modified | 12,715 | Native test/fixture |
| [native/RecoveryDiscoveryTests.cpp](../native/RecoveryDiscoveryTests.cpp) | Modified | 17,342 | Native test/fixture |
| [native/RecoveryFingerprint.hpp](../native/RecoveryFingerprint.hpp) | Added | 3,955 | Native implementation/interface or build configuration |
| [native/RecoveryJournal.hpp](../native/RecoveryJournal.hpp) | Modified | 14,248 | Native implementation/interface or build configuration |
| [native/RecoveryJournalTests.cpp](../native/RecoveryJournalTests.cpp) | Modified | 9,854 | Native test/fixture |
| [native/RecoveryPruningTests.cpp](../native/RecoveryPruningTests.cpp) | Modified | 13,384 | Native test/fixture |
| [native/RecoverySession.hpp](../native/RecoverySession.hpp) | Modified | 4,638 | Native implementation/interface or build configuration |
| [native/RefreshCaptureAdmissionTests.cpp](../native/RefreshCaptureAdmissionTests.cpp) | Added | 13,058 | Native test/fixture |
| [native/RefreshPageUiTests.cpp](../native/RefreshPageUiTests.cpp) | Added | 9,462 | Native test/fixture |
| [native/RefreshProposalCrashTests.cpp](../native/RefreshProposalCrashTests.cpp) | Added | 12,647 | Native test/fixture |
| [native/RefreshProposalReservationTests.cpp](../native/RefreshProposalReservationTests.cpp) | Added | 8,583 | Native test/fixture |
| [native/RemovalDeferredExitUiTests.cpp](../native/RemovalDeferredExitUiTests.cpp) | Added | 4,492 | Native test/fixture |
| [native/RemovalMainWindowUiTests.cpp](../native/RemovalMainWindowUiTests.cpp) | Added | 5,712 | Native test/fixture |
| [native/RemovalPreferencesPersistence.hpp](../native/RemovalPreferencesPersistence.hpp) | Added | 1,612 | Native implementation/interface or build configuration |
| [native/RemovalPreferencesTests.cpp](../native/RemovalPreferencesTests.cpp) | Added | 11,040 | Native test/fixture |
| [native/RemovalPublicationContext.hpp](../native/RemovalPublicationContext.hpp) | Added | 999 | Native implementation/interface or build configuration |
| [native/RemovalSelectionTask.hpp](../native/RemovalSelectionTask.hpp) | Added | 2,924 | Native implementation/interface or build configuration |
| [native/RemovalSelectionTaskTests.cpp](../native/RemovalSelectionTaskTests.cpp) | Added | 16,320 | Native test/fixture |
| [native/RemovalUi.hpp](../native/RemovalUi.hpp) | Modified | 4,837 | Native implementation/interface or build configuration |
| [native/ReplacementAutomaticRefreshTests.cpp](../native/ReplacementAutomaticRefreshTests.cpp) | Added | 11,211 | Native test/fixture |
| [native/ReplacementCommitTests.cpp](../native/ReplacementCommitTests.cpp) | Modified | 23,605 | Native test/fixture |
| [native/ReplacementReviewRefreshTests.cpp](../native/ReplacementReviewRefreshTests.cpp) | Added | 9,088 | Native test/fixture |
| [native/ResponseReservationPublicationTests.cpp](../native/ResponseReservationPublicationTests.cpp) | Added | 8,403 | Native test/fixture |
| [native/RestartAcceptanceAnchorTests.cpp](../native/RestartAcceptanceAnchorTests.cpp) | Added | 12,278 | Native test/fixture |
| [native/RestartAcceptanceDescriptor.hpp](../native/RestartAcceptanceDescriptor.hpp) | Added | 14,951 | Native implementation/interface or build configuration |
| [native/RestartAcceptanceDescriptorTests.cpp](../native/RestartAcceptanceDescriptorTests.cpp) | Added | 18,754 | Native test/fixture |
| [native/RestartAncestry.hpp](../native/RestartAncestry.hpp) | Added | 1,868 | Native implementation/interface or build configuration |
| [native/RestartAncestryTests.cpp](../native/RestartAncestryTests.cpp) | Added | 6,534 | Native test/fixture |
| [native/RestartChainTests.cpp](../native/RestartChainTests.cpp) | Added | 13,802 | Native test/fixture |
| [native/RestartCommittedReceiptTests.cpp](../native/RestartCommittedReceiptTests.cpp) | Added | 5,874 | Native test/fixture |
| [native/RestartDecisionSnapshot.hpp](../native/RestartDecisionSnapshot.hpp) | Added | 6,067 | Native implementation/interface or build configuration |
| [native/RestartDecisionSnapshotTests.cpp](../native/RestartDecisionSnapshotTests.cpp) | Added | 13,167 | Native test/fixture |
| [native/RestartDiscoveryTests.cpp](../native/RestartDiscoveryTests.cpp) | Added | 13,206 | Native test/fixture |
| [native/RestartDraftCreationTests.cpp](../native/RestartDraftCreationTests.cpp) | Added | 7,953 | Native test/fixture |
| [native/RestartDraftScope.hpp](../native/RestartDraftScope.hpp) | Added | 6,628 | Native implementation/interface or build configuration |
| [native/RestartInputImageTests.cpp](../native/RestartInputImageTests.cpp) | Added | 10,592 | Native test/fixture |
| [native/RestartLiveProtection.hpp](../native/RestartLiveProtection.hpp) | Added | 4,891 | Native implementation/interface or build configuration |
| [native/RestartLiveProtectionTests.cpp](../native/RestartLiveProtectionTests.cpp) | Added | 4,907 | Native test/fixture |
| [native/RestartOwnershipTests.cpp](../native/RestartOwnershipTests.cpp) | Added | 7,697 | Native test/fixture |
| [native/RestartReceiptProbe.hpp](../native/RestartReceiptProbe.hpp) | Added | 3,319 | Native implementation/interface or build configuration |
| [native/RestartRecord.hpp](../native/RestartRecord.hpp) | Added | 3,246 | Native implementation/interface or build configuration |
| [native/RestartRecordTests.cpp](../native/RestartRecordTests.cpp) | Added | 10,666 | Native test/fixture |
| [native/RestartRejectedReceiptTests.cpp](../native/RestartRejectedReceiptTests.cpp) | Added | 7,118 | Native test/fixture |
| [native/RestartScopeOwnershipTests.cpp](../native/RestartScopeOwnershipTests.cpp) | Added | 7,743 | Native test/fixture |
| [native/RestartUnavailableAncestryTests.cpp](../native/RestartUnavailableAncestryTests.cpp) | Added | 6,087 | Native test/fixture |
| [native/ResumeSelectionTask.hpp](../native/ResumeSelectionTask.hpp) | Modified | 8,721 | Native implementation/interface or build configuration |
| [native/RetainCaptureReviewTests.cpp](../native/RetainCaptureReviewTests.cpp) | Added | 15,972 | Native test/fixture |
| [native/RetainedMediaPath.hpp](../native/RetainedMediaPath.hpp) | Added | 1,888 | Native implementation/interface or build configuration |
| [native/RetiringCaptureAdmissionTests.cpp](../native/RetiringCaptureAdmissionTests.cpp) | Added | 11,532 | Native test/fixture |
| [native/RootControlPublicationTests.cpp](../native/RootControlPublicationTests.cpp) | Added | 10,035 | Native test/fixture |
| [native/SchedulePreparationTask.hpp](../native/SchedulePreparationTask.hpp) | Modified | 6,215 | Native implementation/interface or build configuration |
| [native/SchedulePreparationTaskTests.cpp](../native/SchedulePreparationTaskTests.cpp) | Modified | 12,911 | Native test/fixture |
| [native/ScheduledAdmissionPublicationTests.cpp](../native/ScheduledAdmissionPublicationTests.cpp) | Added | 12,130 | Native test/fixture |
| [native/SchedulerUi.hpp](../native/SchedulerUi.hpp) | Modified | 50,240 | Native implementation/interface or build configuration |
| [native/ShareUi.hpp](../native/ShareUi.hpp) | Modified | 2,621 | Native implementation/interface or build configuration |
| [native/ShellAddressTask.hpp](../native/ShellAddressTask.hpp) | Added | 2,823 | Native implementation/interface or build configuration |
| [native/ShellAddressTaskTests.cpp](../native/ShellAddressTaskTests.cpp) | Added | 3,385 | Native test/fixture |
| [native/ShellFolderReadTask.hpp](../native/ShellFolderReadTask.hpp) | Added | 2,981 | Native implementation/interface or build configuration |
| [native/ShellFolderReadTaskTests.cpp](../native/ShellFolderReadTaskTests.cpp) | Added | 4,345 | Native test/fixture |
| [native/ShellFolderTask.hpp](../native/ShellFolderTask.hpp) | Modified | 3,136 | Native implementation/interface or build configuration |
| [native/ShellFolderTaskTests.cpp](../native/ShellFolderTaskTests.cpp) | Modified | 6,325 | Native test/fixture |
| [native/ShellFolderUiTests.cpp](../native/ShellFolderUiTests.cpp) | Modified | 12,235 | Native test/fixture |
| [native/StagedPostBodyRetentionTests.cpp](../native/StagedPostBodyRetentionTests.cpp) | Added | 15,620 | Native test/fixture |
| [native/StartupQueuePublicationTests.cpp](../native/StartupQueuePublicationTests.cpp) | Added | 7,124 | Native test/fixture |
| [native/StoppedFileInfoResponseTests.cpp](../native/StoppedFileInfoResponseTests.cpp) | Added | 15,112 | Native test/fixture |
| [native/SynchronizationPublicationTests.cpp](../native/SynchronizationPublicationTests.cpp) | Added | 8,659 | Native test/fixture |
| [native/SynchronizationRestartCrashTests.cpp](../native/SynchronizationRestartCrashTests.cpp) | Added | 5,574 | Native test/fixture |
| [native/SynchronizationRestartGuardTests.cpp](../native/SynchronizationRestartGuardTests.cpp) | Added | 7,363 | Native test/fixture |
| [native/SynchronizationResultPublicationTests.cpp](../native/SynchronizationResultPublicationTests.cpp) | Added | 8,326 | Native test/fixture |
| [native/ThemeControls.hpp](../native/ThemeControls.hpp) | Modified | 22,022 | Native implementation/interface or build configuration |
| [native/TipOfDayTask.hpp](../native/TipOfDayTask.hpp) | Added | 4,078 | Native implementation/interface or build configuration |
| [native/TipOfDayTaskTests.cpp](../native/TipOfDayTaskTests.cpp) | Added | 5,982 | Native test/fixture |
| [native/TipOfDayUi.hpp](../native/TipOfDayUi.hpp) | Added | 4,018 | Native implementation/interface or build configuration |
| [native/TipOfDayUiTests.cpp](../native/TipOfDayUiTests.cpp) | Added | 42,691 | Native test/fixture |
| [native/ToolbarCatalogTask.hpp](../native/ToolbarCatalogTask.hpp) | Added | 3,070 | Native implementation/interface or build configuration |
| [native/ToolbarCatalogTaskTests.cpp](../native/ToolbarCatalogTaskTests.cpp) | Added | 5,157 | Native test/fixture |
| [native/ToolbarCatalogUi.hpp](../native/ToolbarCatalogUi.hpp) | Added | 1,410 | Native implementation/interface or build configuration |
| [native/ToolbarFolderOwnedUiTests.cpp](../native/ToolbarFolderOwnedUiTests.cpp) | Added | 8,325 | Native test/fixture |
| [native/ToolbarSkinReadTask.hpp](../native/ToolbarSkinReadTask.hpp) | Added | 2,582 | Native implementation/interface or build configuration |
| [native/ToolbarSkinReadTaskTests.cpp](../native/ToolbarSkinReadTaskTests.cpp) | Added | 4,778 | Native test/fixture |
| [native/ToolbarSkinStartupUiTests.cpp](../native/ToolbarSkinStartupUiTests.cpp) | Added | 10,207 | Native test/fixture |
| [native/ToolbarTooltipUi.hpp](../native/ToolbarTooltipUi.hpp) | Added | 2,427 | Native implementation/interface or build configuration |
| [native/ToolbarTooltipUiTests.cpp](../native/ToolbarTooltipUiTests.cpp) | Added | 16,238 | Native test/fixture |
| [native/ToolbarUi.hpp](../native/ToolbarUi.hpp) | Modified | 22,962 | Native implementation/interface or build configuration |
| [native/TopLevelControlPublicationTests.cpp](../native/TopLevelControlPublicationTests.cpp) | Added | 10,389 | Native test/fixture |
| [native/Transfer.cpp](../native/Transfer.cpp) | Modified | 214,706 | Native implementation/interface or build configuration |
| [native/TrayMenuTask.hpp](../native/TrayMenuTask.hpp) | Added | 3,105 | Native implementation/interface or build configuration |
| [native/TrayMenuTaskTests.cpp](../native/TrayMenuTaskTests.cpp) | Added | 4,842 | Native test/fixture |
| [native/TrayMenuUi.hpp](../native/TrayMenuUi.hpp) | Added | 6,608 | Native implementation/interface or build configuration |
| [native/TrayRegistration.hpp](../native/TrayRegistration.hpp) | Added | 948 | Native implementation/interface or build configuration |
| [native/TrayRegistrationTests.cpp](../native/TrayRegistrationTests.cpp) | Added | 4,543 | Native test/fixture |
| [native/Ui.hpp](../native/Ui.hpp) | Modified | 71,541 | Native implementation/interface or build configuration |
| [native/UiTaskSignalTests.cpp](../native/UiTaskSignalTests.cpp) | Modified | 2,623 | Native test/fixture |
| [native/UiTextFormat.hpp](../native/UiTextFormat.hpp) | Added | 2,562 | Native implementation/interface or build configuration |
| [native/UiTextFormatTests.cpp](../native/UiTextFormatTests.cpp) | Added | 4,135 | Native test/fixture |
| [native/UnownedRestartTransactionTests.cpp](../native/UnownedRestartTransactionTests.cpp) | Added | 3,737 | Native test/fixture |
| [native/UpdateOwnedUiTests.cpp](../native/UpdateOwnedUiTests.cpp) | Added | 11,969 | Native test/fixture |
| [native/UpdateUi.hpp](../native/UpdateUi.hpp) | Modified | 5,992 | Native implementation/interface or build configuration |
| [native/Version.hpp](../native/Version.hpp) | Modified | 125 | Native implementation/interface or build configuration |
| [native/backend-tests.json](../native/backend-tests.json) | Modified | 22,798 | Native implementation/interface or build configuration |
| [native/build.ps1](../native/build.ps1) | Modified | 32,824 | Native implementation/interface or build configuration |
| [native/fixtures/AcknowledgementBindingReference11_19.hpp](../native/fixtures/AcknowledgementBindingReference11_19.hpp) | Added | 1,185 | Native implementation/interface or build configuration |
| [native/fixtures/ExistingOfferReference11_20.hpp](../native/fixtures/ExistingOfferReference11_20.hpp) | Added | 1,545 | Native implementation/interface or build configuration |
| [native/fixtures/HistoryCleanupPriorReader.cpp](../native/fixtures/HistoryCleanupPriorReader.cpp) | Added | 750 | Native implementation/interface or build configuration |
| [native/test-add-address-download.ps1](../native/test-add-address-download.ps1) | Added | 1,381 | Native implementation/interface or build configuration |
| [native/test-add-address.ps1](../native/test-add-address.ps1) | Added | 1,795 | Native implementation/interface or build configuration |
| [native/test-completion-physical.ps1](../native/test-completion-physical.ps1) | Added | 2,844 | Native implementation/interface or build configuration |
| [native/test-dropdown-reference.ps1](../native/test-dropdown-reference.ps1) | Added | 1,365 | Native implementation/interface or build configuration |
| [native/test-file-completion.ps1](../native/test-file-completion.ps1) | Added | 2,526 | Native implementation/interface or build configuration |
| [native/test-file-info-construction.ps1](../native/test-file-info-construction.ps1) | Added | 1,533 | Native implementation/interface or build configuration |
| [native/test-file-info-size.ps1](../native/test-file-info-size.ps1) | Added | 1,189 | Native implementation/interface or build configuration |
| [native/test-progress-close.ps1](../native/test-progress-close.ps1) | Added | 1,865 | Native implementation/interface or build configuration |
| [native/test-progress-file.ps1](../native/test-progress-file.ps1) | Added | 2,555 | Native implementation/interface or build configuration |
| [native/test-progress-folder.ps1](../native/test-progress-folder.ps1) | Added | 2,334 | Native implementation/interface or build configuration |
| [native/test-progress-login.ps1](../native/test-progress-login.ps1) | Added | 1,491 | Native implementation/interface or build configuration |
| [native/test-progress-opening.ps1](../native/test-progress-opening.ps1) | Added | 2,151 | Native implementation/interface or build configuration |
| [native/test-progress-tabs.ps1](../native/test-progress-tabs.ps1) | Added | 1,521 | Native implementation/interface or build configuration |
| [tests/capture-catalog-refresh.browser.cjs](../tests/capture-catalog-refresh.browser.cjs) | Added | 6,453 | Regression/integration fixture source |
| [tests/curl-proxy-interruption.native-live.py](../tests/curl-proxy-interruption.native-live.py) | Added | 7,572 | Regression/integration fixture source |
| [tests/dash-resource-anonymous.native-live.py](../tests/dash-resource-anonymous.native-live.py) | Added | 5,008 | Regression/integration fixture source |
| [tests/dash-resource-proxy.native-live.py](../tests/dash-resource-proxy.native-live.py) | Added | 9,533 | Regression/integration fixture source |
| [tests/dash-resource-untrusted-tls.native-live.py](../tests/dash-resource-untrusted-tls.native-live.py) | Added | 5,161 | Regression/integration fixture source |
| [tests/http-tail-retirement.native-live.py](../tests/http-tail-retirement.native-live.py) | Added | 10,121 | Regression/integration fixture source |
| [tests/http-user-agent.native-live.py](../tests/http-user-agent.native-live.py) | Added | 3,006 | Regression/integration fixture source |
| [tests/media-origin-cookies.test.cjs](../tests/media-origin-cookies.test.cjs) | Added | 8,090 | Regression/integration fixture source |
| [tests/media-receipt-errors.test.cjs](../tests/media-receipt-errors.test.cjs) | Modified | 2,198 | Regression/integration fixture source |
| [tests/original-response-resume.py](../tests/original-response-resume.py) | Modified | 4,854 | Regression/integration fixture source |
| [tests/post-auto-capture.test.cjs](../tests/post-auto-capture.test.cjs) | Modified | 9,258 | Regression/integration fixture source |
| [tests/post-context.test.cjs](../tests/post-context.test.cjs) | Modified | 10,795 | Regression/integration fixture source |
| [tests/video-menu.browser.cjs](../tests/video-menu.browser.cjs) | Modified | 9,586 | Regression/integration fixture source |
| [tools/category-image-generator.cpp](../tools/category-image-generator.cpp) | Added | 4,160 | Repository source/configuration |
