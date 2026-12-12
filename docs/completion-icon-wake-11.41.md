# UDM 11.41: completion file-type icon wake-up

Native **11.41**, Chromium and Firefox source manifests **0.75.5**. Completion now requests its file-type icon during construction and posts an owned task wake when the shared Shell worker publishes a result. It can consume a warm cached icon during construction. Cold first paint retains the existing application-icon fallback while Shell runs.

## Source attribution

The retained completion resource metadata and ordinary-file observation already describe the current main geometry, labels and action order: [control metadata](reference/completion-dialog.json) and [recorded observation](gui-parity-2026-10-18/idm-download-complete.uia.txt). Those records do not establish the exact media transport-versus-output count wording of a current IDM run.

The qualified 11.40 `FileDragIcon::setPath` only invalidated the control. Its first type request occurred when the completion pulse called `refreshIcon`, and publication itself did not wake that form. The existing Form cadence is 250 ms. This identifies a possible cadence wait in the source; it is not a measured 250 ms delay in every download or a full-dialog/IDM timing result.

Current construction binds `Form::taskNotifier()` before `setPath`. The latter requests the shared asynchronous icon immediately and checks the existing small cache. Publication wakes the interested form; its existing task-signal handler invokes the existing pulse, which consumes the result. The periodic timer remains a fallback, with no new polling timer. No foreground/show-window call is added.

## Shared ownership

`AsyncFileIcons::Watch` retains one advisory interest; worker state keeps weak references. Each interest belongs to an extension and generation. Shared requests coalesce, live views receive their own wake, and a late subscriber sees an already queued result. Invalidation, stop and watch destruction retire interests. Callbacks run outside the worker mutex, can inspect the loader without deadlocking it, and cannot suppress other wakes by throwing.

The callback is a wake-up only. Retirement is advisory: a callback already executing can finish, so it must never retain a raw control/window lifetime or carry a file action. Completion uses the existing weak `UiTaskSignal` notifier and identity check. Shell work still runs on its single shared STA worker; closing a loader does not join a blocked Shell extension on the interface thread.

The existing request/result API remains available for main-list, File Info and Properties consumers. All three real Shell icon modes are checked. Completion retries a cache miss through the deduplicated request API instead of keeping a permanent requested flag; an evicted result or temporary queue-capacity refusal therefore does not permanently strand that control. Case-only extension changes keep the same type icon.

## Qualification

**150 current assertions** pass across five native suites:

| Suite | Checks |
| --- | ---: |
| AsyncFileIconWakeTests | 38 |
| UiTaskSignalTests | 8 |
| CompletionReadinessTaskTests | 47 |
| CompletionClaimTaskTests | 40 |
| CompletionSettingsTaskTests | 17 |

The new actor covers shared/duplicate requests, ready and expired subscribers, callback reentrancy, throwing observers, generation invalidation, shutdown while resolution is held, and real `.txt` resolution in LargeWithType, Small and SmallWithType modes. An isolated message-only endpoint receives the production task wake without a visible window or WM_TIMER. Separate signal tests verify disarming, destruction and rejection of older identities. These are owned native protocol checks, not fallback automation of an existing desktop application.

An initial test compile collided with the Windows `small` macro; its local variable was renamed. A subsequent wait helper consumed a queued message and then checked again; it now returns on the first successful observation. Only final-source passing actors contribute current counts.

All five native programs build at **11.41.0.0**. The 416 production inputs, 42 core objects, resource, actor inputs and program hashes/versions are qualified. The exact prior icon headers and all prior build artifacts remain preserved, and 91 installed baseline files are unchanged. Existing tools/assets are shared through junctions, without FFmpeg/runtime copies. [Sanitized qualification](validation/completion-icon-wake-11.41/results.json).

## Remaining acceptance

This increment changes icon readiness, not file publication, flushing, scanner policy, media size-summary semantics or the complete completion-dialog timing path. A cold or blocked Shell lookup can still finish after first paint. Full CWnd painting, foreground behavior, installed browser workflow and a current paired IDM timing distribution remain unverified.

The last supported desktop-control attempt failed before initialization with a missing kernel-assets path error, including after a fresh reset. Next investigate that startup failure so these compiled changes can be compared live. Older-writer migration, physical cross-session, special captures, generic removal/response-file retirement and the full parity backlog remain open. No installer, installation or browser-runtime change is included; both source manifests advance as requested.

## 2026-12-10 live QA follow-up

[Runtime recovery and Windows-session gate](desktop-runtime-recovery-11.41.md) supersedes the earlier kernel-startup blocker: JavaScript and capture now work. Actual current main/address windows were observed, but keyboard input is denied while the Usama tools session is disconnected. No test transfer or physical completion/IDM timing acceptance was completed. The application source/build/version above is unchanged.
