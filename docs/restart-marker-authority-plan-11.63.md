# Fresh restart marker authority — implementation sequence after 11.63

Implementation follow-up **11.81 / browser sources 0.75.45**: [unowned restart transaction refusal](restart-owner-refusal-11.81.md) rejects failed actual guard enrollment for missing, foreign and closed scopes, restores both rows and rolls back its own draft. The frozen 11.80 actor loses previous partial bytes in all three cases; the unchanged current actor passes 18 checks. The current producer/caller audit is included. Legitimate restart callers still require their own enrolled acceptance/rollback lifetime; this does not implement durable acceptance, detach recovery or close all sixteen lifecycle families.

Implementation follow-up **11.80 / browser sources 0.75.44**: [synchronization restart publication guards](synchronization-restart-guards-11.80.md) enroll missing-destination synchronization in actual creator retention through the enclosing reservation. Exact final rows and removed-candidate absence accompany capture bindings; rejected model restoration precedes guard release. A frozen 11.79 actor reproduces old-partial loss, and current rejection, acceptance, lost-reply and two process-exit cases pass. This closes this live entry point; durable source provenance, immutable acceptance and the remaining caller-family audit are still open.

Implementation follow-up **11.76 / browser sources 0.75.40**: [enclosing creator guard retention](enclosing-restart-guards-11.76.md) keeps actual source pins through enrolled batch, canonical fallback and synchronous ordinary/audio capture decisions. It closes a reproduced live-state-before-publication partial-file loss window, validates retained chains/final rows/candidate absence and keeps raw source bodies out of the retained owner. This is live in-process retention for those entry points, not durable on-disk retention, detached source ownership or a completed migration of all sixteen caller families.

Implementation follow-up **11.75 / browser sources 0.75.39**: [native created-generation guards](created-restart-generations-11.75.md) pair actual native creation with a bounded complete-generation digest and pin the exact source read-only through direct canonical publication. Reader snapshots or a serialized reference cannot construct this live creator owner. This is not the durable binding: references are not stored in accepted rows, a containing transaction does not retain the guard through its outer decision, and legacy marker rewriting remains unchanged after release.

Implementation follow-up **11.74 / browser sources 0.75.38**: [exact job generation witnesses](exact-control-rows-11.74.md) add full typed serialized-row matching and descendant identity ownership to the real duplicate and batch saves. The generic delta proof was insufficient to prove an unchanged field in a complete generation. This remains an in-process acceptance witness: original source fingerprints, descriptor-specific validation and durable retained decisions still require their separate implementation.

Implementation follow-up **11.73 / browser sources 0.75.37**: [original draft creation](restart-draft-creation-11.73.md) adds create-new stages, no-replacement publication, a readback-verified writer-object handoff and same-object rejected rollback. Original fingerprints are not yet retained in accepted rows or containing dispositions; this does not activate the complete authority chain or format five.

Implementation follow-up **11.72 / browser sources 0.75.36**: [full journal identities, raw fingerprints and bounded prototype descriptions](restart-descriptors-11.72.md) now provide captured source summaries and observational tuple matching. 4,715 assertions and five native builds pass. Native-created draft binding, actual accepted generation/routing proof, the acceptance writer, retention/retirement and format-five activation remain open.

Implementation follow-up **11.71 / browser sources 0.75.35**: [owned root/group publication and startup reconciliation](root-control-publication-11.71.md) now provide the exact root-delta outcome witness needed by a later acceptance writer. 4,638 assertions and five native builds pass. Descriptor/fingerprint types, original-writer publication, lifetime retention floor, format five and detached destructive IO remain unfinished; follow the [catalog-bound acceptance plan](restart-acceptance-catalog-binding-plan-11.70.md).

