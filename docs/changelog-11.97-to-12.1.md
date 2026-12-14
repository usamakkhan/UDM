# Complete changelog: UDM 11.97 → 12.1

This release includes **every local source change since published v11.97**. The milestones below describe their actual scope; 11.98, 11.99 and 12.0 were local candidates, not separately published releases. The final native programs are **12.1.0.0**, with matching Chromium and Firefox manifests **0.75.65**. The 11.99 → 12.0 transition follows the two-digit version component rollover.

## Version accounting

| Native milestone | Both browser manifests | Functional increment |
| --- | --- | --- |
| 11.97 | 0.75.61 | Previous published baseline |
| 11.98 | 0.75.62 | Immediate, localized quota warning presentation |
| 11.99 | 0.75.63 | File Info caption bindings and control-identity cancellation |
| 12.0 | 0.75.64 | File Info size/provenance projection, preparation text and typed server names |
| 12.1 | 0.75.65 | File Info category/queue metadata and localized selector labels |

Browser versions account for each native improvement as requested. Browser JavaScript, permissions, host registration and media capture algorithms have no new functional changes in this interval. Reload an existing unpacked extension after upgrading its files to activate the manifest version. Firefox source files are provided for unpacked/development use; this is not a Mozilla-signed store release.

## 11.98 — quota warnings paint their captured notice immediately

The native quota-warning window initializes its message from the notice captured when the warning was created. It no longer needs a later successful model read to show the initial text. Explicit English/Spanish resources cover the warning title and message. While open, an acknowledged language change refreshes the same native controls from the cached observation before attempting another nonblocking catalog read.

Quota accounting, countdown authority, one-warning ownership and original close rules are preserved. An unchanged displayed value avoids another native text write. The owned warning remains responsive when a fixture deliberately holds the model. This is a presentation change; it does not change download limits or promise a measured wall-time improvement over IDM.

Historical qualification: **4,421 focused assertions** (1,244 native, 3,129 owned UI, 48 actual native-host checks). The new pure/UI suites passed 254/576 checks. A frozen 11.97 control fails the reproduced UI assertion. Five native programs were built, 448 production pins and 42 Core objects verified, and 91 normally installed files remained unchanged. [Implementation and evidence](quota-warning-11.98.md).

## 11.99 — File Info language bindings and reliable Cancel identity

Twenty-seven owned File Info captions gain explicit resource identities. Loading, ready and expanded controls relabel in place before task-dependent early returns. The registry remembers native control handles and dynamic command identities rather than guessing resources from arbitrary external text. Category path captions escape literal ampersands while preserving custom category text.

The caption registry clears before a loading cohort is destroyed. Draft edits, selection values, ordinary English geometry and backend decisions stay intact. Busy-state command labels follow language changes. Literal user/server values are not treated as resources.

Cancel is excluded from advisory/refreshed-request draft freezes by HWND identity. Previously an English-caption comparison could cease to recognize a translated Cancel control. The same control remains enabled while owned preparation is held, and cancellation still joins its tasks before returning.

Historical qualification: **10,979 focused assertions**, including 9,356 new owned UI assertions and the prior construction cohort at 124 assertions in each language. Five programs built with 449 source pins, 42 Core objects and 91 unchanged installed files. The frozen 11.98 failure and test-only English-title tracing correction are retained. [Implementation and evidence](file-info-captions-11.99.md).

## 12.0 — precise provenance instead of ambiguous translated size text

The existing size-selection block becomes the pure synchronous FileInfoStatusText projection. Its inputs are an already normalized display snapshot, preview metadata and explicit context. Its outputs own the displayed amount, caption, explanation, compact byte row, detail, MIME and existing fast-size-pulse classification. The renderer performs no model read, IO, admission, preview, transfer, verification or persistence operation.

The original precedence remains explicit: verified prefetched final response, observed assembled output, calculated output, saved output, selected input tracks, browser/server reports and estimates. A track total is still a track total. An estimate keeps its approximation marker. Observed assembled bytes retain verification-in-progress wording. This release does not turn every unknown stream into a known exact final size.

Ninety owned resources cover size/provenance states, preparation and cancellation, verification, HTTP retry advice, retained bytes, server-name display and ordinary queue/category actions. Exact numeric byte values and existing formatted precision remain unchanged. MIME types, format descriptions, URLs, filenames and opaque external diagnostics stay literal; long diagnostics bypass bounded short-template formatting.

Initial/loading value factories capture immutable observations so language changes can update visible amounts before the next model result arrives. A literal display update removes an obsolete factory. Busy-state bindings cannot overwrite a later literal error. The synchronous context borrows text through string_view, avoiding a potentially large diagnostic copy each pulse; output fields still own their storage. English literals keep their direct fast path.

Suggested server filenames are retained as typed data instead of being extracted by removing an English prefix length from a translated STATIC caption. Applying the suggestion reads that retained filename, and Use server name/Checking name stay bound. SS_NOPREFIX preserves literal ampersands. Applying a filename changes the draft until the normal Start/Later acceptance path commits it.

The initial compact row uses the already normalized unknown-size flag. Encoded response lengths do not accidentally relabel an unknown decoded estimate as a known final size. This display normalization does not change encoded range offsets or transport accounting.

Historical qualification: **20,873 focused assertions** (2,693 native, 18,132 owned UI, 48 actual host), with **24,576 separately reported projection matrix comparisons**. The 32-case status fixture passes 17,884 assertions; existing construction cases pass in English and Spanish. Five programs, 450 source pins, 42 objects, prior source/product closures and 91 installed files are verified. [Implementation, retained fixture failures and evidence](file-info-status-12.0.md).

