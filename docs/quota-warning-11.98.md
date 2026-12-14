# Responsive quota warning language — 11.98

Local native candidate **11.98**, Chromium/Firefox source manifests **0.75.62**. Published release remains **11.97 / 0.75.61**. No installer, installation or new publication accompanies this improvement.

## Observed gap and change

The actual quota warning still used hardcoded English title and text. It created an empty message label and tried to obtain quota status again during initialization. If another thread obtained the model lock after the warning notice was captured, the initial pulse skipped that read and left the message blank until a later successful pulse. This blank-initial-message dependency is established by the old source path; the frozen UI reproduction below specifically proves the separate language failure.

Construct the warning message directly from the already captured notice, in the selected language. Retain that private observation for presentation, then use later successful nonblocking model reads to update the countdown. The warning title and complete message have explicit English/Spanish resources. Existing progress quota formatting supplies the translated automatic-resumption time. The configured size retains the existing two-decimal unit formatting, and every numeric value remains unchanged.

On language changes, update the same title and message from cached presentation data before attempting the model read. A busy catalog therefore cannot block relabeling. An unchanged locale skips this preliminary refresh; text updates compare the complete displayed value before calling SetWindowText. Ordinary successful pulses retain their single status read and original close rules. OK, Cancel, native geometry, control identity, default-button behavior and non-activating presentation remain unchanged.

The cached observation is display data only. It does not extend a quota window, grant download bytes, change persistence, or decide that a wait is over. Only a successful fresh read closes a warning for no longer waiting, a changed period or disabled notices. While the model is busy the displayed countdown remains the last observed countdown; no speculative local decrement or permission is introduced. Quota accounting, one-notice-per-period ownership, settings validation and transfer code are unchanged.

## Qualification

**4,421 targeted checks pass**:

| Suite | Checks |
| --- | ---: |
| QuotaWarningTextTests | 254 |
| UiTextFormatTests | 50 |
| LocalizationTaskTests | 797 |
| ProgressValueTextTests | 76 |
| CompletionTextTests | 50 |
| CompletionSettingsTaskTests | 17 |
| QuotaWarningLanguageUiTests | 576 |
| CompletionLanguageUiTests | 2,536 |
| CompletionAddressUiTests | 17 |
| Actual native messaging host | 48 |

The new pure-text suite passes 254 checks across 1/2/168-hour periods, four configured sizes and seven remaining-time boundaries. It preserves the complete old English message, verifies the complete Spanish message/countdown, retains every input field and checks the active-locale default. The 576-check owned UI suite covers both themes, English/Spanish initial creation, 96/144/192 simulated DPI, repeated language changes while another thread holds the actual model, native text fit, unchanged handles/focus/geometry, no catalog bytes/mtime or enforcement-state mutation, one existing dialog, and closure for disabled warnings, disabled quota and expired period.

A frozen exact 11.97 App source with its original Core/resource and current headers uses the same UI fixture source. It passes five assertions, then fails the sixth: the existing warning title remains English when language changes while the model is busy. The fixed actor passes that assertion and the rest of the complete cohort. This is a targeted historical-source control, not a full reconstructed historical installer.

The existing completion-language/address fixtures pass on fresh current actors, preserving the preceding dialog work. Existing localization, format, progress-value, completion-text and completion-settings native tests pass. Actual host checks use isolated root/preferences and owned loopback HTTP, not a browser or public video.

All five native programs build as 11.98.0.0. Qualification verifies 448 production source pins, 42 Core objects, all current actor/product input and artifact hashes, the retained 11.97 products and 91 unchanged installed files. Only the version-dependent Transfer, DashManifest and Bridge Core units rebuild; there is no quota-engine Core change. Browser runtime JavaScript and permissions are unchanged, and both source manifests advance together.

[Sanitized results, exact source/artifact closures and frozen failure](validation/quota-warning-11.98/results.json).

## Repeating the focused tests

The standard native builder registers QuotaWarningTextTests in its backend registry and accepts QuotaWarningLanguageUiTests as an explicit Windows-subsystem target with the normal entry point. Build the named targets with BackendTestsOnly, BackendTestNames, OmitDebugSymbols and UseInstalledToolchain. Run each executable with one fresh output directory. The UI actor creates only its own windows and synthetic catalog; run focus-sensitive UI fixtures sequentially. No real download or authentication is necessary.

## Remaining work

No normal installation, browser activation, fresh external desktop-control attempt, live IDM comparison, physical-DPI/accessibility audit, full backend run or complete reference suite is claimed. Initial busy-model creation is improved by removing the source dependency, while the UI gate directly tests busy-model language refresh after creation. Source presence and isolated checks do not establish full IDM behavior or speed parity.

The next visible localization gap is Download File Info: its title, action buttons, pending/size/preparation states and expanded controls remain English. Bind static captions and structured states separately from literal URLs, filenames, categories, queue names and diagnostics. Preserve canonical decisions, capture identity, exact-size evidence, early File Info paint and prefetch/request ownership. Verify pending Start/Cancel/Retry and mode changes before accepting that wider workflow. Durable recovery authority and installed media/whole-runtime timing also remain open.
