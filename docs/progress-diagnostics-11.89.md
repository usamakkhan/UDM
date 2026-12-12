# 11.89: scanner-result and media-phase presentation

Native candidate **11.89**, Chromium/Firefox source manifests **0.75.53**. The five native programs are built. Extension runtime code and permissions are unchanged. This candidate has not been installed or packaged as an installer.

## Implementation

`ProgressValueText.hpp` now translates seven known scanner statuses and fourteen fixed media phases at the Information display boundary. An absent or malformed scan result has a localized no-scan description. Twenty-two resources cover these fields in English and Spanish.

English scanner output still delegates to the existing scanner summary, and English media phases remain byte-compatible with producer text. Spanish translates only exact recognized canonical values. External engine messages, unfamiliar status names and parameterized retry diagnostics remain literal, including braces, percent signs, ampersands and Unicode. Long diagnostic messages bypass template formatting and remain untruncated by the helper.

The stored scanner status, message and exit code are unchanged. When scanner evidence exists, completion permission continues to use the raw Finished status and zero exit code; a localized or imported Finalizado string cannot grant permission. No scanner adapter, transfer scheduling, network requests, persistence rules or timing algorithm changes.

The previous value fixture has one intentional Spanish expected-prefix update, from Finished to Finalizado. Its English golden output and assertion names/outcomes remain unchanged.

## Validation

**2,497 targeted assertions pass**: 1,273 across eight native suites, 1,176 across six native UI fixtures and 48 native-host checks. The new diagnostic helper passes 94 checks for known/unknown statuses, exit-code gating, malformed and absent evidence, all fixed phases, literal dynamic diagnostics, immutable records and a two-MiB engine message.

The new actual-control fixture passes 69 checks across English/Spanish and 96/144/192 simulated DPI. It reads the Information control for Finished, Attention and custom results, absent evidence and a parameterized phase; verifies unchanged completion eligibility, window identity/geometry and catalog bytes/timestamp. These are isolated owned controls and synthetic records, not an installed scanner or physical-monitor check.

The existing value/caption/menu/status/reference UI fixtures pass 111/469/88/26/413, with assertion names/outcomes matched to 11.88. Reference timer measurements are retained separately and do not establish a speed comparison. The native localization suite passes 767 checks. The full backend registry has not been rerun.

All five programs report **11.89.0.0**. Verification binds 444 production source pins, 42 Core objects, product/test input closures and hashes, previous outputs, the saved reference metadata and 91 unchanged installed files. [Sanitized validation records](validation/progress-diagnostics-11.89/results.json) contain the build and check records.

## Live comparison and remaining work

Desktop-control initialization was retried through the supported @oai/sky interface and failed before returning any windows: failed to write kernel assets; path not found (OS error 3). No desktop input or installed IDM comparison occurred. Administrator approval was not requested for a session that could not initialize.

Remaining work includes live HLS/DASH recording, segment-wait and period-transition phase labels; wider dialog/help/configuration localization; deliberate treatment of parameterized producer diagnostics; installed extension/media acceptance and matched IDM completion measurements including background work. This change does not establish complete visual or behavioral parity. No media helpers were copied and no temporary files were manually deleted in this candidate.
