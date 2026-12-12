# Fresh captured formats without discarding ready choices — UDM 10.72

Native **10.72**; Chromium and Firefox source packages **0.74.36**. This increment changes the browser content bundles. Native binaries advance with the paired version policy; their transfer algorithms are unchanged from 10.71.

## Cause and implementation

A prepared catalog remains reusable for 90 seconds. Previously `capturedSourceReady` ignored a fresh capture when a prepared catalog or visible choices already existed. A newly observed quality could therefore remain absent until manual Refresh or cache expiry. A capture arriving during an initial lookup could also be consumed without a follow-up once that lookup produced any rows.

Allow one capture-driven refresh per player scope, including a completed prepared catalog. Keep existing choices and the document/player binding while requesting fresh metadata. If the menu is closed, retain the known catalog plus a scoped refresh intent; background preparation or the next opening consumes that intent. An opening during the held background request can show the known rows immediately. A capture during initial preparation schedules a follow-up even when the first result contains rows.

The new response still uses the existing catalog revision, pressed-pointer deferral, keyboard focus and selected-key checks. Repeated notifications cannot create a lookup loop. Navigation, encrypted media, disabled integration and source identity checks remain in place. Metadata refresh does not submit a download. The generic-site refresh retains its `site-formats` request identity; YouTube uses the identity-bound `formats` route.

## Qualification status

The frozen source reproduces the ignored prepared-list notification and lost in-flight refresh. **68 current browser workflow checks, 12 frozen controls, 62 readiness/context checks and 28 native HTTP identity assertions pass.** The controlled matrix covers both bundles, YouTube and generic blob players, open cached menus and capture during background preparation. All five native programs build and report 10.72; 317 native-build inputs and 42 linked core objects match their build records. Nine protected installed files remain unchanged.

The [sanitized results](validation/capture-catalog-refresh-10.72/results.json) distinguish each scope. Final browser source hashes are pinned independently after interpreted-script refinements; those scripts are not embedded by the native linker. These are private headless Chrome pages with mocked extension APIs, exercising both JavaScript bundles; they do not establish installed Chrome/Firefox activation, a live public-video download or an IDM timing result. The eight-format 512×340 screenshot was also inspected.

The older `video-menu.browser.cjs` fixture originally expected Download all in the options menu, where frozen and current source both hide it. Its corrected flow checks the options controls, returns to the format menu for the eight-format viewport check, and requests Refresh explicitly between independent mocked catalogs. Refreshing metadata retains an earlier partial-handoff warning because it cannot prove whether an uncertain handoff was accepted. The ten existing geometry, bulk, error, pointer, focus and chooser cases remain covered. The original fixture and unsuccessful runs are preserved in private evidence.

No installer or installation belongs to this increment. The separate Windows writeback delay and broader installed IDM parity remain open.
