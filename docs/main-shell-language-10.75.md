# Main-window language binding and single-pass menu startup — 10.75

## Change

Extend the 10.74 English/Spanish resource boundary to native toolbar captions and full action infotips, all twelve column headings, category/search controls, navigation groups, built-in category labels and default queue-role labels in the navigation tree. Static menus and the full Tip of the Day workflow retain their previous translations.

This is still partial F088 completion: transfer rows/status, dynamic/context menus, other dialogs, help and the browser UI remain to migrate. Default queue labels in navigation are translated; this does not claim every queue selector or context menu is translated.

## Preserve identity and interaction

`NavigationTreeSnapshot` now carries detached queue roles and explicit custom-category identities. These fields participate in its structure key/cache comparison. Display translation never renames a catalog category, queue, project or saved filter. A renamed default queue is recognized by its role, not a name heuristic. A custom category using a hidden built-in name retains its literal text.

Role queue labels are reserved before custom labels, including when a custom queue precedes its default role in stored order. Case-insensitive ordinal collision detection produces display-only custom aliases. A custom category's literal name is retained; a colliding translated built-in category gets a built-in display suffix. English restores the existing queue alias map.

`refreshShellLanguage` updates native text in place. Toolbar text changes use `TBIF_TEXT`: no bitmap/skin read, image-list replacement, button rebuild or catalog read is introduced. Compact Spanish button captions have separate full action infotips. Column updates use `LVCF_TEXT`. Navigation captions use existing stable handles rather than deleting/rebuilding the tree. Qualification checks column widths/order, sort, toolbar state/geometry/images, tree identities/expansion, caret, filter and first-visible anchor. Native controls may adjust their valid scroll range as text lengths change.

## Avoid redundant startup work

The main-window constructor already captures preferences for Find state. It now initializes the locale from that same owned snapshot before creating controls. The first static-menu recipe records the locale it rendered. Applying the unchanged locale at the end of window creation therefore does not construct and replace an equivalent menu. A failed later menu replacement restores its prior rendered-locale marker. This removes a source-established redundant construction; no new wall-clock IDM speed claim is made.

## Qualification

All five native programs build. **1213 assertions pass: 18 shell text checks, 330 locale/resource/persistence checks, 852 production UI checks and 13 existing history/navigation regression checks.** Nine protected installed-file hashes remain unchanged. Product fingerprints, the retained initial UI failure and individual assertions are recorded in [tracked evidence](validation/main-shell-language-10.75/results.json). Pure text checks cover role ownership, custom names, localized collisions, Unicode case-insensitive comparison and navigation cache invalidation. Existing locale/resource/persistence checks run against the expanded resource set.

The owned production UI fixture switches languages with a model held before and after Save, checks actual toolbar messages/column/tree text and preserved interaction state, exercises both themes and reloads the durable catalog into a fresh window. It checks exactly one menu construction on startup, including Spanish. Existing menu, tip rotation, retry, cancellation and text-fit checks remain in the fixture.

## Toolbar popup correction

The first production UI run failed its static menu identity check. Avoiding the startup rebuild exposed a toolbar popup that was inserted later by `createToolbar`; language replacement recreated a leaf command instead. The corrected main-menu builder creates and binds a fresh root-owned toolbar popup before translating static resources. The prior root retains its old popup until replacement succeeds; failure restores the borrowed wrapper, and shutdown detaches it before root-owned destruction. Dynamic skin labels stay outside static translation. The fixture compares the static recipe while excluding dynamic popup contents and explicitly verifies the live popup binding before/after switching. The original failed run is retained in the evidence.

## Build and boundaries

Native **10.75**, extension source manifests **0.74.39**. JavaScript remains unchanged from qualified 10.72/0.74.36. Borrowed native objects are verified by immutable hash; affected version-dependent objects are recompiled. App/resource/test inputs are frozen and rechecked across compilation. Assets/tools remain shared junctions, with no FFmpeg copy.

No installer, installation, browser activation or fresh personal-browser/IDM comparison is included. No download bodies are needed for this work. The older IO observer must still be rebound/requalified for the current app/core cohort. The broader [parity backlog](parity-current-10.69.md) remains active.

## Next work

Replace linear prior-label scanning with a cached UTF-16 ordinal lookup and qualify large queue catalogs before closing language-switch scaling. Migrate dynamic/context menus and complete transfer-facing workflows with parameterized resource text. Preserve raw model status/identity values for sorting, resume and recovery while localizing their presentation. Extend locale/layout qualification to the remaining dialogs, help, browser and eventually RTL locales before declaring F088 complete.
