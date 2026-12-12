# Native toolbar tooltips on demand — 11.0

December 9, 2026. Native **11.0**, both extension source manifests **0.74.64**. All five native programs build with resource tuple 11.0.0.0 and display version 11.0. This rolls 10.99 to 11.0 while keeping each part at two digits or fewer. Built and uninstalled; no installer, publication, browser activation or paired IDM acceptance.

## Runtime behavior

Toolbar rebuilding no longer asks Windows for a tooltip before one is needed. The first TB_GETTOOLTIPS request creates a native popup and measured about 10–11 ms in the retained [10.99 attribution](appearance-startup-attribution-10.99.md). Its cost was mostly the getter/creation operation; setting its theme was about 0.3 ms.

ToolbarTooltipUi.hpp keeps a borrowed tooltip HWND with a window-owned property tying it to the toolbar. On a real TBN_GETINFOTIPW request, prepareToolbarTooltip obtains the current native tooltip and applies the existing theme before display. Repeated callbacks reuse that theme. Real requests still query the current native handle, detecting a replacement even while an older HWND remains alive. Text always comes from the acknowledged UI language.

Appearance and system-color changes refresh an existing owned tooltip without forcing creation. Destroyed/reused handles, unrelated control classes and another thread's windows are refused. A reentrant theme callback can supply text without recursively requesting another tooltip. Native controls retain ownership of their windows and fonts. The helper adds no idle timer or background worker.

Read-only information-tip requests remain available during an appearance save. They use the acknowledged UI locale and native controls without acquiring Manager. Conflicting appearance mutations keep their existing guard.

## Qualification

**899 focused current native assertions pass:** 396 tooltip assertions across four language/theme cases, 44 image-list checks, 36 appearance-repaint checks, 322 appearance-command checks, 45 tray checks, 29 Close-to-tray checks and 27 Exit/layout checks. The frozen reference contributes **284** separate assertions. Eight browser receipt cases, three diagnostic-generator admission tests and the build-script syntax check pass. This is a targeted suite, not a full backend regression run.

The cases request English and Spanish with light and dark settings. Startup and empty/hidden/restored toolbar appearances make zero tooltip requests. Enumeration of already-existing native windows independently finds no toolbar tooltip after construction; first use creates exactly one.

The final first-display test does **not** fetch text before activation. A subclass checks colors at the very first native SWP_SHOWWINDOW request; later requests cannot overwrite that observation. Native tracking activation obtains its caption through the actual toolbar callback. Across first/repeat use, theme/system-color changes, language changes, and small/icons-only, medium/text-only and large/icons-and-text modes, all **32** current client captures match 10.99 in text, colors, DPI, dimensions and BGR pixels.

Additional cases verify accessible first-button names, callback return while a real writer holds Manager and an accepted appearance task is pending, bounded buffers, reentrancy, a live replacement tooltip, destruction and an unrelated substituted HWND. The font-order fixture confirms that eager creation before a Tahoma-to-bold-Consolas change and lazy creation after it yield the same native tooltip font in light/dark modes at the observed 120 DPI. Its owned fonts and windows are cleaned up.

These are owned native callbacks, tracking activation and client rendering. Physical mouse/keyboard navigation, a screen reader, OS high-contrast switching, multiple monitors and external skins remain separate live gates. This does not establish installed or IDM visual equivalence.

## Startup measurements

Both builds finish before timing. Two independently ordered, balanced sixteen-run cohorts compare the same category-window fixture with frozen 10.99 and current 11.0. The second begins with the new variant. Both use matched Od compilation, private empty catalogs and shared assets/tools. No cl/link process is observed at either cohort's boundaries.

| Own hidden MainWindow construction | 10.99 median | 11.0 median |
| --- | ---: | ---: |
| First sixteen-run cohort | 337.61 ms | 300.57 ms |
| Reverse-order sixteen-run cohort | 311.20 ms | 288.15 ms |
| All thirty-two runs | 326.54 ms | 291.87 ms |

Combined process-wall medians are **521.38 / 492.24 ms**. This includes fixture setup, assertions, image rebuilding, cleanup and exit. It is not normal installed startup, input-to-paint, download finishing or measurement of every system worker after exit.

