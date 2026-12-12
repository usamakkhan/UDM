# 11.79: actual-snapshot capture control witnesses

Candidate **11.79**, Chromium/Firefox sources **0.75.43**. No installer or installation is included. Desktop control failed to initialize with a missing kernel-assets path, so no live GUI/IDM comparison is claimed.

## Reproduced defect

A minimal native actor linked to frozen 11.78 Core/resource reproduces a phase race in a newer removal control. The native reuse owner is prepared and preview predicts an accepted receipt without its dialog. After the removal registers its proof, the older capture writer has failed and its last ticket has retired; its resolver runs outside the Manager lock and returns unaccepted. The newer real save now correctly excludes that exhausted native owner and contains the canonical prepared receipt, but the control proof still expects the earlier accepted preview. It rejects the actual snapshot and Remove rolls back.

The frozen actor records both owners unaccepted, one job still on disk, unchanged catalog bytes before rollback, and intact partial bytes. Its error is the pending-publication containment rejection. This is not disk corruption, a successful older capture, or a GUI timing result.

## Implementation

Control registration retains the exact canonical receipt row after validating it against the live model. It no longer evaluates a preview or clones history to predict the future native admission phase.

Before the actual native overlay, the snapshot pipeline queries the active control receipt tokens under the proof registry lock. The native registry copies only those requested rows, only when an actual admission is selected, applies its existing overlays, and retains only changed before/after values in the enrolled publication ticket. Ordinary saves with no controlled receipts retain no such copies. Ticket move/release semantics preserve or clear the witnesses with the captured writer lifetime.

Control capture accepts a positive receipt when it is either the exact canonical row or the exact transformation witnessed by that actual native ticket. The ticket must belong to the current Manager's native lifetime, and token, complete input and complete output must match. Missing/foreign/default tickets, altered values and an unrelated ticket with no requested row do not supply authority. An explicit receipt-absence requirement remains strict even if an actual native addition could otherwise be witnessed.

The ordinary save, final-save checks and destructor checkpoint inspection all carry the native ticket into proof capture. Job/queue/settings/root/history bindings remain unchanged. Actual file publication still acknowledges native admission and control outcomes separately. No preview, ticket enrollment, token, sequence guess or caller-supplied JSON grants durability. A failed older owner can now remain failed while the independently successful newer control stays accepted.

## Validation

The unchanged minimal reproducer passes against current Core. Its source bytes are identical to the preserved frozen 11.78 actor source; actual project includes and original Core/resource hashes are checked against the old source pins. The earlier failed baseline is preserved and excluded from passing totals.

| Observed outcome | Frozen 11.78 | 11.79 |
| --- | --- | --- |
| Older capture accepted | No | No |
| Newer removal accepted | No | Yes |
| Jobs in the actual saved catalog | 1 | 0 |
| Capture status on disk | Prepared | Prepared |
| Original partial bytes preserved | Yes | Yes |

The witness suite passes 16 checks for exact transformation, other Manager lifetimes, changed input/output/token, default/missing/uncaptured/foreign tickets, enrollment without publication, exhausted owners and strict absence. Synthetic ticket checks are separate from the actual save/rejection/lost-reply fixtures; they do not count as physical durability or additional process-loss cases.

**5,804 assertions pass**: 5,756 across 28 native suites and 48 actual native-host checks. Every preceding 11.78 suite retains its complete passing sequence, including the real rejection/lost-reply capture outcomes and 43 process-loss/reopen cases. The new race scenario contributes one actual-save regression assertion and the witness suite contributes 16.

All five programs build at **11.79.0.0**. Verification covers 437 production pins, all Core/product/test inputs and binaries, both manifest versions and their version-only reconstruction against 11.78, frozen reference actor/header/Core/resource pins, previous artifacts and 91 unchanged installed files. [Sanitized evidence](validation/capture-control-resolution-11.79/results.json) includes the full focused reports and old failure; it also records the desktop-control initialization error independently of native qualification.

The 11.78 idle preview helper remains available and unchanged; canonical control preparation no longer needs that prediction. No new timing comparison was performed. No new live UI, installed performance or IDM parity claim follows from this change.

Space maintenance transparently compressed 30 older generated outputs with content, file identity and modification time preserved, recovering 269,362,691 physical bytes (about 256.9 MiB). Current/11.78/11.77/11.76/11.75/11.74 outputs, source, fixtures and installed tools were excluded. No files were manually deleted, no FFmpeg copies were added, and nothing was installed or reloaded.

## Remaining work

Audit the other canonical capture-retirement families against their actual overlay/control composition, including duplicate-choice and private-history transformations; this witness covers native admission transformations, not arbitrary overlay authority. Keep process-loss roots, immutable acceptance/source retention, alias/adoption/cancellation fences and the unsupported higher-format gate open. GUI rendering, browser activation, complete downloads and paired IDM completion/background-work timing still need their own live evidence.
