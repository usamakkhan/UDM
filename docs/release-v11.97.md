# UDM 11.97 — complete dialog text and completion language support

UDM **11.97**, Chromium/Firefox integration **0.75.61**. This release contains all changes since **11.94**, including the 11.95 completion-language milestone, the separately versioned 11.96 scanner correction, and the 11.97 shared edit-control fix.

## What changed

- Completion dialogs use explicit English/Spanish captions, actions, exact-byte summaries, address availability and scanner presentation. Open dialogs follow acknowledged language changes without replacing their controls.
- Exact integer byte formatting, input-track totals and final output sizes remain distinct. Filenames, URLs and external diagnostic messages stay literal.
- Long completion scanner messages load after native edit creation, avoiding the observed construction failure.
- All shared EDIT controls with initial text above 32,767 UTF-16 units use empty creation followed by complete text initialization. Ordinary short fields keep their original creation/notification behavior; styles, IDs, callbacks and typing limits remain intact.
- Native fixtures cover language transitions, scanner diagnostics, generic long fields, literal Unicode/CRLF and existing File Info/address workflows. The completion suppression fixture now destroys its original catalog writer before reopening; production writer exclusion is unchanged.
- Both browser manifests advance through 0.75.59, 0.75.60 and **0.75.61** alongside the native improvements. Browser JavaScript and permissions are unchanged from 11.94.

## Validation

| Check | Result |
| --- | ---: |
| Six focused native suites | **973 passed** |
| Owned native UI, including twelve File Info mode/theme cases | **3,330 passed** |
| Actual native messaging host | **48 passed** |
| Native/UI/host subtotal | **4,351 passed** |
| Browser memory/VM fixtures | **76 passed** |
| Isolated installer install/repair/uninstall | **35 passed** |
| Production programs | **5 built at 11.97.0.0** |
| Production input verification | **447 source pins, 42 Core objects** |
| Installed baseline | **91 files unchanged** |

These counts are current focused runs, not the full backend registry. Historical 11.95/11.96 counts overlap and must not be added as unique coverage. Frozen baseline failures, the unpromoted 11.95 GUI failure, and the corrected File Info invocation are recorded in the detailed documentation. Native controls are owned by isolated fixtures; File Info cases send no wire requests. No new installed-browser/video acceptance or fresh paired IDM speed comparison was completed. Desktop discovery works, but the external IDM launch remains denied by Windows. Full reference/accessibility/recovery acceptance and whole-app IDM parity remain open.

## Download and install

Download **UDM-11.97-Browser-0.75.61-Setup-x64.exe** and run it on Windows 10/11 x64. Close UDM and browsers using its connector before upgrading. Setup includes the five native programs, browser bundles, automation registration, licenses, existing media helpers and verified network runtime. Reload existing unpacked extensions; their version should show **0.75.61**. The browser ZIP is provided separately. Firefox files are source/unpacked files, not a Mozilla-signed store add-on.

The installer is **unsigned**. It was built with the existing verified Inno Setup compiler. The installed user application was not changed by this release task; isolated installer tests use private paths and registration roots. Unchanged runtime/media helpers are reused and hash-verified against 11.94 rather than copied into additional development folders.

## Detailed records

- [Every change since 11.94](https://github.com/usamakkhan/UDM/blob/v11.97/docs/changelog-11.94-to-11.97.md)
- [Completion language, scanner fix and retained failures](https://github.com/usamakkhan/UDM/blob/v11.97/docs/completion-language-11.96.md)
- [Shared form-text implementation and baseline](https://github.com/usamakkhan/UDM/blob/v11.97/docs/form-text-11.97.md)
- [Current native/UI/host qualification](https://github.com/usamakkhan/UDM/blob/v11.97/docs/validation/form-text-11.97/results.json)
- [Package payload and hashes](https://github.com/usamakkhan/UDM/blob/v11.97/docs/validation/release-11.97/package.json)
- [Isolated installer results](https://github.com/usamakkhan/UDM/blob/v11.97/docs/validation/release-11.97/installer-results.json)

Installer: **61,341,757 bytes**. SHA-256: `133ae3eb985774d3224bb75100d5b7de8ae7d910c4f2d8435a89d3b643bb314b`. The attached SHA256SUMS.txt covers all uploaded content assets. Source archives are generated from the release tag; build outputs and media binaries are not committed to Git.
