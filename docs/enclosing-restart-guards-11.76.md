# Enclosing restart publication guards — 11.76

Follow-up: [11.77](capture-control-outcomes-11.77.md) fixes the two browser failures recorded here. This 11.76 qualification remains the historical failed run.

Desktop **11.76**, browser sources **0.75.40**. No extension runtime/permission change, installation, installer, release, live browser result or IDM timing is implied.

## Reproduced failure

The inner restart function returned while its caller still owned a deferred catalog transaction. Its creation/read pin was released at that return. Before the outer snapshot was written, the model already contained the new restart attempt. Reentrant canonical recovery could interpret that live head as accepted, rewrite its source marker and delete the previous partial inventory. If the outer write then failed, restoring the old job metadata could not restore the deleted bytes.

A new behavioral harness linked against the verified frozen **11.75 Core objects/resource** reproduced this in its first rejected-batch case: recovery ran at `snapshot-prepared`, the original partial file disappeared, and the containing caller subsequently failed. Every actual compiled project header in that baseline matched its 11.75 pin; compiler/SDK headers were recorded separately. This is native isolated-file evidence, not an installed UI or physical IDM comparison.

## Live enclosing owner

`RestartDraftScope` retains the actual native creation owners through the enrolled containing operation. A deferred inner restart transfers its already pinned creator into the nearest active owner for that Manager, together with its discarded candidate ID. Enrollment checks the canonical journal role, rejects repeated sources and allocates before transferring the caller's capability. A prepared or completed owner cannot absorb another restart.

Before saving, retained attempts must form the selected live chains for their jobs. Missing/ambiguous heads, lost pins, changed parts generations, branches, cycles, cross-job links and mismatched parent parts associations refuse. Every retained source must be accounted for. A predecessor outside this scope remains a legacy dependency; this does not prove its durable acceptance or retired disposition.

The complete final head snapshot is digested after permitted enclosing metadata changes. The containing helper requires that exact positive row in the actual publication proof, together with absence of every discarded candidate. It also keeps the caller's explicit settings and changed browser-routing receipts. No source or complete request body is copied into a new disk descriptor. Raw cached journal text is released after its original fingerprint is captured; the live source/file pins and small identity/digest data remain.

All source names remain guarded while the real enclosing write resolves. Reentrant recovery can read them but cannot perform its fresh-marker replacement and proceed to inventory retirement. After accepted exact publication, the guards release before canonical cleanup. On rejection, callers restore their original model/runtime state before releasing guards for existing recovery. The scope itself never deletes a source merely because its destructor is unwinding.

## Enrolled paths

- Canonical no-token browser/native `receive` fallback, including its exact surviving rows and discarded candidates.
- Complete batch admission, including repeated restart generations and final batch configuration.
- Synchronous protocol-two captured-link commits containing a restart.
- Synchronous protocol-three media/direct-audio commits containing a restart.

Source-bearing browser operations cannot take a detached append/proposal branch. Append/proposal paths without sources retain their existing behavior. The protocol-two source-bearing fallback now uses an exact containing proof, so a published save's lost reply no longer causes that source-bearing outcome to roll back.

Other project, synchronization, review/import and special transaction families still require their own enrollment/fence audit. No global reinterpretation of `catalogTransaction` grants acceptance, and no destructive IO moves off the model lock.

## Validation and fixture corrections

The new integration suite passes 50 assertions across rejected/accepted batch, canonical, ordinary browser and protocol-three audio operations, reentrant recovery, lost save replies, and a repeated two-generation chain. The separate ownership suite passes 31 assertions covering final metadata, candidate absence, changed/missing rows and pins, branches/cycles/parts links, wrong roots/Managers and sealed ownership.

The first integration attempt correctly preserved an existing description; its last assertion incorrectly expected replacement by the second batch description. That assertion was corrected without changing production behavior. The first audio fixture was still awaiting confirmation and therefore exercised offer reuse; setting the original to genuinely Paused makes the audio test exercise restart. Both intermediate artifacts remain recorded.

The existing cyclic/legacy chain fixture used to replace journals at `control-catalog-written`. It is now intentionally blocked by the live guard. Its malformed-input injection moves after guard release: ordinary reader handles defer first cleanup, then the fixture makes the legacy/cyclic edits and runs recovery. All old safety assertions remain; four new assertions verify that deferral and the intended malformed edits actually occur. This preserves that recovery coverage instead of accepting a failed mutation as a test of legacy metadata.

The expanded browser regressions also exposed old fixture lifetimes that called `stop()` and reopened the same root while the first Manager still existed. Those fixtures now destroy the stopped owner before reopening; their restart/history, credentials and staged-body assertions remain. The prepared-capture fixture additionally verifies that stopping alone does not release writer exclusion. The production root-ownership rule is unchanged.

Twenty native suites pass 5,244 assertions. Two expanded browser suites remain failing: RefreshCaptureAdmissionTests reaches 80 checks and refuses a pending-publication snapshot; ExistingCaptureAdmissionTests reaches 24 checks and propagates the injected old-writer failure. Both corrected test sources were separately linked to the frozen, hash-verified 11.75 Core/resource. Their actual project includes match that baseline. Each old run reproduces the new run's exact check sequence and error. These are open defects, not passing tests, and broader qualification is explicitly failed. The passing total excludes both incomplete sequences and the expected-failing data-loss baseline.

The next browser step is to isolate the first failing concurrent property/address control, inspect the pending private receipt's containing-publication projection, and establish whether the control should retain the exact request for review or prove accepted reuse. Preserve the failed writer and newer control outcomes separately; do not weaken pending-publication containment or accept a row based only on its identifier. Re-run both failing suites before claiming broad browser compatibility.

The actual built native host passes 48 checks, bringing the passing total to **5,292**. All five programs build at 11.76.0.0. Verification covers 437 production source pins, 42 Core objects, product and test inputs, previous artifacts and 91 unchanged installed files. Passing suites include 43 process-loss/reopen cases. [Sanitized evidence](validation/enclosing-restart-guards-11.76/results.json) records the failed broader status explicitly, reconstructable test-source corrections, the reproduced batch data-loss baseline, and both unchanged browser failure baselines. No installation, installer, browser GUI test or paired IDM comparison was performed.

## Space maintenance

A reviewed batch compresses 30 direct older generated outputs, excluding 11.74, 11.75 and the current build as well as installed files, source, fixtures and media tools. Compression preserves hashes, file identity and modification time. Nothing is manually deleted; no FFmpeg copies are added. Verified physical allocation savings are 228,081,152 bytes (217.5 MiB).

## Remaining authority gates

This is live, synchronous, enrolled retention. It is not an immutable acceptance ledger, persistent original-source reference, root-origin proof, complete accepted/retired ancestry record or lifetime-retention floor against later rollback. Guards do not survive process loss. Legacy marker rewriting and its fresh-marker identity gap still exist after release. Logical parts association is not physical parts ownership or file deletion permission.

All remaining caller families and their consumer-adoption/cancellation/alias/relocation fences still need explicit work. Fresh higher-format activation, immutable source/acceptance anchoring and durable resolution remain open; format five is still refused. Full IDM parity and performance equality remain unproven.
