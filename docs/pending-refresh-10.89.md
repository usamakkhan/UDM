# Early captured-address refresh — UDM 10.89

Native **10.89**, extension source manifests **0.74.53**. Browser JavaScript and permissions are unchanged. This candidate is built locally, not installed or released. **533 focused assertions pass** across eight current actors. All 383 production input pins, 42 core object hashes, five product hashes/version resources, and actor include closures verify. Nine installed-file hashes and four retained browser-input hashes are unchanged. Qualification results are recorded in [the validation record](validation/pending-refresh-10.89/results.json).

## User-visible behavior

An ordinary matching HTTP/HTTPS GET capture can populate the native Refresh download address form while its catalog save is still pending. The captured address, original filename and retained-byte count are display metadata. Save address, Save and resume, page handoff and editing remain disabled until the exact receipt and original target are validated. There is no new download job, preliminary transfer or replacement of the original partial file.

An already-open refresh form also receives this preview. A failed originating save retains the address and exposes Retry save. Retry uses the original capture token and expected fingerprint. A containing writer may instead accept the proposal or retain it for review when the original request changes. Close preserves a reviewable link; it never silently applies that link to the edited original. If a newer accepted capture supersedes the early one, the form must display the current validated proposal before accepting Save.

## Architecture

`PreparedRefreshView` is a shared immutable display object with no live job, manager, headers, cookies or proxy credentials. A refresh reservation optionally carries that view. Registry reads use a nonblocking registry lock and do not acquire the download-model lock. This is necessary when a containing writer holds the model while waiting for catalog IO.

The producer posts an advisory weak UI notification after releasing the model. MainWindow coalesces pending tokens, defers presentation during other modal/exit work and isolates the native refresh dialog from the main list. Active ownership suppresses duplicate accepted restoration only while that preview is actually being presented. Construction failure permits retry. Notification failure falls back to normal polling/accepted restoration.

`DownloadRefreshTask` serializes Begin, Read, Apply, RetryCapture and Close on its joined worker. An early form initially has no JobPtr. Begin checks the protected receipt fingerprint, target binding and actual current refresh cohort before resolving the original job. Pending metadata cannot authorize Apply. Retry runs canonical capture admission outside the outer model lock with an expected fingerprint, then binds the accepted view. The dialog retains its native controls and local draft when a preview enters or leaves the form.

Pending Close waits for an existing publication owner outside the model lock, then classifies its final receipt. Accepted cancellation retires only the exact token; failed unsaved preparation can be durably discarded; review is retained unless explicitly requested otherwise. A published-but-unreconciled owner is preserved instead of repeatedly waiting or discarding its proof. Save failures remain visible for Retry close. Original transfer state and final durability barriers are unchanged.

## Qualification and reproduction

The focused backend fixture holds real catalog publication, inspects immutable previews during another worker's model ownership, exercises an existing form and an initially unbound form, and covers acceptance, cancel, originating failure/retry, expected-fingerprint refusal, newer accepted proposals and containing newer property edits. It verifies original identity, seven-byte partial contents and progress after each case.

The native modal fixture operates only its own windows in light and dark themes. It inspects the actual address edit and disabled Save/Resume controls before releasing publication, clicks Save, Cancel or Retry save, and checks the original request and bytes afterward. The separate MainWindow fixture removes the regular timer and holds the model on another worker while dispatching the actual weak notification; a presenter hook inspects exact active/coalesced ownership. That hook is routing evidence, not a measurement of real browser click-to-paint latency.

Explicit fresh-directory builds are available through `native/build.ps1 -BackendTestsOnly -BackendTestNames PendingRefreshTaskTests,PendingRefreshUiTests,PendingRefreshWakeUiTests -OmitDebugSymbols -OutputRoot <fresh-output>`. Each produced fixture receives its own new result-directory argument. UI actors use the Windows subsystem. Do not use the same output directory as the current production binaries.

## Remaining gates

- Installed browser handoff, foreground/taskbar behavior and actual input-to-visible-control timing against IDM.
- Media/special refresh targets, POST, protocol 1 and remaining manual/legacy paths.
- General mixed stale/newer receipt groups beyond exact known supersession.
- Abrupt termination qualification for new early-UI cancellation/retry states; 10.88 crash evidence remains version-scoped.
- Paired sequential/split finishing and full background-writeback measurements. This feature changes no physical flush policy and claims no universal IDM speed parity.

No installer, installation, Git publication or external desktop/browser control is part of this qualification. Shared tools/assets junctions avoid another FFmpeg copy.
