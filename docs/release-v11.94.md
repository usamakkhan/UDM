# UDM 11.94 — desktop and browser integration release

UDM **11.94**, browser integration **0.75.58** for Chromium and Firefox. This release packages the documented work since 10.9, including the 11.92 top-level acknowledgement and 11.93 owned-identity alias fixes, followed by 11.94 recovery-fixture and installer qualification. It does not claim complete IDM feature or speed parity.

## Download and install

Download **UDM-11.94-Browser-0.75.58-Setup-x64.exe** from this release and run it on Windows 10/11 x64. Close UDM and browsers using its connector before upgrading. Setup registers the native host and download automation, includes both browser bundles, media tools, licenses and the network runtime, and preserves the selected data location. Reload existing unpacked extensions after updating; their manifests should show **0.75.58**. The separate browser ZIP is also attached for manual extension setup. Firefox files are source/unpacked extension files, not a Mozilla-signed store add-on.

The installer is unsigned. Its native programs are freshly built as **11.94.0.0**; the bundled network/media runtime is reused unchanged where documented and verified separately. GitHub source ZIP/TAR archives are generated from the release tag; generated compiler outputs are not committed.

## Main changes since 10.9

### Transfer, request identity and transport

The documented sequence improves HTTP/browser identity propagation, negotiated proxy authentication, POST body/context preservation, redirect handling and bounded transport. Supported browser POST handoffs preserve exact request identity; ambiguous or unsupported cases remain in the browser. This is cumulative documented behavior, not a promise that every site or authentication scheme works.

### Desktop responsiveness and completion workflows

Expensive preparation for Open/Open folder, completion address reads, File Info decisions/prefetch and model work moves away from immediate UI callbacks where documented. Frame close/exit and completion ownership gain lifetime/revalidation handling. Toolbar appearance, tooltip preparation and shutdown behavior receive scoped corrections. No new paired IDM startup/dialog/completion benchmark was obtained for this release.

### Admission, duplicates and exact publication

Native/browser admission reservations and receipts correlate accepted rows with the writer that actually persisted them. Duplicate choices, containing-writer acknowledgement, rollback and reply loss use explicit outcome evidence. Exact controls compare complete typed rows and descendants.

**11.92** adds opt-in top-level identity requirements to direct duplicate and enclosing restart/admission saves, preventing a matching nested row from acknowledging a root operation. Generic any-position controls retain their contract.

**11.93** counts hexadecimal case aliases of owned job/track IDs during publication membership, expected graph validation and pending-owner conflicts. It preserves exact serialized values and refuses ambiguous ownership without new IO or silently rewriting imported records. The frozen 11.92 actor reproduces the missing track-alias check.

### Recovery and compatibility

Journal claims, native-created source guards, enclosing restart retention, synchronization and unowned-transaction refusal receive separate checks. Root compatibility/origin observations and prototype descriptors distinguish missing, foreign, conflicting and unavailable state. Read-only saved-generation/anchor observations are not accepted decisions or cleanup authority. Catalog format five remains disabled for normal Manager use; durable acceptance/retirement and physical-root/adoption/alias work remain open.

### Progress presentation and localization

English/Spanish display binding extends through list/Scheduler statuses, progress captions/actions/menus, checkbox accessible names, byte/time values, clocks, quotas, subtitle summaries, scanner results and fixed media phases. Display text stays separate from canonical IDs and completion decisions; opaque messages remain literal. Broader physical accessibility, localization and installed acceptance remain incomplete.

### Browser handoff and recovery

Chromium/Firefox recovery retains native rejection details and distinguishes released, accepted, uncertain and review-required receipts. Disabled/refused/unavailable desktop handoffs release browser ownership. Exact POST body/context boundaries and permission handling receive fixture checks. The latest source versions are paired; no new installed-browser or real-site video acceptance is claimed.

### 11.94 qualification fixes

Commit and history-removal tests now release the original Manager before reopening a catalog. The writer lock still lasts for the complete Manager lifetime, including after stop(). Five new assertions protect writer exclusion, exact checkpoint bytes and successful reopen after destruction. A stale fixture callback guard is disarmed before destroying its owner. Installer tests can stage from cross-volume junctions and protected installed helpers by copying only when hard linking is refused for those reasons; production setup logic is unchanged.

## Fresh validation at this release boundary

| Check | Result | Limit |
| --- | ---: | --- |
| Native publication/recovery suites | **860 passed / 7 suites** | Includes commit 352, history removal 132, overlap 107, alias 28, recovery 73, top-level 33 and control 135. |
| Actual native messaging host | **48 passed** | Isolated preferences/root refusals and owned loopback requests. |
| Native and host total | **908 passed** | Full backend registry and native UI fixtures were not rerun. |
| Browser memory/VM fixtures | **76 passed** | Receipt errors 8, automatic POST capture 40, POST context 28. |
| Isolated installer lifecycle | **35 passed** | Install, repair and uninstall with private paths/AppId/registry and no normal app launch. |
| Production build | **5 matching native programs** | All 11.94.0.0; 446 production pins and 42 Core objects verified. |
| Package | **155 payload file hashes recorded** | Fresh setup, automation type library and matching browser sources; existing verified network/media helpers. |
| Installed baseline | **91 files unchanged** | This task does not install the release on the user's normal app. |

Historical candidate counts overlap and must not be summed as unique coverage. The two 11.93 fixture failures, first corrective test attempt and first installer-staging failure are preserved/explained in the qualification records. The later runs above pass. Production installation into Program Files, live browser/video acceptance, physical GUI inspection and paired IDM completion/background-work timing remain independent gates. Two temporary installer-test folders remain because automatic review blocked cleanup; no cleanup success is claimed.

## Complete changelog and evidence

- [Detailed 10.9–11.92 changelog: 130 documented candidate entries](https://github.com/usamakkhan/UDM/blob/v11.94/docs/changelog-10.9-to-11.92.md).
- [Detailed 11.92–11.93 changes and baseline](https://github.com/usamakkhan/UDM/blob/v11.94/docs/changelog-11.92-to-11.93.md).
- [11.94 changes, fixture corrections and remaining work](https://github.com/usamakkhan/UDM/blob/v11.94/docs/writer-lifetime-11.94.md).
- [Current native/host/browser qualification](https://github.com/usamakkhan/UDM/blob/v11.94/docs/validation/writer-lifetime-11.94/results.json).
- [Installer package manifest, artifact and payload hashes](https://github.com/usamakkhan/UDM/blob/v11.94/docs/validation/release-11.94/package.json).
- [Isolated installer lifecycle checks](https://github.com/usamakkhan/UDM/blob/v11.94/docs/validation/release-11.94/installer-results.json).

The attached **CHANGELOG-10.9-to-11.94.md** combines the detailed historical candidate records with the current release notes. Statements that earlier candidates were uninstalled/unpackaged describe their historical qualification, not the status of this new installer.

## Artifact verification

Installer size: **61,342,025 bytes**.

SHA-256: `24265cc05d8f46386720854acbd5ed6efcc24512b9f150f238f0418677d4b393`

Use the attached **SHA256SUMS.txt** to verify all uploaded assets. The hashes identify these built files; they are separate from publisher signing and do not establish whole-app IDM parity.
