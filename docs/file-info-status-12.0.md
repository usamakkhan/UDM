# File Info size provenance and preparation text — 12.0

Local native candidate **12.0**, Chromium/Firefox source manifests **0.75.64**. This is the next increment after 11.99 under the two-digit component rollover. Published release remains **11.97 / 0.75.61**. No installer, installation or publication is included.

## Presentation boundary

Extract the existing File Info size selection and text construction into **FileInfoStatusText.hpp**. The UI supplies its already normalized, coherent display snapshot, preview metadata and explicit context. The pure synchronous renderer returns amount, provenance caption, explanatory status, compact exact-byte row, detail, MIME and the existing fast-size-pulse classification. It performs no model read, IO, preview, transfer, admission, verification or persistence operation. Existing metadata validation remains in the caller; projectHttpOutput still runs before rendering.

Preserve the original selection order: verified prefetched output, observed assembled output, calculated MP4, retained saved output, selected input tracks, browser/server reports and estimates. Saved/track/reported/estimated values do not gain final-output authority through translation. The original admission, login/address validation, response-header and pending-gzip rules remain. The same classification controls the existing 80 ms assembly-size pulse; the renderer does not itself change a timer.

Add **90 owned text/message resources**, covering size provenance, unknown/waiting/checking/preparing amounts, body/prefetch/verification explanations, HTTP retry advice, media-refresh advice, retained bytes, server-name prefixes, POST explanation, provisional acceptance and ordinary category/preparation/start/queue/cancellation phases. English output remains compatible. Numeric byte counts remain literal integers in compact/detail rows; formatted amounts retain their original precision and approximation marker. Spanish uses translated owned words and the lowercase byte unit without altering numbers.

Unknown server errors, preview exceptions, opaque format descriptions, MIME, URLs and filenames stay literal. External diagnostic values are appended directly instead of entering a bounded short-template formatter or being interpreted as resources. The projection context borrows display strings only for the synchronous call through string_view; returned fields own their text. This avoids copying a potentially long diagnostic into the context each pulse. English literals bypass resource lookup. Pointer/length and complete 2 MiB output assertions verify the borrow/ownership boundary; no wall-time speed claim is made.

## Pending and initial values

Extend the per-dialog text registry with immutable value factories. Initial amounts, type/provenance and compact rows can relabel from the captured initial view before a fresh model result arrives. Loading amounts/kind/detail use the same prepared snapshot with an explicit locale. These factories never reacquire Manager or start a lookup. Once the normal display renderer supplies a coherent row, a literal assignment retires that initial factory.

Ordinary held preparation and cancellation phases remain bound as owned text, so language changes update them before task-dependent early returns. Literal error assignments disarm any older busy-state binding; changing language cannot restore a stale preparing message over an external error. Registry bindings still clear before loading-control destruction. Native fields, controls, focus, layout and original canonical decisions are preserved.

## Server-name data and normalized initial state

Retain the suggested filename as typed immutable-provider data instead of extracting it from a translated STATIC caption. The old callback compared a localized prefix but still removed thirteen English-prefix bytes; advisory refresh also reset its button to English. Actions now read the retained filename directly, and the dynamic Use server name/Checking name captions remain bound. A retained-value factory relabels its prefix even without a fresh display result. SS_NOPREFIX preserves literal ampersands in the native display. The native UI applies “Server & {bytes} Ω.bin” under Spanish and verifies that only the draft changes until Start/Later acceptance.

The initial compact row retains the already normalized unknown-size flag. It does not re-read raw encoded Size from its immutable source snapshot when choosing the estimate label. An encoded media fixture with a positive encoded length, unknown decoded length and a reported estimate holds the display reader while switching language; the captured initial estimate remains explicitly estimated. Decoded byte projections never feed encoded range offsets or transport authority.

## Current validation

**20,873 focused checks pass**:

| Suite/scope | Checks |
| --- | ---: |
| FileInfoSizeTextTests | 786 |
| FileInfoCaptionTextTests | 478 |
| FileInfoLoadingViewTests | 40 |
| UiTextFormatTests | 50 |
| LocalizationTaskTests | 1,035 |
| QuotaWarningTextTests | 254 |
| CompletionTextTests | 50 |
| Actual File Info status UI | 17,884 |
| Existing construction workflow, English | 124 |
| Existing construction workflow, Spanish | 124 |
| Actual native messaging host | 48 |

The pure size suite includes **24,576 structured matrix cases**: 256 context masks, eight records, four preview phases and three retained-output observations. It compares every English output field and pulse classification with a mechanically extracted frozen 11.99 English block. Spanish retains all numeric tokens, MIME and pulse classification, and all input JSON remains unchanged. Matrix cases are reported separately from the 786 assertion records; they are not added again to the total.