## 12.1 — localized selectors retain canonical names

The captured File Info view gains explicit default queue-role metadata and built-in custom-category overrides. Both enter rendering-cache equality. A role-only or override-only change therefore invalidates stale labels even when English display text happens to be identical.

The new FileInfoSelectorText helper reuses the existing main-shell resource and collision rules. Built-ins translate; custom names remain literal. A custom queue matching a translated default gets a display suffix without changing the stored queue key. Custom overrides of built-in category keys remain custom, including Archives. Unknown roles and legacy snapshots are not inferred from English names.

Closed fixed selectors relabel after acknowledged language changes while preserving canonical selected queue/category, no-selection state, top row, native handles, styles and comparison locale. Editable queue controls refuse this operation so an unaccepted typed draft is preserved. The File Info pulse defers rebuilding an open dropdown, tracks applied locale independently for each selector and adopts the latest locale after it closes. Loading-control callbacks are cleared before cohort replacement.

Saved-category results supply updated override metadata without a second Manager read. Advanced queue controls initialize in the active language. The metadata and projection never authorize a download, change a receipt, rewrite persistence or issue extra network requests.

The initial full application compile caught a display-language/Windows-locale naming collision, corrected before packaging. The new native UI fixture needed the repository's standard MFC-first include order. The older fixed-selector assertion was updated to check canonical selection rather than English display text. One intermediate simulated-DPI run failed a control-geometry assertion; a later diagnostic-only fixture revision passed without a production geometry change. The failure is retained, its cause is not established, and physical-DPI acceptance remains open. Final counts and package verification are recorded in the [release notes](release-v12.1.md) and [current qualification](validation/file-info-selectors-12.1/results.json). [Selector design and scope](file-info-selectors-12.1.md).

## Validation interpretation and remaining gates

Historical counts overlap and must **not** be added into a unique cumulative assertion total. The final release reruns focused current-source suites; its report is the authoritative current count. Owned Win32 control tests and isolated installer lifecycle tests are distinct from testing the user's installed application.

The full backend/reference suite, complete open-dropdown File Info acceptance, physical DPI and accessibility, installed browser/media workflows, generic/nested dialog localization and matched IDM timing including all background work remain open. No claim of whole-app IDM parity or universal speed superiority is made. The normal installed user application remains untouched by this publishing task.

The setup is unsigned. It uses the existing verified Inno Setup compiler, freshly built five production executables, paired browser manifests, and hash-verified unchanged network/media/runtime/type-library files. Large FFmpeg helpers are reused rather than duplicated into another development copy. The release includes setup, browser source ZIP, this detailed changelog and SHA-256 checksums. Build products, private catalogs, captured URLs, tracing data, compiler caches and media binaries are excluded from Git.

## Source and documentation inventory

- `CHANGELOG.md`
- `README.md`
- `browser/README.md`
- `browser/chromium/manifest.json`
- `browser/firefox/manifest.json`
- `docs/architecture.md`
- `docs/changelog-11.97-to-12.1.md`
- `docs/file-info-captions-11.99.md`
- `docs/file-info-pending-admission-architecture.md`
- `docs/file-info-selectors-12.1.md`
- `docs/file-info-status-12.0.md`
- `docs/idm-parity-architecture-plan.md`
- `docs/idm-parity-execution-plan-20261107.md`
- `docs/next-major-release.md`
- `docs/quota-warning-11.98.md`
- `docs/release-v12.1.md`
- `docs/validation/file-info-captions-11.99/results.json`
- `docs/validation/file-info-selectors-12.1/results.json`
- `docs/validation/file-info-status-12.0/results.json`
- `docs/validation/quota-warning-11.98/results.json`
- `docs/validation/release-12.1/assets.json`
- `docs/validation/release-12.1/browser-checks.json`
- `docs/validation/release-12.1/installer-compile.log`
- `docs/validation/release-12.1/installer-install.log`
- `docs/validation/release-12.1/installer-repair.log`
- `docs/validation/release-12.1/installer-results.json`
- `docs/validation/release-12.1/installer-uninstall.log`
- `docs/validation/release-12.1/media-receipt-errors.log`
- `docs/validation/release-12.1/package.json`
- `docs/validation/release-12.1/post-auto-capture.log`
- `docs/validation/release-12.1/post-context.log`
- `native/App.cpp`
- `native/DownloadInfoUi.hpp`
- `native/FileInfoCaptionText.hpp`
- `native/FileInfoCaptionTextTests.cpp`
- `native/FileInfoInitialView.hpp`
- `native/FileInfoLanguageUiTests.cpp`
- `native/FileInfoLoadingView.hpp`
- `native/FileInfoSelectorMetadata.hpp`
- `native/FileInfoSelectorText.hpp`
- `native/FileInfoSelectorTextTests.cpp`
- `native/FileInfoSelectorUiTests.cpp`
- `native/FileInfoSizeTextTests.cpp`
- `native/FileInfoStatusText.hpp`
- `native/FileInfoStatusUiTests.cpp`
- `native/Localization.hpp`
- `native/QuotaWarningLanguageUiTests.cpp`
- `native/QuotaWarningText.hpp`
- `native/QuotaWarningTextTests.cpp`
- `native/README.md`
- `native/Ui.hpp`
- `native/Version.hpp`
- `native/backend-tests.json`
- `native/build.ps1`

The three historical qualification documents and their sanitized JSON are included, together with current selector qualification and release payload/asset records. Architecture, pending-admission and parity execution plans point to the new boundary while retaining their historical evidence. Historical binary receipts and historical version numbers are not rewritten.
