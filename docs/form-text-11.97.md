# Complete initial edit text — UDM 11.97

Native **11.97**, Chromium/Firefox source **0.75.61**. This increment follows the completion-language 11.95 milestone and its 11.96 long-scanner correction. The 11.97 release packages all three increments; their original qualification records remain historical snapshots.

## Problem and implementation

The shared Form control helper passed every initial value as the native window name. The scanner-specific 11.96 workaround avoided that path for completion diagnostics, but other long edit values could still make native control creation fail. On this PC, the owned API probe reproduces failure for 65,590 and 262,144 characters in both single-line and multiline edits; empty creation followed by SetWindowText retains the complete values. Creation succeeds for the tested lengths through 65,535. These observations are not a universal Windows size guarantee.

Form::control now converts initial text once and selects deferred initialization only for EDIT controls exceeding **32,767 UTF-16 code units**. That cutoff is an application policy, not an asserted operating-system maximum. A preliminary UTF-8 byte-length check avoids the class/length branch for ordinary short text; the actual decision uses the converted Windows length. A value with 36,000 UTF-8 bytes but 12,000 UTF-16 units retains the ordinary path.

Large edits are created empty, receive their original font/styles, and load their complete value after a valid HWND exists. Failure of either creation or text initialization raises the existing construction error path instead of silently showing blank or truncated data. Ordinary fields keep their original CreateEx text and notification path. Non-edit controls, control IDs, callbacks, geometry, and typing limits are unchanged. The completion scanner's explicit 11.96 workaround remains in place.

Programmatic values can exceed the interactive typing limit; this change does not relax the single-line 32,768 or multiline 1 MiB typing policy. Unicode, literal ampersands, braces, percent signs and Windows CRLF are retained. It does not add support for arbitrary binary/NUL data or fix large values for every non-edit control class.

## Validation at the 11.97 boundary

| Scope | Passed checks |
| --- | ---: |
| CompletionTextTests | 50 |
| UiTextFormatTests | 50 |
| LocalizationTaskTests | 793 |
| CompletionAddressReaderTests | 16 |
| CompletionReadinessTaskTests | 47 |
| CompletionSettingsTaskTests | 17 |
| FormInitialTextUiTests | 653 |
| CompletionLanguageUiTests | 2,536 |
| CompletionAddressUiTests | 17 |
| FileInfoConstructionUiTests, twelve mode/theme cases | 124 |
| Actual native messaging host | 48 |
| **Native/UI/host total** | **4,351** |

The new form fixture creates controls owned by its own process: editable/read-only, single-line/multiline, light/dark, empty and threshold values through 2 MiB, Unicode byte/unit differences, and three simulated DPI values. Assertions cover exact complete initial text, native styles/limits, stable handles/IDs, registered notification dispatch, and no invented dirty callback upon binding. Six additional checks cover long multiline CRLF values in both read-only modes.

A frozen 11.96 helper with the initial 647-check source passes its first 52 checks and fails check 53 during large-edit construction. The fixed initial actor passes 647. The final actor appends six CRLF checks, passes 653, and retains the first 647 assertion records. The baseline therefore demonstrates the missing production behavior without claiming that its entire source is identical to the final appended fixture.

The completion-language suite retains controls and layout across acknowledged language changes, literal long diagnostics, canonical suppression preference and stubbed Open dispatch. The address suite exercises blocked metadata while the dialog paints/closes. File Info covers warm, waiting-ready, waiting-cancel, media-warm, media-waiting-ready and retry paths in both themes: **zero real network downloads and zero wire requests** in these component cases. Those are construction/behavior checks, not an installed-browser or elapsed-time benchmark.

The first File Info invocation omitted its required theme argument and was refused before creating an output directory; the corrected invocation of the same actor passes. This wrapper mistake is retained separately, not counted as a passing product test.

All five production programs build as 11.97.0.0. Qualification checks 447 production source pins, 42 Core objects, each current actor/product input and artifact hash, and 91 unchanged files in the installed baseline. Only version-dependent Transfer, DashManifest and Bridge Core units require recompilation from the prior candidate. Browser runtime scripts and permissions are unchanged; both manifests advance together.

[Sanitized qualification and baseline/probe records](validation/form-text-11.97/results.json). [Earlier completion-language implementation and retained failures](completion-language-11.96.md). [Release and package verification](release-v11.97.md).

## Reproduce the new fixture

Build the opt-in Windows UI target with native/build.ps1, BackendTestsOnly, BackendTestNames FormInitialTextUiTests, OmitDebugSymbols and UseInstalledToolchain. Run Udm.FormInitialTextUiTests.exe with one fresh output directory. CompletionLanguageUiTests is also an explicit opt-in Windows UI target. Do not run focus-sensitive UI fixtures concurrently. These are synthetic, isolated scenarios and need a usable desktop.

## Remaining gates

Desktop discovery succeeds, but the attempted external IDM launch fails with GetCursorPos: Access is denied (0x80070005), and no IDM target window appears on recheck. No fresh live IDM timing, installed-browser/video acceptance, full backend registry, complete saved-reference suite, physical-DPI/accessibility or whole-app parity is claimed. The normal installed app is unchanged by build/package work. Durable restart acceptance/root/retirement authority and broader feature/localization acceptance remain separate work.
