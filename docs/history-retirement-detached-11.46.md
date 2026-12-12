# History maintenance disk work outside the model lock — 11.46

Native UDM **11.46** and Chromium/Firefox source versions **0.75.10** improve the retained ordinary-history cleanup worker. All five production programs build at 11.46.0.0. No installer or installation was performed. Browser runtime code and permissions are unchanged from 0.75.9.

## Change and ownership sequence

The 11.45 maintenance actor retained the model lock through descriptor recovery, physical catalog validation and file retirement. A slow filesystem operation could therefore block a snapshot reader or settings change even though the actor ran in the background.

The single retained worker now follows this sequence:

1. Under its sole model lease, select and copy an exact supported pending receipt and the root. Refuse shutdown, containing transactions and File Info decisions.
2. Release the model lock while recovering the protected declared inventory. Reacquire with cancellation-aware waiting; reject a changed receipt, active downloads or a changed admission state.
3. Capture current ownership and prove exact selected-row absence. Reserve every declared file and the operation name using the existing publication registry, and mark the lease committing.
4. Release the model lock. Pin/read the accepted primary catalog and verify its exact receipt and absence. Close the physical catalog handle before file retirement so it does not hold catalog replacement sharing through cleanup.
5. Execute the existing identity/generation-checked inventory against captured ownership while runtime paths remain reserved. Saved final/previous files, identity aliases, changed/shared objects and uninspectable ownership retain the 11.45 protections.
6. Reacquire the model lock using the retained worker's cancellation signal. Revalidate the exact live pending receipt and selected-row absence against current state. A newer unrelated settings change is retained. A changed receipt or admission condition leaves the operation pending; no stale receipt is restored over newer state.
7. Publish exact acknowledgement only for a complete report. Rejected acknowledgement restores only its own still-bound pending receipt through the existing control-save protocol. Accepted lost replies keep accepted state. Existing managed pruning/retry and joined shutdown remain in place.

This is a private maintenance entry point, called only by the audited worker that owns one model-lock level. Canonical removal callers keep their separate API; this change does not attempt to release an unknown recursive outer lease. Manager layout and receipt/root formats are unchanged.

## Current and prior evidence

[Sanitized qualification](validation/history-retirement-detached-11.46/results.json) records source/object/program hashes, native reports and actual program resource versions.

| Scope | Result |
| --- | --- |
| Fourteen focused current suites | **1,623 assertions passed** |
| New maintenance responsiveness suite | **44 assertions passed** |
| Surrounding actual process-loss/reopen cases | **57**, including 28 canonical history cuts |
| Actual prior 11.45 maintenance comparison | **12 separate assertions passed** |
| Production programs | Five at 11.46.0.0 |
| Installed baseline | 91 files unchanged |

The new suite holds the actual worker at inventory recovery, catalog-read admission, before file execution, a per-file check, and after file execution. Concurrent model snapshots and unrelated settings saves complete before releasing each current hold. Settings remain in memory and on disk after acknowledgement/pruning. Runtime reservations remain present during the admitted file phases, requested temporary files retire, saved-file hashes match, and all work joins.

The prior comparison links actual 11.45 Core/resource with the two exact frozen owning maintenance headers and unchanged dependencies. At the three shared retirement boundaries, its concurrent reader remains blocked until the hold is released. Prior assertions are not added to the current total. This is a real implementation comparison, not an installed old-app or IDM benchmark.

Additional current cases change the pending operation during off-lock recovery and after actual deletion: stale acknowledgement is rejected without overwriting the changed receipt. Deterministic cancellation signals the actual retained work at the post-deletion boundary; shutdown joins, pending ownership survives, and a later attempt acknowledges already absent files without another transfer. The earlier non-deterministic fixture run is superseded by the final deterministic actor and counted once.

The first fallback-admission run stopped when the new private output folder lacked its shared media-helper links. A diagnostic captured the actual missing-helper exception. Restoring the tools/assets junctions allowed the same unchanged admission executable to pass all 364 checks. The initial failure and diagnosis are retained separately and not counted as successful assertions. No FFmpeg payload was copied. The new responsiveness suite is registered in `native/backend-tests.json`; the standard runner itself was not rerun, and the reported results come from the qualified focused native actors.

Held observers establish ordering at production boundaries, not natural milliseconds or slow-disk timing. The 57 process-loss cases rerun surrounding protocols; they are not new crash cuts inside this detached worker and are not physical power-loss tests. The full backend suite was not rerun.

## Remaining gates and next sequence

1. **Detach initial ordinary removal capture and immediate retirement.** Those canonical paths still hold the model lock. Preserve exact selected graph ownership, containing/special authority and revalidation; do not blindly unlock a recursive caller.
2. **Detach acknowledgement/pruning persistence and expensive ownership inspection where justified.** This increment still uses canonical acknowledgement saves, guard verification, journal discovery and staged-input pruning. A briefly pinned physical catalog can still contend with a concurrent save during its read; closing it before file retirement removes the long sharing window, not every possible contention.
3. **Add bounded large-cache batching.** The 4,096-file, 65,536-directory and 16,384 inspected-media-entry limits remain. Refusal preserves data; no inventory is truncated.
4. **Complete special/containing cleanup and older-writer deployment coordination.** This increment changes neither those owners nor compatibility formats.
5. **Run installed visible/IDM acceptance after desktop access returns.** The last Usama-session observation was disconnected. File Info latency/size/focus, completion rendering, browser handoff, requests, actual total time and all background work still need live comparison. No overall IDM parity is claimed.

Build and native fixtures use C:; no FFmpeg payload was copied, installer generated or manual cleanup deletion attempted. Existing user/source work and installed files remain intact.
