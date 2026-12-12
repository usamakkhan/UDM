# Cold appearance startup attribution — 10.99

Historical 10.99 source cohort. The newer [11.0 candidate](lazy-toolbar-tooltip-11.0.md) implements on-demand toolbar tooltips; the records below retain their original scope and values.

December 9, 2026. This is diagnostic work on unchanged native **10.99** and extension source **0.74.63**. No runtime code, installation, installer, Git publication or release changes. The next functional change should advance to **11.0 / 0.74.64**; 10.100 would violate the two-digit version-part rule.

## What ran

Two source-pinned O2 fixtures each ran eight traced and eight untraced hidden MainWindow constructions, with private catalogs and shared assets/tools. The initial fixture measures seventeen appearance steps, toolbar PNG loading and native raster scaling. The detailed fixture separates image loading, tooltip retrieval/theming, button installation, native image-list binding and metrics. Both traces run only in their own process. A bounded in-memory buffer records QPC intervals; JSON is written after the measured work. Intervals are nested and must not be added across levels.

A third, small native fixture separates toolbar creation, font binding, first/repeated TB_GETTOOLTIPS, SetWindowTheme and the two tooltip color messages. It runs four light and four dark cases. All its windows and fonts are owned and cleaned up; it verifies that no owned tooltip remains after destruction.

Three generator tests verify exact transformation reversal with unchanged inputs, refusal to overwrite an existing directory and refusal of unexpected source before creating outputs. The generator derives three small diagnostic overlays from current source and checks every replacement. The first and detailed overlays contain thirty and forty-two reversible transformations respectively. The first generator source is archived under its original hash because the maintained generator later gained the finer probes. Neither the native source tree nor an installed process is instrumented.

## Results

The detailed fixture gives these medians across eight traced cases. The raw first-run sample and every other sample are retained; none was discarded.

| Actual measured step | Median |
| --- | ---: |
| Entire appearance entry | 100.38 ms |
| Toolbar rebuild | 41.85 ms |
| Main font creation/binding | 14.57 ms |
| Main layout | 13.71 ms |
| updateTray | 9.45 ms |
| Shell language updates | 8.89 ms |
| Tree scrollbar theme | 3.89 ms |
| Menu theme | 2.60 ms |
| Table theme | 2.37 ms |

The appearance median is calculated from the complete recorded intervals, rather than the sum of individual medians. The full seventeen-step table remains in the evidence.

Inside toolbar rebuild, image loading is **20.14 ms**, tooltip retrieval/theming **13.36 ms**, and button installation **8.48 ms**. Nested image loading includes about fourteen milliseconds for twelve PNG source loads and four milliseconds for thirty-six raster frames; the exact per-cohort values remain in the evidence. Native image-list additions total **1.47 ms**. Eleven individual native button-add messages total **4.42 ms**; definitions total **0.27 ms**. This does not justify attributing all toolbar time to PNG decoding or expecting a large gain from button batching alone.

### Tooltip getter, not theme reset

The isolated native reproduction separates the combined toolbar tooltip expression:

| Call | Light median | Dark median |
| --- | ---: | ---: |
| First TB_GETTOOLTIPS | 10.47 ms | 10.72 ms |
| Repeated TB_GETTOOLTIPS | 0.048 ms | 0.054 ms |
| First SetWindowTheme | 0.294 ms | 0.304 ms |
| Repeated identical SetWindowTheme | 0.253 ms | 0.255 ms |

The first native getter accounts for the large cost in this reproduction; a cache around SetWindowTheme alone would target the smaller operation. In all eight isolated cases the tooltip count changes from zero to one at the first getter and returns to zero after cleanup. The fixture records tooltip counts before/after the getter and verifies handle/thread ownership and final cleanup. It is an isolated native-control reproduction, not proof of unchanged visual rendering or notification order in the full app.

### Cold tray outlier and controls

The detailed cohort's first updateTray interval is **74.60 ms**, compared with its 9.45 ms median. It wraps the full updateTray method; it does not exclusively time Shell_NotifyIcon or establish an Explorer, storage, scheduling or filter cause. The 10.99 tray work already registers once, so this is not evidence of another duplicate ADD.

