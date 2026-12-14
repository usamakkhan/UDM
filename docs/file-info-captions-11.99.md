# File Info caption binding and Cancel identity — 11.99

Local native candidate **11.99**, Chromium/Firefox source manifests **0.75.63**. The preceding **11.98 / 0.75.62** quota-warning milestone remains documented separately. Published release is still **11.97**; this work creates no installer, installation, commit, push or release.

## File Info presentation

Add explicit English/Spanish resources for 27 owned captions: title; URL, Category, Save As and Description; Use server name; Links, page, queue and scheduling controls; login/password labels and checkboxes; refresh/preview/check-size commands; More/Less; Start, Download Later, Cancel and Retry. The English wording, accelerators, initial native geometry and canonical actions remain unchanged.

A per-dialog caption registry creates controls directly in their selected language and retains immutable caption identities alongside their HWNDs. The existing pulse checks the active locale before any task/model-dependent early return. Changed language relabels the same controls; an unchanged locale does no registry traversal. Dynamic More/Less/Retry and Preview/Check size/Refresh transitions update their owned registry entry, preventing a later language change from restoring an obsolete action caption. Programmatic set compares existing text before updating it.

Clear the registry before destroying/replacing loading controls, then bind the ready controls as they are created. This avoids assigning old captions to reused native handles. Expanded controls created later inherit the current language. Category-path text uses explicit translated prefix/suffix resources and appends escaped category data literally, preserving braces, percent sequences, Unicode and ampersands without the short-template size limit.

Editable URLs, filenames, paths, descriptions, credentials and selector values never enter the caption registry. Language changes do not rebuild those values, alter selection, recreate controls, issue new metadata reads or change their persisted draft. Existing built-in/custom category and queue selector labels are retained during relabeling; refreshing their built-in display names is still separate work.

## Cancel is an identity, not an English word

The old Start/Later advisory-preparation and refreshed-request paths enumerated editable controls and exempted the window whose caption equalled English `&Cancel`. Translating that caption would disable Cancel with the rest of the draft. Both paths now use one shared enumerator and the registered Cancel HWND. Preparation still records/restores each original enabled state. Accepted cancellation/decisions retain their original complete freeze and owned-worker join behavior.

No prefetch, request-capture, admission, scheduling, exact-size classification, retry policy, login, durability or background transfer decision is changed. Size/status/error text is not translated by arbitrary string matching. This increment supplies the caption/control-identity layer needed before completing those presentation states.

## Current qualification

**10,979 targeted checks pass**:

| Scope | Checks |
| --- | ---: |
| FileInfoCaptionTextTests | 118 |
| UiTextFormatTests | 50 |
| LocalizationTaskTests | 855 |
| QuotaWarningTextTests | 254 |
| CompletionTextTests | 50 |
| New actual File Info language UI | 9,356 |
| Existing construction cases, English | 124 |
| Same construction assertions, Spanish | 124 |
| Actual native messaging host | 48 |

The new UI suite covers sixteen theme/initial-language/workflow combinations: warm, held initial reader, held Start preparation and held Download Later preparation. It opens the expanded controls, switches languages at 96/144/192 simulated DPI, verifies actual action text fit, unchanged native controls/focus/geometry and literal edit/combo contents, compares complete job/catalog bytes and timestamp, and cancels without accepting a transfer. During held action preparation, Cancel remains enabled across relabeling and dispatches the existing asynchronous cancellation. All HTTP sentinel counts remain zero.

The legacy construction suite covers warm, waiting-ready, waiting-cancel, media-warm, media-waiting-ready and retry in both themes. A private Spanish harness changes only initial locale, dialog-title discovery and owned-caption lookup; all original assertions are retained. Each of its twelve passing name/outcome sequences equals its English counterpart, including two ready-form combos, one full control cohort, delayed resize and joined cancellation. There are no real network downloads.

The first Spanish warm check failed because the **test-only** FormStageScope recorder accepted only the English dialog title, producing no typed-control observations for Spanish. The failed actor/report are retained. The recorder now recognizes the two declared File Info title identities under its existing test macro; production tracing remains excluded. The original count assertion is unchanged. Fresh actors repeat both languages, and all 9,356 earlier language-UI assertion records match the current passing run. This instrumentation correction is not an app-speed result.

A frozen exact 11.98 Ui.hpp/DownloadInfoUi.hpp pair, original Core/resource and otherwise current headers fails the existing-title language assertion. The private fixture changes only its include binding and explicitly includes the current caption lookup for observing expected labels; all assertion code is identical. This is a historical-header control, not a full historical installer reconstruction.

All five native programs build as **11.99.0.0**. Verify 449 production source pins, 42 Core objects, current actor/product inputs and artifact hashes, retained 11.98 products and 91 unchanged installed files. Only the version-dependent Transfer, DashManifest and Bridge Core units rebuild. Both browser manifests advance; JavaScript and permissions are unchanged. No large media helper copies are introduced.

[Sanitized complete reports, source/artifact closures, Spanish tracing failure and frozen baseline](validation/file-info-captions-11.99/results.json).

## Reproduce and remaining work

The native builder registers FileInfoCaptionTextTests and accepts FileInfoLanguageUiTests as an explicit Windows-subsystem UI target. Build named targets with BackendTestsOnly, BackendTestNames, OmitDebugSymbols and UseInstalledToolchain, then run each executable with one fresh output directory. Focus-sensitive UI scenarios must run sequentially. The private legacy Spanish harness is recorded by source/hash and its three transformations in the evidence.

File Info's dynamic size provenance, pending/preparation/error messages, server-name prefixes, nested queue/schedule/refresh/ZIP dialogs and full built-in selector relabeling remain separate work. Translate explicit structured states and parameters at their owning display boundary; keep URLs, filenames, actual server errors and exact request/size evidence literal. Qualify pending Start/Later/Cancel/Retry, refreshed requests, media modes and disclosure transitions before accepting the full localization workflow.

No installed-browser/video test, physical DPI/accessibility acceptance, full backend/reference rerun, fresh external desktop-control attempt or matched IDM timing was performed. Native caption fit and zero-request fixtures do not establish first-paint speed or whole-app IDM parity. Durable recovery authority and full background-work comparisons also remain open.
