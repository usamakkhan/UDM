# Single-pass tray registration — 10.99

Historical 10.99 source cohort. The newer [11.0 candidate](lazy-toolbar-tooltip-11.0.md) implements on-demand toolbar tooltips; the records below retain their original scope and values.



December 9, 2026. Native source **10.99**, both extension source manifests **0.74.63**. All five native programs build; their resource tuples are 10.99.0.0 and display versions 10.99. Functional qualification passes; a startup speed benefit is not established. No installation, installer creation, release or paired IDM result is included.



## Implementation



Previously OnCreate registered the default icon before reading the final appearance. applyAppearance then attempted another ADD and always a MODIFY. Visible startup therefore issued three synchronous Shell requests; hidden startup briefly registered an icon before deleting it.



OnCreate now initializes the descriptor only. The first appearance installs the selected color/classic icon with one successful ADD, or makes no Shell request for a hidden icon. Existing visible icons use MODIFY first. Failed MODIFY falls back to ADD, while failed ADD falls back to MODIFY; both failures return false without spinning. The implementation adds no worker, timer or scheduling delay.



TrayRegistration owns only UI-thread registration state, never an HICON. Every visible update obtains a fresh Shell acknowledgement instead of treating cached state as success. TaskbarCreated invalidates the state before recovery. Repeated notifications and unannounced icon loss remain recoverable. Successful deletion allows later hidden updates and shutdown to skip redundant deletes; failed or interrupted notifications leave uncertain state so cleanup can be retried. Hidden preference keeps the previous caller return semantics, including when Explorer has already removed the icon. This does not redesign CloseToTray policy or promise success after failed Shell deletion.



The original icons, tray menu, activation messages, tooltip, callback and final appearance preference remain. Third-party Shell extensions and installed desktop behavior require separate live acceptance.



## Qualification



**483 focused native assertions pass:** 16 registration/failure/cleanup controls, 45 real Shell/owned-window tray assertions across color/classic/hidden startup, 44 native image-list checks, 322 appearance-command checks, 29 Close-to-tray checks and 27 Exit/layout checks. The fixture removes only its own icon and sends TaskbarCreated to its own window; Explorer itself is not restarted. Shell failures are injected in the separate registration controls. Hidden startup makes zero notifications; visible startup makes one ADD; an ordinary appearance update makes one successful MODIFY. Recovery, keyboard activation and final owned-icon removal pass.



All 393 production input pins, 42 core objects, resources, six actor closures and five native output hashes verify. Transfer, DashManifest and Bridge recompile for the version update. Ninety-one installed file pins and all five previous products remain unchanged. The source manifests advance by version alone; browser JavaScript and permissions are unchanged. Eight browser receipt cases and the build-script parser check pass. This is a targeted suite, not a full regression run.



## Startup timing: benefit not established



Two independently retained balanced alternating cohorts compare the frozen 10.98 and current 10.99 hidden-window fixtures, with shared assets/tools and matched Od compilation. Both native builds finish first; no cl/link process is observed before or after either cohort. All twenty native image-list rasters match for the requested light/dark cases.



| Cohort | Total runs | 10.98 construction median | 10.99 construction median |

| --- | ---: | ---: | ---: |

| Initial alternating cohort | 8 | 300.48 ms | 286.37 ms |

| Independent expanded cohort | 16 | 281.32 ms | 284.92 ms |



The first cohort favors the new path; the expanded cohort slightly favors the old path. Individual timings overlap and reverse. This does **not** establish a general startup improvement, every-case non-regression, visible responsiveness or IDM parity. Removing redundant requests is verified; attributing the remaining construction time needs finer measurements. Functional qualification passes and performance acceptance remains false. Full samples, raster equality, hashes and explicit scope are in [sanitized evidence](validation/tray-registration-10.99/results.json).



## Disk use



Native outputs and new compiler objects reside in the ignored native/out-tray-registration-10.99 directory on D:. Assets and installed tools are junctions; FFmpeg is not copied. A bounded compression attempt on five finished UI objects preserves bytes, identity and modification times but reclaims **zero bytes**: D: uses 128 KiB NTFS allocation units, and normal file compression did not apply. No files are deleted. The prior objects and latest core/product hashes remain intact.



## Next work



Instrument the remaining appearance work separately: shell-language updates, frame/menu theming, font bindings, toolbar source/raster/native bindings and layout. Font and toolbar reuse already exist; measure their remaining cold work rather than duplicating caches. Keep the request-count improvement separate from any speed claim. Rebind the final-writeback observer to the new source before fresh kernel tracing; the previous one-hour elevated recorder has expired. Full background IO, installed browser handoff, video capture and direct IDM performance comparisons remain open. Do not claim zero delay or complete parity from this startup improvement.

