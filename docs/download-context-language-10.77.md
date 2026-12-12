# Complete download context-menu captions — 10.77

## Scope

Finish English/Spanish presentation of the download context menu: Open/Open with/folder, Move/Rename, Redownload, Resume/Stop, address refresh, removal, Properties, double-click choices, progress, ZIP, recycle, queue ordering, scheduling and More actions. Queue membership captions retain the explicit resources introduced in 10.76. This completes captions for this menu, not the dialogs or Windows actions it launches.

Nineteen new resources bring the compiled catalog to 179 entries. `uiLiteral` matches a literal only inside an explicitly requested resource scope. Unknown scopes/captions preserve their exact fallback. The menu builder passes only its static UI literals through `download.context.`; user names and model values are not candidates for translation.

## Preserve behavior

The existing asynchronous download-menu reader, captured selection/catalog, command-availability decisions, regular-file inspection path, separators, submenus, IDs and invocation validation are retained. Localization adds no catalog or filesystem read to menu construction. The Ctrl-M hint is retained.

Double-click checkmarks still compare the raw `Open`/`Properties` preference values. Schedule commands retain their existing/edit/new eligibility branches. Queue labels use the already captured full catalog; a literal custom queue named `Properties` remains `Properties` while the action caption becomes `Propiedades` in Spanish. No persisted category, filename, URL, queue identity or behavior key is translated.

## Qualification

All five native programs build. **4,457 assertions pass: 377 resource/settings checks and 4,080 production UI checks.** Nine protected installed-file hashes remain unchanged. Build fingerprints and individual checks are recorded in [tracked evidence](validation/download-context-language-10.77/results.json). The resource/persistence checks include scope isolation and Unicode fallback. The owned production UI fixture covers primary/secondary captions and enabled/disabled states, both double-click choices and checkmarks, all three schedule branches, both Add/Move variants, data preservation and the literal custom-name boundary, in both languages/themes. Existing native menu ownership, command bounds, actual empty-queue Start/Stop routing, single-pass startup, state preservation, retry/reload and tip checks remain included.

The context views use controlled availability data and no actual target files. These checks prove menu bindings; they do not newly qualify Windows Open/Open with, recycle, relocation, schedule execution or installed IDM timing. Those action owners are unchanged and retain their separate acceptance gates.

## Storage work before this build

[Reviewed compiler-object compaction](compiler-compaction-10.76.md) reduced reported storage for 35 inactive objects by 1.71 GiB without deletion. Every file retained its hash, identity, logical size and last-write timestamp. All 42 latest borrowed core objects, five products and nine installed files passed integrity verification. FFmpeg and runtime executable references were excluded. This maintenance operation itself did not change an app version.

## Build and next work

Native **10.77**, extension source manifests **0.74.41**. Browser JavaScript is unchanged from qualified 10.72/0.74.36. Shared tools/assets stay junctions; no FFmpeg copy or download-body workload is required. Native/test inputs and the reused object cohort are pinned and verified across compilation.

No installer, installation, extension activation or new personal-browser/IDM comparison is included. Continue F088 with remaining toolbar/tray/header menus and complete transfer-facing dialogs, parameterized status/date/size text, Options/Scheduler/Grabber/help and browser presentation. RTL locales need their own layout qualification. Final finishing-delay attribution, exact-size/live-browser and current-cohort trace gates remain higher-priority acceptance work when their runtime prerequisites are available. See the [active parity backlog](parity-current-10.69.md).
