# File Info selector identities and language — 12.1

UDM **12.1**, Chromium/Firefox integration **0.75.65**. Included in the release after 11.97 alongside the previously local 11.98, 11.99 and 12.0 work. See the [complete release changelog](changelog-11.97-to-12.1.md).

## Captured metadata and canonical identities

FileInfoInitialView now captures recognized default queue roles and built-in category override identities from the same protected catalog observation as its existing labels. Only Download and Synchronization roles are recognized. Unknown roles do not gain default-queue meaning through an English name. Built-in overrides are deduplicated and bounded by the seven recognized category keys; other custom category keys already identify literal values. Rendering-cache equality includes both added fields, so an override-only or role-only change invalidates the observation.

FileInfoSelectorText reuses the main shell's explicit category/queue language resources and collision rules. Built-in labels translate, custom names remain literal, and a custom name colliding with a translated default gains a display suffix. A custom Archives override stays Archives instead of becoming Compressed. Legacy manually constructed observations without role metadata do not guess a default queue role. English queues retain captured aliases.

The extra metadata is private in-process render data. It does not change receipt fingerprints, serialized jobs, queue keys, admission protocol, download destinations, transfer authority or stored identity. Category edits refresh their override set from the existing saved-category result, avoiding a second catalog read.

## Existing controls and open dropdowns

The ready form remembers the applied category and queue locale independently. Closed lists rebuild only after a language change; the selected canonical category index or queue name, no-selection state and native top row are retained. Existing HWND, styles and Windows comparison locale remain intact. The category path caption uses the resulting display name. The advanced queue starts with labels for the current language rather than first creating English rows.

QueueCombo::relabelQueues refuses editable controls and open dropdowns. The File Info pulse also defers category and queue relabeling while a dropdown is open. Applied locale is acknowledged only after the relevant closed control updates. This preserves an active dropdown across changes and naturally adopts the latest language after it closes. Editable destination text is outside this rebuilding path. These are source-level guarantees; the focused control fixture does not claim a complete installed open-popup workflow test.

The disabled loading category uses the prepared immutable observation, including custom overrides. Its callback is cleared before loading controls are destroyed and replaced. Relabeling uses cached metadata; it neither waits for a model lock nor starts media inspection, HTTP requests, transfer preparation or persistence.

## Build corrections and validation scope

The first application compile rejected a newly added display-language argument because the function already had a Windows comparison-locale local variable with the same name. The argument is now displayLocale; the native comparison locale remains separate. This was caught before packaging. The new owned-control fixture also needed the standard MFC-first include order; that test-only compilation correction is retained in the private build logs. No failed compilation is counted as a passing result.

The prior status fixture also assumed every selector display string remained English. Its fixed-list checks now preserve selected index/canonical queue identity while editable text stays literal. A subsequent simulated-DPI run failed one native control-geometry assertion; a diagnostic-only fixture revision then passed the complete cohort without a production geometry change. The earlier failure is retained and its exact cause is not established. Physical DPI and broader layout acceptance remain open.

FileInfoSelectorTextTests checks literal/custom categories, translated collisions, explicit queue roles, legacy no-role fallback, immutable canonical identities and metadata-only cache invalidation. FileInfoSelectorUiTests exercises actual fixed and editable Win32 queue controls and category lists in both theme modes, including twenty repeated language changes, no selection, retained control identity and refusing editable drafts. Existing initial/binding/category tasks, size/caption/localization helpers, loading behavior, the 32-case status UI cohort and construction cohort are repeated against the release sources.

[Current sanitized qualification](validation/file-info-selectors-12.1/results.json). The release notes provide the final counts and package record. The full backend registry, physical DPI/accessibility, installed browser/video acceptance, complete open-dropdown File Info workflow and fresh paired IDM timing remain unverified. No user application installation is performed by publishing this release.
