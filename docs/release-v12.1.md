# UDM 12.1 — responsive dialog text and localized File Info selectors

UDM **12.1**, Chromium/Firefox integration **0.75.65**. This release includes all local work since **11.97**: the 11.98 quota warning, 11.99 File Info caption/cancellation, 12.0 size/provenance/server-name and 12.1 selector milestones. Each improvement advances both manifest versions; the 11.99 → 12.0 rollover follows the two-digit component policy.

## User-facing changes

- Quota warnings show their captured notice immediately and refresh English/Spanish text while a later catalog read is busy.
- File Info loading, ready and expanded captions follow the display language in the existing controls. Cancel remains enabled by control identity during held preparation and cancellation.
- Size and preparation text distinguish exact final, assembled, calculated, saved, input-track, reported and estimated values. Numeric bytes and opaque server errors remain literal; estimates do not become exact through translation.
- Initial/loading size text relabels from immutable captured observations without another model lookup. Typed server filenames apply correctly under translated prefixes, preserving Unicode and ampersands.
- Built-in category/queue labels follow the language while custom names and canonical selection identities remain intact. Closed lists retain selection and native control identity; editable queue drafts refuse relabeling, and open dropdowns defer it.
- Both browser source manifests advance to **0.75.65**. Runtime JavaScript, permissions and capture algorithms are unchanged in this release interval.

## Current release validation

| Check | Result |
| --- | ---: |
| Eleven focused native suites | **3,066 passed** |
| Owned native UI/control and twelve File Info construction cases | **18,192 passed** |
| Actual native messaging host | **48 passed** |
| Native/UI/host subtotal | **21,306 passed** |
| Browser memory/VM fixtures | **76 passed** |
| Isolated installer install/repair/uninstall | **35 passed** |
| Production programs | **5 built at 12.1.0.0** |
| Verified build inputs | **452 source pins, 42 Core objects** |
| Normal installed baseline | **91 files unchanged** |

The new selector helper/control suites pass 16/184 assertions. The 32-case File Info status suite passes 17,884 assertions; repeating its exact final executable produces an identical passing assertion sequence. The twelve construction cases pass 124 assertions with zero sentinel HTTP requests. The size projection also performs 24,576 separately recorded matrix comparisons; these are not added to the assertion subtotal. Historical milestone totals overlap and are not cumulative unique coverage.

Retained intermediate failures include the initial selector argument-name compilation error, the new fixture's MFC include-order correction, an obsolete English-selector assertion and one simulated-DPI geometry failure. The final diagnostic-only fixture revision and exact-actor repetition pass without a production geometry change; the earlier geometry failure's cause remains unestablished. Do not treat these fixture results as physical-DPI or installed-browser acceptance.

The full backend/reference suite, complete open-dropdown File Info workflow, physical accessibility/DPI, installed browser/video acceptance, nested/generic dialog localization and fresh matched IDM timing including all background work remain open. This release does not establish complete IDM parity or universal speed superiority.

## Download and installation

Download **UDM-12.1-Browser-0.75.65-Setup-x64.exe** for Windows 10/11 x64. Close UDM and browsers using its connector before upgrading. Setup includes all five native programs, both browser bundles, automation registration, licenses and verified existing media/network helpers. Existing unpacked browser extensions need a reload after their files are upgraded; confirm **0.75.65**. The separate browser ZIP includes both variants and license files; Firefox files are not a Mozilla-signed store add-on.

The setup is **unsigned**, compiled using the existing validly signed Inno Setup compiler. Unchanged large media helpers, signed network runtime and automation type library are hash-verified against the prior release payload. Development packaging reuses them without additional FFmpeg copies. Publishing does not install the application on this PC; the 91-file normal installation baseline is unchanged. Installer lifecycle verification uses isolated paths/registration roots and a derived lowest-privilege fixture, rather than machine-wide setup acceptance.

Setup: **61,356,269 bytes**. SHA-256: `76c616256a890ad4f7c5713946543600a673f39f8a3feca17b4303208a10a15a`.

## Detailed records

- [Complete changelog, every milestone and source inventory](https://github.com/usamakkhan/UDM/blob/v12.1/docs/changelog-11.97-to-12.1.md)
- [Quota warning implementation](https://github.com/usamakkhan/UDM/blob/v12.1/docs/quota-warning-11.98.md)
- [File Info caption and Cancel binding](https://github.com/usamakkhan/UDM/blob/v12.1/docs/file-info-captions-11.99.md)
- [Size provenance, server names and retained failures](https://github.com/usamakkhan/UDM/blob/v12.1/docs/file-info-status-12.0.md)
- [Selector architecture and remaining acceptance](https://github.com/usamakkhan/UDM/blob/v12.1/docs/file-info-selectors-12.1.md)
- [Current source/build/UI/host qualification](https://github.com/usamakkhan/UDM/blob/v12.1/docs/validation/file-info-selectors-12.1/results.json)
- [Package payload, versions and hashes](https://github.com/usamakkhan/UDM/blob/v12.1/docs/validation/release-12.1/package.json)
- [Isolated installer lifecycle](https://github.com/usamakkhan/UDM/blob/v12.1/docs/validation/release-12.1/installer-results.json)

The attached SHA256SUMS.txt covers setup, the browser ZIP and the detailed changelog. Build outputs, private catalogs, media binaries and compiler caches are excluded from Git. GitHub source archives are generated from the release tag.
