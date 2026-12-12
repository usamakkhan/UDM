# Completed duplicate-file verification outside the catalog — 11.8

December 9, 2026. Native **11.8**, Chromium and Firefox source manifests **0.74.72**. Five native programs are built and qualified. No installer, installation, extension activation or release is included.

## Cost and ownership change

An explicit Replace decision for a completed original previously reached `fileHash(existing->target())` while `applyDuplicateDecision` and `resolveDuplicate` held the outer catalog lock. The decision already ran on a joined worker, so moving the click handler to a thread had not removed that catalog hold. Verification scales with the entire existing file and can delay unrelated transfers or readers.

The actual `DuplicateDecisionTask` worker now opts into completed-file verification through `DuplicateReplacementContext`. It releases its outer model lease before calling the manager. The manager consumes the permission so nested callbacks cannot inherit it, validates the immutable displayed choice under the model, enrolls a discovery lifetime and releases the model for the existing `ReplacementVerification` file reader.

The original stays open with read-only sharing during hashing. The prepared digest and measured handle are reused by `resolveDuplicateChoice`; its existing same-volume/file-index check reopens the selected destination and requires the exact measured object. The original handle remains pinned through choice persistence. Preparing the replacement changes neither its original bytes nor its backup location on disk; actual backup/publication still happens when the new download completes.

After verification, the worker reacquires the catalog and revalidates the displayed candidate and original before applying the choice. Candidate/original removal, changed request, destination, browser route or restart generation prevents stale acceptance. Current notes remain mergeable because they are not request identity. No whole original snapshot is restored over newer state.

Remembered policy is applied only after verification and revalidation. Its rollback snapshot is taken from current settings, avoiding a new concurrency regression in which a failed hash or save could restore pre-hash settings over another writer. A successful explicit choice with Remember disabled does not overwrite a newly selected global policy.

Shutdown is checked between hash reads through the owned observer and cancellation object. The discovery lease makes shutdown join the off-model slice. This is not asynchronous cancellation of an arbitrary blocking filesystem open or kernel read; those calls must return before the next cancellation check.

## Request identity and scope

Duplicate display/identity keys now include `ProtectedProxy`, `ProtectedBrowserProxy`, `RestartAttempt` and `OriginalResponse` in addition to the prior request/session/destination fields. The new matrix specifically exercises late browser-proxy and restart-generation edits. Wider OriginalResponse workflows still require their own lifetime and UI qualification.

Only the audited joined duplicate worker opts into unlocking. Direct/manual/automatic callers and unknown outer-lock scopes retain canonical verification. Incomplete originals, missing completed destinations and unfinished restart journals keep their existing path. Their directory discovery, journal publication and old-parts retirement are not moved by this change.

The final duplicate-choice catalog save also still runs under the canonical model lease. This feature removes bulk completed-file hashing from that lease; it does not establish that every duplicate operation is fully nonblocking or that UDM has reached IDM's end-to-end latency.

## Qualification

[Sanitized final records](validation/duplicate-verification-11.8/results.json) contain **2,024 current-cohort native assertions across seven actors**. Four browser module tests and the native build-script parser pass. Verification checks 398 production inputs, 42 core objects, every actor and its inputs, five retained product objects and five output versions/hashes. Four core units were recompiled. All five programs have file/display version **11.8.0.0 / 11.8**. The previous five 11.7 products and 91 installed-file pins remain unchanged. Assets/tools are linked without FFmpeg copies; test fixtures use D:.

`DuplicateVerificationTests` passes **404 assertions** across 39 matrix cases, four real owned process exits and an independent authenticated-transfer workflow. Its 262,163-byte original is held at file open, after the first hash-read chunk, and after hash completion. Each boundary exercises success, newer notes/settings, changed candidate, changed original/candidate browser route, restart generation, removed history, a newly occupied candidate destination, actual catalog publication failure, observer failure and shutdown.

At every held verification boundary, a real catalog reader can acquire the model while the duplicate command remains owned and pending. A write-open against the original is refused. Successful choices retain the exact original hash and bytes, stage the correct replacement hash without premature backup or transfer, and acknowledge the decision guard once. Failed/stale choices preserve current candidate edits and settings, leave unrelated destination occupants intact and do not resurrect removed history.

