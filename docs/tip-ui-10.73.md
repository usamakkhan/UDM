# Tip of the Day without catalog work on the UI thread — 10.73

## Problem and scope

The previous `App::showTipOfDay` called `preferences()` before creating the dialog. Its Close/Escape handler read preferences again and called `Manager::setSettings` synchronously. A busy model could delay appearance; catalog persistence could freeze input while closing. This is a source-established blocking path, not a fresh measured IDM comparison.

## Implementation

`TipOfDayTask` owns the settings read or an immutable accepted save. Reads wait outside the UI thread, observe decision completion without timer retries, and cancel/join on Close. Model and decision waiters are woken on cancellation. Accepted saves retain their guard until acknowledgement, join on owner cleanup, and merge only `ShowTipsOnStartup` and `NextTipIndex` into live settings. The normal durable catalog transaction and rollback remain intact.

`TipOfDayDialog` retains the existing dimensions, artwork, tip text, checkbox and button placement. It opens with a loading state. Next/checkbox are disabled until the owned read completes; Close remains available. Next advances locally. Close saves the checkbox and following tip index, including wraparound. Duplicate Close/Escape cannot abandon or duplicate an accepted save. Read errors offer Retry; save errors retain the checkbox/index draft for explicit Close retry.

Native source advances to **10.73** and both browser source manifests advance to **0.74.37**. The browser JavaScript is unchanged from 0.74.36; this is a coordinated native improvement increment.

## Qualification

All five native programs build. **106 assertions pass: 34 task checks and 72 dialog checks across eight cases in both themes.** Nine protected installed-file hashes remain unchanged. Source/core/product hashes and individual assertions are recorded in [the tracked evidence](validation/tip-ui-10.73/results.json). Task checks cover held-model cancellation, decision notification races, accepted-save ownership, unrelated-setting preservation, persistence rollback/retry and manager lifetime. The actual production dialog is exercised by an owned fixture in both themes; the fixture does not control the user's IDM or browser.

## Limits and next work

This is a native build milestone, not installation or release. No claim of IDM timing parity follows from the source or fixture. Windows desktop control currently fails with `GetCursorPos: Access is denied`; live comparisons remain pending. The retained 10.72 observer is tied to its old App/core cohort and must be rebuilt and requalified before tracing 10.73. Final writeback attribution and the ordered [parity backlog](parity-current-10.69.md) remain open. No final durability barrier was removed, no download bodies were written for this improvement, and no FFmpeg runtime was copied.
