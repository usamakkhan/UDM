# Unavailable restart predecessor protection — 11.63

Native UDM **11.63**, Chromium/Firefox source manifests **0.75.27**. Distinguish present unavailable predecessor records from genuinely absent ones. Malformed, unsupported, non-file or unreadable GUID-named receipts block dependent restart ancestry and preserve descendant inventory; unrelated chains and actually missing predecessors remain compatible. **3637 assertions in twelve focused native suites** pass, with **17 process-loss/reopen cases**. A frozen 11.62 reference reproduces four inventory-loss cases with twelve failures in 36 separate assertions. All five programs build at 11.63.0.0; previous artifacts and 91 installed files remain unchanged. No installer or installation; browser runtime code and permissions are unchanged.

## Confirmed predecessor discovery gap

Canonical discovery previously indexed only successfully parsed, supported receipts. A present predecessor that was malformed, unsupported, a directory or unreadable could disappear from that index. RestartAncestry then treated it like an actually missing predecessor that might already have retired. An existing committed descendant could consequently delete its inventoried files and receipt even though its present ancestry was unresolved.

A frozen executable linked unchanged 11.62 Core objects/resource and reproduced all four inventory-loss cases with isolated tiny files. Its 36-check report has twelve failures; genuinely absent and unrelated-invalid-file controls pass. The frozen source, executable and dependency hashes are bound in the validation record. No user downloads were involved.

## Runtime correction

Discovery records GUID-shaped JSON names as unavailable until ordinary-file inspection, a stable snapshot read, supported shape/schema and record/name identity validation all succeed. Unsupported, unreadable, malformed or non-file entries retain that unavailable status. Directory enumeration/inspection exceptions still preserve the pass through the existing outer fallback.

RestartAncestry receives that unavailable-name set. Encountering a known reference to one makes the ancestry path ineligible and propagates the result through its memoized descendants. A name truly absent from both the supported index and unavailable set keeps the existing retired-predecessor compatibility rule. Unrelated invalid files do not disable independent chains. Parsed payloads are not copied or mutated by this structural check.

The existing invalid-ancestry mask overrides old Committed flags and rejection inference, so blocked descendants reach neither inventory retirement nor receipt removal. Same-object claims, saved provenance, live inputs and all-markers-before-retirement ordering remain in force. No durable format change is introduced.

## Verification

RestartUnavailableAncestryTests passes **40 assertions**: 36 actual canonical checks across malformed, unsupported-schema, directory, held-writer, absent and unrelated predecessor cases; four structural checks cover transitive blocking, independent-chain eligibility, immutable payloads and memoized edge bounds. Repairing the actual predecessor permits eventual cleanup without changing unrelated records or the catalog.

All eleven suites from 11.62 rerun with exact prior assertion sequences. Current total: **3637 assertions**, twelve native suites, **17 process-loss/reopen cases**. Frozen-reference failures are separate. [Sanitized validation record](validation/restart-unavailable-11.63/results.json).

Five production programs have version 11.63.0.0. All 429 production source pins, 42 Core objects, five product objects and the resource verify. Prior 11.62 artifacts and 91 installed files retain their hashes. Tools/assets share the installed runtime by junction. No setup package, installation, browser reload or manual deletion was performed.

## Marker writer investigation and next execution

Two bounded file-handle capability probes accompanied this work. Both first verified that a normal target rename was refused while an exclusive receipt claim existed. The relative-target FileRenameInfoEx attempt returned error 87; the absolute-target attempt returned sharing error 32. Neither published a marker. Source and executable hashes bind both observations in the evidence record. These results concern these exact calls on this host, not every possible Windows replacement protocol.

The probes prevent treating an exclusive old-file claim plus ordinary atomic replacement as an already-solved writer handoff. The [fresh marker authority execution plan](restart-marker-authority-plan-11.63.md) specifies the proposed immutable acceptance-ledger direction, required root/older-writer gates, publication identity binding, recovery states and tests. That protocol is not implemented or enabled by 11.63. Existing newly written Committed marker publication remains the explicit locked legacy path.

Canonical IO and destructive cleanup still hold the model lock. Full immutable ancestry/namespace binding, containing disposition lifetime, input-adoption fences, process/root compatibility and installed acceptance remain open in the [overall detachment plan](restart-recovery-detachment-plan-11.55.md). The entire backend, prior 32-suite/hidden MainWindow set, physical installed browser/UI, cross-volume and paired IDM timing were not rerun. This is a correctness result, not a finishing-speed or complete-parity claim.
