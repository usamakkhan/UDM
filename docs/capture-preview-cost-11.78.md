# 11.78: avoid whole-history copies for idle capture controls

Follow-up: [11.79](capture-control-resolution-11.79.md) removes preview prediction from canonical receipt-control registration entirely and binds transformations to actual snapshot tickets. This page retains the 11.78 helper measurement; it is not a new timing claim for 11.79.

Candidate **11.78**, Chromium/Firefox sources **0.75.42**. This increment follows the exact pending-capture outcome correction in [11.77](capture-control-outcomes-11.77.md). It changes native selection/preview cost, not extension runtime behavior.

## Measured cause

The previous `controlCaptureOutcomes` always called `Manager::snapshot`, even when no eligible native admission could change a receipt. That copied Settings, capture rows, every saved job and nested tracks under the canonical caller's model lock, only to return BrowserCaptures.

An optimized native actor linked against frozen 11.77 Core/resource measures that API with 64 synthetic capture rows and 0, 128 and 4,096 paused jobs. Sixteen alternating samples compare the actual API with a receipt-only JSON copy; all outputs must match exactly. Medians were 0.2121 ms, 0.7300 ms and 28.6612 ms respectively, while direct receipt copies were 0.0689 ms, 0.0641 ms and 0.0915 ms. These are isolated synthetic API timings, not an installed app or IDM comparison. No network or large payload files are involved.

## Implementation

A shared `pendingLocked` selector now supplies both preview and actual publication. It preserves the previous uncommitted-resolving/outstanding-publication refusal and selects precisely the same prepared, uninstalled native reservations as before. Real publication increments its tickets only after every selected overlay succeeds.

Preview briefly retains the selected immutable reservations. This is a selection snapshot, not a phase reservation: a later concurrent resolve may cause the actual save to refuse or its exact expected-output proof to fail; preview alone must never acknowledge that race. If none are eligible, it copies only the canonical capture store and does not build a whole-history snapshot. With active reservations, it keeps the full validated snapshot and existing native overlays. The canonical caller still holds the Manager lock. The preview does not increment publication counts, set a durable sequence, install a job, or turn a reservation into acceptance.

The idle branch is an expected-output calculation, not catalog validation or a save. Full snapshot/root/compatibility validation and exact containing-publication proofs remain on the actual write path. A prepared owner without a reservation, an exhausted resolving owner with no captured writes, and an installed owner cannot introduce a new projection. An unresolved captured-write outcome still refuses both paths.

## Validation

A new selection suite compares empty/preparing/prepared/resolving/committed-not-installed/installed states and independent Managers. Synthetic registry publication tickets test selection only; they do not prove physical disk durability. The real containing-write suite remains separate, covering rejected writes, accepted removal, lost replies and preserved partial bytes.

All **5,787 assertions pass**: 5,739 across 26 native suites and 48 actual native-host checks. The new suite supplies 12 selection checks; every preceding 11.77 suite retains its exact passing check sequence, including the real containing-write outcomes and 43 process-loss/reopen cases. Synthetic registry tickets in the new selection suite are not counted as physical durability or extra process-loss tests.

All five programs build at **11.78.0.0**. Verification covers 437 production pins, Core/product/test inputs and binaries, both manifests and their version-only reconstruction against 11.77, the frozen benchmark's actual project includes against the previous source pins, prior artifacts and 91 unchanged installed files. [Sanitized evidence](validation/capture-preview-cost-11.78/results.json) includes the full focused reports, benchmark actors, raw timing samples and artifact hashes.

The paired run starts after native builds, regressions and compression have finished. Its order is old/new/new/old, with 16 alternating API/direct-copy samples per history size in each process. Each combined median below uses **32 API samples per version**, and every sample preserves the exact same 64 capture rows.

| Synthetic paused jobs | 11.77 median preview (ms) | 11.78 median preview (ms) | Reduction |
| ---: | ---: | ---: | ---: |
| 0 | 0.21110 | 0.06470 | 69.35% |
| 128 | 0.77800 | 0.06450 | 91.71% |
| 4,096 | 28.72550 | 0.06295 | 99.78% |

This demonstrates removal of history-size-dependent copying from this idle native API in the sampled synthetic cases. It does not measure installed dialog latency, active-admission projection, file flush/completion, complete download time, disk throughput or IDM. Full UI/IDM equality remains unverified.

Space maintenance compressed 30 older generated outputs, preserving contents, file identity and modification time and recovering 222,824,021 physical bytes (about 212.5 MiB). Current/11.77/11.76/11.75/11.74 outputs, source, fixtures and installed tools were excluded. Two older JSON documentation reports on D: were also compressed with the same integrity checks, recovering 2,870,453 bytes (about 2.7 MiB). No files were manually deleted and no FFmpeg copies were added.

No installer was created; the installed desktop and extension files were not replaced or reloaded.

## Remaining work

Active admission previews still build a full snapshot, and copying a large capture journal still scales with its own size. Profile those cases before changing the native projection/indexing contract. Continue the other canonical caller audits and the durable restart/source-retention plan independently; this change activates neither a higher disk format nor destructive work outside the model lock. Installation, browser activation, final downloaded files and paired IDM timing remain separate acceptance gates.

## Repeatable benchmark

The [native actor source](../benchmarks/speed/capture_control_preview_cost.cpp) accepts a fresh output-directory argument. Compile it against the intended Core/resource generation; retain its actual include list, source/binary hashes and build inputs, as this evidence does. Do not mix old Core objects with changed inline headers.

The [comparison runner](../benchmarks/speed/compare_capture_preview.py) accepts `--baseline`, `--candidate` and a new `--work-dir`. Its executable inputs must be the compiled benchmark actors, not desktop applications. It runs old/new/new/old, preserves each process log and JSON report, checks case/output completeness and reports combined medians for 32 samples per version at each history size. It never deletes existing evidence or treats a fast synthetic result as IDM parity.
