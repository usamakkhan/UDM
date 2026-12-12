# UDM 11.15: remove protected-request copies from catalog validation

Native source version **11.15**, Chromium and Firefox source manifests **0.74.79**. This change removes avoidable allocation from native removal validation; it does not activate the remaining detached Existing/Cancel coordinator.

## Finding and change

The root-format barrier added in 11.14 calls `nativeRemovalOutcome` while inspecting the current snapshot and the final snapshot after overlays. Pending-outcome retention and staged-body ownership discovery also use that validator. The previous helper calls `str` on protected retired request, presentation and original-binding fields merely to check whether they are empty. That returns a new string, so large inline request metadata is copied without being decrypted or used. The ordinary boolean accessor also creates temporary long key strings through its JSON lookup path.

`nativeDuplicateString` now borrows an existing JSON string for the duration of inspection. Structural validation and exact native acknowledgement checks compare those references. Boolean reads use already type-checked values found directly in the object. No reference is stored beyond the call, no protected data is decrypted and no acknowledgement is granted by inspection. The mutating acknowledgement operation still prepares its own independent state before swapping; that is distinct from the read-only optimization.

Validity, conservative pending retention, exact operation acknowledgement and supported format semantics remain unchanged. In particular, malformed or future Schema-2-or-later removal records stay pending; a bare or wrong-operation acknowledgement does not release ownership. Non-removal schema values retain the previous interpretation. The change does not remove the necessary snapshot copy, serialization, protection, file flush or atomic publication work.

## Diagnostic method

The maintained `native/NativeRemovalValidationTests.cpp` instruments ordinary allocation calls only inside synchronous helper invocations. Fixture construction, timer access, IO and result serialization are outside the recording gate. Small and 4,194,327-byte opaque protected-shaped retired strings exercise Cancel and Existing in pending and acknowledged states, plus the actual catalog-format scanner. Each measurement repeats 16 validation pairs or 16 format scans. Opaque strings are appropriate here because the structural helper does not decrypt them; the separate native format/recovery suites use actual protected requests and complete staged input.

The baseline actor uses the qualified 11.14 helper, verified against that build's source hash, the qualified 11.14 core/resource artifacts and a frozen format-header include redirection. Current and baseline actors record the same 76 valid/malformed/acknowledgement interpretations. Requested allocation bytes are an instrumentation total across repeated calls, not peak memory, downloaded bytes or disk writes. Timer results are diagnostics under compilation load and do not establish natural application or IDM latency.

The first provisional diagnostic removed payload copies but still failed the zero-allocation check because boolean access allocated temporary key strings. That failure and the provisional helper hash are preserved separately. Final production compilation and regression qualification must use the corrected helper; the earlier provisional build and diagnostic are not accepted as the final product.

## Remaining work

The [11.14 execution gates](catalog-format-11.14.md#next-implementation-and-activation-gates) remain open. In particular, implement lifetime-owned retiring candidates, retained incoming captures, complete conditional delta publication outside the model, exact accepted installation, generation-bound file cleanup and recoverable acknowledgement. Existing/Cancel final saves currently use the canonical outer lock. Before activating production format-2 outcomes, exclude already-running older writers; fresh-open refusal alone is insufficient. Measure complete large-record publication and receipt binding costs, not only this structural helper. Installed UI/browser and paired IDM comparisons including all background IO are still required for parity acceptance.

## Final qualification

[Sanitized evidence](validation/removal-validation-11.15/results.json) records **1,113 native assertions**, a passing current producer probe and **14 paired allocation/interpretation checks**. The final validation actor passes 94 assertions across the 76 recorded semantic cases and nine allocation measurements. Its baseline passes 85 assertions; those control assertions are recorded separately and are not added to the native current-source total. All paired current measurements request **zero allocations and zero allocation bytes**.

For the 4,194,327-byte fixture, the old helper requests approximately 144 MiB for 16 Cancel validation pairs and 208 MiB for 16 Existing pairs. Its actual catalog-format scanner requests approximately 104 MiB across 16 scans. These repeated-call totals are eliminated in the corresponding current helper measurements. Small and acknowledged records also retain their exact semantics without allocations. This does not mean the entire save or download uses zero allocations.

The final-source suites also pass CatalogFormatTests (52), CatalogLoadTests (112), BackupTests (29), CatalogAdmissionRegistryTests (62), CatalogAdmissionReservationTests (189), DuplicateRemovalPlanTests (123), DuplicateChoicePersistenceTests (187), DuplicateReplacementPersistenceTests (218) and StagedPostBodyRetentionTests (47). They include 27 owned process-loss cuts, actual protected input recovery, external retired-asset recovery and ordinary Numbered/Replace/Existing/Cancel behavior. The root-format producer probe still emits Schema 2. The 11.14 separate old-reader/recovery comparison is historical evidence, not a rerun in this increment.

All five native programs build at **11.15.0.0**. Evidence pins 404 production inputs, 42 core objects, five retained program objects, eleven final-source actors and all five product hashes/versions. Qualified 11.14 artifacts and **91 installed files** retain their hashes. Both extension source manifests advance to **0.74.79**; JavaScript and permissions are unchanged. The previous 79 browser module assertions belong to 11.11 and are not counted as rerun.

Build outputs use the development folder on C: to avoid growing large compiler products on the constrained D: drive. Completed generated objects/programs are losslessly compressed with content and timestamp verification. Shared media tools/assets use junctions; no FFmpeg copy or manual cleanup deletion is performed. The evidence contains actual final free-space measurements, without attributing every free-space change to this work. No installation, installer, release, live browser, physical dialog or paired IDM timing acceptance is included.

## Follow-up: 11.16 typed removal persistence

[11.16 / browser 0.74.80](removal-persistence-11.16.md) connects immutable removal plans to the production writer's exact publication proof and conditional installation, including containing writers, lost replies, durable-orphan retry and protected input retention. Controlled publication ownership and six process cuts qualify this component; the actual native Existing/Cancel UI worker is not switched yet. Complete incoming-capture retention, typed file cleanup/acknowledgement and presentation/resume ownership before activation. Historical qualification above remains unchanged.