Implementation follow-up **11.70 / browser sources 0.75.34**: [strict restart records and Windows ancestry names](restart-records-11.70.md) close an ambiguous-input cleanup grant. 4,428 assertions pass and five native programs build. The next ledger must bind its original created acceptance object through an exact accepted catalog disposition; follow the [catalog-bound publication/retirement plan](restart-acceptance-catalog-binding-plan-11.70.md). Format five and detached destructive IO remain unimplemented.

Implementation follow-up **11.69 / browser sources 0.75.33**: [safe opt-in fresh-folder creation](fresh-catalog-root-11.69.md) now provides the real producer and a narrowly scoped command. Live sealed/published admission races with frozen Managers pass; 4,329 total assertions and five native builds are qualified. Normal roots remain classic; existing-root conversion and the immutable acceptance ledger remain disabled. Earlier scope statements below describe 11.68 or older evidence.

Implementation follow-up **11.68 / browser sources 0.75.32**: [origin-bound reader and recoverable initialization](catalog-origin-11.68.md) now implements the record/security contract on isolated fresh fixtures. 4,236 assertions pass and five native programs build. The production folder creator, actual older-writer creation race, existing-root migration and immutable acceptance ledger remain open. Earlier research below describes its historical state.

> Research update — Root-protocol research on unchanged **11.67 / browser sources 0.75.31**: [fresh-root publication findings](fresh-root-publication-research-11.67.md) add **26 diagnostic assertions and two real process-loss cases**. Handle-only directory publication with open children failed here; a restricted-access, closed-child prototype preserves identity and supports explicit same-owner completion after a crash. The production origin/ready contract, parent/security policy, higher-format integration and older-writer race remain unfinished. No new root format or initializer is enabled; the existing product qualification was not rerun.

> Implementation update — 11.67 / source manifests 0.75.31: [strict catalog-bearing boundaries](catalog-boundaries-11.67.md) now cover cleanup proofs, recovery image state/manifest, import preparation and direct browser-host preference reads. Startup remains guarded. Formats stay 1–3; this does not activate the fresh-root or immutable acceptance protocol.

> Implementation update — 11.66 / source manifests 0.75.30: [unambiguous catalog startup](catalog-unambiguous-11.66.md) rejects duplicate decoded member names before backup/adoption/recovery. Formats remain 1–3. Durable-proof/backup/import readers need the same contract next; fresh-root publication and the immutable ledger remain unimplemented.

> Implementation update — 11.65 / source manifests 0.75.29: [bounded announced compatibility](catalog-compatibility-11.65.md) now guards startup and catalog publication, including the post-flush boundary. Supported catalogs remain 1–3. No compatibility record is produced; higher-format parsing/activation, migration and older-writer fencing are still unfinished.

> Implementation update — 11.64 / source manifests 0.75.28: [cooperative physical-root ownership](catalog-root-owner-11.64.md) is implemented and qualified. Stage 2 remains incomplete: the frozen older writer demonstrably bypasses it and loses a row in a synthetic mixed-version control. No catalog-format migration or acceptance ledger is enabled.

Original plan pinned to 11.63 / browser source 0.75.27; follow the implementation update above for current status. The durable marker protocol remains design work. The exact accepted target remains an interface that stays responsive while recovery preserves accepted ancestry, saved files, foreign records and interrupted work. No pacing, deferred progress presentation or unproved identity rebase substitutes for actual completion.

## Owning code and evidence

Duplicates.cpp creates restart drafts, classifies ancestry, writes Committed markers and retires inventory. RecoveryJournal.hpp supplies stable snapshots and same-object claims. RestartAncestry.hpp supplies structural eligibility, including 11.63 unavailable predecessor names. PendingHistoryRemovalTask.hpp owns the explicit maintenance handoff; other nested callers remain in the sixteen-call matrix of restart-recovery-detachment-plan-11.55.md.

Core.cpp::atomicText closes its exclusive temporary writer before ReplaceFileW or MoveFileExW publication. The existing receipt snapshot refers to the replaced object, not the new marker. Equal parsed JSON or length cannot bind that new object. Two private host probes failed to publish through FileRenameInfoEx while retaining the old exclusive claim: relative form error 87, absolute form error 32. Their source/program hashes and exact outputs are in validation/restart-unavailable-11.63/results.json. Do not generalize a rejected probe into proof that no other primitive exists.

