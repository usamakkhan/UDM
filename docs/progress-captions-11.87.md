# 11.87: progress captions and canonical completion choices

Follow-up native candidate **11.88 / browser sources 0.75.52** localizes progress values, unit symbols, recognized worker states and Information labels with unchanged canonical decisions and literal diagnostics. [Implementation and 2,290-check qualification](progress-values-11.88.md). Earlier findings below describe historical snapshots; raw diagnostic/media-phase and wider dialog/help/browser localization remain open.

Native candidate **11.87**, Chromium/Firefox source manifests **0.75.51**. Extension runtime code and permissions are unchanged. All five native programs are built; no installer or installation is included.

## Explicit caption bindings

Sixty-two resources now cover progress tabs, fixed status/limiter/completion labels, graph/detail actions, worker headers, primary/dismiss actions, power choices, force warning and context-menu text. Fixed controls have owned explicit resource bindings; arbitrary filenames, URLs, server details and child-window text are not scanned or translated. Dynamic action labels remain derived from the existing action decisions, with a small canonical caption cache for language-only redraw.

A caption batch runs initially and when the acknowledged UI locale changes. Ordinary refreshes reuse it. Cached captions, including primary/dismiss and graph/detail actions, can redraw before the non-blocking model snapshot is available. The refresh reads no Manager state and changes no dispatch authority. Existing enabled-state, command enums, checkbox values and transfer rules remain separate from visible text. English labels and reference geometry are retained.

Compact completion checkbox glyphs have a separate native accessible name. Their setter updates that name and sends the Windows name-change notification without painting a duplicate caption in the glyph. The real MSAA provider returns the translated names in the fixture. Visible labels are updated separately. This is not physical screen-reader acceptance.

## Power choices retain command identity

The four completion choices use the established ordered canonical commands: Shut down, Restart, Sleep and Hibernate. Spanish display strings are separate. Saving uses a checked selection index rather than translated combo text; refresh/restoration also selects by canonical identity. Invalid indices are refused. Relabeling preserves selection and item data.

An open completion combo defers its caption batch until the popup closes. The tested Sleep selection stays at index two and remains the persisted English command while the display changes between Sleep and Suspender. No second save is needed for a language change. The force-confirmation revalidation compares canonical choice identity rather than its potentially changed translated label. The shared UI header explicitly includes its caption dependency, so standalone progress clients do not rely on App.cpp's include order.

## Fit finding and correction

The first actual-caption run stopped after **62 checks**: the Spanish Retry save caption Guardar de nuevo exceeded the fixed 96-DPI action button. Its actor, original source/resource inputs and failed report are retained. The action caption is now the shorter Reintentar; its underlying save command is unchanged. The same fit assertion passes, with the preceding 61 check records identical. No fit assertion was removed. Additional completed cases cover all action captions and supported synthetic DPI values.

## Validation and build

**2,009 targeted assertions pass**: 965 across six native suites, 996 across four actual native UI fixtures and 48 actual native-host checks. Native caption/command identity passes **47 checks**; existing formatter, progress-message, locale, download-status and shell suites pass 50, 27, 629, 194 and 18.

The new caption fixture passes **469 checks** across 96/144/192 synthetic DPI and English/Spanish. It verifies static resources and real accessible names, text fit, tab bounds, primary actions, popup command IDs/eligibility, graph/detail captions, same-window geometry and catalog preservation. A held-model case proves caption redraw returns before that owner releases its lock. The actual translated completion controls persist canonical Sleep on a paused, non-running synthetic job; no power action is executed. An open-combo case verifies deferred relabeling and retained selection. Translated Hide tab saves the correct page, and a later language switch uses remaining page identities rather than stale tab indices.

The existing standalone menu/persistence fixture passes **88 checks**. Progress-message/literal-value UI remains **26 checks**, and the existing progress/reference sequence passes all **413**, including reference control geometry/fonts at three DPI values, accessibility, settings, graphs/tabs, contention, scanner and shutdown checks. Its check names/outcomes match 11.86. Current and prior synthetic timer measurements remain separate; the optional POST transport argument was not supplied. The full backend registry was not rerun.

All five programs are **11.87.0.0**. Qualification verifies 443 production pins, 42 Core objects, current product/test inputs, previous artifacts, source-before copies, both manifests, the pinned saved reference metadata and 91 unchanged installed files. No manual temporary-file deletion or media-helper copy occurred. The installed app and extension are unchanged.

[Sanitized validation record](validation/progress-captions-11.87/results.json).

### Inspected synthetic renders

At 96 DPI:

![Spanish progress captions at synthetic 96 DPI](validation/progress-captions-11.87/spanish-96.png)

The [144-DPI render](validation/progress-captions-11.87/spanish-144.png) and [192-DPI render](validation/progress-captions-11.87/spanish-192.png) were also inspected. These are owned synthetic-DPI controls, not real monitor switching or paired IDM screen captures. Resume-capability values still show their existing English wording.

## Next work

Finish resume-capability, duration/stream-length, quota and connection-row wording, and the read-only Information summary. Keep their model values and parameter inputs separate from presentation. Continue configuration/help/File Info/completion/browser resources and plural handling. Qualify physical keyboard focus/access keys, screen readers, high contrast, real monitor transitions and installed language switching. Retain the installed capture/exact-size/request/prefetch and matched full-completion IDM gates. F088 and full inside-and-out IDM parity remain open; these results do not establish a speed winner.
