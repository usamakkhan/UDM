# Language resources and switching — 10.74

## Reference and remaining scope

IDM exposes language selection through View → Language and distributes translations for program, tips and help separately. Its [official language page](https://www.internetdownloadmanager.com/language.html) lists Spanish among the available program translations. This change adds original UDM translations; it does not copy IDM's language packages or claim full localization parity.

F088 previously consisted of an English-only menu and a no-op command. The new boundary covers the freshly constructed **static main-menu tree** and the **complete Tip of the Day workflow** in English and Spanish. Toolbars, dynamic queue/context menus, list headings/status, other dialogs, help and the browser extension remain English. They are explicit next migration work, not translated by matching arbitrary user text. Right-to-left locales are not offered.

## Architecture

- `Localization.hpp` defines 97 compiled resources with stable IDs, English fallback and original Spanish text. Lookup is in memory, with no language-file reads on the UI path. Unsupported/missing saved locales use English; supported Spanish regional imports resolve to the Spanish resources. Interactive choices accept only canonical `en` or `es`.
- `defaultSettings` initializes `UiLanguage` to `en`. `AppearanceSettingsTask` accepts an immutable Language intent and merges the locale under the existing guarded durable transaction. It preserves concurrent unrelated settings, rolls back a persistence failure, and joins accepted work at owner cleanup.
- The main window applies a locale only from an acknowledged result. It rebuilds the original static menu recipe with the same commands and structure. A detached old menu remains available until replacement succeeds. A language-only update avoids catalog reacquisition and toolbar/skin reload. Owner-painted menu bindings are rebuilt for the existing theme.
- The static menu translation boundary never receives runtime queue names, filenames, URLs or transfer-state keys. Spanish sibling accelerators are assigned uniquely from Unicode letters/digits; English captions and accelerators are retained exactly.
- Tip of the Day uses explicit title, heading, loading, saving, controls, retry messages and eight body resources. It retains the 10.73 owned read/save behavior, geometry, checkbox/index draft, rotation and persistence. Save/read failures show localized recovery instructions rather than presenting untranslated internal exceptions as the workflow text.

## Qualification and failed attempts

All five native programs build. **765 assertions pass: 210 locale/resource task checks, 524 production UI checks and 31 existing appearance-worker checks.** Nine protected installed-file hashes remain unchanged. Product/source fingerprints and individual checks are in [tracked evidence](validation/localization-10.74/results.json). Task qualification includes every resource and fallback plus held-model persistence, duplicate rejection, unrelated-field preservation, real durable-save rollback/retry and owner lifetime. The UI fixture operates its own compiled production main window/dialog, not the user's apps. It checks command identity and accelerator preservation, acknowledgement without a new model lock, failure/retry, restart from the reopened catalog, both themes, all tips and text-fit at the fixture DPI.

The first normal build failed because the new menu helper lacked an explicit `<stdexcept>` include; the include was corrected. An initial UI run passed, but its test source was expanded during compilation, so that actor's after-the-fact source fingerprint is not accepted as final qualification. The final UI build freezes and rechecks its source inputs. Theme rebinding was added during source review before final qualification. These corrections belong to the same undelivered 10.74 improvement.

## Build and acceptance boundary

Native **10.74**, browser source manifests **0.74.38**. The browser JavaScript remains unchanged from qualified 10.72/0.74.36. Core, Transfer, DashManifest and Bridge are recompiled; other core objects are reused by verified immutable hashes. The build record pins its declared source inputs and borrowed object cohort; it does not assert that every unrelated worktree file was rebuilt.

No installer, installation, extension activation or new IDM timing comparison is included. The retained 10.72 IO observer must be rebound/requalified for the current app/core cohort. No download bodies are needed for these checks. Existing assets/tools are junctions; FFmpeg is not copied.

## Next execution order

1. Initialize the locale from the constructor's existing settings snapshot before the first menu recipe, so startup does not create and replace an equivalent menu. Qualify construction counts without adding another settings read. Migrate the main toolbar, list headings, navigation groups, queue/context menus and associated status sentences to explicit resources. Preserve stable queue/category keys and user names.
2. Translate entire File Info, progress and completion workflows, including asynchronous states, cancellation, exact-size labels, errors, keyboard and layout. Retain parameterized values without translating model data.
3. Migrate Options, Scheduler, Site Grabber, recovery and help with plural/format rules and complete per-workflow coverage. Add translation completeness checks when a workflow is declared translated.
4. Localize browser UI through the same saved preference/handoff contract; retain selection identity and document guards.
5. Add further languages only with their own completeness/layout review. Right-to-left work needs explicit layout, numerical/path direction and mirrored-control qualification before offering such a locale.
6. Perform installed acceptance and comparison with responsive IDM after desktop access is restored. Source/tests alone cannot close F088 or the wider parity goal.
