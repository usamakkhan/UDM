# UDM 11.26: reconcile canonical capture-store saves

Native source **11.26**, Chromium and Firefox source manifests **0.74.90**. Canonical capture journal preparation, release, discard, reconciliation and pruning now retain exact changes that physically reached the catalog even if the save reply fails. Nested admissions keep their existing outer transaction authority.

## Reproduced old discard failure

A maintained actor links qualified 11.25 core objects. Protocol-two and protocol-three canonical Discard share a real catalog snapshot with an independent native duplicate-removal outcome. The snapshot publishes Discard, then its duplicate-choice observer throws. The old helper restores the previous Review receipt and protected request. A later save writes Review back over the discarded outcome.

The current actor keeps Discard after the same injected failure, preserves the possible saved job and all original partial bytes, and retains the outcome through later saving. Twelve assertions per actor cover both protocols. Independent removal resolution proves actual containing publication. The old actor's twelve reproduction assertions are excluded from corrected current behavior.

The baseline manager header has one explicit compatibility exception: the new friend-function access declaration. Removing that one line reconstructs the prior header byte-for-byte and matches its qualified hash. No fields, member implementations or object layout changed. The reference imports no new CaptureReceipts, ControlCatalogSave or PublicationCatalogProof inline definitions, so the old core functions execute the old helper.

## Canonical replacement and proof

saveCaptureStore now holds the model lock across replacement, proof preparation and saving. It validates the incoming object/2,048-row limit and the previous journal before replacement. It collects every added, changed and removed receipt, then uses the existing exact runtime publication witness. A saved change survives a lost reply and clears its own stale storage error; an unproven failure restores the exact old journal, including original root-field absence.

When catalogTransaction is active, the helper performs only the existing deferred save. It creates no premature publication witness and grants no separate acceptance. The outer admission still owns commit, rollback and any file-retirement authority. An unchanged journal retains its forced save barrier without inventing receipt ownership; changes outside the receipt store remain their caller's responsibility.

The generic witness treats bounded nonempty journal keys as opaque ownership keys, permitting exact retirement of older keys. Public capture operations still validate their primary timestamp/UUID token through captureTime. A test confirms an opaque historical key can be pruned while that same key is rejected as a new public capture token. Undecided protected inputs remain retained regardless of age.

No catalog schema or transport permission changes are introduced. Supported detached review/admission behavior is preserved. Canonical model-lock holding and existing journal-copy costs remain; this is correctness work, not an installed latency claim.

## Qualification

[Sanitized qualification](validation/capture-store-publication-11.26/results.json) records **3,748 current assertions**:

| Coverage | Assertions |
| --- | ---: |
| CaptureStorePublicationTests | 177 |
| StagedPostBodyRetentionTests | 47 |
| Previous twelve native suites rerun | 3,512 |
| Current containing-publication comparison | 12 |

The fourteen suite actors contribute 3,736 assertions. The earlier 208 OriginalResponseTests assertions belong to 11.24 and are not rerun or counted here. No complete backend rerun is claimed.

The new store suite covers twenty before/after-publication operation cases: protected POST preparation, prepared release, both canonical discard protocols, ordinary/media missing-receipt barriers, explicit legacy releases, opaque historical pruning and exact receipt absence. It checks live/disk agreement, original partial hashes, retained undecided input, legacy refresh identity and refusal of late replay without a second job. Deferred commit/rollback, unchanged forced saving and invalid journal/primary-token input are checked separately.

Four additional file-backed fault cases use **4,194,321-byte** bodies. Failed preparation retains the sealed transient input; published preparation retains its exact catalog-owned input. Failed release retains the prepared input. Proven release permits normal pruning. Final normal release reclaims only the body while preserving possible saved-download bytes. Final qualification uses the expanded 177-assertion actor; initial 158-assertion coverage is separate private preflight evidence.

The maintained staged-body suite executes exactly one local POST carrying all 4,194,321 original binary bytes. Admission waits for explicit Start without a speculative POST, the complete response matches its stored hash, removing the last job retires only its input body, and an accepted-token replay creates no second POST. It also checks sealing leases, missing/unreadable owners and process loss.

Ten new store process-exit/reopen cases cover discard, prepared release, reconciliation, pruning and removal on each side of publication. Three body sealing cuts plus previous review/response/project/control cuts bring the current total to **41**. These establish process recovery, not physical power-loss durability.

All 411 production inputs, 42 core objects, fourteen current suite actors, comparison actors and five programs are hash-pinned. All 24 native core translation units were rebuilt; eighteen unchanged vendor objects were reused. Five numeric program versions are 11.26.0.0. Qualified 11.25 artifacts and 91 installed files retain their hashes. Browser JavaScript and permissions are unchanged; both manifest versions advance. Candidate runtime uses shared assets/tools junctions without FFmpeg copies.

## Disk preservation

Five exact older generated UI object files on D: were losslessly compressed. Their **465,840,733 logical bytes** occupy **43,253,760 stored bytes**, saving **422,586,973 bytes (403.01 MiB)**. SHA-256, logical sizes and modification timestamps were verified unchanged. D: rose from roughly 14 MiB to 417 MiB free before later build/documentation writes. Free-space readings are point-in-time values.

No generated files were manually deleted. Native test cleanup exercised only the application's owned staged-body retirement rules; previous denied cleanup roots were not retried.

## Next implementation gates

1. Finish the remaining audited outer transactions: synchronization journals, scheduled/batch/CLI admission, redownload and independent top-level offline creation. Receipt-only proof does not establish acceptance of their other mutations.
2. Finish the detached Existing/Cancel final-save coordinator with exact original presentation and conditional resume. Its current final saving remains canonical.
3. Complete identity-bound retirement of unreferenced pre-publication response files and retain appropriate writer/collector ownership during cleanup.
4. Profile large journals/selections and model-lock allocation. Then validate installed old-writer exclusion, driver/browser capture identity, complete real files, dialog focus/latency and paired IDM total/background work.

Site Grabber, published response reservation, canonical New/Refresh review and canonical capture-store saving are now covered through 11.23-11.26. No installer, installation, release, live browser acceptance or IDM speed-parity claim is included here.


## 11.27 follow-up: new download ownership

[New-record publication](new-download-publication-11.27.md) now covers redownload and standalone offline creation. Proven copies survive lost save replies; nested archives stay owned by their containing transaction. Actual rendered ZIP integration passes separately from preservation fixtures. Synchronization, scheduled/batch/CLI operations and detached Existing/Cancel final saving remain separate gates; earlier pending descriptions are historical.
