# Menu and language workflow audit on 11.84

Follow-up native candidate **11.88 / browser sources 0.75.52** localizes progress values, unit symbols, recognized worker states and Information labels with unchanged canonical decisions and literal diagnostics. [Implementation and 2,290-check qualification](progress-values-11.88.md). Earlier findings below describe historical snapshots; raw diagnostic/media-phase and wider dialog/help/browser localization remain open.

Follow-up native candidate **11.87 / browser sources 0.75.51** adds progress caption/menu bindings, native accessible names and canonical power-choice persistence, with a reproduced/fixed caption overflow. [Implementation and 2,009-check qualification](progress-captions-11.87.md). Earlier findings below describe their historical snapshots; value/unit/summary and wider dialog/help/browser localization remain open.

Follow-up native candidate **11.86 / browser sources 0.75.50** adds literal-safe parameterized progress resources and preserves the complete 413-check progress/reference sequence. [Implementation and 1,281-check targeted qualification](progress-status-language-11.86.md). Earlier source findings below describe their historical snapshots; full progress/dialog/help/browser localization remains open.

Follow-up native candidate **11.85 / browser sources 0.75.49** implements the recognized list/Scheduler status resource boundary and acknowledged cached-row refresh. [Implementation and 1,213-check targeted qualification](download-status-language-11.85.md). Earlier source findings below describe their pinned historical snapshots; full progress/dialog/help/browser localization remains open.

Native candidate **11.84**, Chromium/Firefox source manifests **0.75.48**. This follow-up changes a test fixture and documentation only. Application logic, versions, all five production programs and the installed app/extension remain unchanged. It follows the [saved-toolbar loading improvement](toolbar-skin-read-11.84.md) and the [11.83 reference audit](reference-ui-audit-11.83.md).

## Reproduced fixture failure and correction

The unchanged full `MenuStateTests` actor reached 199 checks and failed at “English is the supported checked language.” Its assertion required exactly one language item, while the current native menu already offers English and Spanish. The first 198 checks passed. The failed actor, report and original fixture source are retained and pinned separately from the corrected run.

The fixture now requires exactly the English and Spanish command IDs in their established order, with English alone checked initially. It waits for the existing appearance task's persistence acknowledgement before examining preferences or menu state. The old test inspected a potentially pending command immediately. It reacquires the native language submenu after switching because language changes rebuild static menus.

A Spanish-to-English round trip verifies the active locale, exact saved preferences, actual translated Tasks caption, stable language command identity and mutually exclusive radio selection. Each choice changes only `UiLanguage`; all download records remain equal to the original JSON snapshot. Returning to English also restores the pre-existing expectations for the downstream menu workflow. No other assertions are removed or skipped.

## Current evidence

**903 targeted assertions pass**: 405 in `LocalizationTaskTests`, 18 in `MainShellTextTests`, and **480 in the complete `MenuStateTests` run**. The locale task tests cover compiled resource identities and exact text, scoped Unicode fallbacks, imported locale normalization, unsupported-choice refusal, guarded asynchronous persistence and concurrent preference preservation. Shell-text tests cover explicit queue roles, case-insensitive collision aliases, literal custom names, categories and unchanged navigation identities.

The complete menu fixture continues beyond the corrected language block through existing font, limiter, list/sort and transfer workflows. Its own loopback server supplies real download bytes; the final resumed transfers pass SHA-256 checks against its expected file. The first 198 check records are identical to the original failed run. This is broader evidence than stopping after the language choice, but it remains an owned component workflow rather than physical user input or installed acceptance.

Qualification verifies 439 current production source pins, product input closures, 42 Core objects, all five unchanged 11.84 programs, current test actors/inputs, the archived baseline fixture and 91 unchanged installed files. The full backend registry, installed-browser workflow and paired IDM timing were not rerun. The two standalone localization suites were invoked explicitly; this audit does not imply that every suite is in the backend registry.

The corrected actor's first launch was refused by the 256 MiB free-space reserve before executing. Twelve direct older generated outputs were compressed with SHA-256, size and modification timestamps preserved, recovering **118.7 MiB**. The same already-built actor was then resumed. No test weakening, manual file deletion, installer or media-helper copy was involved.

[Sanitized validation record](validation/menu-language-audit-11.84/results.json).

## Next implementation work

1. **Localize owned status presentation.** `StreamProgress.hpp::downloadStatusText` still supplies literal Complete, Not Found and Error text and returns some internal state labels. `App.cpp` adds a literal Waiting for quota cell. Introduce an explicit presentation-only resource boundary for recognized statuses, with exact English compatibility and Spanish text. Keep unknown/imported states and user text unchanged. Never translate serialized status values, recovery decisions, queue identity, sort scores or error payloads.
2. **Invalidate visible text safely on language acknowledgement.** The shell already updates toolbar, headers, navigation and search resources. A new status boundary must also refresh unchanged cached list rows and Scheduler rows without forcing catalog mutations, changing selection, rebuilding unrelated images or reading model state while Windows controls own callbacks. Check both English-to-Spanish and the return path, pending persistence and failed persistence.
3. **Finish progress and dialog resources.** `ProgressUi.hpp` still constructs English scanning/connection/detail messages, and File Info has English size-provenance messages. Inventory each static caption and parameterized message by explicit scope. Do not translate captured titles, filenames, addresses, credentials or server errors. Define safe formatting/plural behavior before replacing concatenated strings; keep exact-size evidence and transfer/request rules unchanged.
4. **Broaden acceptance.** Register the explicitly invoked localization suites with the normal runner alongside the next versioned implementation, then qualify the affected presentation/locale suites. Continue complete dialogs, help and browser localization; keep RTL unavailable until qualified. Verify installed language switching, accessibility, real browser capture and IDM timing through working desktop control before making parity claims.

This audit closes the stale menu-test expectation. It does not close F088 full localization, the 103-feature parity inventory or the inside-and-out IDM objective.
