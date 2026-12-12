# HTTP response retirement — UDM 10.69

December 8, 2026. Native **10.69** and Chromium/Firefox source manifests **0.74.33**. All five native programs are built; nothing was installed or packaged as an installer.

## Changed behavior

A full initial HTTP response, or a response shortened by dynamic splitting, can contain bytes beyond its current assignment. Previously that response remained open while the worker saved its last buffer and updated progress. The origin could keep sending bytes that no worker would use.

The Windows HTTP range worker can now signal closure before that consumer work. Its guard keeps the actual callback context owned until `HANDLE_CLOSING` is acknowledged, before the owning `Http` object is destroyed. It rejects retirement while a read is pending. Ordinary sequential transfers avoid the additional context lookup; the curl route retains its existing behavior.

Range ownership is checked under the existing model lock. Retirement is deferred while an active helper still awaiting admission could return its untouched tail. This includes a non-last child slot that could become eligible after another refused split is removed. For an eligible retirement, the worker removes the response's tail-restoration extent before closing, while keeping the storage-busy worker counted as accepted. A failed optional close retains ordinary teardown and restores the extent only for the unchanged assignment.

Fully consumed responses retain their EOF/excess-data checks and normal connection reuse. Validators, adjacent overlap verification, byte credit, final writeback and publication/recovery barriers are unchanged.

## Validation

**242 focused assertions pass**, with separate results and scopes in the [sanitized evidence](validation/http-tail-retirement-10.69/results.json):

- 88 guard assertions across 12 processes, including 12 pending-tail ownership assertions, an actual pending read, disabled retirement, repeated close admission, and delayed delivery of the application's closing notification.
- Four alternating disposal pairs consume 4 KiB from a 2 MiB full response, retain 400 ms of consumer work, and then dispose it. Origin body output is 524,288 bytes for ordinary disposal and 262,144 bytes for early retirement in every pair. These controls save no response bodies to disk. They measure this disposal scenario, not normal full-file throughput or IDM parity.
- 36 assertions across eight actual transfer processes cover a small sequential response, ranged downloads, a refused initial helper, a refused dynamic helper whose tail returns to a live donor, a late connection refusal after donor closure, interruption recovery, and short/excess body rejection. Completed files match the independent origin digest and exact range credit. Invalid bodies cannot publish a completed file.
- 48 wire-identity assertions across 16 requests and 28 user-agent assertions across 14 requests preserve Windows/curl identity, methods, ranges and explicit overrides.
- 42 Add URL → File Info → prefetch → Start → saved-file UI assertions pass in both themes. Each case shows 4,096 bytes before the body and before Start, receives 4,096 bytes before Start, and saves exactly 4,096 bytes, using one GET and no HEAD.

The normal UDM executable additionally completes an isolated 4 KiB CLI download, exits normally, records Complete with the matching digest, and leaves an exclusively openable output. All five product versions, 42 linked core objects and 317 project inputs were checked. Nine protected installed files remain unchanged.

The guard actor includes the production `Transfer.cpp`; link it without a separate `Transfer.obj`. The full-transfer actor links the ordinary production transfer object. Run `tests/http-tail-retirement.native-live.py` with the matching actor, a fresh `--output-root`, and `--part guards` or `--part transfers`.

## Preserved failures and limits

The first delayed-callback fixture blocked an inline Windows callback while waiting for a release thread that could only start after the close returned. That fixture was stopped only after checking its exact executable, case and controller identity. It is not counted as an app failure or passing test. The corrected fixture queues the application's closing notification and verifies that the real guard joins it before releasing context.

The first GUI driver invocation also failed because its Windows PowerShell environment could not resolve `Get-FileHash`; its light-theme native case had passed. The driver was resumed under the checked build PowerShell runtime, and both themes passed. Both failed attempts remain in the private evidence.

Installed/browser acceptance and a valid IDM timing comparison remain outstanding. The separate final Windows writeback delay is unresolved. Source versions, completed native builds and these checks do not establish a release or whole-app IDM parity. Generated test artifacts remain available for review and manual cleanup.

Retiring unused traffic can also move the last origin-send timestamp. Future timing comparisons must retain whole-process completion, exclusive output availability, post-exit writeback and per-request byte accounting rather than rank this change from a last-send tail alone.
