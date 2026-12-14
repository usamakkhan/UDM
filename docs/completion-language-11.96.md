# Completion dialog language and long-diagnostic handling — 11.96

Current native candidate **11.96**, Chromium/Firefox source manifests **0.75.60**. All five native programs build as 11.96.0.0. This is local development after the published 11.94 release; no installer, installation, commit, push or release is included in this increment.

## User-visible changes

The completion dialog now uses explicit English/Spanish resources for its title, Open/Open with/Open folder/Close actions, suppression checkbox, address availability, saved-path label, downloaded/final-size summary, byte unit and scanner heading. An already-open dialog follows acknowledged display-language changes through its existing pulse. It retains its native controls rather than rebuilding the window.

English numeric formatting preserves the reference's integer hundredths and full exact byte count. Completed input-track totals and final output size remain distinct when they differ; unknown final size retains its prior display rule. This changes completion presentation, not download requests, pre-Start size qualification, verification, scanner eligibility or transfer behavior.

Filenames, paths, source addresses, unknown scanner states and external scanner messages remain literal. Structured known scanner states use the existing presentation resources. Captured scanner inputs are immutable; relabeling does not reacquire the model or reread the catalog. Initial captions are created in their selected language once, and unchanged pulses skip relabeling. The existing pulse still performs its original advisory target synchronization with try_lock.

## Long scanner message failure and fix

The initial **11.95 / browser 0.75.59** language candidate built all five programs and passed 973 native assertions, but failed GUI qualification. Two native UI attempts terminated without a final report when opening the scanner case; a direct rerun recorded **0xc0000409**. The second fixture added a bounded wait before accessing a newly admitted dialog, yet still stopped during the scanner window's creation. Both failed actors and their source/input hashes are retained.

A separate hidden, owned Win32 probe isolated the operation on this PC: passing **65,590 initial characters** to CreateWindowExW for the read-only multiline edit returned no control, while creating an empty edit then calling SetWindowTextW succeeded and retained all 65,590 characters. This is an observed API result on this machine, not a claimed universal maximum. UDM's generic control helper throws when creation fails; the observed GUI termination occurred on that construction path.

**11.96** creates the scanner edit empty and then loads its complete diagnostic through the normal text-setting operation. The same layout, styles and language cache remain. The full native UI scenario now passes with more than 65,000 message characters, in both themes and all tested scales. No text truncation, new scan, network request or file read is introduced. Microsoft documents that the edit typing limit does not restrict text placed through [WM_SETTEXT](https://learn.microsoft.com/en-us/windows/win32/controls/em-setlimittext).

The 11.95 build is retained as an unpromoted milestone, including its failed UI acceptance. The additional functional fix advances both versions instead of silently replacing that build.

## Validation

**3,574 targeted checks pass**:

| Suite | Checks |
| --- | ---: |
| CompletionTextTests | 50 |
| UiTextFormatTests | 50 |
| LocalizationTaskTests | 793 |
| CompletionAddressReaderTests | 16 |
| CompletionReadinessTaskTests | 47 |
| CompletionSettingsTaskTests | 17 |
| CompletionLanguageUiTests | 2536 |
| CompletionAddressUiTests | 17 |
| Actual native messaging host | 48 |

The new UI suite covers ten synthetic dialog scenarios across light/dark themes, 96/144/192 simulated DPI, and repeated Spanish/English/Spanish transitions. It checks exact summary values, literal Unicode paths/URLs/diagnostics, retained HWNDs and rectangles, Close focus, checkbox selection, caption fit, unchanged complete job records and unchanged catalog bytes/modification time. The Spanish suppression checkbox persists its original canonical preference; translated Open reaches the original command once through a stub launcher. No user file is actually launched.

The existing address UI suite passes all 17 assertions: protected metadata can remain blocked while completion paints, the main list stays hidden, Close returns without joining that read, and its owned wake updates the same field or reports unavailable data. All six native assertion sequences match their 11.95 passing runs.

The suppression-task fixture initially failed after six checks because it reopened a catalog while its original Manager still held the writer lease. It now stops/destroys the first owner and rebinds its fixture pointer before opening the saved catalog; the original reopened-value assertion and every prior passing record remain. Its corrected 17 checks pass. The production writer lock is unchanged.

A frozen 11.94 App source, original Core/resource and current resource headers fails the third language assertion: the open completion does not acquire its Spanish title while the model is held. The first two passing records and the third assertion's name match the current passing UI sequence. Later fixture-only admission/failure diagnostics are recorded separately; this is not a full historical application rebuild.

Qualification verifies **447 source pins, 42 Core objects**, current test/product input and artifact hashes, prior artifacts, all five 11.96.0.0 resources and **91 unchanged installed files**. Only the version-dependent Transfer, DashManifest and Bridge Core units rebuild between 11.95 and 11.96. Browser runtime scripts and permissions are unchanged; the two source manifests advance together.

[Complete sanitized qualification, retained failures and API probe](validation/completion-long-diagnostic-11.96/results.json). Eighteen native synthetic renders were generated and retained locally; three representative renders were visually inspected. Their full destination fields include a development-profile path, so the raw PNGs are not copied into tracked documentation.

## Repeating the focused tests

The native builder registers CompletionTextTests and accepts CompletionLanguageUiTests as an explicit UI target with the Windows subsystem/entry point. From PowerShell, build with:

```powershell
./native/build.ps1 -BackendTestsOnly -BackendTestNames @('CompletionTextTests','CompletionLanguageUiTests') -OmitDebugSymbols -UseInstalledToolchain -OutputRoot C:\UDM-Fixture-Build
```

Run each resulting executable with a different, nonexistent output directory. CompletionLanguageUiTests uses a private synthetic catalog and a stub launcher, creates its own native windows, and needs an available Windows desktop. Its captured outputs are test artifacts, not a browser/video acceptance run. The qualification record also binds the exact locally compiled actors and their dependencies.

## Reference and remaining work

The installed IDM executable still hashes to **03cc62e9adb77a380f9dc12f67ccaaee5106f12844aa73ce32c914ddd16d607c**, matching the saved completion resource metadata (dialog 286, 303 × 132 dialog units). Window discovery now works, but the attempted IDM launch returned **GetCursorPos: Access is denied (0x80070005)**; the recheck returned no IDM window. No live IDM interaction or matched timing occurred. The full saved-reference completion suite and full backend registry were not rerun.

Installed UDM remains **8.68** and unchanged; this build has not been installed or its browser manifests activated. Physical DPI/accessibility, wider dialogs/help/browser localization, installed media acceptance, full completion/background-work speed parity and durable restart acceptance/root/retirement authority remain open. Source presence, saved reference identity and these isolated tests do not establish whole-app IDM parity. No media helper was copied and no temporary file deletion is claimed.
