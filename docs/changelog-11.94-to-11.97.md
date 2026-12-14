# Detailed changes: UDM 11.94 → 11.97

Baseline: published tag **v11.94**, commit **9c8cf4e0ebf4b42736ac712eaeae607cfa82614f**. Release target: **11.97**, browser **0.75.61**, on main. This document records the complete accumulated local changes; 11.95 and 11.96 were intermediate development milestones, not separate public releases.

## 11.95 / browser 0.75.59 — completion language milestone

Extract CompletionText.hpp helpers for exact integer-hundredths size display, completion summary, address caption and scanner heading. Add thirteen English/Spanish completion resources. Bind the completion window title, Open/Open with/Open folder/Close, suppression checkbox, saved-path label and summary to the selected display language.

Capture immutable scanner presentation inputs once while the model is held; do not re-read the catalog during relabeling. Use the existing pulse and cached locale to update the same controls only when the language changes. Preserve initial caption creation once, English reference geometry, deferred address delivery, target synchronization and original action callbacks. User-controlled paths, URLs and diagnostic strings remain literal; only structured known states are translated. Keep input-track totals separate from final output size and retain unknown-size behavior.

Add CompletionTextTests and opt-in CompletionLanguageUiTests. Correct the existing CompletionSettingsTaskTests fixture to stop/destroy its original Manager before reopening a saved catalog, then rebind the fixture pointer. Preserve all assertions and production writer exclusion. All five programs built and 973 native checks passed, but the actual long-scanner GUI construction failed; two failing actors and 0xc0000409 evidence remain documented. This candidate was not promoted as passing.

## 11.96 / browser 0.75.60 — long scanner edit correction

Create the completion scanner edit empty before assigning its full diagnostic. A hidden owned Win32 probe reproduces failure with 65,590 initial characters and success when loading after creation. Preserve readonly/multiline/scroll styles and all layout/localization behavior. No truncation, new transfer, scan or model read is introduced.

Pass 3,574 focused native/UI/host checks, including 2,536 completion-language assertions across ten scenario/theme combinations, repeated language changes and simulated DPI. Preserve canonical suppression persistence, stubbed Open dispatch, exact job/catalog bytes and mtime, and the existing completion-address behavior. Verify 447 pins, 42 Core objects, five production programs and 91 unchanged installed files. Record the frozen prior-language failure, API probe and fixture corrections in sanitized tracked documentation. This was an intermediate local build; release packaging happens at 11.97.

## 11.97 / browser 0.75.61 — shared long initial text support

Move the safe large-value initialization behavior into Form::control for EDIT classes. Convert text once; select deferred loading only above 32,767 UTF-16 units, with a cheap UTF-8-length precheck. Treat the threshold as application policy, not a Windows API maximum. Preserve ordinary short-field CreateEx text/notifications, all non-edit classes, control identity, font/styles, logical geometry, callback registration and original interactive typing limits. Throw on creation or complete text assignment failure; retain the existing scanner workaround.

Add a 653-check owned UI fixture: both themes, editable/read-only, single/multiline, empty and boundary sizes through 2 MiB, UTF-8/UTF-16 length differences, literal ampersands/braces/percent signs, Unicode, CRLF and simulated DPI 96/144/192. Prove the frozen 11.96 helper fails check 53 after 52 passing records; retain the 647-check initial actor and append six CRLF checks in the final fixture. Keep non-edit captions unchanged and verify callback/control-ID routing without real authentication or user data.

Repeat six native suites (973), completion language/address UI, new form UI and twelve File Info mode/theme cases (3,330 combined UI), plus actual native messaging host (48): **4,351** current focused checks. The 124 File Info checks exercise warm, waiting-ready/cancel, media-warm/waiting-ready and retry in both themes, with zero real network downloads/wire requests. Retain the wrapper's initial missing-theme refusal separately. Repeat 76 browser fixtures and 35 isolated installer lifecycle checks. All five native programs are 11.97.0.0; 447 source pins, 42 Core objects and actor/product closures are verified.

## Build and distribution