The initial fixture construction medians are **271.90 ms traced / 269.36 ms control**; detailed medians are **277.25 / 272.78 ms**. These cohorts begin with a traced case and include cold first-run effects. Do not subtract their difference as a calibrated observer overhead or claim that the probe is free. There is no installed/IDM ranking or every-case non-regression result.

## Source and artifact admission

All **393** normal production input pins, **42** core objects, **five** native outputs and **91** installed file pins remain unchanged. The three probe executables, both full-application overlay sets, their matching core/resource inputs, benchmark sources and initial archived/current generator pins verify. No normal product is rebuilt or rebound to changed source. No full regression suite is rerun: the previous 483 focused assertions remain the existing functional qualification; this work adds diagnostic runs and generator-admission checks.

The complete, sanitized record is [validation evidence](validation/appearance-startup-attribution-10.99/results.json). Its passed flag means diagnostic/source-admission qualification; performance acceptance is explicitly false.

## Execution order for the next improvement

1. **Remove the eager toolbar tooltip getter from startup**, if the native lifecycle supports it. First prove the actual notification order in an owned real toolbar. Candidate integration is ToolbarUi.hpp::toolbarNotification / TBN_GETINFOTIPW, with styling before the first tooltip becomes visible. Do not assume this ordering from the isolated getter test. Cover first hover, repeat hover, keyboard/accessibility behavior, light/dark/high-contrast and toolbar style/skin changes, caption/language changes and a pending appearance save. Avoid reading the model in a tooltip callback.
2. **Preserve tooltip lifetime and theme refresh.** Refresh an existing owned tooltip on appearance and system-color changes without forcing creation. Validate destroyed or replaced HWNDs and handle reuse; a bare cached HWND is insufficient. Keep new tooltips styled before first display and avoid touching unrelated native windows. Compare the resulting tooltip text, colors, dimensions and native rendering with the current eager path.
3. **Build 11.0 / 0.74.64 only after the runtime change.** Recompile the version-dependent core cohort and all five native products. Compare the same complete cold startup path against the frozen 10.99 cohort, retaining every sample. Measure first tooltip use separately: moving its initialization to real use must not be reported as eliminating that work or improving total background IO. No extra idle/pacing timer should conceal the cost.
4. **Then separate the cold tray API.** Time icon selection/load and the actual notification request independently before choosing a fix for the 74.6 ms sample. Preserve failed-registration recovery and Close-to-tray safety. Do not reuse the expired elevated recorder or attribute this to disk/filter work without a new admissible trace.
5. **Continue the remaining cold work.** Inspect main-font binding and layout at their actual native calls. Toolbar source/raster caches already exist. A PNG-only replacement may move initial WIC activation into toolbarFrame, which also creates a WIC factory; do not equate source-load time with avoidable decoder time. Batch button creation only after confirming its smaller measured budget and preserving layout, separators, dropdowns, localization, command state and rollback.
6. **Keep full parity gates separate.** Final writeback and all background IO, remaining special/legacy refresh paths, installed browser/video handoff, completion timing and direct IDM acceptance are still open. These startup fixtures do not close those gates.

## Development use and disk scope

The maintained sources are benchmarks/speed/appearance_startup_probe.cpp, tooltip_initialization_probe.cpp, prepare_appearance_startup_probe.py and its preparation tests. Generate the required overlay from owning source with:

```powershell
python benchmarks/speed/test_prepare_appearance_startup_probe.py
python benchmarks/speed/prepare_appearance_startup_probe.py native/out-appearance-probe/overlay
```

Compile the appearance fixture as a Windows O2 target against a matching production core/App.res cohort, adding the generated overlay and native include directories. Its arguments are a fresh result directory, light|dark and trace|control. The isolated tooltip fixture is a console target with a fresh result directory and light|dark. The retained receipts bind the exact inputs used here; generated overlay metadata is not a prerequisite for ordinary product builds.

The probes borrow the current forty-two core objects and use junctions for assets/tools; no FFmpeg or runtime tree is duplicated. The small generated overlays and outputs stay in local native/out-* roots. Those entire roots are now excluded from Git, including generated source/resource files that were not covered by the older release-native and object-file rules. No application/user data or previous rejected cleanup target is deleted.
