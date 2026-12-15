# Native enclosing restart BEFORE ownership - 12.19

Development source **UDM 12.19 / Chromium and Firefox 0.75.83**. Published main/release remains 12.18. This is the first implementation step of the [executed enclosing-admission integration plan](enclosing-restart-integration-gate-12.18.md). All five native programs build at **12.19.0.0**. **875 focused checks pass**, including 52 new native BEFORE assertions. This candidate is not installed, committed, packaged or published.

## Native relationship captured

An admitted immutable enclosing scope captures the actual selected Job pointer, its old raw data digest, complete nested pointer/data graph, current thread, Manager lifetime, root path and private frame lifetime before creating a restart source. The capture retains the original graph through strong native references. It refuses missing/duplicate top-level producers, null catalog rows, cycles, shared graph nodes and more than 256 graph nodes; aggregate raw metadata is bounded to 32 MiB. Observer callbacks are rechecked before source creation.

The opaque BEFORE cannot be default constructed, copied or moved by callers. Only a live matching scope captures it. Default format-four roots return without allocating a BEFORE, hashing old data or invoking the observer. Unscoped callers do not receive a fabricated transaction owner.

## Source binding and transfer

Bind while the original producer still has its BEFORE state. Require the original source creator to be publication-pinned, its Job and namespace to match, its supplied operation's Before digest to match the captured old data, and its complete serialized body length/SHA256 to match the creator's actual Source fingerprint. Compare native creator address and complete reference digest on later use. This does not reread or replace the source file.

The real restartDuplicate producer captures before creating its source, pins and binds before callbacks/model mutation, then rechecks after the journal-written callback. Its exception boundary includes creation and callback validation so a refused binding can roll back that exact original source. Enclosing enrollment validates both native owners and performs fallible validation/reservation before transferring either. Immutable scopes refuse metadata-only enrollment; legacy scopes retain their existing contract.

Preparation rechecks native producer identity even after the scope was previously prepared. Repeated generations retain distinct captured BEFORE owners for the same actual producer. Final authorized metadata remains supported by the existing complete head continuation digest. Release/destruction expires frame lifetime and releases references; it grants no deletion right.

## Authority deliberately still missing

This is an in-process producer observation, **not a saved BEFORE, durable acceptance, current input adoption, source retirement or recovery capability**. The executed 12.18 immutable enclosing acceptance counterexample remains unresolved: no typed proposed serialized AFTER image or native containing acceptance is introduced here. All sixteen caller families, co-created intermediate generations, acknowledgement-aware rollback, pruning/default activation and installed UI/browser/IDM comparisons remain open.

No installer, installation, commit, push or release is requested by this development continuation. Browser capture scripts/permissions and storage compatibility barriers are unchanged.

## Executed qualification

| Suite | Passing assertions |
|---|---:|
| RestartBeforeOwnershipTests | 52 |
| RestartScopeOwnershipTests | 31 |
| TopLevelControlPublicationTests | 33 |
| EnclosingRestartScopeTests | 50 |
| FallbackAdmissionTests | 364 |
| DuplicateSavePublicationTests | 288 |
| Actual current native host | 57 |
| **Distinct current passing total** | **875** |

The new suite exercises real immutable/legacy roots, the genuine creator and actual Manager::offerDownload Replace. It checks raw BEFORE and source-body disagreement, absent pins, equal-JSON top-level and nested object substitution, callback mutation, wrong Manager/root/thread, nested/released/destroyed frame rejection, null/ambiguous/cyclic/aliased/oversized graphs, caller ownership after refusal, usable exact-original rollback, repeated generations and revalidation after preparation. Compile-time assertions refuse default/copy/move construction of the opaque type.

The existing suites include canonical/browser/batch/audio enclosing outcomes, save reply loss and process exits. The fallback suite also completes a real 32 KiB local transfer and compares every final byte/hash. These are native controlled fixtures, not installed browser or IDM timing observations. No physical power-failure claim follows.

The first broad fallback actor stopped at assertion 229 after 228 passes: its standalone executable directory lacked the media helpers. An isolated diagnostic copy records the actual error, `Run setup-media.ps1 to install the local media helpers.`, before the intended save fault. Link the already verified installed tools and repository assets into that private test directory; create no extra FFmpeg/FFprobe copies. The original unmodified executable then passes all 364 checks, with the first 228 assertion records exactly matching the initial run. Preserve both failed reports, the diagnostic log and source snapshots. Production source and helper bytes are unchanged by this correction.

The first qualification wrapper compared the FileVersion text `12.19` against the numeric tuple `12.19.0.0`. Inspect the actual resource and correct only the wrapper to record both values explicitly. All five programs have numeric tuple 12.19.0.0 and FileVersion/ProductVersion strings 12.19. Preserve the initial wrapper privately; no binary relabeling or rebuild resolves this reporting distinction.

Reverify **468 production pins**, all current actor/product include closures, all 42 Core objects, the resource and five output hashes. Recompile Queue, FileWorkflows, Duplicates, Transfer, DashManifest, Bridge and CaptureAdmission; rebuild App and SetupHelper product closures and relink the matching five programs. Preserve all 468 prior source pins through unchanged files or six exact archives/reconstruction patches, plus the prior 42 objects and five outputs. Verify all 91 installed baseline hashes remain unchanged. A short-lived initial 12.19 Duplicates object was refined before product/test qualification to restore the original generation serialization buffer lifetime before callbacks/save; the final object and source are pinned together.

[Sanitized qualification, exact prior-source reconstruction, all current assertion arrays, retained fixture failure and original sources](validation/native-restart-before-12.19/results.json). The new backend registration has a 180-second bound. No full backend rerun is claimed.

## Same current-Core counterexample, rerun

The unchanged earlier audit links these actual current Core objects and calls real ordinary Replace under fresh formats four and seven. Both still use one containing control write and keep live/saved state equal. Format four emits no BEFORE capture callback and retires its old partial/source through the existing contract. Format seven emits exactly one native BEFORE capture callback, preserves the original source/partial, and still has zero acceptance preparations/artifacts. Its desired durable-acceptance assertion **fails** and is separately recorded, excluded from the 875 passing checks. This guards against presenting the new in-process relationship as completed durable integration.

## Next implementation sequence

1. Use the captured native frame/source relationship to enroll a typed exact proposed AFTER image from the actual enclosing serializer and overlays; do not publish a preliminary primary catalog or invent a file identity.
2. Define atomic co-created intermediate generations and multiple heads, distinguishing them from independently acknowledged ancestors.
3. Retain actual acceptance owners through one complete containing writer; resolve acknowledgement before deciding rollback. Preserve accepted state after lost replies and defer recoverable final publication safely.
4. Add consuming adoption/retirement scopes and pending-input fences, then migrate and qualify all sixteen caller families, process-loss boundaries and cancellation/outside-lock joins.
5. Complete bounded pruning/activation and installed desktop/browser/IDM comparisons through all final background work. The full inside/outside parity goal remains open.
