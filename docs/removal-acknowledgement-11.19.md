# UDM 11.19: durable duplicate-removal acknowledgement

Native source version **11.19**, Chromium and Firefox source manifests **0.74.83**. This increment connects a completed native file-retirement result to separately durable acknowledgement. The actual Existing/Cancel UI still uses its canonical worker pending original controls and exact presentation/resume coordination.

## Authority and transition

`DuplicateRetirementResult` now carries the originating Manager pointer and weak lifetime identity as private fields. Only the native retirement worker can construct it. `DuplicateChoicePersistence::acknowledgement` requires a completed result from the same live Manager lifetime, matching catalog root and native operation. Deferred/shared/changed cleanup, another manager, address reuse or a changed exact removal receipt cannot grant acknowledgement.

The factory prepares an immutable before/after pair. The after receipt differs only by `NativeAcknowledged: true` and the matching `NativeAckOperation`. The candidate must remain absent and the catalog must retain the supported removal format. No live field changes during preparation. No original job, destination or remembered policy is reserved or altered by acknowledgement.

The existing duplicate-choice publication registry owns this delta. A containing catalog writer applies the same transition and supplies actual publication proof. The original caller's save may fail or lose its reply without invalidating an already published containing result. An obsolete removal ticket retains its original entry; it cannot become acknowledgement proof by changing the registry's current entry.

An unpublished failure releases its private delta and leaves the removal pending. An accepted but uninstalled acknowledgement survives as a runtime orphan: later writers keep overlaying the exact acknowledged receipt. Exact retry reuses that entry and operation. Live installation requires publication proof, checks the current receipt and absent candidate, and swaps only the acknowledged decision into current state. Unrelated metadata, original progress and browser identities remain current.

## Input collection and restart

Preparation and failed publication retain the retired protected request. Publication alone also leaves live state pending until the owner installs the exact acknowledgement. The staged-body collector consequently retains that live reference even when disk already contains acknowledgement. After installation, its existing reference inventory can release input only if no live job, browser request, admission owner or other pending removal still references it. This increment does not move the existing staged-body collector's IO outside its model lock.

After process restart, the actual catalog decides whether acknowledgement was accepted. A pre-publication cut leaves the exact pending inventory recoverable. A post-publication cut leaves acknowledgement accepted even if its caller never received the reply. The owner does not replay the duplicate choice, invent a new native operation or redownload request data to recover.

## Worker lifetime

`acknowledgeDuplicateRetirement` retains a managed worker before launch and requires the caller to hold no outer model lock. The caller keeps Manager alive through return. Model acquisition is cancellation-aware. Cancellation before saving abandons the unaccepted transition. An already-owned save is reconciled against actual publication proof and installed if durable, including during shutdown. The worker is joined before return and before the final shutdown checkpoint; a stopped Manager admits no new acknowledgement work.

The native observer exposes preparation, before-install and installed boundaries for controlled acceptance. Publication/flush boundaries come from the existing catalog checkpoint observer. Neither observer is a browser protocol or user-facing success signal.

## Qualification scope

The maintained `native/DuplicateAcknowledgementTests.cpp` covers Existing and Cancel through held flush, failed flush, containing publication, containing reply failure, publication reply failure and live-install reply loss. It exercises the real native save/install path, reference collection, retained workers and restart. Ten owned process exits cover both choices before saving, after temporary-file flush, after actual catalog publication, before live installation and after installation.

The suite also retries a reply lost after live installation and holds an actual obsolete removal writer across acknowledgement preparation. Its older physical publication ticket cannot supply acknowledgement proof. The original installed removal lease may remain alive without taking ownership of the newer acknowledgement.

Staged-input cases compare all 4,194,327 bytes before acknowledgement and after disk publication while installation remains pending. After installation, an unshared body is collected while the same body referenced by an independent job remains complete. Separate checks reject incomplete cleanup, a changed exact receipt, another Manager and a recycled Manager address. Shutdown covers cancellation before save and settlement of an already-owned publication.

The initial fixture assigned a protected request directly without its native staged-body publication provenance. The sealer correctly retained the unclaimed bytes, so immediate collection failed that fixture's expectation. The corrected fixture supplies the same exact `stagedPostBodyHint` used by native publication and proves actual snapshot adoption before evaluating collection. No collector rule was relaxed. The failed diagnostic remains separate from final qualification.

Five native programs build at resource version 11.19.0.0. **1,972 native assertions** pass across fifteen actors; 408 production inputs, 42 core objects, five program objects and output/actor hashes are pinned. The rerun records 45 process cuts, including ten new acknowledgement boundaries. Qualified 11.18 artifacts and 91 installed files are unchanged.

Final-source results, product/source hashes and unchanged installed-file pins are recorded in [sanitized qualification](validation/removal-acknowledgement-11.19/results.json). Controlled native checks do not establish physical power-loss durability, installed browser/dialog behavior, remote media completion or paired IDM speed including background IO. Browser JavaScript and permissions are unchanged; source manifest increments do not activate installed extensions.

## Next activation work

1. Bind original controls and remembered-policy changes to Existing/Cancel without blocking independent original progress. Retain browser presentation and optional resume until their exact accepted owner settles.
2. Bound acknowledgement preparation/installation cost for large histories and large inline requests. The current native primitive still takes complete model snapshots for validation and copies its private receipt pair; these controlled correctness checks are not a model-lock latency acceptance.
3. Exercise the actual UI worker on the coordinator only after those interactions pass. Preserve canonical behavior for unfinished Restart until its journal IO has a separate owner.
4. Exclude older writers before installed acceptance. Measure actual dialog, transfer and completion behavior against IDM through all background IO; verify complete files and retire only the bounded test artifacts afterward.


## Follow-up: borrowed binding in 11.20

[11.20 / browser sources 0.74.84](acknowledgement-binding-11.20.md) removes acknowledgement-specific whole-model copies. Private preparation and displaced receipt destruction move outside the lock; live binding preserves snapshot/pruning semantics before a single-row swap. Common snapshot writing and staged-body collection remain separate latency gates. Actual Existing/Cancel UI activation still awaits controls and presentation/resume coordination.

## Follow-up: 11.36 detached ordinary dialog worker

[Eligible actual Existing/Cancel coordination](detached-removal-11.36.md) now composes retained off-lock inventory/save, exact file retirement and durable acknowledgement with the original intent guard. Actual old/current reader checks show disk-phase model responsiveness. Captured-response/owner-bound Existing protocols, automatic deferred recovery, older-writer exclusion and installed IDM comparison remain separate gates; earlier evidence above stays historical.

## Follow-up: 11.37 automatic pending recovery

[Desktop-pulsed ordinary recovery](pending-duplicate-recovery-11.37.md) now settles pending cleanup and exact accepted removal/recovery/acknowledgement orphans without replaying presentation/resume. It retains special protocols, active-work admission, per-outcome backoff and native ownership checks. The compiled desktop hook and its native task have separate current evidence; installed startup, older-writer exclusion and IDM acceptance remain open.
