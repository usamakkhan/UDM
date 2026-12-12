# Scoped guard ownership snapshots — 11.52

> Superseded development candidate: [11.53 corrects a saved-file provenance regression](guard-folder-alias-11.53.md) for file-valued cache-folder aliases. The original validation below did not cover those inputs. No saved-file deletion was attempted or observed in the later reproduction; this candidate was not installed by its development increment.

Native UDM **11.52**, Chromium/Firefox source versions **0.75.16**. Replace both whole-catalog guard-inspection copies with detached ownership-only snapshots. Borrow browser-capture identities during duplicate normalization without copying unrelated stored requests/settings/caches, while preserving exact graph/receipt checks and legacy malformed-shape behavior. **2,459 current assertions** pass (2,441 focused native plus 18 hidden MainWindow), with **131 surrounding process-loss/reopen cases** rerun. Seventeen normalized ownership views match frozen 11.51 behavior; three prior-reference assertions are separate. All five programs build at 11.52.0.0; previous artifacts and 91 installed files remain unchanged. This candidate is not installed; no installer was created. Browser runtime JavaScript and permissions are unchanged in this increment.

## Remaining cost found in 11.51

The detached guard inspector introduced in 11.51 still called Manager::snapshot before releasing the model lock and again during final ownership revalidation. Each call copied the entire catalog, including unrelated stored browser requests, options and caches. Inspection itself was off-lock, but these extra whole-root copies could still consume time and memory while readers waited.

Manager::snapshot also normalizes completed duplicate decisions using download and browser-capture identities. Simply copying four raw state fields would change which duplicate rows were retained, especially for malformed or newly referenced capture identities. This increment preserves the same normalization through a borrowed read-only identity source.

## Implementation and invariants

1. While holding the existing model lease, snapshot complete current download graphs and copy only HistoryRemovals, DuplicateDecisions and PublicationReceipts with exact presence/value semantics.
2. HistoryGuardOwnership::capture borrows the current BrowserCaptures object only for synchronous identity inspection. DuplicateChoicePersistence now has a const-source overload; the ordinary one-argument API delegates to the same implementation. No source pointer is retained or returned.
3. The normalization loop still retains live/referenced and pending decisions and conservatively preserves malformed shapes exactly as before. It reads only capture id/presentation identity fields and never clones stored request bodies. The scoped result contains no Settings, BrowserCaptures or unrelated future root fields.
4. Use this owned four-field image for detached inspection and build the same scoped image again under the lock before canonical pruning. Complete job/guard/decision/publication ownership remains bound; this is not an ID-only shortcut.
5. Preserve the discovery watermark, cancellation checks, active-owner gates, new-alias detection and final journal check from 11.51. Canonical prune serialization/durable save still uses the normal complete Manager snapshot and exact publication proof.

The public full snapshot/backup behavior, Manager layout, file format, receipt versions and file-deletion authority are unchanged. Local normalized decision maps are copies; normalization does not mutate live decisions or browser metadata. Large legitimate owned job/guard/decision data is still part of its required ownership image; batching that data remains future work.

## Allocation and independent-reference evidence

The new native probe uses synthetic two-MiB request/settings strings in memory. A test-process allocator observes capture/recheck phases; production programs have no allocator replacement or gate. The probe deliberately aborts before the final canonical save and restores its small original state before shutdown, so these synthetic caches are not written to disk.

- The frozen actual 11.51 reference observed **two large allocations totaling 4,194,414 bytes** while making its first cleanup snapshot. Holding the allocation briefly blocked a concurrent model reader. The reference uses prior qualified Core objects/headers and a test-only allocator in its own process; it does not attach to IDM or another application.
- Current scoped capture and native revalidation observed **zero allocations of one MiB or more** from those unrelated fields, across both explicit native phases. A pure scoped-capture probe also observed zero such allocations.
- **17 ownership views** from absent, valid, malformed and large-payload capture fixtures exactly match outputs computed by the frozen old normalization code. This supplements the current wrapper-versus-scoped property checks with an independent prior implementation.
- **38 new focused assertions** cover source preservation, excluded unrelated fields, conservative malformed metadata, identity-based decision retention, actual native capture/recheck instrumentation, untouched saved bytes and an unchanged small disk catalog.

These are allocation/scope and held-boundary responsiveness facts, not measured natural dialog latency, total download throughput or superiority over IDM. The final prune save still copies/serializes the full catalog as required; the allocation probe stops before it and makes no claim of zero copies for the entire maintenance operation.

## Current build and regression coverage

The surrounding 23 native suites and 18 actual hidden MainWindow assertions are rebuilt and rerun. The 131 surrounding process-loss cases retain their scope; no new durable protocol or new crash boundary is introduced by this optimization. Production-valid hard-link/temporary-alias fixtures remain enforced.

Five programs, 426 source pins, 42 Core objects, dependency hashes, previous artifacts and installed-file hashes are verified. [Sanitized validation record](validation/guard-ownership-snapshot-11.52/results.json). Full backend registry, installed physical workflows and live browser/paired IDM acceptance remain open. The tool desktop session remains disconnected; no other user session was operated. No installation, installer, UAC, commit, push or manual cleanup deletion occurred. New build/fixture products use C: and shared runtime junctions without FFmpeg copies.

## Next execution gates

1. Complete private guard-removal publication with a provenance fence covering new owners and durable restart/replacement journals before catalog publication. A JSON-capture-only invalidation cannot close that earlier journal window; current canonical locking remains until the full fence is correct.
2. Detach remaining restart/recovery, final journal-check and staged-body collection IO, preserving cancellation and exact accepted state.
3. Batch large legitimate ownership images and measure identity-index costs under realistic long-lived histories. The global discovery watermark may conservatively defer pruning when another Manager publishes.
4. Finish special/containing owner and older-writer deployment gates, then install a qualified candidate when requested and run actual desktop/browser IDM comparisons including final background work and fixture-owned cleanup.

Full inside/outside IDM parity remains an active project goal.
