# Abrupt media refresh qualification — UDM 10.91

**98 actual abrupt process exits and 1,749 additional assertions pass** against the unchanged native **10.91 / extension sources 0.74.55** cohort. [Sanitized evidence](validation/media-refresh-crash-10.91/results.json). The previous 1,354 native assertions remain separately qualified; all 389 production inputs, 42 core objects, five native product hashes and thirteen retained actor input sets still match. Nine installed files and browser JavaScript are unchanged. No app installation, installer or release was performed; no production version was incremented for this qualification.

## Matrix and source of truth

The matrix covers adaptive HLS, adaptive DASH, direct video with companion audio, SABR video and SABR audio. Twenty boundary/decision modes are exercised for each kind; the child-request case applies only to the three kinds with child JobPtrs, giving 98 cases.

| Boundary group | Primary state before restart | What is proved |
| --- | --- | --- |
| First temporary opened / bytes written / temporary flushed | Missing receipt | Unpublished temporary bytes cannot claim acceptance or alter the original target/proposal |
| First committed / retry committed | Accepted | The durable receipt binds the selected protected proposal and unchanged original request/children |
| Containing accepted / newer progress / known supersession | Accepted | Another save can publish acceptance while the owner is still waiting and its live row/proposal remain uninstalled |
| Containing parent request / child request / removal / newer proposal | Review | Current canonical state wins and the complete protected capture remains reviewable; no removed original is resurrected |
| Failed originating write, still unsaved | Missing receipt | An in-memory preparation alone does not become a persisted ownership claim |
| Failed preparation explicitly saved / interrupted explicit retry / interrupted discard | Prepared | The exact protected request survives without claiming acceptance, and later resolution remains explicit |
| Completed failed-preparation cancellation | Discarded | The cancellation barrier rejects delayed old submissions without touching the original |
| Cancel queued before owner installation | Accepted, prompt still present | An unresolved cancellation cannot discard acceptance merely because containing bytes have been published |
| Completed accepted cancellation | Accepted, prompt retired | Cancellation preserves acceptance history and original media data while removing only its prompt |
| Conflicting explicit retry | Review | A changed original cannot be overwritten by replaying a failed capture |

The final state distribution is 20 missing, 35 accepted, 23 reviewed, 15 prepared and five discarded. Every process is confirmed to exit with code 197. Test-created process handles are the only targets of forced termination. No IDM, installed UDM, browser or unrelated process is stopped.

The parent inspects the primary `state.json` before constructing a restarted Manager. For containing writes it also inspects the primary while the child is alive, with a marker proving the owner is still waiting and the live receipt remains prepared. The marker does not substitute for primary-byte inspection. Missing/prepared captures are never accepted from abandoned `.tmp` files. The tests check exact protected request/proposal fingerprints, target keys, current retained-byte counters, known prompt retirement and all original parent/track partial-file hashes.

## Recovery assertions

After raw inspection, a fresh Manager must report the appropriate media wire state: missing/discarded operations have release barriers; preparations remain uncertain; review stays review; accepted history remains accepted. Delayed old requests cannot bypass release/discard barriers. Prepared requests may be retried only through the explicit joined native path, reusing their original identity. Reviews cannot silently replay or recreate a removed job. Repeated accepted receipt recovery cannot reapply a proposal or append another job. Older cancellation after supersession preserves the latest pending token.

The actual producer emits typed media preview metadata before the interrupted first publication. This is metadata availability evidence, not a browser click-to-visible-dialog measurement. Parent/child files contain tiny synthetic partials, not valid completed videos. These tests do not establish full stream decoding, completed-track reuse or output-mux integrity.

## Reproduction and build guard

`PendingMediaRefreshCrashTests` is an explicit opt-in backend target, excluded from ordinary default runs. Build with `native/build.ps1 -BackendTestsOnly -BackendTestNames PendingMediaRefreshCrashTests -OmitDebugSymbols -OutputRoot <fresh-absolute-directory>`, then run `release-native/Udm.PendingMediaRefreshCrashTests.exe <fresh-result-directory>` under that output root. Provide the output's `tools` folder as a junction to the already verified shared media tools; this fixture checks for media helpers and does not duplicate FFmpeg. Assets and resource inputs must belong to the same source cohort.

The no-symbol argument guard previously rejected `BackendTestsOnly` despite the documented command. It now admits that selector and the explicit UI diagnostic selector while retaining rejection for unsupported uses. Three checks execute the actual parsed guard; the script parses, and target registration/hash are recorded. The complete repository builder was not redundantly run into a second large output tree; the crash actor was built against the verified current core/resource inputs.

## Separate UI diagnostic and next action

The [captured-link review baseline](validation/capture-review-blocking-10.91/results.json) confirms a remaining UI dependency on the model. With another worker holding the model for 500 ms, the real review form became visible after 562 ms in light theme and 563 ms in dark theme. Its own Later button closed it and retained the request. This probe has **product acceptance false**. It is `/Od` controlled diagnostic evidence, not normal app latency or a paired IDM result.

The initial observer used an unsafe cross-thread window-text read and deadlocked in the fixture. Only that newly created diagnostic process was stopped. The final bounded probe observes window class/visibility without sending text queries from the holder thread; its text/control actions run on the window thread. The corrected run is the qualified record. Production code was unchanged throughout.

[The next implementation plan](captured-link-review-ownership-10.91.md) moves review construction/read and New/Refresh/Discard decisions off the UI thread while preserving exact displayed-revision checks, cancellation and shutdown ownership.

## Limits still open

Ordinary process termination is not power loss, disk removal, a full disk or filesystem corruption. No final flush policy changed, and no physical writeback timing was measured. Special original-response/replacement and direct-M4A refresh routes, generic mixed receipt groups, remaining manual/legacy/protocol-one workflows, installed browser/foreground behavior, full media downloads and paired IDM total/background timing remain open. The detailed [current execution order](parity-current-10.69.md) remains authoritative.
