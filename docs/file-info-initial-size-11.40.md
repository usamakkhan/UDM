# UDM 11.40: preserve known output sizes in the initial File Info view

Native **11.40**, Chromium and Firefox source manifests **0.75.4**. The initial read-only loading view now preserves already recorded saved, prefetched-final and assembled output byte counts. It no longer replaces them with a selected-track total while the ordinary initial reader is preparing current controls.

## Confirmed gap and result

The qualified 11.39 formatter probe uses the same three scenarios as the current probe. These are controlled rendering fixtures, not completed video downloads or IDM benchmarks.

| Prepared scenario | Prior initial view | Current initial view |
| --- | --- | --- |
| Saved-output receipt, 12,345 bytes | Selected tracks: 4,000 bytes | Saved output: 12,345 bytes |
| Owned confirmation prefetch, 18,001 bytes | Selected tracks: 4,000 bytes | Recorded final size: 18,001 bytes |
| Owned assembled-file announcement, 20,203 bytes | Selected tracks: 4,000 bytes | Recorded assembled size: 20,203 bytes |

`FileInfoInitialView` now captures the prefetch-final metadata, media phase, in-memory assembled size and matching current prefetch ownership. Its rendering-cache comparison includes ownership and assembled size. Ending either invalidates a prepared cache even if JSON markers did not otherwise change. Existing saved-output validation continues to reject pending refresh offers, adaptive refresh and a mismatched expected digest.

`fileInfoLoadingView` prioritizes those recorded output bytes over track totals. Final prefetch metadata requires matching recorded ownership and confirmation state; media also requires the confirmation phase. Assembled bytes remain distinct from completed verification. Completed media now uses its recorded final size rather than an unknown loading value. Estimates remain approximate and browser hints remain qualified.

## Admission and latency boundary

The loading formatter reads only its immutable owned view. It performs no Manager lock, file probe, network request or catalog write. The ordinary initial reader still revalidates current membership, metadata and request before enabling Start or other live controls. A recorded loading label does not claim that an old view still owns the current output. The steady live display and its verification rules remain unchanged.

A native test holds the model lock while a 16,387-byte assembled fixture remains pinned by `VerifiedMediaFile` and announced through the production `ScopedAssembledPrefetchSize`. Loading formatting returns before either hold is released. After retirement, current preparation replaces the stale view. This tests display ownership and size propagation, not media-container validity or natural user-visible timing.

## Qualification

**456 current checks** pass: 450 across six focused native suites plus six current comparison checks. The three old-reference assertions are separate, not added to the current total.

| Suite | Current checks |
| --- | ---: |
| FileInfoLoadingViewTests | 40 |
| FileInfoInitialTaskTests | 85 |
| FileInfoDisplayTaskTests | 35 |
| FileInfoDisplaySignalTests | 24 |
| DetachedMediaAdmissionTests | 78 |
| FileInfoBindingTaskTests | 188 |

The real direct-response fixture withholds the entire 4 KiB body until response headers reach the initial loading view. It then retains the complete prefetch before Start, publishes it on Start, and verifies saved length, bytes and SHA-256. The before-Start size and final length agree with one GET and zero HEAD requests. This is a direct-response acceptance test, not a new YouTube/X or cross-format media qualification.

All five native programs build at **11.40.0.0**. The 416 production inputs, 42 core objects, resource, actor inputs and output hashes/versions are qualified. The prior artifacts and all 91 installed baseline files are unchanged. [Sanitized evidence](validation/file-info-initial-size-11.40/results.json).

The first media-check attempt stopped because the candidate lacked its tools junction. The final fresh-root checks share the existing installed tools/assets through junctions, with no FFmpeg/runtime copies. No installer, installation or manual generated-file deletion is performed. Browser JavaScript and permissions are unchanged; only the source version is advanced.

## Live comparison and next work

Supported desktop initialization failed with `failed to write kernel assets: The system cannot find the path specified. (os error 3)` and failed again after a fresh reset. No fallback Windows UI automation was used. The tracked IDM dialog measurements were inspected, but no current physical screenshot or paired timing distribution was obtained.

Next restore supported desktop access, measure cold/warm File Info first paint and completion against IDM, and verify this compiled path in the installed browser workflow. Keep older-writer migration, physical cross-session ownership, special captures, generic removal/response-file retirement and full visible parity open. This increment preserves already known values; it does not make unavailable exact sizes appear instantly or prove full IDM parity.

## 11.41 follow-up

[Completion icon readiness](completion-icon-wake-11.41.md) adds construction-time requests and weak publication wakes for the completion type icon. The initial-size result above is unchanged. Restore supported desktop control before claiming physical File Info/completion or IDM timing acceptance.
