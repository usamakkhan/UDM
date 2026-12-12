# UDM 11.94: writer lifetime and release qualification

Native **11.94**, Chromium/Firefox source **0.75.58**. All five native programs report 11.94.0.0. This increment corrects the fixtures that blocked broader qualification in 11.93, preserves the writer-lifetime contract, and packages the accumulated development work for release. Application runtime source is unchanged beyond version resources and version-derived strings.

## Why the previous checks stopped

PublicationCommitTests and HistoryRemovalPublicationTests called stop() and then constructed a second Manager before the original Manager was destroyed. The catalog writer lease lasts for the original Manager's complete lifetime; stopping transfers does not relinquish its ability to save. The second constructor correctly refused. These were fixture failures, not evidence that the writer lock needed weakening.

PublicationCommitTests now retains its original root path and destroys the original owner before the three families of reopen checks. The catalog callback cleanup guard is explicitly disarmed before that destruction; its first corrective attempt otherwise retained a dangling reference. HistoryRemovalPublicationTests uses a lexical scope so its ownership and decision objects retire before the original Manager and its reopen.

Five additional assertions verify that a live writer refuses a second writer, the refusal preserves catalog bytes, stop() still excludes a second writer, the post-stop refusal preserves the checkpoint, and destruction permits reopening with the exact saved identity and description. Existing recovery, interrupted-publication, metadata, cleanup and saved-file assertions remain.

## Current validation

| Suite | Passing checks |
| --- | ---: |
| PublicationCommitTests | 352 |
| HistoryRemovalPublicationTests | 132 |
| PublicationOverlapTests | 107 |
| PublicationIdentityAliasTests | 28 |
| PublicationRecoveryTests | 73 |
| TopLevelControlPublicationTests | 33 |
| ControlPublicationTests | 135 |

**860 native assertions plus 48 actual-host assertions pass: 908 total.** Another 76 browser memory/VM assertions pass. Four unchanged suites match the full prior assertion sequences. The first nine/eleven assertions match the corresponding failed 11.93 reports, which remain retained. History removal covers eight accepted/rejected cleanup combinations and six actual process-loss cases. Commit publication includes four actual private-publication process-loss boundaries. All background work owned by these fixtures is joined before their outcomes are evaluated; this is not an IDM speed comparison.

Qualification verifies 446 production input pins, 42 Core objects, current test/product input and artifact hashes, previous build outputs and 91 unchanged installed files. Transfer, DashManifest and Bridge rebuild because their input closures include the version. The native UI fixtures and full backend registry were not rerun.

[Sanitized qualification, reports and failed-attempt details](validation/writer-lifetime-11.94/results.json).

## Installer qualification

The production installer compiles with the existing signature-verified Inno Setup 6.7.3 compiler. It contains the five new native programs, a freshly generated automation type library, current repository assets, both matching browser bundles, licenses, media helpers and the verified existing network runtime. Network source and assets are unchanged from the prior release. The setup is unsigned; the runtime's own verification remains separate.

All **35** isolated production-derived install/repair/uninstall checks pass: custom history location, private native-host registration, history/partial-byte preservation, exact browser script repair, configuration preservation and removal of owned installed payload/registrations. The fixture uses lowest privileges, a private AppId and registry prefix, no shortcuts or app launch. It is not a test of elevated installation into Program Files.

The first staging attempt could not hard-link across repository-volume junctions or to protected installed helpers. The harness now falls back to copying only for Windows access-denied/different-volume errors; unexpected failures still abort. This changes the test harness, not production installer logic. The initially failed staging outcome is retained. Temporary copies created by the successful installer fixture remain because automatic review rejected their removal; no deletion is claimed.

[Installer payload and SHA-256](validation/release-11.94/package.json) · [Installer checks](validation/release-11.94/installer-results.json) · [Sanitized install log](validation/release-11.94/installer-install.log) · [Staging correction](validation/release-11.94/installer-staging-first-attempt.json).

## Remaining scope

The 11.93 owned-ID alias guard and 11.92 explicit top-level acknowledgement guard remain active. Higher catalog-format activation, independently trusted physical roots/adoption/aliases, durable immutable acceptance/retired ancestry and off-lock destructive recovery remain separate work. This release does not establish complete IDM parity, new completion/background-work timing, an installed-browser download or current GUI acceptance. No installation on the user's normal app has been performed by this release task.
