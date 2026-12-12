# File Info size delivery after decisions — UDM 10.70

Native source **10.70**, Chromium and Firefox source manifests **0.74.34**. This change addresses a missed display wake-up; it does not change media-size calculation or the unresolved final writeback delay.

## Cause and change

`captureFileInfoDisplay` previously returned no snapshot when a File Info decision was pending. The display's notification worker could consume a one-shot metadata update during that interval. Completing the decision wakes the decision flag, but not the prefetch subscription. Without another input or notification, the display relied on a recurring UI timer to request the size again.

The existing background reader now releases the model lock and waits for that decision transition. It then reacquires the model and revalidates membership before publishing a coherent snapshot. It does not expose intermediate transaction state, wait on the UI thread, make another network request, or poll the model. The display owner's Stop wakes this additional wait before joining its reader and watcher.

## Qualification

The frozen 10.69 header reproduces the missed update: one request reaches the pending-decision boundary, no uncommitted view is exposed, the model receives a verified final-size value, and decision completion alone does not deliver it within the bounded observation window. No response body is downloaded by this control.

All five native programs build and report 10.70. The 317 production inputs and 42 linked core objects match their build records. **91 current assertions pass**, plus four frozen-control assertions:

- Nine new decision-boundary assertions cover one-shot final-size delivery, withholding uncommitted state, cancellation before decision release, stopped-owner rejection and fresh membership after removal.
- Thirty-five existing display assertions cover coherent metadata, minimal private projections, coalescing, retained immutable views, error recovery, draft changes and joined teardown. The draft-change case now requires decision completion to resume the reader without another request.
- Twenty-one signal/transfer assertions cover actual GET metadata, prefetch before Start and complete byte preservation.
- Thirteen production-control assertions in each theme show 4,096 bytes before Start and save exactly 4,096 bytes, with one GET and no HEAD. The recurring display timer is disabled. Observed header-release-to-render intervals are 15 ms and below the millisecond tick respectively; these single observations are not a paired speed result.

See the [sanitized qualification record](validation/file-info-decision-display-10.70/results.json). Nine protected installed files remain unchanged. Test bodies total only 12 KiB; shared tools use junctions rather than FFmpeg copies. The first control compilation needed an explicit `<future>` include; no test process started in that failed attempt.

A repaired notification path does not establish installed-browser latency, arbitrary-media exact size, or IDM speed parity. Final writeback attribution remains open. No installer or installation is part of this increment.
