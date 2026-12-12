# 11.88: progress values, clocks and Information text

Native candidate **11.88**, Chromium/Firefox source manifests **0.75.52**. Extension runtime code and permissions are unchanged. All five native programs are built; no installer or installation is included.

## Display values stay separate from decisions

`ProgressValueText.hpp` owns progress byte/time formatting, resume-capability labels, recognized connection states, media-clock notes, quota wording, subtitle-count summaries and Information labels. Forty-seven resources cover this presentation boundary. The existing raw resume-capability result is still used for range/resume/action decisions; only the final control text is translated. Unknown capability and worker strings remain literal.

English byte/time output preserves the original binary units, precision, grouping and arithmetic. Spanish unknown size and capability values use Desconocido/Desconocida, and elapsed/remaining-time unit symbols use h/min/seg. Actual byte counts, percentages and media clocks are unchanged. Quota wording uses the structured remaining seconds, while the backend wait decision and scheduling remain untouched. Eighteen recognized flat worker states are translated; free-form and parameterized diagnostics are preserved rather than parsed.

Spanish subtitle summaries distinguish zero, one and multiple validated cue counts. The existing English wording and count bounds remain exact. Information labels translate while filenames, paths, hashes, format descriptions, scanner output and raw media-phase values are appended literally. Long diagnostic fields bypass the short-message formatter rather than being silently truncated or reinterpreted. The native helper test preserves a two-MiB diagnostic value; this is not acceptance of every large payload in the physical read-only edit control.

The three existing byte/time/connection-total functions moved from the dialog include into the reusable value header. Existing progress/graph callers consume the same helpers, with the active display locale as their default. No transfer authority, range support, ETA formula, network request, catalog schema or persistence rule changes.

## Fixture and dependency corrections

Initial console/UI compilation exposed a missing scanner-summary declaration in the extracted helper. The helper now explicitly includes Scanner.hpp. The initial diagnostics are retained and sanitized separately. The verified candidate App compiler was stopped before correcting that header input; the final programs were rebuilt afterward. That deliberate stop is not reported as a product-test failure.

The first real value fixture stopped after **13 checks** because it expected a one-second ETA on a paused record. The existing progress algorithm intentionally suppresses that ETA. The corrected fixture adds an explicit paused `--` assertion and supplies a separate eligible synthetic Downloading record for the one-second formatting case. The preceding twelve checks remain identical. No ETA algorithm was changed and no real transfer was started by this fixture.

## Validation and build

**2,290 targeted assertions pass**: 1,135 across seven native suites, 1,107 across five actual native UI fixtures and 48 actual native-host checks. The new value suite passes **76 checks**, including exact English golden output, eight capability labels with unchanged canonical decisions, eighteen worker states, literal unknown diagnostics, zero/singular/plural subtitle counts, structured quota time, integer totals and a long literal Information value. Existing caption, template, message, locale, download-status and shell suites pass 47, 50, 27, 723, 194 and 18.

The new real-control fixture passes **111 checks** across 96/144/192 synthetic DPI and both languages. It checks unknown/resume values, capability text fit, paused ETA suppression and eligible ETA units, worker rows, exact media percentages/clocks, literal Information fields and singular/plural summaries. Its controlled synthetic progress fields are restored, and the catalog bytes/timestamp remain unchanged. The inspected renders deliberately supply an unknown total size; they are not evidence of a failure to calculate a real media output size.

Existing caption, menu, message/provenance and progress/reference UI fixtures pass **469, 88, 26 and 413 checks**. Their check names/outcomes match 11.87; synthetic timer measurements are retained independently. The reference suite continues to cover geometry/fonts, accessibility, settings, graphs/tabs, contention, scanner monitoring and shutdown. Its optional POST transport argument was not supplied. The full backend registry was not rerun.

All five programs are **11.88.0.0**. Qualification verifies 444 production pins, 42 Core objects, current product/test input closures, previous artifacts, source-before copies, both manifests, saved reference metadata and 91 unchanged installed files. Twenty-four older generated outputs were compressed with hashes, lengths and modification times preserved, recovering approximately **219.4 MiB**. No manual temporary-file deletion or media-helper copy occurred.

[Sanitized validation record](validation/progress-values-11.88/results.json), [initial native dependency diagnostic](validation/progress-values-11.88/initial-native-dependency.log), [initial UI dependency diagnostic](validation/progress-values-11.88/initial-ui-dependency.log), and [stopped initial App-build log](validation/progress-values-11.88/stopped-initial-app-build.log). The installed app and extension remain unchanged. These are owned native controls and synthetic counters, not installed-browser acceptance, a real quota/scanner workflow or a paired IDM speed comparison.

### Inspected synthetic renders

At 96 DPI:

![Spanish progress values at synthetic 96 DPI](validation/progress-values-11.88/spanish-values-96.png)

The [144-DPI render](validation/progress-values-11.88/spanish-values-144.png) and [192-DPI render](validation/progress-values-11.88/spanish-values-192.png) were also inspected. Values and glyphs fit in the tested controls; placeholder-like server text remains literal.

## Next work

Finish structured scanner-result/media-phase presentation and parameterized worker diagnostics without translating arbitrary external text. Continue configuration, File Info, completion, help and browser resources and wider plural handling. Verify physical keyboard focus/access keys, screen readers, real monitor/high-contrast transitions and installed switching. Keep installed capture/exact-size/request/prefetch and matched full-completion IDM gates open. F088 and full inside-and-out parity remain incomplete; no speed winner is established here.

## Follow-up

[11.89](progress-diagnostics-11.89.md) localizes recognized scanner statuses and fixed media phases. The 11.88 records above remain historical; opaque messages and dynamic retry text still remain literal.
