# Committed restart ancestry protection — 11.60

Native UDM **11.60**, Chromium/Firefox source manifests **0.75.24**. Prevent existing Committed markers from bypassing cyclic, cross-job or invalid-generation ancestry that is still present on disk. Preserve the affected files and receipt bytes through retries and reopen; repairing the ancestry permits cleanup. **634 assertions in seven focused native suites** pass, with **17 process-loss/reopen cases**. A frozen 11.59 reference reproduces three destructive cases with 12 failures in 15 separate assertions. All five programs build at 11.60.0.0; previous artifacts and 91 installed files remain unchanged. No installer or installation; browser runtime code and permissions are unchanged.

## Confirmed defect

Canonical recovery initialized acceptance directly from each receipt's Committed flag. The later live-chain walk could mark a chain unresolved without clearing that preexisting acceptance. Committed receipts with no current matching root were not structurally checked at all. Consequently a marker could bypass a still-present cycle, invalid generation link or link to another job, allowing inventoried files and their receipts to retire despite unresolved ancestry.

A private native executable linked the unchanged 11.59 Core objects/resource. It created three isolated two-receipt cases with known tiny-file hashes, correct file identity/size/time inventories and Committed=true. All three lost original inventoried bytes and receipt bytes; repeated and reopened recovery did not preserve the unresolved chain. The 15-check reference report has 12 failures. These were synthetic owned files, not user downloads. Its source snapshot, executable hash and dependency pins are bound in the validation record.

## Runtime fix

RestartAncestry evaluates structural eligibility before accepting old markers or inferring rejection. It follows only present predecessors, requiring matching job identity and the existing canonical generation predicate. Cycles, self-cycles and invalid links block the affected chain and its descendants. Missing predecessors remain compatible with valid legacy committed markers because those predecessors may already have retired.

The traversal is iterative and memoized: each receipt and predecessor edge is evaluated once. It borrows existing parsed records without copying Before/request payloads and uses no recursive call stack. A 5,000-node test chain validates this bounded traversal work. It is structural eligibility only, not catalog acceptance, filesystem identity, ancestry-handle binding or deletion authority.

Canonical recovery seeds unresolved flags from this mask, permits committed acceptance only for eligible entries, and reapplies the mask after its live-root walk. Invalid entries therefore reach neither marker publication, inventory retirement nor rejected-receipt removal. Existing marker ordering, live-input protection, saved provenance, current file identity checks and locked IO remain unchanged.

## Current verification

RestartAncestryTests passes **36 assertions**:

- Three actual canonical cases: committed cycle, invalid generation link and cross-job link. Each preserves all bytes, retries safely, survives Manager reopen, and converges after the actual ancestry is repaired.
- Nine structural cases: valid, missing predecessor, cycle, self-cycle, cross-job, invalid edge, invalid ancestor/descendant, shared ancestor and a 5,000-node chain. Input payloads remain unchanged and each case evaluates at most one predecessor edge per receipt.

RestartChainTests, RestartOwnershipTests, RestartLiveProtectionTests, RestartInputImageTests, RestartDiscoveryTests and HistoryGuardInspectionTests rerun. Their assertion sequences match their qualified prior reports. Current total: **634 assertions**, seven native suites, **17 process-loss/reopen cases**. Reference failures are separate from passing current assertions. [Sanitized evidence](validation/restart-ancestry-11.60/results.json) contains exact suite counts and source/artifact bindings.

Five production programs are version 11.60.0.0. All 429 production source pins, 42 Core objects, product objects and resource verify; prior 11.59 artifacts and 91 installed files retain their recorded hashes. Tools and assets are shared by junction, without copying FFmpeg. No setup package, installation, browser reload or manual test-file deletion was performed.

## Next architecture work

This closes the old-marker structural bypass, not the broader [restart recovery detachment plan](restart-recovery-detachment-plan-11.55.md). Exact immutable receipt/namespace/ancestry bindings, containing acceptance/restoration lifetime, native input-adoption fences and cross-process/old-writer root gates remain open. Positive canonical IO and destructive cleanup still hold the model lock. An external namespace replacement is not prevented by this pure mask.

The entire backend, prior 32-suite set and hidden MainWindow tests were not rerun. Installed browser/UI, cross-volume and paired IDM timing including final background work remain unverified. No total-time or complete-parity claim follows from this correction.
