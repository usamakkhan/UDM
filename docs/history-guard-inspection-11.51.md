# Detached history-guard inspection — 11.51

> Superseded development candidate: [11.53 corrects a saved-file provenance regression](guard-folder-alias-11.53.md) for file-valued cache-folder aliases. The original validation below did not cover those inputs. No saved-file deletion was attempted or observed in the later reproduction; this candidate was not installed by its development increment.

Native UDM **11.51**, Chromium/Firefox source versions **0.75.15**. Inspect acknowledged history guards outside the model lock: recover sealed inventories/reports and check saved-file identities and ancestry on detached data. Revalidate exact current ownership plus an uncontested discovery token before canonical pruning; preserve new aliases and newer settings. **2,421 current assertions** pass (2,403 focused native plus 18 hidden MainWindow), including **131 process-loss/reopen cases**; three frozen 11.50 reference assertions are separate. All five programs build at 11.51.0.0; previous artifacts and 91 installed files remain unchanged. This candidate is not installed; no installer was created. Browser runtime code and permissions are unchanged in this increment.

## Observed blocking and exact scope

11.50 moved remembered Remove/Clean confirmation saves outside the model lock. Acknowledged-guard pruning still performed receipt decryption, declared inventory/report validation, saved-file identity checks and directory ancestry probes under that lock before its metadata save. With many guards or slow filesystem probes, model readers could wait for the entire inspection.

The frozen 11.50 reference reproduces a blocked model reader while its own CryptUnprotectData import is held. Only that isolated reference process is instrumented; its frozen Core objects, resource and headers are verified against the prior qualified source/build. The pause changes no decryption output, edits no on-disk binary and never attaches to IDM or another process. Three reference assertions demonstrate lock ownership under a controlled pause, not natural disk latency or an IDM speed comparison.

This increment moves inspection off-lock. The final journal check and canonical guard-removal serialization/durable save still hold the model lock. They remain explicit work rather than being presented as solved by inspection detachment.

## Ownership and execution sequence

1. The retained maintenance actor owns its model lease and verifies no shutdown, competing decision, containing transaction, active download, pending duplicate outcome or unretired publication receipt prevents pruning. Guard state must be nonempty and the existing publication registry idle.
2. Capture a detached catalog snapshot and enroll a read-only discovery lease. The lease retains its runtime scope but does not claim jobs/paths or mark every download active. Release the model lock before inspecting filesystem journals, decrypting guard descriptors, validating inventory/report scope, or probing identity/ancestry.
3. HistoryGuardInspection has no Manager reference, delete operation, acknowledgement factory or publication capability. It decrypts each saved descriptor once, verifies native acknowledged receipt and operation/report correspondence, validates every declared file outcome, and collects saved final/previous targets through bounded child traversal.
4. Compare current temporary inputs against those saved targets, including differently named hard links, retained outputs and temporary-directory ancestry. Invalid/uninspectable input remains protected. Guard identity must also be absent from the captured download forest.
5. Observe cancellation at inspection boundaries. Reacquire the model lock with cancellation-aware waiting, then recheck active/native owners, exact Downloads/HistoryRemovals/DuplicateDecisions/PublicationReceipts presence and values, and absence of filesystem journals. Settings and capture metadata may advance independently.
6. Require the original discovery token to remain uncontested. Its own discovery entry must be the sole runtime entry and no newer publication identifier may have been allocated. This also catches a publication that started and ended during inspection even if visible metadata returned to the same value. Activity on another Manager conservatively invalidates inspection too.
7. If any prerequisite changed, release the read-only scope and defer; do not prune from a stale snapshot or roll back newer intent. Otherwise release discovery while still holding the model lock and run the existing exact accepted control publication for guard absence. No gap permits a new model owner between validation and this canonical commit.

The discovery sequence is a negative runtime check, never a durable-acceptance or file-deletion token. Actual pruning still requires the existing exact native catalog proof. Manager layout, root format and history receipt version remain unchanged.

## Validation

- **75 focused assertions** exercise held inspection-started, record/decryption, path/identity and inspection-ready stages with concurrent model snapshots and settings writes. Live acknowledged provenance remains installed throughout inspection; successful pruning preserves newer settings.
- A newly saved temporary alias invalidates stale inspection and a fresh scan retains its guard. An already-finished publication on the same Manager, activity on an independent Manager, and cancellation also defer pruning. A later uncontested attempt can finish after the conflicting scope ends.
- Differently named hard-link inputs retain saved-file protection. Changed report operation, mismatched cleanup scope, foreign report paths and malformed child graphs fail closed, preserve exact guard metadata/files, and release managed work.
- **12 new process terminations/reopens** cover paused/completed fixtures at four inspection stages, accepted catalog publication and completed pruning. Startup follows actual persisted guard membership while both saved files retain their exact hashes. These are process-loss tests, not physical power loss.
- The surrounding 22 native suites and 18 actual hidden MainWindow assertions are rebuilt and rerun. Pre-review 67/75-assertion inspection runs are superseded by the final 75-assertion safety run. Alias fixtures must pass the production temporary-path parser and retain guards without an inspection error, proving actual identity protection rather than invalid-input rejection. Only this final result counts toward the current total.
- Five production programs, 425 pinned sources, 42 Core objects, dependency hashes, prior artifacts and installed hashes are verified. New work remains on C:, with tools/assets shared by junction rather than copying FFmpeg.

[Sanitized validation record](validation/history-guard-inspection-11.51/results.json). Full backend registry, installed physical workflows, live browser and paired IDM comparison remain open. The Windows tool session remains disconnected; no other user session was operated. No installation, installer, UAC, commit, push or manual cleanup deletion was performed.

## Next work and acceptance gates

1. Complete private guard-removal publication using an ownership fence that protects saved provenance throughout serialization and acceptance. The present read-only inspection result cannot be reused as authority after releasing the canonical commit lock. Newly admitted aliases and transient owners must remain excluded or force revalidation without unsafe rollback. A restart/replacement journal can become durable before its catalog save; invalidating only at JSON capture would leave an unsafe guard-absence window. The fence must cover that earlier journal publication too.
2. Detach remaining restart/recovery, final journal-check and staged-input collection IO. Preserve cancellation and accepted state across native task shutdown; do not clear another writer's storage error.
3. Add bounded guard/cache batches and consider a lifecycle-safe per-Manager discovery watermark. The current global invalidation intentionally favors retaining metadata when another Manager publishes; it may defer pruning under unrelated concurrent work.
4. Finish large staged initial-removal, special/containing owner and older-writer deployment gates. Then run installed desktop/browser and paired IDM acceptance, including final background work and fixture-owned cleanup.

Full inside/outside IDM parity remains an active project goal. Controlled held-boundary responsiveness is not a zero-latency or faster-than-IDM claim.
