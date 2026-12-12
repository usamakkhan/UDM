# Bounded restart previews and cancellation — 11.59

Native UDM **11.59**, Chromium/Firefox source manifests **0.75.23**. Limit read-only restart discovery previews to 64 KiB; larger receipts go directly to unchanged canonical recovery without a duplicate preview body read or parse. Poll cancellation during ancestor inspections and JSON events. **504 assertions in five focused native suites** pass, with **17 process-loss/reopen cases**. All five programs build at 11.59.0.0; prior artifacts and 91 installed files remain unchanged. No installer or installation; browser runtime JavaScript and permissions are unchanged.

## Runtime change

The 11.58 scheduling probe could duplicate a receipt body read of up to 32 MiB, including request-cache metadata, before canonical recovery reread it under the model lock. 11.59 reduces this optional preview to 64 KiB. RecoveryJournal::snapshot rejects a larger held file before allocating or reading its body. Large or uncertain snapshots select canonical fallback, preserving existing recovery eligibility and size limits. Small known records may still be parsed twice.

The result remains a scheduling hint, never a parsed receipt, file list or deletion right. The 256-entry and 64 MiB aggregate raw-read ceilings remain. Large malformed records can conservatively select fallback rather than being classified by the preview. All destructive recovery safeguards and the fresh canonical reread remain unchanged.

Cancellation polls before each parent-path inspection and on JSON parser events, as well as prior phase/entry/read boundaries. Cancelled propagates out of parsing and closes the held snapshot. These are cooperative checks: a single OS call or individual JSON token is not made interruptible, and no wall-clock bound is promised.

## Current verification

RestartDiscoveryTests passes 86 assertions. The prior 80-check report remains an exact prefix. Six added assertions cover a valid 128 KiB request-metadata receipt selecting fallback with zero preview body bytes and no parse checkpoint; cancellation during JSON events; writable reopening after cancellation proving snapshot release; and cancellation between ancestor inspections without creating filesystem state. File hashes are preserved.

RestartOwnershipTests, RestartChainTests, HistoryGuardInspectionTests and HistoryMaintenanceResponsivenessTests also rerun. Their assertion sequences match the prior reports. Current total: **504 assertions**, five native suites, **17 process-loss/reopen cases**. [Sanitized evidence](validation/restart-preview-11.59/results.json) records the exact suite counts and hashes. The previous 32-suite and hidden-MainWindow results remain historical and were not rerun here.

All 428 production source pins, 42 Core objects, five product objects, five binaries and the resource verify. Prior 11.58 artifacts and 91 installed files retain their hashes. No media-tool copy, installer, installation or manual deletion was made.

## Remaining execution gates

The [restart detachment plan](restart-recovery-detachment-plan-11.55.md) still requires immutable receipt/ancestry authority, containing disposition ownership and native input-adoption/publication fences before destructive IO can move outside the model lock. Positive canonical recovery, final guard prune-save and staged-body collection remain locked; other nested callers remain unchanged.

This is native functional/synchronization evidence. It does not establish a total-time improvement, installed dialog/browser latency, cross-volume behavior or paired IDM parity including final background work.