Four child exits cover file open, mid-read, hash completion and `choice-saved`. Raw primary bytes show a pending duplicate and unchanged remembered policy before commit, or the prepared replacement and remembered choice after commit. Normal restart retains both history records and the exact original bytes. These are process-loss checks, not power-loss/filesystem-corruption acceptance.

The existing actual duplicate worker regression adds 31 assertions, including complete downloaded replacement bytes and exact previous-file preservation. The synchronization live regression adds 13 assertions against the shared verification implementation. Legacy refresh adds 342, ordinary refresh admission 130 and automatic pending-replacement refresh 1,062 assertions.

## Other downloads continue during verification

The new suite starts an independent authenticated loopback download before pausing duplicate verification after its first original-file chunk. While that hash remains held, the other download completes all **1,048,647 bytes** and matches its exact payload and stored SHA-256. The duplicate worker then finishes its own preparation without changing either completed file. The origin observes one request, one authenticated body response and zero challenges.

This is native transfer/model integration. It is not a physical browser test, dialog first-paint measurement, media decode test, natural disk-speed comparison or paired IDM/background-writeback acceptance. The original selected for replacement remains physically pinned while other files are free to progress.

## Unfinished restart regression

The [focused restart actor](../benchmarks/speed/unfinished_duplicate_restart_checks.cpp) passes **42 assertions across six cases** through the same actual duplicate worker. It confirms that unfinished choices do not enter completed-file hashing, preserve the original identity/name/metadata, reset old counters/validators and atomically remember successful choices. Failed publication preserves both records, the exact old prefix, remembered preference and primary catalog hash. An unrelated destination is never overwritten.

Locked old prefix bytes remain until normal recovery can retry; releasing the owned lock lets journal cleanup finish. A selected custom temporary root and the committed generation survive restart. These are compatibility checks for the unchanged canonical restart transaction, not a performance migration of that transaction or a new complete HTTP-resume matrix.

## Reproduction and next work

Build the registered `DuplicateVerificationTests` actor with `native/build.ps1 -BackendTestsOnly -OmitDebugSymbols -BackendTestNames DuplicateVerificationTests` and an absolute private `-OutputRoot`, then run it with one fresh absolute fixture directory. Its crash entry point is reserved for its own bounded child processes. The restart benchmark links the same core/resource cohort and also takes a fresh absolute directory.

Next, design conditional persistence for the final explicit duplicate choice: bind the current candidate, original/dependency proof, reserved backup/destination, token retargeting and the remembered-policy delta. Keep unaccepted state private, preserve newer edits/removal, resolve containing publication and distinguish acceptance from reply loss before releasing the model for that save. Unfinished restart requires a separate immutable parts inventory and journal-generation proof before its discovery/write/cleanup phases can move outside the model.

Physical duplicate modal behavior, first paint/focus, original-response/special targets, larger mixed owners, actual storage faults and all paired IDM comparisons remain open. Rebind current finishing instrumentation to 11.8 before current-source tracing; older results and expired recorder permissions are historical. The [ordered parity plan](parity-current-10.69.md) retains the full inside-and-out goal.


## Final duplicate-choice persistence diagnostic (11.8 unchanged)

[Measured blocking and execution design](duplicate-choice-persistence-architecture-11.8.md) identifies the final choice save as a remaining outer-model hold across all five decisions. The next implementation must publish candidate/original changes, remembered policy and presentation ownership together, with private staged intent and containing-writer recovery. Migrate Numbered, completed Replace, Existing/Cancel, then the separate restart journal/inventory path. This is diagnostic evidence and planned work, not a runtime migration, installed comparison or new version.


## Implemented follow-up: 11.9 / 0.74.73

[Private numbered-copy persistence](duplicate-choice-persistence-11.9.md) implements the first typed choice migration and its snapshot-bound publication proof. The 11.8 baseline and diagnostic remain historical evidence. Completed Replace final saving, Existing/Cancel and the restart journal/inventory migration remain open; do not route them through the Numbered-only plan.


## Implemented follow-up: 11.10 / 0.74.74

[Completed replacement persistence](duplicate-replacement-persistence-11.10.md) adds the typed completed-file Replace migration, retains its verified original pin and routes pending/orphan claims through the shared publication queries. Numbered remains supported. This document preserves its earlier version scope; removed-row decisions still require extended outcome retention and incoming-capture/presentation ownership, and unfinished Restart still needs its journal/inventory migration.
