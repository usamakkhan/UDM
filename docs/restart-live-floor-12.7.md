# Live accepted-preparation floor — 12.7

Local native candidate **12.7**, Chromium/Firefox source **0.75.71**. Published release remains **12.4 / 0.75.68**. This is an opt-in **live Manager lifetime** retention mechanism. It does not import a trusted ledger on restart, enable format five, publish a final acceptance or grant inventory deletion rights.

## From an acknowledgement to a retained record

The 12.6 containing proof validates one actual serialized generation/routing/descriptor snapshot. Releasing that generic lease intentionally permits later changes. The new prepareRetainedRestart path adds an explicit, separate retention contract; existing generic controls and the 12.6 non-retaining path keep their semantics.

Before any IO, allocate a bounded provisional floor row containing only this native factory's exact descriptor and small immutable disposition. Register its containing proof under the existing model/registry ownership rules. The sealed descriptor, recorded original identities, complete generation/routing and captured root envelope must match at enrollment and snapshot capture. Pending same-job/descendant and whole-ledger root owners cannot silently overlap this operation.

Only the actual captured writer's publication acknowledgement activates the floor row. Activation occurs under the same registry lock as the durable control flag, before a fallible post-publication observer, and needs no allocation. A later sequence alone, caller callback, raw stored field or unrelated successful save cannot activate a provisional row. Rejection releases an unaccepted row after its last owner/capture retires; a real retry still requires its own acknowledgement. Re-enrolling an already accepted descriptor does not forge acknowledgement for the new lease.

The floor is independent of the released control entry and mutable Manager state. After acceptance, discard the control owner normally while retaining only its small descriptor/disposition row. Full old jobs, protected requests, queue/capture bodies and preferences are not retained in the floor. The accepted descriptor records historical generation/routing digests; current job metadata and progress remain free to evolve.

## Snapshot projection and writer ordering

Manager snapshots and mutable publication capture restore omitted accepted descriptors. Conflicting replacements, invalid maps and changed root envelopes refuse. A read-only detached publication must already contain the complete accepted floor. Validation precedes mutation; any needed merge is built privately and swapped only after all retained records have been checked. Unknown or merely persisted-looking entries are not promoted into the native floor.

The latest successful writer reconciles only retained root metadata into live state alongside its checkpoint cache. This avoids repeated dirty automatic writes after an ordinary rollback/save. With no retained rows anywhere, snapshot projection takes a zero-count fast path without a registry lock or descriptor copy. Ordinary application callers do not opt in yet.

Writers captured before enrollment rely on the existing monotonic catalog coordinator: they cannot overwrite a newer accepted sequence. Writers captured while a native owner is pending must still satisfy that owner's complete snapshot condition. A matching newer writer can acknowledge the same enrolled preparation, but only after its actual validated bytes publish. Pending captured writers retain registry ownership until their own publication/retirement finishes.

Floor registration is bounded to 128 descriptors and 8 MiB of normalized descriptor data per Manager. Each descriptor already has the strict 64 KiB limit. This bound is not garbage collection: resolved/retired ancestry and safe pruning remain unimplemented. Manager shutdown performs its final normal save before removing its registry floor; another physical root at the same Manager address must not inherit those records.

## Deliberate activation boundary

Format-four persisted fields are not imported as trusted native retention at startup. Their presence cannot recreate an original creator or prove the earlier native writer. The restart fixture explicitly retains this refusal boundary. Qualified startup reconstruction must be delivered with an independently admitted new root/format contract and older-reader refusal before enabling the normal producer.

PreparedRestartAcceptance still has no final-publication method. Legacy fresh-marker rewriting remains unchanged. All required acceptances before retirement, immutable original drafts, resolved/retired ancestry, current consumer/provenance checks, caller adoption fences and safe off-lock ownership remain separate gates. This milestone closes live rollback retention, not the entire durable acceptance chain or IDM parity. See the [full execution order](restart-acceptance-catalog-binding-plan-11.70.md).

