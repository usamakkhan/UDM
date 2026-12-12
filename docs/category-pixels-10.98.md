# Built-in category pixels — 10.98

December 9, 2026. Native **10.98**, both extension source manifests **0.74.62**. All five native programs build with verified 10.98 version resources. This is built and uninstalled; no installer, browser activation, Git publication or paired IDM result is included.

## Runtime change

MainWindow::rebuildListImages now loads the twelve default category images from generated BGRA pixel runs. This removes PNG decoding from that default UI path. The pixel data was generated with the same ATL CImage decoder previously used there; the same native CImage drawing, magenta image-list mask, category ordering and queue indicators remain.

The loader compares the small external PNG with its compiled source bytes. A changed file still uses the existing PNG decoder, preserving external artwork overrides. Missing/unreadable defaults and failed external decoding recover the built-in category artwork. Unknown missing images retain the caller's application-icon fallback. Decoding rejects malformed dimensions, run counts and coverage before allocating a bitmap, and refuses to overwrite an occupied image.

The generated header is 164,024 bytes of source. No FFmpeg, runtime tree or original PNG tree is copied. Menu-attachment and category-rebuild diagnostic markers are compiled out of normal products.

## Qualification

**895 focused native assertions pass:** 334 category pixel/override/recovery checks, 176 current native window checks, 36 appearance-repaint checks, 322 appearance-command checks and 27 Exit/layout checks. Source pixels match the original decoder, and native scaled rendering is byte-identical at 96, 120, 144, 168, 192, 240 and 288 DPI on magenta, white and dark backgrounds. All twenty installed category/queue image-list rasters match the frozen 10.97 window fixture in the requested light/dark cases. The generated header reproduces byte-for-byte.

An initial window comparison ran during compilation and is retained privately as exploratory data. The qualified comparison ran after both builds completed, with no cl/link process observed before or after the balanced alternating sequence. Individual samples remain in the evidence.

| Controlled measurement | Previous path / 10.97 fixture | Current path / 10.98 fixture |
| --- | ---: | ---: |
| Median fresh hidden MainWindow construction | 491.83 ms | 303.54 ms |
| Median live native image-list rebuild | 199.31 ms | 10.97 ms |
| Median isolated cold category source/render path | 203.04 ms | 5.90 ms |

The window fixtures use matching Od builds, shared runtime assets and private catalogs. The isolated component modes use the same current O2 executable. These measure owned native construction/render paths, not normal-product startup, visible input-to-paint, browser handoff or installed IDM speed. They do not establish every-sample or every-configuration performance parity. Custom PNG decoding remains the existing path.

All 392 production input pins, 42 core objects, current actor closures and five native output hashes verify. Transfer, DashManifest and Bridge are recompiled for the version update. Nine installed files, the five previous products and retained installed-browser input pins are unchanged. Eight browser receipt cases pass; browser JavaScript and manifest permissions are unchanged, and only the source manifest version advances.

## Regenerating the data

The generator is tools/category-image-generator.cpp. From an x64 MSVC developer environment with ATL headers, build it in an ignored scratch directory:

```powershell
New-Item -ItemType Directory -Path native/out-category-generator/generated -Force | Out-Null
cl /nologo /std:c++17 /EHsc /MT /DUNICODE /D_UNICODE /DNOMINMAX tools/category-image-generator.cpp /Fonative/out-category-generator/generator.obj /Fenative/out-category-generator/generator.exe /link gdi32.lib user32.lib ole32.lib oleaut32.lib gdiplus.lib
native/out-category-generator/generator.exe assets native/out-category-generator/generated/CategoryImageData.hpp
```

The output must be fresh. Review it against native/CategoryImageData.hpp after an asset update, then run CategoryImageTests with a fresh output directory and the assets directory. CategoryImageStartupUiTests takes a fresh output directory and `light` or `dark`. Both are opt-in native/build.ps1 backend targets; the latter retains the Windows subsystem. Changed external PNGs continue working before regeneration, but the packaged-source selection test intentionally detects stale generated data.

## Space and remaining work

Verified NTFS compression of 52 obsolete compiler objects reclaimed **701,838,216 stored bytes** (about 669 MiB) without deletion. Their bytes, identity, link count and modification time remain intact; latest protected objects/programs were excluded. Additional compression of five now-inactive UI-test objects reclaimed 336,603,750 stored bytes (about 321 MiB), with the same byte/identity checks and no executable changes. Total recorded object-storage reclamation is about 990 MiB; no files were deleted.

Tray registration and appearance startup work, installed/browser input-to-paint, final writeback and complete background-IO attribution, and paired IDM comparisons remain open. Continue those measured owners and the broader remaining feature plan; this image improvement does not close them. [Sanitized results, individual samples and hashes](validation/category-pixels-10.98/results.json).