Microsoft documents the [rename information fields](https://learn.microsoft.com/en-us/windows/win32/api/winbase/ns-winbase-file_rename_info), [POSIX replacement semantics](https://learn.microsoft.com/en-us/openspecs/windows_protocols/ms-fscc/4217551b-d2c0-42cb-9dc1-69a716cf6d0c), and [ReOpenFile sharing requirements](https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-reopenfile). Those API descriptions guide implementation; the recorded host probe is the actual capability observation.

## Proposed protocol direction

Prefer an immutable acceptance record published without replacing an existing receipt name. Keep the original draft JSON unchanged and bind acceptance to its exact stable source identity, content digest, generation, complete accepted ancestry and catalog disposition. A private create-new staging file can be flushed and published to a previously absent acceptance name without overwriting a foreign target. A successful publication must retain or rebind the exact writer-created file object, not just reopen its pathname and compare JSON.

This is a proposed design, not yet a schema. Define the exact acceptance location, fields, bounded sizes and compatibility rules before runtime integration. Store only the required proof and digests, not a second unbounded copy of protected request bodies or preferences. Legacy committed receipts remain readable; a new ledger must not make a rejected original draft authoritative merely because its stage or acceptance filename exists.

### 1. Compatibility parser and monotonic format support

Audit CatalogFormat.hpp, CatalogAdmissionRegistry.hpp, PublicationCatalogProof.hpp and every serialization/acceptance path before adding a format. Current supported catalog formats are 1–3. requiredCatalogFormat currently assigns HistoryRetirements when a history ledger is nonempty, and private acknowledgement checks compare exactly with HistoryRetirements. Blindly adding a higher enum would permit a downgrade or reject otherwise valid private history proofs. Preserve the strongest required format and exact receipt semantics across all paths.

A candidate format 4 is a design placeholder, not a value enabled by this document. Add exact parser fixtures for legacy catalogs, new valid catalogs, malformed/future capabilities, schema preservation through unrelated saves and private history operations. Keep unknown future roots closed before job adoption or cleanup. Do not introduce or migrate real user roots merely to make tests pass.

### 2. Root and older-writer gate

A schema bump is not cross-process exclusion. Core.cpp validates catalog format at Manager construction, while CatalogCommitCoordinator serializes a Manager's own writer using its cached sequence; it is not a root-wide old-writer fence. An older process already holding schema-3 state can outlive a migration. A new advisory file or mutex that old binaries ignore is insufficient by itself.

Specify supported root ownership and installation transitions. Cooperating new Managers/processes must acquire the root lease before adopting jobs or opening mutation paths, with normalized/aliased root identity handled. Migration must prove older writers have drained and cannot resume; otherwise refuse activation and preserve the old root. Begin experiments on fresh private roots with no older writer, then prove the deployment path. No host-wide privileged helper or hidden process termination belongs in the app's protocol.

### 3. Immutable draft and containing disposition

Capture exact draft identity/content under a stable read snapshot and bind the full predecessor chain, including unavailable, malformed, cyclic, duplicated and cross-job states. A containing admission/rollback owner must retain its disposition beyond restartDuplicate's return. Accepted catalog evidence must identify the exact restored or accepted rows and browser receipts; an unrelated successful save or latest global sequence is not enough.

Keep the existing canonical fallback visible until each of the sixteen callers is migrated by family. Startup, accepted batch, rejected/unwinding admission, capture and synchronization cannot all share an implicit unlock contract.

### 4. Create-new acceptance writer and object binding

Choose an unpredictable stage name, use create-new semantics and retain its writer handle through writing, flush and publication. A foreign existing acceptance name must survive unchanged. Decide whether an existing record is a verified idempotent acceptance or an unresolved conflict from exact current proof; never overwrite it on a filename guess.

Bind the published acceptance to the original writer object across any access/share transition. If a transition needs ReOpenFile or closing a writer, retain object identity and validate exact bytes under a new stable pin before granting authority. An unavailable or changed object defers cleanup. New marker creation must not use an old snapshot after replacing its file or adopt a same-content foreign file as the writer's own publication.

### 5. Durable order and reopen interpretation

Persist every required accepted-chain marker before any descendant receipt or inventory can retire. Define outcomes for: draft only; stage not flushed; stage flushed but unpublished; immutable acceptance published with reply lost; partial accepted prefix; foreign/conflicting acceptance; malformed/unknown acceptance; inventory partly retired; source receipt retired with acceptance remaining; final acceptance retirement interrupted.

Reopen must derive authority from durable accepted evidence and exact current source/object bindings, not a cache or runtime success flag. Missing and unavailable names remain different. Preserve unknown records and unrecorded neighboring files. Specify how source and acceptance records retire together without losing the ancestry or saved-provenance proof needed by a later reopen.

### 6. Native input and filesystem fences

Before unlocking destructive work, integrate the native adoption/consumption points in the overall plan: root/nested jobs, parts/media folders, retained outputs, PreviousPath, aliases/hard links, active transports, Move/Rename, replacements, imports/restoration, stream refresh, staged bodies and private accepted deltas. Reserve actual consuming scopes, not only string destinations at save time. Unrelated descriptions/rate/queue preferences should remain usable.

Pin and revalidate ordinary filesystem ancestry and inventoried objects. A source file ID is not the identity of every parent name, nor the creation history of an external hard-link name. Document supported external writer assumptions and preserve uncertainty rather than granting deletion rights from a normalized string or user-controlled reparse path.

### 7. Bounded detached execution and shutdown

Use only the audited explicit managed maintenance lease first. Capture minimal proof under the model lock, perform bounded IO outside it, rejoin cancellably and validate the current proof before any authority transition. Keep Manager/work, root and disposition lifetimes until actual final release. Cancellation or a lost reply must not turn unaccepted work into acknowledged cleanup. Stop must join all real work and cannot wait while holding a lock the worker needs.

The final guard prune/save and staged-body phases retain their own authorities and are separate migration tasks. Removing restart IO alone does not establish full MainWindow responsiveness.

### 8. Required verification sequence

First add parser/format/root-gate tests without activation on user roots. Then implement and verify create-new writer binding on fresh private roots. Inject process loss at every durable writer/publication/retirement boundary using tiny files. Add foreign/identical replacements before and after publication, writer/share-transition interference, held readers, partial prefixes, malformed/unavailable parents, current input adoption and containing rollback.

Rerun repeated/mixed chains, 11.55 live-input protections, 11.60 structural ancestry, 11.61 rejected claims, 11.62 committed claims, 11.63 unavailable predecessors, guard pruning, staged-body retention and actual Stop. Verify exact saved/foreign bytes, disk/live acceptance, retries and joined work. Direct helper tests are not sufficient for caller migration.

Only after these gates migrate runtime callers, then install a validated major candidate with the old-writer transition accounted for. Verify actual MainWindow and browser commands while real IO is pending, then compare IDM including final publication, saves, flushes, joins and background work. Keep installed behavior separate from source and offline evidence. No universal one-millisecond parity claim follows from a fixed-size benchmark.

## Immediate next work

Stage 1 now has a bounded optional compatibility reader and lifetime refusal, but still needs the exact higher-format/feature contract before any activation. Keep runtime migration and ledger production disabled. Stage 2 now has executable cooperating-root isolation and an explicitly unsafe older-writer control; next close the supported older-writer deployment transition rather than assuming the new event fences legacy clients. Do not skip either gate and jump directly to replacing Committed writes. The acceptance writer is the next functional protocol step after those contracts, not another cosmetic delay experiment.
