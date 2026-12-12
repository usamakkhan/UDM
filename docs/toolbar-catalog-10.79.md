# Owned toolbar skin discovery — 10.79

## Problem and resulting behavior

`fillToolbarMenu` previously enumerated both toolbar folders and parsed every discovered `.tbi` descriptor on the UI thread each time the menu opened. A slow folder or descriptor could delay both the right-click toolbar popup and View → Toolbar. The builder now uses acknowledged UI settings and the last completed read-only catalog. It does not enumerate folders, inspect files or acquire the download model.

`ToolbarCatalogTask` owns folder paths, saved path and fallback name by value. It scans and reads descriptor names on its worker, with no manager, window or menu capture. Startup warms the catalog; each subsequent menu opening requests a refresh without waiting for it. A completed refresh updates the cache, not an already displayed command mapping. Discovered changes appear on the next opening. This bounded stale-view behavior is explicit: the first cold popup can show a disabled loading row while its static commands and any saved skin remain available. A successful empty snapshot does not keep showing a loading row on every refresh.

## Identity, failure and lifecycle

The visible numeric skin IDs map to the same captured paths until that menu is rebuilt. Cache publication never rewrites `toolbarSkins`. Custom names remain data and native-menu ampersands are escaped. The existing 64-entry bound, sorted path order, repeated-folder deduplication, malformed descriptor filename fallback and saved-path overflow policy are retained. Discovery reads only bounded descriptor metadata; it does not load/decode skin images or accept a preference change.

A failure preserves the last usable entries and presents a disabled retry diagnostic. A later opening retries. Worker creation failure also leaves the static menu usable. The new loading/retry rows have original English/Spanish resources; existing static toolbar captions are still pending migration.

Cancellation stops between directory entries and descriptor admissions and suppresses partial publication. It cannot interrupt an individual Windows filesystem operation already in progress. Hiding to the tray remains immediate and leaves discovery running. Real exit cancels discovery and defers asynchronously until its acknowledgement, rather than joining a blocked read on the UI thread. The close intent prevents another discovery from starting in that interval. Final window destruction joins the worker before its signal owners retire.

## Qualification

All five native programs build. **4,695 assertions pass: 18 catalog-worker, 27 retained tray-worker, 405 resource/settings and 4,245 production UI checks.** [Tracked evidence](validation/toolbar-catalog-10.79/results.json) records the individual checks and final fingerprints. All 330 declared source inputs, 42 core objects, five products and four test actors' actual quoted include closures are verified; the final UI actor also matches every declared input. Nine installed-file hashes and four retained browser/test pins remain unchanged. Product version tuples are 10,79,0,0. These controlled results do not establish installed behavior or IDM timing.

The worker controls cover owned inputs after caller mutation, blocked discovery, duplicate rejection, cancellation at descriptor admission, partial-result refusal, failure/retry, literal names, Unicode fallback, read-only bytes, the existing directory oracle through its 64-row bound, notification failure and repeated cleanup. The production UI fixture calls the shared native menu builder/controller and additionally exercises construction under simultaneous model/filesystem holds, frozen displayed IDs, next-opening publication, retry, immediate hide-to-tray with a held read and deferred real window close.

## Build boundaries and next work

Native **10.79**, both extension source manifests **0.74.43**. Browser JavaScript remains the qualified 10.72/0.74.36 content. Shared tools/assets remain junctions; no FFmpeg copy, download-body workload, installer, installation, browser activation, Git publication or new personal-browser/IDM timing is included.

This removes menu-discovery work from the UI thread; it does not newly qualify image loading at initial custom-skin rendering, every toolbar action, interactive popup paint timing, or the installed shell. Full toolbar/header caption and dialog migration, finishing attribution, File Info exact-size/media acceptance and paired IDM performance remain in the [ordered backlog](parity-current-10.69.md).