The floor owns proof data, not the original stage writer or creator guards. The source-owned fixtures keep PreparedRestartAcceptance alive through their writes. Before a normal producer uses this path, its persistence owner must retain that actual capability through every captured writer and terminal outcome, including an abandoned caller. A copied disposition alone is not a substitute. An owning handoff and qualified startup reconstruction remain required before exposing final publication or cleanup.

## Completed qualification

Seven native suites pass **407 assertions**: live floor 41; containing disposition 73; prepared owner 99; generic root controls 53; exact control rows 43; catalog commit coordinator 46; catalog format 52. The actual isolated native messaging host passes **48**, for **455 total**. The six overlapping regression assertion sequences match 12.6 exactly. Historical totals are not added, and no full backend/UI, installed browser/media, physical DPI/accessibility or IDM timing result is implied.

The floor fixture uses real origin-bound private roots and the actual native writer. It covers accepted rollback, seven conflicting field/envelope modes, detached immutable snapshots, non-adoption of unknown persisted entries, failed/lost-reply outcomes, same-stage retry, both captured-writer orders, a fresh lease over an already accepted row, 128 distinct native preparations with a 129th refusal, one containing publication acknowledging all 128, and same-address Manager reuse. Repeated unchanged automatic checkpoints cause no additional write observations. It also explicitly demonstrates that format-four reopen still does not self-adopt stored fields as a native retention floor.

The exact frozen 12.6 proof and its matching 42 Core objects run the identical final fixture with the old non-retaining containing path. Its first assertion matches; the second fails after owner release and model rollback. This is a source-level counterexample using current fixture code/resources and unchanged public Manager ABI, not a historical application reconstruction. The shared test fixture extraction preserves all 73 containing-disposition assertion records.

All five programs report **12.7.0.0**. Verify **455 source pins**, **42 Core objects**, final actor/product inputs and hashes, all **455 previous production inputs** with seven exact changed-input archives, seven previous actor artifacts, previous production programs, and **91 unchanged installed file content hashes**. [Sanitized build, current results, counterexample and storage records](validation/restart-live-floor-12.7/results.json). Eight public source-reconstruction patches preserve the previous runtime inputs and pre-extraction test source; their hashes accompany the record.

## Storage and development output

Preserve the original C: build metadata and copy only its top-level files/syntax logs to a new ignored D: metadata directory, verifying copied hashes. Recreate output links without traversing media/runtime folders. Native test roots resolve to ordinary D: paths so fresh-root ancestor admission is not weakened by the development junction. Compiler/linker/temp/test outputs stay on D:, with the same **256 MiB free reserve on the actual output volumes**. C: remains constrained; its free-space fluctuations are not attributed to this build.

Lossless compression verifies raw hashes, file IDs and timestamps for **262 reviewed documents/reports**: 98 tracked validation JSON files on D: and 164 completed private reports on C:. Standard compression was unsupported on D:'s filesystem/cluster configuration; the first ignored-error attempt reclaimed nothing. The corrected pass verifies WOF LZX stored sizes there. WOF backing attributes change, while contents/identities/timestamps remain; runtime catalogs and source code are not compressed. C: uses verified standard NTFS compression. Free-space deltas include background activity and are not allocation benchmarks.

Automatic approval review rejected deleting 36 exact obsolete test compiler objects with “blocked by policy.” The command did not run. All 36 objects and their corresponding executables are still present and hash-verified. No alternate deletion was attempted. The safe alternative retains those files and compresses completed validation documents. No files were deleted, no setup generated, and no user installation, commit, push or release was performed.

Next add an owning stage/source persistence handoff through every captured writer, then qualify startup reconstruction under the new root/format contract. Keep final publication, resolved/retired ancestry, adoption fences and destructive recovery disabled until their complete chain is proved.
