# 11.84: saved toolbar images outside main-window opening

Native candidate **11.84**, Chromium/Firefox source manifests **0.75.48**. The browser manifests advance with the app; extension runtime code and permissions are unchanged. No installer or installation is included.

## Opening-path change

The 11.83 reference audit found a synchronous full saved-skin load in `MainWindow::loadToolbarImages` whenever an acknowledged appearance result was unavailable. Initial main-window construction could therefore wait for skin metadata and bitmap files before supplying its toolbar.

`ToolbarSkinReadTask` now owns the selected path, an asynchronous bounded loader and an immutable decoded result. It borrows no Manager, Job or Windows control. The main window uses its existing built-in icons while that read is pending. Its owned maintenance wake consumes the result without needing a main timer tick, then updates the toolbar using the already displayed appearance preferences. Directory/catalog discovery remains a separate background metadata reader; this does not promise exactly one filesystem access across all toolbar work.

Decoded source pixels are reused for the selected skin across repaint and layout work. Rasterization uses the current DPI and size, rather than the values when the read began. GDI image-list creation and raster work remain on the UI thread. Adoption waits while a menu, move/size loop, relevant appearance operation or modal presentation is active. Command identity, order and enabled state are retained.

## Selection, errors and lifetime

One passive full-skin read is pending at a time. A changed selection cancels adoption of the older result and queues the latest path. An explicit acknowledged selection or Reload result takes priority, including Reload of the same path. Missing or invalid skins retain usable built-in icons; the error is cached until a path change or explicit Reload, avoiding repeat reads on repaint. Selected preferences are not erased.

The new A-to-B-to-A test found that cancellation after a worker had completed could still leave an unconsumed old reply eligible for adoption. `take()` now rechecks the sticky cancellation flag before exposing pixels. The same unchanged native and actual-main-window test cases fail against the initial 11.84 header, then pass after this correction. These are intra-candidate regressions caught during development, not a frozen 11.83 product comparison.

Exit requests cancellation and returns to message dispatch while the read finishes; its owned completion posts a normal close continuation. It does not destroy the frame inside the polling function. Cancellation suppresses adoption but does not forcibly interrupt a filesystem call. A slow or unavailable filesystem can still postpone final shutdown, while the window remains responsive. No persistent cache format, catalog save, download admission or transfer request is added by this reader.

## Validation and build

**358 targeted assertions pass**: 98 across four native suites, 212 across two actual native UI fixtures and 48 actual native-host checks. The new reader suite passes 16 checks. The new main-window fixture passes 55 across ready, obsolete selection, completed A-to-B-to-A selection, DPI, failure/Reload and Exit cases. It deliberately holds the reader, verifies usable and paintable fallback controls, checks exact decoded pixels and command preservation, and delivers owned results without the normal timer. Existing toolbar settings UI passes 157 checks; image-cache, catalog-reader and appearance-task suites pass 33, 18 and 31.

All five programs build at **11.84.0.0**. Qualification verifies 439 production pins, 42 Core objects, test/product input closures, previous build artifacts, both browser manifests and 91 unchanged installed files. Both captured failure actors retain their unchanged test sources and the pre-correction header. The full backend registry was not rerun.

Compilation temporarily reduced C: below the 256 MiB reserve. The runner refused to launch the next UI test or product link; it did not report a product-test failure. Compressing the completed UI object restored space with identical SHA-256 and timestamp, and the same test executable was resumed. Twenty older generated outputs were also compressed with bytes and timestamps preserved, recovering approximately 191 MiB. No manual temporary-file deletion or media-helper copy occurred.

[Sanitized validation record](validation/toolbar-skin-read-11.84/results.json). These are owned scheduling and native-control fixtures, not installed startup timing, browser acceptance or paired IDM performance. The installed app and extension are unchanged.

## Next work

Measure installed cold main-window opening and first usable paint, attributing remaining raster, tray, font and filesystem work separately. Repeat paired IDM observations under a qualified desktop connection before claiming a speed improvement. Continue complete localization workflows and installed-browser File Info size/request/finishing acceptance from the [11.83 reference audit](reference-ui-audit-11.83.md). The historical 103-ID inventory remains pinned to its audit source snapshot; this change does not requalify its other rows or establish full IDM parity.
