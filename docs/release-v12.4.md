# UDM 12.4 — localized queue workflows and safer restart journals

UDM **12.4**, Chromium/Firefox integration **0.75.68**. This release contains all changes since **12.1**, including the separately versioned 12.2 and 12.3 milestones.

## Changes

- Localize the nested queue picker and name prompt, preserve literal custom names and canonical choices, and defer rebuilding open lists without another model read.
- Refuse restart cleanup when distinct live jobs share case-aliased IDs, IDs are unsupported, or null/ambiguous jobs appear during cleanup. Preserve files/receipts and allow normal retry after the ambiguity is removed.
- Separate original-writer stage preparation from nonreplacement publication and exact reader binding. Preserve foreign final records, retryable stage collisions and abandoned stages; retain old createNew event order.
- Advance all five native programs to 12.4.0.0 and both browser manifests to 0.75.68. Browser scripts and permissions are unchanged.

## Validation

**1,302 current checks pass:** 1,168 native, 48 actual isolated native-host, 76 browser memory/VM and 10 isolated installer-lock/uninstall assertions. The new staging suite passes 144 assertions, including five actual process-loss children. Verify 453 source pins, 42 Core objects, current product/actor hashes, five version resources and 91 unchanged normally installed file hashes. Six recovery assertion sequences match 12.3 exactly.

Historical 12.2 qualification passed 21,022 native/UI/host checks; 12.3 passed 922 native/host checks. These overlapping totals are recorded separately, not counted as a current GUI rerun. Retained frozen-source failures reproduce the old queue-language and live-ID gaps. Retained compiler/memory/free-space failures and completed-object relinks remain documented.

This is not a full backend/reference run, installed browser/media acceptance or matched IDM timing. Catalog-bound acceptance, independently trusted roots, retained decisions, fresh format-five activation, caller adoption fences and off-lock recovery remain open. The new acceptance-candidate stage name grants no acceptance or cleanup authority.

## Downloads

Use **UDM-12.4-Browser-0.75.68-Setup-x64.exe** for Windows 10/11 x64. Close UDM and browsers using its connector before installing. After upgrading files, reload existing unpacked browser integrations and confirm **0.75.68**. The separate browser ZIP contains Chromium/Firefox variants and licenses; Firefox is not a Mozilla-signed store add-on.

The setup is unsigned and built using the existing validly signed compiler. All five native programs are fresh 12.4 outputs. Large unchanged media/network helpers and automation type library are hash-verified against v12.1 and reused without creating extra FFmpeg copies. Assets match the current repository. The browser ZIP is checked byte for byte. Publishing does not install the app on this PC. The current installer check is the isolated lock/uninstall fixture, not elevated production setup install/repair/uninstall acceptance.

## Detailed records

- [Every milestone, implementation detail, retained failure and changed file](https://github.com/usamakkhan/UDM/blob/v12.4/docs/changelog-12.1-to-12.4.md)
- [Queue-dialog architecture and original UI validation](https://github.com/usamakkhan/UDM/blob/v12.4/docs/queue-dialog-language-12.2.md)
- [Live identity correction and frozen failure](https://github.com/usamakkhan/UDM/blob/v12.4/docs/restart-live-identities-12.3.md)
- [Original-writer staging and remaining authority](https://github.com/usamakkhan/UDM/blob/v12.4/docs/restart-stage-12.4.md)
- [Current native/host source and artifact qualification](https://github.com/usamakkhan/UDM/blob/v12.4/docs/validation/restart-stage-12.4/results.json)
- [Payload, versions and SHA-256 hashes](https://github.com/usamakkhan/UDM/blob/v12.4/docs/validation/release-12.4/package.json)
- [Browser fixtures](https://github.com/usamakkhan/UDM/blob/v12.4/docs/validation/release-12.4/browser-checks.json)
- [Installer lock/uninstall fixture](https://github.com/usamakkhan/UDM/blob/v12.4/docs/validation/release-12.4/installer-lock-lifecycle.json)

SHA256SUMS.txt covers setup, browser ZIP and the attached detailed changelog. Generated/private build files are excluded from Git.

Setup: **61349858 bytes**. SHA-256: `21a099151e0641dc30b07444ebddc5cdcc93de3a7970e3cc72922b808b1b8995`.
