# Current interface observation — UDM 10.9

An interactive comparison surface was built from the current production `MainWindow` and ordinary dialog code in `native/App.cpp`, using the qualified 10.9 core objects. It opens only an owned empty catalog. It does not run the production Application startup, named-pipe server, automation class-object registration or startup queue dispatch. This is a component-level visual surface, not an installed-product or startup-performance test.

The controller initially could not read accessibility text, but refreshing the window binding returned the complete current tree. The observed default toolbar has eleven controls, in order: Add URL, Resume, Stop, Stop All, Delete, Delete Completed, Options, Scheduler, Start Queue, Stop Queue, Tell a Friend. With the empty list, Resume, Stop, Stop All, Delete and Delete Completed are disabled. Category-close and split queue controls are exposed.

The fresh IDM-style category profile shows All Downloads with Compressed, Documents, Music, Programs and Video. Other roots are Unfinished, Finished, Grabber projects and Queues. Images is absent in this fresh profile; older profiles retaining Images are a different migration/preservation case. This corrects the execution plan's blanket description of Images as a current fresh-profile difference.

Accessibility exposes twelve list-header names, including the Q column, Referer and Parent web page. That does not prove all twelve are visible or that every width matches IDM. The menu order is Tasks, File, Downloads, View, Help. Registration remains an intentional product difference. The comparison title includes an explicit isolation marker, so it is not evidence for the production title's exact layout.

## Artwork setup correction

The first comparison executable had its embedded toolbar recovery images but lacked the external category assets. All category nodes therefore displayed the app-icon fallback. The production build script packages the assets folder; this initial harness image is not evidence that a correctly packaged installation loses its category artwork.

The complete current 33-file runtime asset bundle, 447,786 bytes, has now been staged and each file's hash checked against the repository. It includes the accompanying license/data files and no copied media tools. The current window must be closed and reopened to verify category images after that correction. That second rendered state is not yet observed.

## Input blocker and comparison limits

Launching a shortcut with explicit isolation arguments was rejected by the controller, which accepts installed-app IDs or executable identifiers. The comparison surface is an ordinary executable with its own fixed test catalog, so it can be opened through the supported launcher without changing UDM's product launch behavior.

The attempted close failed with `failed to activate captured window`. Fresh window rebinding succeeded, but its exposed Raise action failed with `GetCursorPos failed: Access is denied. (0x80070005)`. Further input stopped. The isolated comparison window may remain open, with zero downloads. No alternative UI automation or forced process termination was used. A question about the user's local/remote/locked desktop session is pending.

IDM's earlier main-window screenshot is a limited visual reference. Its About selection previously produced a Not Responding state. A later capture did not provide a trustworthy newly active IDM view, so no new coordinate actions were derived from it. No current paired download, progress/completion dialog timing, tooltip, keyboard-navigation, artwork-after-restart or complete visual-parity claim is made.

See [observation and source bindings](validation/ui-parity-10.9/observation.json), [comparison build](validation/ui-parity-10.9/build.json) and [asset provenance](validation/ui-parity-10.9/asset-provenance.json). No personal download-list screenshot or catalog rows are stored in the repository. Production source and native/extension versions are unchanged by this qualification work.

## Next UI work

1. Restore supported input access, close/reopen the isolated window once, and verify the staged artwork. Do not diagnose the missing-bundle screenshot as a product rendering bug.
2. Obtain a responsive IDM reference and match the same theme, toolbar size, DPI, window dimensions and selection state. Keep private download rows out of shared evidence.
3. Compare toolbar glyphs/captions, category and column geometry, menu ordering, disabled/hover/pressed states and keyboard navigation before selecting a visual change.
4. Exercise owned Add URL → File Info → progress/graph → completion workflows, measuring actual request and finishing work separately from dialog paint. The current component harness does not exercise browser handoff or full product startup.
