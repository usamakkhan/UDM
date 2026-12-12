# 11.85: localized download-list and Scheduler status captions

Follow-up native candidate **11.88 / browser sources 0.75.52** localizes progress values, unit symbols, recognized worker states and Information labels with unchanged canonical decisions and literal diagnostics. [Implementation and 2,290-check qualification](progress-values-11.88.md). Earlier findings below describe historical snapshots; raw diagnostic/media-phase and wider dialog/help/browser localization remain open.

Follow-up native candidate **11.87 / browser sources 0.75.51** adds progress caption/menu bindings, native accessible names and canonical power-choice persistence, with a reproduced/fixed caption overflow. [Implementation and 2,009-check qualification](progress-captions-11.87.md). Earlier findings below describe their historical snapshots; value/unit/summary and wider dialog/help/browser localization remain open.

Follow-up native candidate **11.86 / browser sources 0.75.50** adds literal-safe parameterized progress resources and preserves the complete 413-check progress/reference sequence. [Implementation and 1,281-check targeted qualification](progress-status-language-11.86.md). Earlier source findings below describe their historical snapshots; full progress/dialog/help/browser localization remains open.

Native candidate **11.85**, Chromium/Firefox source manifests **0.75.49**. Extension runtime code and permissions are unchanged. This is a native build, without an installer or installation.

## Explicit presentation boundary

`DownloadStatusText.hpp` translates recognized native status captions through explicit resources. The main list and Scheduler now show Spanish completion, live transfer/paused states, zero-coverage failure labels and quota waiting. The Scheduler also translates nine recognized synchronization captions, such as checking, up to date, retained previous version and retry waiting. Missing synchronization captions fall back to localized completion; an explicitly empty or unknown caption stays unchanged.

The existing `downloadStatusText` formatter and the persisted Status/SyncStatus fields are untouched. English returns the original formatter's result directly before translation-resource lookup. Reference percentage truncation and the Windows decimal separator, retained-coverage precedence over failures, blank ordinary zero-coverage cells and internal sorting scores remain unchanged. Unknown imported states, filenames, URLs, server errors and custom text are not translated. A caption resembling Error or Not Found is not automatically treated as an owned failure state.

## Acknowledged changes and cached rows

The existing appearance task persists a language choice before adopting it. Its text-only shell update now repaints status cells from the exact immutable row snapshots and quota flags already displayed. It does not acquire the Manager lock, capture a new catalog generation, sort/rebuild the list or replace image lists. This prevents unchanged rows from retaining English until their next ordinary refresh. Cached text is updated alongside its native cell. Selection, layout, HWNDs and model identities remain intact.

Pending saves keep the previous acknowledged captions. A refused save leaves the previous language and catalog bytes/timestamp unchanged, and releases the appearance guard. The Scheduler's existing row refresh consumes the same presentation boundary, preserving its synchronization-specific state display. Other Scheduler captions, progress-dialog messages and parameterized errors remain separate localization work.

## Validation and build

**1,213 targeted assertions pass**: 667 across three native suites, 498 across two actual native UI fixtures and 48 actual native-host checks. The new presentation suite passes 194 checks for exact English compatibility, known Spanish labels, literal imported/unknown states, coverage precedence, exact percentages, synchronization statuses and unchanged records/sort keys. Localization resources/persistence pass 455 checks, and shell alias/identity behavior passes 18. All three are registered in the backend test inventory; the full inventory was not rerun.

The new actual-main-window/Scheduler fixture passes **18 checks**. It holds the Manager lock while refreshing cached captions, preserves the displayed row generation, verifies quota text, then performs real pending and acknowledged Spanish/English appearance commands. It checks catalog persistence, unchanged download records, selection, list layout and toolbar images; reads actual Scheduler list cells in both languages; and injects a pre-save refusal to verify English retention and exact disk preservation. The complete existing menu workflow passes **480 checks**, with the same complete check sequence as the 11.84 menu audit, including its owned loopback transfer/resume and final-file hashes.

An initial UI fixture run was correctly refused before its first assertion because the fixture attempted to convert the protected built-in Main queue to synchronization mode. That failed actor, report and original fixture source are retained. The corrected fixture creates a custom synchronization queue. No product assertion was removed, and the protected built-in queue rule is unchanged.

All five programs build at **11.85.0.0**. Qualification verifies 440 production source pins, 42 Core objects, current product/test input closures, previous build artifacts, both manifests and 91 unchanged installed files. The 11.84 source-before copies are pinned separately. Initial native results before the English fast path are superseded by fresh final actors. Existing installed tools/assets are linked into the isolated release area; no FFmpeg copy or manual temporary-file deletion occurred.

Twenty-four direct older generated outputs were compressed with content hashes, sizes and modification timestamps preserved, recovering **229.8 MiB** for compiler room. Source, installed files and fixtures were excluded from that compression pass.

[Sanitized validation record](validation/download-status-language-11.85/results.json). These are owned controls and scheduling fixtures. They do not establish installed language switching, physical keyboard/screen-reader acceptance, browser capture behavior, an app-speed improvement or paired IDM timing. No installation, installer, release or push is included.

## Next work

Continue parameterized progress/status and complete dialog localization with explicit resource scopes, safe parameters and plurals. Preserve private values and server messages; do not translate arbitrary model strings. Cover remaining Scheduler/help/browser captions and installed switching, DPI/accessibility and persistence failure paths. Continue the installed File Info exact-size/request/prefetch gates and matched full-completion IDM comparison when desktop control is qualified. F088 and inside-and-out IDM parity remain incomplete.
