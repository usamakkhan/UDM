# UDM 11.12: retain native choices while browser history still references them

Native source version **11.12**, Chromium and Firefox source manifest versions **0.74.76**. This corrects decision-history lifetime for the existing Numbered and completed Replace transactions and is a prerequisite to Existing/Cancel removal migration. It does not migrate those final transactions or the unfinished Restart journal.

## Native baseline

The maintained `benchmarks/speed/duplicate_decision_retention_probe.cpp` links the qualified 11.11 core. It saves a native decision and accepted browser identity, removes the selected history record through the actual Manager workflow, and inspects the resulting snapshot. The candidate is removed and the historical browser receipt survives, but its exact native outcome is lost. This control has no network transfer or physical desktop timing component.

## Reference lifetime

Snapshot pruning now retains a decision when its candidate id occurs in a live Downloads row, a retained BrowserCaptures historical id, or a presentation target. Historical accepted ids remain historical even when presentation was retargeted to an original download. Reference collection does not rewrite a receipt, change presentation, resume a transfer, invent a user choice or infer acceptance from row absence.

When the last reference disappears, the next saved snapshot removes the unreferenced outcome and omits an empty decision map. Browser journal expiry remains authoritative for browser history lifetime; no new clock expiry is added to decisions. Repeated pruning is idempotent. A missing or malformed download inventory, malformed capture journal, malformed referenced id or malformed presentation cannot prove absence; pruning conservatively retains the decision map.

Existing Schema-1 receipts and choices remain unchanged, including legacy browser receipts without a protocol field. The collector reads the explicit historical and presentation ids without interpreting protected request envelopes. This is not the future versioned removed-row acknowledgement protocol: a new Existing/Cancel decision still needs an explicit native outcome that survives before and through acknowledgement, even if it never had a browser reference.

## Qualification

Seven affected core translation units and all five native programs have been rebuilt at resource version **11.12.0.0**. The final current-source control retains the complete native outcome and historical browser receipt after candidate removal. **443 native assertions** pass: 38 retention checks, 187 Numbered persistence assertions and 218 completed Replace persistence assertions. Twenty existing owned process-loss cuts pass. The new registered native suite covers receipt/presentation references, malformed inventories, actual owned Numbered and Replace choices, history removal, primary publication, original-file preservation, accepted browser replay, catalog reopen and final-reference retirement. Existing Numbered and completed Replace persistence suites are rerun; their process-loss and publication cases remain separate from physical power-loss acceptance.

[Sanitized qualification](validation/duplicate-decision-retention-11.12/results.json) pins all 401 production inputs, 42 core objects, five retained program objects, four native actors and five output hashes/versions. The previous 11.11 core/program hashes and 91 installed-file hashes remain unchanged. The earlier Replace run passed 215 checks before its old immediate-pruning expectation failed; the final regression now explicitly checks retention, unchanged browser identity and pruning after last-reference release, matching the Numbered regression. The failed run is recorded separately and is not accepted as passing.

No extension JavaScript or permissions change. The prior 79 browser module assertions belong to 11.11 and are not rerun or counted as current native acceptance. Manifest increments do not activate an installed extension. No installation, installer, release, live browser comparison or IDM speed claim is included.

## Storage

Only this candidate's own compiler files are compressed as each compilation finishes. Before starting this build, lossless compression of the completed 11.11 candidate's idle objects, programs and completed validation fixtures reclaimed working space without deleting files; logical bytes and hashes remain unchanged. Qualified 11.11 programs and borrowed objects are preserved. No FFmpeg copy or previously rejected cleanup is involved. [Compression evidence](validation/duplicate-decision-retention-11.12/compression.json) records lossless preservation separately from app behavior. Development executables are transparently compressed; this build is not used to claim natural startup, dialog or IDM speed parity.

After qualification, actual free space is approximately 136 MiB on C: and 142 MiB on D:. Working space remains constrained; no files were manually deleted.

## Next

Add a versioned native removal outcome with exact operation/choice, current original and candidate bindings, presentation deltas, relevant browser identities and acknowledgement lifetime independent of live Downloads. Existing and Cancel must remain distinguishable when both remove the candidate. Claim removal and input/body cleanup ownership before releasing the model; incoming newer captures must retain their complete request for review. Publish the complete outcome and row/presentation/policy delta together outside the model, reconcile containing writers and lost replies, and retire files only after acceptance. Unfinished Restart needs its own immutable generation-bound parts inventory and journal transaction. Physical dialog/browser latency and paired IDM total/finishing/background IO remain open acceptance gates.
