# Responsive owned tray menu — 10.78

## Scope

Replace synchronous tray queue/settings preparation with an owned read-only worker. The native popup is constructed from the current UI-owned queue cohort immediately. Queue actions and model-dependent root actions remain disabled until fresh advice arrives; Exit remains available. The worker captures queue identities, settings and availability under the catalog lock, then prepares localized labels and its availability index after unlocking. It never captures a window or menu handle.

The visible command-to-name mapping stays frozen for the whole popup lifetime. Newly discovered queues populate the next opening, rather than changing the meaning of an already displayed numeric command. Tree-structure epochs and explicit locale keys invalidate old caches. Preparation failure leaves the existing popup usable for dismissal; reopening retries. Closing the popup cancels its reader; closing the window defers destruction until presentation unwinds and joins owned work before manager retirement.

While the popup is active, normal main-window maintenance is deferred so its synchronous paths cannot reintroduce a catalog wait into the native menu loop. Retirement requests a maintenance wake. Tray command-update overrides apply only to the tray root and its own child menus; unrelated toolbar/main-menu updates retain their normal policy. Start/Stop and all other actions keep their existing invocation validation and persistence owners. This change does not make a subsequent mutating command independent of its required catalog work.

## Language and menu ownership

Twelve original English/Spanish resources cover all fixed tray captions and the empty queue row, bringing the compiled catalog to 191 entries. User queue names remain data. Queue child menus retain the 1,000-row command bound and existing overflow chooser. Root ownership and theme-popup retirement stay with the UI thread. Both native and test trackers return a command only after presentation; command dispatch occurs after popup state is retired.

## Qualification status

**4,645 assertions pass: 27 tray-worker, 401 resource/settings and 4,217 production UI checks.** [Tracked evidence](validation/tray-menu-reader-10.78/results.json) records individual checks, sanitized intermediate failures and final input/binary fingerprints. The UI fixture covers pending and after-read model holders, native child-menu updates, failure/reopen, fixed visible identity cohorts, cache refresh/invalidation, retired generations, deferred close/owner lifetime, both themes and Spanish tray binding. Existing language/menu/context/tip checks remain included. Its injected tracker exercises production construction/controller code; it does not measure interactive shell popup paint latency or newly qualify mutating command execution.

The expanded fixture initially omitted MFC command-update index bounds; correcting its synthetic CCmdUI removed the exception. Review also scoped the production tray update override to its own menu handles. A later layout comparison mixed an injected tray-error status bar with an independent language workflow: clearing that error changed the pane height and its clamped scroll range. The fixture now clears injected error presentation before taking the independent baseline and retains the original strict state invariant. Experimental scroll-anchor workarounds were removed. Intermediate failures remain recorded and are not counted as passing checks.

## Build and boundaries

Native source version is **10.78**; both browser source manifests are **0.74.42**. Browser JavaScript is unchanged from qualified 10.72/0.74.36. All five native products build with version tuple 10,78,0,0. All 328 declared inputs, 42 borrowed core objects, five products and actual quoted include closures of all three test actors pass fingerprint verification. The final UI actor also matches every declared input. Nine installed-file hashes and four retained browser/test pins remain unchanged. Shared tools/assets stay junctions; no FFmpeg duplication or download-body workload is required.

No installer, installation, extension activation, Git publication or fresh personal-browser/IDM comparison is included. Tray binding coverage does not complete F088: toolbar/header menus, transfer-facing workflows, parameterized status text, full Options/Scheduler/Grabber/help/browser presentation and RTL qualification remain. Finishing-delay attribution and current installed exact-size/prefetch/media acceptance retain their separate higher-priority runtime gates in the [active backlog](parity-current-10.69.md).