Advance native Version.hpp and both browser manifests for each functional increment. Register pure CompletionTextTests in the backend registry and both new UI tests as explicit Windows-subsystem targets with wWinMainCRTStartup. No default unattended UI execution is added. Browser runtime scripts, capture rules, permissions and site behavior are unchanged since 11.94.

Build a fresh production 11.97 installer with current five native binaries and matching browser manifests. Reuse the unchanged automation type library, licensed media helpers and verified network runtime from the prior package, recording their payload hashes. Use hard links/junctions for development staging instead of duplicating large media helpers. Add a separate browser ZIP, this changelog, and SHA256SUMS.txt to the release. Update README, native/browser notes and all five architecture/execution documents with the current release boundary. Publish source to main and tag v11.97.

## Validation boundaries and remaining gaps

Current focused results do not replace full backend, all saved-reference UI, installed browser/media, physical DPI/accessibility or fresh IDM timing. The normal installed app remains unchanged. Owned UI tests and isolated installer registration are not proof of installed end-to-end behavior. Desktop access errors prevent the fresh IDM launch; no speed parity claim is made. Recovery authority/retirement and broader parity work remain open. No temporary cleanup success or complete-project status is claimed. Prior evidence records keep their historical uninstalled/unreleased status; those fields describe the original candidate runs.

## Changed-file inventory

Line counts are the pre-commit diff against v11.94; newly added files are listed separately. This document itself is also new. No generated native objects, installers, private profiles or media helpers enter the source commit.

| File | Added | Removed |
| --- | ---: | ---: |
| `CHANGELOG.md` | 18 | 0 |
| `README.md` | 1 | 1 |
| `browser/README.md` | 5 | 1 |
| `browser/chromium/manifest.json` | 1 | 1 |
| `browser/firefox/manifest.json` | 1 | 1 |
| `docs/architecture.md` | 6 | 1 |
| `docs/file-info-pending-admission-architecture.md` | 6 | 1 |
| `docs/idm-parity-architecture-plan.md` | 6 | 1 |
| `docs/idm-parity-execution-plan-20261107.md` | 6 | 1 |
| `docs/next-major-release.md` | 6 | 1 |
| `native/App.cpp` | 30 | 32 |
| `native/CompletionSettingsTaskTests.cpp` | 11 | 11 |
| `native/Localization.hpp` | 13 | 0 |
| `native/README.md` | 15 | 0 |
| `native/Ui.hpp` | 6 | 1 |
| `native/Version.hpp` | 3 | 3 |
| `native/backend-tests.json` | 4 | 0 |
| `native/build.ps1` | 3 | 2 |
| `docs/completion-language-11.96.md` | new | — |
| `docs/form-text-11.97.md` | new | — |
| `docs/release-v11.97.md` | new | — |
| `docs/validation/completion-long-diagnostic-11.96/results.json` | new | — |
| `docs/validation/form-text-11.97/results.json` | new | — |
| `docs/validation/release-11.97/assets.json` | new | — |
| `docs/validation/release-11.97/browser-checks.json` | new | — |
| `docs/validation/release-11.97/installer-compile.log` | new | — |
| `docs/validation/release-11.97/installer-install.log` | new | — |
| `docs/validation/release-11.97/installer-repair.log` | new | — |
| `docs/validation/release-11.97/installer-results.json` | new | — |
| `docs/validation/release-11.97/installer-uninstall.log` | new | — |
| `docs/validation/release-11.97/media-receipt-errors.log` | new | — |
| `docs/validation/release-11.97/package.json` | new | — |
| `docs/validation/release-11.97/post-auto-capture.log` | new | — |
| `docs/validation/release-11.97/post-context.log` | new | — |
| `native/CompletionLanguageUiTests.cpp` | new | — |
| `native/CompletionText.hpp` | new | — |
| `native/CompletionTextTests.cpp` | new | — |
| `native/FormInitialTextUiTests.cpp` | new | — |

See [11.97 release notes](release-v11.97.md), [11.97 implementation](form-text-11.97.md), and [11.95/11.96 retained qualification](completion-language-11.96.md) for exact scope and evidence links.
