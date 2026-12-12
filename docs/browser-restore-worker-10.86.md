# Accepted browser-request restoration — UDM 10.86

Native version: **10.86**. Both extension source manifests: **0.74.50**. Browser JavaScript and permissions are unchanged. This is a native source/build increment, not an installation or release.

## Behavior

The ordinary accepted browser-offer branch now queues restoration instead of calling `Manager::restoreBrowserPresentation` on the window thread. `BrowserPresentationRestoreTask` owns its request, future, cancellable model wait and joined worker. Exact grouped receipt validation, protected target-binding decryption and request hashing execute there. A result retains the original job pointer and exact offered token set. The worker neither acknowledges the receipt nor starts a transfer.

`MainWindow` coalesces matching queued and active offers. Its existing maintenance notification and timer drain ready results. Modal dialogs, options and other presentation fences retain a result; after a modal revision it is validated again on the worker before dispatch. The requested native completion/progress/File Info/address-refresh route remains in use. No waiting dialog is added to the normal handoff.

Restoration or presentation errors offer Retry and Close. Retry owns another check of the same offer. Close suppresses that exact group for the current session and leaves its saved receipt available after restart. Obsolete grouped offers are not presented or acknowledged. A new grouped offer has separate ownership.

Closing to the tray preserves the operation. True Exit cancels an unstarted model read and drains a running restore asynchronously before destroying its Manager. A shutdown continuation returns immediately from its window handler rather than continuing to use a destroyed window. Destruction joins the worker before callback targets disappear.

## Qualification scope

See [tracked results](validation/browser-restore-worker-10.86/results.json) for the final assertion count, source/product hashes and current-cohort reports.

The task fixture covers a real held model, bounded nonblocking start, a 2 MiB protected request, exact job/token identity, cancellation without releasing the held model, obsolete grouped tokens, changed-target errors, retry, and joined retirement. It creates no transfer body.

The window fixture operates only its own compiled MainWindow and modal. It checks coalescing, off-thread validation, window input during a held model, ready-result modal deferral and revalidation, retry, existing/refresh route identity, obsolete offers and actual asynchronous Exit with the normal refresh timer removed. Its final presentation callback is injected; it does not claim an installed completion, refresh or File Info dialog measurement. The existing prepared-GET UI regression is rerun separately.

The two UI fixtures use `/Od` for bounded functional qualification; production products retain `/O2`. Their nonblocking-start budgets establish responsiveness under the injected hold, not a UDM-versus-IDM speed ranking. The earlier modal-fixture failures are retained locally: successive main frames left a stale `WM_QUIT`, so the fixture now drains that retired message and releases its worker only after actual modal ownership begins.

Five native product hashes and version resources, all borrowed core hashes, production inputs, each actor's declared inputs and quoted include closure, unchanged installed-file hashes and unchanged browser JavaScript are checked before recording qualification. Shared assets and installed tools are referenced through junctions; FFmpeg is not copied.

## Remaining work and release gates

This completes the accepted restoration/model-wait portion of E5–E7. It does **not** complete their ordinary existing-download route. `takeAutomaticCapture`, duplicate preparation, `presentOffer`/resume and automatic-capture completion still have synchronous work after restoration. Move them into an owned route/command state machine next, preserving canonical Resume and exact receipt ownership.

Conditional refresh proposal persistence, early typed presentation for special targets, protocol 1 and mixed stale/newer grouped-token classification remain separate work. In particular, a stale target within a current mixed group must not cause newer tokens to be acknowledged blindly.

Installed browser latency, foreground behavior, video sizes and complete media downloads, paired IDM timing and final background writeback are not qualified by these fixtures. The older 10.79 observer must be rebound and requalified before tracing the current source. Keep final durability barriers until the blocking path is demonstrated.