Samples overlap, and one current construction sample reaches 487 ms. Both cohorts favor the new median; they do not prove every-sample non-regression, an exclusive cause for the entire median difference, universal zero delay or IDM speed parity. All twenty native category/queue rasters remain identical. Every timing row, including slower samples, is retained.

The tooltip's first-use work remains. Callback/render fixtures retain firstUseMs, including creation, assertions, tracking and raster capture. Current cases also exercise empty/hidden appearances before first use, so these are diagnostics rather than a matched physical-hover latency ranking. Moving creation to actual use is not reported as eliminating the operation or finishing background IO faster.

## Build and source admission

All **394** production input pins, **42** core objects, resources, seven current GUI actors, the font actor and five product hashes verify. Transfer, DashManifest and Bridge recompile for the version update. Five previous native outputs and **91** installed file pins are unchanged. Source extension manifests change by version alone; JavaScript and permissions are unchanged.

The reference uses App.cpp, MainFeatures.hpp, ToolbarUi.hpp and Version.hpp restored into an isolated generated folder and verified against prior 10.99 pins, with that cohort's core objects/resources. A read-only native Version preinclude handles pragma-once in unchanged dependent headers; frozen macros replace it before App compilation, and a static assertion enforces 10.99. Production sources are never restored or overwritten for the comparison.

[Sanitized qualification and full samples](validation/lazy-toolbar-tooltip-11.0/results.json) retain hashes, cases and explicit remaining gates. Duplicate pixel buffers appear once in rasterDataBySha256. rasterRef/rastersRef use SHA-256 of compact canonical JSON, preserving every sample and exact pixels without repeating large arrays.

No FFmpeg or runtime tree is copied. Products/objects reside in the ignored native/out-lazy-toolbar-tooltip-11.0 root. Assets/tools are junctions; core objects are reused by verified hash. D: uses 128 KiB NTFS allocation units, so the previous normal-compression result is not a space-saving option here. No previously rejected cleanup target is retried. A separate attempt to remove exactly nine new, reviewed finished UI compiler objects (713.74 MiB) was rejected by automatic approval review with "blocked by policy" and no more specific reason. The process never started, zero files were deleted and all nine remain intact. No alternative deletion mechanism was attempted; the programs, sources, resources and shared core remain verified.

## Repeating the owned UI checks

From a configured native development environment, build the opt-in Windows fixture. OutputRoot must be absolute. Choose a fresh results folder for every invocation. These commands omit the full Test switch and its optional FFmpeg staging:

```powershell
$tooltipBuild = Join-Path (Get-Location).Path 'native\out-tooltip-check'
.\native\build.ps1 -BackendTestsOnly -BackendTestNames ToolbarTooltipUiTests -OmitDebugSymbols -OutputRoot $tooltipBuild
& "$tooltipBuild\release-native\Udm.ToolbarTooltipUiTests.exe" "$tooltipBuild\light-en" light en
```

Use dark en, dark es and light es with distinct fresh folders for the other cases. The fixture uses tracked source/native resources and needs no ignored reference JSON. This qualification reused matching core objects rather than running the full build script from scratch. The attribution generator also recognizes the new cached-refresh path conservatively.

## Next execution order

1. Measure icon selection/loading and the actual Shell request separately for the retained 74.6 ms cold updateTray sample. Preserve registration recovery and Close-to-tray safety. Do not introduce pacing or call deferred work an IO improvement.
2. Inspect native font binding, shell-language and layout calls. Source/raster caches already exist. First WIC activation may move between PNG decoding and scaling; preserve metrics, fonts, command state, labels and borrowed handles when reducing work.
3. Rebind the final-writeback observer to 11.0 App/core/resource inputs before new current-source captures. The old elevated worker has expired. Full version-5/system-worker attribution and sequential/split finishing gates remain open.
4. Continue OriginalResponse/manual/legacy/protocol-one and remaining automatic-replacement paths, then installed browser/video, exact size, complete media and actual IDM comparisons. This startup change does not close those gates.
5. Package/install only for the requested milestone, preserving the catalog and verifying browser activation and Explorer registration. A source manifest bump does not activate an installed extension.
