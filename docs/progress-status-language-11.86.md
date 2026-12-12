# 11.86: literal-safe localized progress messages

Follow-up native candidate **11.88 / browser sources 0.75.52** localizes progress values, unit symbols, recognized worker states and Information labels with unchanged canonical decisions and literal diagnostics. [Implementation and 2,290-check qualification](progress-values-11.88.md). Earlier findings below describe historical snapshots; raw diagnostic/media-phase and wider dialog/help/browser localization remain open.

Follow-up native candidate **11.87 / browser sources 0.75.51** adds progress caption/menu bindings, native accessible names and canonical power-choice persistence, with a reproduced/fixed caption overflow. [Implementation and 2,009-check qualification](progress-captions-11.87.md). Earlier findings below describe their historical snapshots; value/unit/summary and wider dialog/help/browser localization remain open.

Native candidate **11.86**, Chromium/Firefox source manifests **0.75.50**. Extension runtime code and permissions are unchanged. All five native programs are built; no installer or installation is included.

## Resource and parameter boundary

`UiTextFormat.hpp` formats owned resources with named arguments. Values are appended once and are never reinterpreted as templates, markup or printf specifiers. Literal resource braces use `{{` and `}}`. Missing, duplicate, unused or invalid argument names and malformed templates are explicit errors. Names are bounded ASCII identifiers; at most 32 arguments and 65,536 output wide characters are accepted. Unknown resource IDs retain their explicit fallback template. Explicit locale calls keep concurrent callers isolated.

`ProgressStatusText.hpp` uses this boundary for destination paths, copy/check percentages, track-size and estimated-size notes, exact saved/verified byte values and measured prefetch notes/rates. Twenty-five explicit resources cover these formats and fixed save, scan, publication and live-stop phases. The numeric calculations, exact output-size provenance, measured prefetch values, rate history and transfer commands are unchanged. No rate or size prediction is added.

A missing/non-string ConnectionStatus uses the recognized native state's localized caption. An explicit string override, including an empty or placeholder-like one, remains literal. Captured/server error text and filenames are preserved. The static status-value and destination controls now use `SS_NOPREFIX`, so ampersands display literally instead of acting as Windows mnemonics. The existing reference geometry is retained.

## Actual progress behavior

Owned progress controls show the selected language's dynamic captions in the same window. Track totals remain labelled as tracks with final size pending; verified publication still shows the exact integer output byte value. Received bytes and measured prefetch rates retain their supplied numbers, and the destination path is inserted without translating any filename component. The error detail stays literal beside a translated owned phase.

The update path still takes its existing non-blocking model snapshot and formats that snapshot after releasing the lock. It introduces no network lookup, catalog save, new dialog, transfer authority or filesystem read. This is a presentation change, not an installed opening/finishing-speed claim.

Static tabs, field labels, buttons, menus and several other dynamic strings remain English. Resume-capability wording, duration/stream-length units, quota messages, connection-row messages, complete dialog/help/browser text and plurals remain separate work. This does not complete the progress dialog's localization or F088.

## Validation and build

**1,281 targeted assertions pass**: 794 across five native suites, 439 across two actual native UI fixtures and 48 actual native-host checks. The new formatter suite passes **50 checks**, including all eleven compiled progress-template argument contracts in both languages, literal Unicode/braces/percent text, malformed contracts, output bounds and concurrent lookups. Progress-message semantics pass **27 checks**. Existing localization, download-status and shell-text suites pass 505, 194 and 18.

The new real progress-control fixture passes **26 checks**. It exercises English/Spanish fallback and explicit connection text, filenames and destination paths containing ampersands/Unicode/braces, track/final-size provenance, exact downloaded bytes, measured prefetch notes/rates, scanner/publication messages and same-window geometry. The final language round trip preserves the original catalog bytes and timestamp. English and Spanish renders were inspected: the tested value captions fit and literal ampersands/placeholders remain visible. The synthetic address field is not awaited by this fixture; it is not an address-resolution acceptance test.

The existing progress/reference suite passes all **413 checks**, with the same check names and outcomes as the 11.83 reference audit. It covers reference status/options geometry, native classes and fonts at 96/144/192 DPI, accessibility checkbox names/roles, settings, graph/tabs, contention, scanner monitoring and shutdown. The optional POST transport argument was not supplied. Current and historical synthetic frame-timer measurements are retained separately, rather than compared as an installed or IDM speed baseline.

All five programs are **11.86.0.0**. Qualification verifies 442 production source pins, 42 Core objects, current test/product input closures, previous artifacts, both manifests, saved reference metadata and 91 unchanged installed files. The full backend registry was not rerun. The reference JSON is saved control metadata from the pinned IDM source hash, not a fresh live IDM observation. Existing installed tools/assets are linked; no media helper was copied and no temporary files were manually deleted.

[Sanitized validation record](validation/progress-status-language-11.86/results.json).

### Inspected synthetic renders

English values:

![English synthetic progress values](validation/progress-status-language-11.86/english-tracks.png)

Spanish values, with static captions still English:

![Spanish synthetic progress values](validation/progress-status-language-11.86/spanish-tracks.png)

## Next work

Finish explicit static progress resources, dynamic action labels and resume/connection/time/quota wording. Preserve action IDs and canonical power/transfer values independently of visible labels, and qualify text fit, keyboard mnemonics, access keys and accessibility at supported DPI values. Use the new named-value contract for parameterized messages and define plural handling before replacing concatenated duration/count text. Continue File Info/completion/help/browser localization and the installed media/request/finishing gates. Full inside-and-out IDM parity and live speed comparison remain open.