Independent golden cases check verified final response, selected track total, estimated media, saved/assembled/calculated output, browser report, 64-bit exact-byte boundary, unknown/unit boundaries, HTTP advice and complete opaque errors. A two-MiB diagnostic remains literal; a context view shares its input buffer and the output owns its complete rendered text.

The actual native UI suite covers **32 theme/initial-language/workflow combinations**: warm, held initial reader, held Start, held Download Later, media track total, media estimate, applying a suggested server filename, and an encoded-response estimate with its display reader held. It repeats language changes at simulated DPI 96/144/192, checks normal native caption fit and retained handles/focus/geometry, and compares complete job/catalog bytes and timestamp. Loading/preparation/cancellation text changes while its worker holds the model. The actual compact row preserves its translated provenance and exact numeric count; track totals and estimates retain their distinct labels. Every File Info HTTP sentinel count is zero.

The prior twelve construction cases repeat in each language, including media height, loading-to-ready replacement, retry and joined cancellation. The Spanish harness also translates the one known loading-message observation and uses resource-based title discovery; all original assertion records match the English counterparts. That observation uses a declared owned resource, never an arbitrary error-string replacement.

A frozen exact 11.99 Ui/DownloadInfoUi pair with original Core/resource and the current observation helper fails the new dynamic server-name action caption check. All assertion code remains identical; the baseline changes only include binding. The separate pure baseline replaces old window writes/timer operations with returned values and explicit context; its mechanical extraction is verified against the archived original UI block. These are scoped controls, not historical whole-application or installer reconstructions.

## Retained fixture corrections and build

The first private pure-baseline compile found C++ argument-dependent lookup ambiguity between frozen and current helper names. Only the frozen helper symbols were renamed; the original source/log are retained. This is a baseline compilation correction, not a production bug fix.

A Spanish private fixture exceeded its own deadline because an intermediate Python rewrite used the Windows default code page and mangled its generated title literal. Own-process diagnostics show a ready, correctly translated File Info window; the driver could not identify it and its timeout could not target Close. The original process was stopped only after checking its exact path, arguments and creation time. A bounded diagnostic child retained its own-window observation, and the final harness uses the declared resource through ASCII code with bounded actor invocations. The twelve Spanish cases then pass. This is a fixture-discovery failure, not evidence of a frozen user application.

The existing loading-view test initially passed fourteen assertions and then stopped because its isolated executable folder had no media-helper link. The exact same actor passed all forty after linking existing installed tools and repository assets through directory junctions. Its original fourteen records match the successful prefix. No setup-media operation, helper copy or normal installation was performed.

Before qualification, review identified copied display strings in the first projection context. The final synchronous context borrows them. The twenty-four earlier UI cohorts retain their original assertion sequences after excluding the new direct server-name-caption checks; eight additional cohorts cover filename application and normalized encoded estimates. The final native actors include the borrow/owned-output and typed-server-name checks. No earlier intermediate result is summed as additional coverage.

All five native programs build as **12.0.0.0**. Qualification verifies **450 production pins, 42 Core objects**, current actor/product input/artifact hashes, the complete retained 11.99 source pins and products, and **91 unchanged installed files**. Only version-dependent Transfer, DashManifest and Bridge Core units rebuild. Chromium/Firefox source manifests advance together; JavaScript and permissions remain unchanged.

[Complete sanitized results, matrix controls, historical-header failure and fixture corrections](validation/file-info-status-12.0/results.json).

## Repeating checks and remaining work

The native backend registry includes FileInfoSizeTextTests. FileInfoStatusUiTests is an explicit Windows-subsystem target in native/build.ps1. Build named targets with BackendTestsOnly, BackendTestNames, OmitDebugSymbols and UseInstalledToolchain; run each executable with one fresh output directory. The private pure baseline is selected by UDM_FILE_INFO_SIZE_BASELINE and bound by its source/hash in the evidence. Run focus-sensitive UI fixtures sequentially and provide the existing tools/assets paths for the loading-view integration fixture.

Full File Info localization is still unfinished. Built-in category/queue selector labels, generic recovery diagnostics and nested queue/schedule/refresh/ZIP dialogs need complete workflow treatment. External errors must remain literal rather than guessed translations. Physical DPI/accessibility, installed browser/media acceptance, full backend/reference suites, durable recovery authority and matched IDM timing including all background work remain open.

This qualification adds no activated extension, real media download, installation, first-paint speed ranking or full IDM parity claim.
