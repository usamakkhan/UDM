# Event-driven prefetch admission — UDM 10.71

Native source **10.71**; Chromium and Firefox source manifests **0.74.35**. This follow-up removes a decision-related timer retry before background prefetch. It does not change exact-size calculation or final file durability.

## Cause and implementation

The 10.70 display reader retains size notifications across a pending File Info decision, but the prefetch-admission worker still returned `deferred` in that situation. The window then needed a later cadence pulse to start a new admission attempt. The frozen control reproduces that dependency without downloading a response body.

The owned admission worker now releases the model lock, waits for decision completion and rechecks the selected job before attempting admission. Capacity outcomes remain explicit; the worker does not retry an accepted mutation or wait indefinitely for a transfer slot. Selected-request guards survive the wait, including changes in browser routing while ZIP preview restores a stopped prefetch.

Cancellation wakes both model and decision waits. It can discard an unaccepted attempt before the unrelated writer or decision finishes. Once admission has begun, teardown still joins its transaction; the following Cancel cleans up the actual prefetch. No detached worker, premature cancellation acknowledgement, new network probe or weakened persistence barrier is introduced.

## Qualification status

The frozen one-shot control confirms that 10.70 returns a deferred result requiring an external retry. All five native programs are built as 10.71; 317 production inputs and 42 linked core objects match their build records. **235 current assertions and two frozen-control assertions pass**:

- Nine decision-boundary controls cover one-attempt resume, disabled prefetch, cancellation of both a decision wait and a real held-model wait, and joined ownership. The cancellation timing applies to the unaccepted admission helper; the full Cancel command still owns its necessary model/persistence cleanup.
- Forty-three prefetch workflow assertions cover authenticated complete-body reuse on Start, Download Later, cancellation before/after admission, capacity, lost acknowledgement, decision release, removed jobs, storage failure and joined callbacks.
- One hundred and one ZIP workflow assertions retain selection/routing checks, real stop/restore behavior, preview ownership, cancellation and request integrity. Routing changed while the reader waits is refused without extra traffic.
- Twenty-one signal/transfer and 35 display assertions preserve metadata delivery, immutable views, error recovery, exact saved bytes and teardown.
- Thirteen production File Info assertions per theme show 4,096 bytes before Start and save exactly 4,096 bytes, with one GET and no HEAD. The recurring display timer is disabled. Single header-to-render observations of 15/16 ms are not paired IDM speed evidence.

See the [sanitized results](validation/file-info-prefetch-decision-10.71/results.json). Nine protected installed files remain unchanged. Shared runtime tools use junctions; no FFmpeg copy was made. Generated fixture payloads are inventoried for cleanup and have not been deleted.

Full installed-browser latency, media-wide exact-size support, the separate final writeback delay and paired IDM performance remain open. No installer or installation belongs to this increment.
