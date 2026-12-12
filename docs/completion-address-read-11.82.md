# 11.82: completion opens before protected address resolution

Native candidate **11.82**, Chromium/Firefox source manifests **0.75.46**. Runtime extension code and permissions are unchanged. No installer or installation is included.

## Opening-path finding

The completion path copied the selected address inputs while briefly holding the Manager lock, then called `downloadAddress` synchronously before constructing its Form. Protected adaptive/SABR or redirected source metadata can require Windows decryption and parsing. A slow advisory address read therefore delayed the complete-file window even after its verified local path and byte count were available.

Plain primary URLs and selected unencrypted track links keep their immediate display path. Protected input resolution now goes to one lazy `CompletionAddressReader` owned by the main window. The immutable input snapshot moves to that worker; it carries no Manager, Job or HWND. File details, local action controls and the completion window can open while address resolution is still pending. The pending source stays empty; a failed read marks Address unavailable and never substitutes a webpage or guessed URL.

## Ownership, bounds and delivery

Each dialog keeps its own ticket. The reader owns only a weak ticket for queued work; abandoned or cancelled queued work is discarded. Dialog Close cancels without joining the active Windows read. An owned integer-only Form wake updates the exact same label and read-only field. Form signal disarming prevents a late result from targeting a recycled window. Address resolution does not grant file-opening, catalog acceptance or transfer authority.

One active read and at most 64 queued snapshots are allowed. Each snapshot and the queued payload budget are bounded at 32 MiB; only the eight supported address-snapshot fields and selected track-URL shapes are accepted. The active request can coexist with the queued budget. Closing a view is nonblocking; final application shutdown still joins an active Windows API call before destroying the reader. The worker has no borrowed model lifetime and performs no file transfer or persistent write.

The existing source precedence, unavailable-address behavior, verified saved destination, action revalidation, modal ownership and hidden main list remain in place. Input snapshot copying and plain URL validation still have their existing costs. This change does not claim zero latency or a measured IDM timing win.

## Validation

The new actual native UI fixture passed **17 assertions** while the protected-address reader was deliberately held. It checks that the real completion window is visible, enabled, paintable and closable before release, that the main list stays hidden, that the same address field updates on its own wake without a timer tick, and that failed metadata stays empty and unavailable. The reader fixture passes sixteen checks for cancellation, abandoned windows, source precedence, malformed/oversized input and failed notifications. These are controlled scheduling gates, not disk/IDM timing measurements.

An initial reader fixture incorrectly invoked its consuming wait predicate twice. Its original actor and failed four-check report are retained; the corrected helper returns immediately after its first successful consumption. An older completion-action fixture reopened its catalog while its first Manager still owned that root. Its failed five-check report is retained; the correction reads the actual persisted disarm immediately, then destroys the original owner before the fresh reopen assertion. The unavailable-address section of the older comprehensive UI fixture now waits for the owned asynchronous wake before checking its unchanged final assertions.

All **394 targeted assertions pass**: 235 across five native suites, 111 across the two actual native UI fixtures and 48 actual native-host checks. The existing completion-admission UI fixture passes 94 checks; completion readiness passes 47, completion claims 41, address selection 46 and File Info initial reads 85. All five production programs are built at **11.82.0.0**. Qualification verifies 438 production pins, 42 Core objects, actual test/product inputs, current and previous artifacts, both source manifests and 91 unchanged installed files. Reversing the recorded exact App edits reproduces the pinned 11.81 source, including its original line endings.

[Sanitized qualification, native UI results and retained fixture failures](validation/completion-address-read-11.82/results.json). The comprehensive completion geometry/action fixture was adapted for asynchronous address delivery but was not rerun; the full backend registry was also not rerun. Installed-browser workflow, actual downloads, complete background-work comparison and licensed IDM timing remain separate acceptance gates.

Thirty older generated outputs were compressed with contents, identity, length and modification time preserved, reclaiming **305,409,671 physical bytes** (about 291 MiB). The current and recent candidate artifacts were excluded. Media tools remain shared through installed-directory junctions; no FFmpeg copies were created. No manual temporary-file deletion, installer or installation occurred.

## Next work

Qualify the installed completion path across direct and assembled media under matching reference conditions. Measure publication, first actionable paint and final background work separately. Continue the broader File Info variants, capture readiness, extra-request accounting and remaining recovery/adoption families; this display-only change does not close them.
