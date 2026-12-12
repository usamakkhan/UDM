# Recoverable ordinary history cleanup — 11.45

Native UDM **11.45** and Chromium/Firefox source versions **0.75.9** activate bounded cleanup for ordinary history removal. The five production programs build at 11.45.0.0. This candidate is not installed; no installer was created. Browser runtime code and permissions are unchanged from 0.75.8.

## Publication and recovery

1. Capture the selected job graph, requested temporary artifacts, file generations and other owners before removing history. Refuse an oversized or uninspectable inventory rather than silently truncating it.
2. Publish selected-row absence, affected browser presentation and a distinct pending history receipt in the same accepted catalog operation. The proof binds the exact receipt and operation, including absence across nested audio/video jobs.
3. Clean only the accepted inventory. Pin/read the primary catalog, validate the exact pending receipt and absence, reserve runtime paths, and use exclusive identity-matched file handles with protected ordinary ancestry. Close the catalog pin before saving acknowledgement.
4. Acknowledge the completed report with the matching operation. A rejected acknowledgement retains the pending owner; an accepted save with a lost reply retains the accepted state. A retry can recognize already absent files.
5. Retain saved-file provenance until competing owners, journals and live temporary references are gone. Only then publish guard absence. The catalog format floor remains sticky.

Saved final and previous files remain protected. A shared saved-file reference permanently waives the stale deletion right. Changed/shared history artifacts are preserved instead of receiving new authority on a later retry. Busy handles or deferred ancestry checks remain pending. Not-requested and intentionally preserved files remain on disk.

## Receipt compatibility

Execution uses **history receipt version 2** in root format 3. It requires acknowledgement state and, when acknowledged, a matching operation and protected retirement report. Version 1 remains recognized for preservation and backup; it is neither executed nor silently converted.

The actual 11.44 Core/resource, linked with its exact frozen owning header, refused the new pending receipt without changing fixture files. The current reader recovered that same profile and preserved the saved file. This comparison does not establish exclusion of every ancient or already-running writer. Manager layout is unchanged; its header changes are two friend declarations only.

## Desktop maintenance and cleanup guards

One retained desktop task retries pending version-2 entries with round-robin selection and per-entry backoff. It defers active downloads, File Info decisions, containing transactions and shutdown, joins on destruction, and does not replay presentation, resume or completion actions. Version-1 records remain preservation-only.

Legacy retained-media, canceled-prefetch and restart cleanup now consult history ownership. Saved-file identity aliases, including hard links, are protected. Acknowledged guards retain saved-file provenance without unnecessarily retaining temporary backup/upload-body inputs. Empty guards carry a minimal final-file snapshot rather than copying an inline POST body.

Review found an inactive job could retain a stale temporary name that aliases another job's saved file. An uninstalled pre-review 11.45 executable reproduced deletion only in its own new private fixture. The fix includes inactive temporary references in provenance discovery and blocks pruning while those references remain. That prototype is not the installed app or 11.44.

## Qualification

[Sanitized qualification record](validation/history-retirement-11.45/results.json) contains source/output hashes, program versions and assertion scope.

| Scope | Result |
| --- | --- |
| Thirteen focused native suites | 1,579 assertions passed |
| Current reader on prior-reader fixture | 4 assertions passed |
| Current total | **1,583 assertions passed** |
| Actual termination/reopen cases | **58**, including one additional reference cut |
| New history-retirement suite | 166 assertions; 28 actual child terminations/reopens |
| Actual prior 11.44 reader | 2 assertions, counted separately |
| Pre-review prototype reproduction | 2 assertions, counted separately |
| Production programs | All five built at 11.45.0.0 |
| Installed baseline | 91 files unchanged |

Coverage includes paused/completed removal with and without requested cleanup, accepted/rejected saves and lost replies, real non-delete-sharing readers, changed/shared objects, malformed operation/root/scope, exact absence proofs, cancellation while waiting for the model, stale inactive aliases and saved-file identity protection. These are native fixtures, not physical power-loss or live video/browser comparisons. The full backend suite was not rerun.

Builds and fixtures use C: and shared runtime junctions; FFmpeg was not copied. No manual cleanup deletion was performed. Qualification recorded approximately 2.36 GiB free on C: and 130 MiB on D:; these are point-in-time figures.

## Required next work

1. **Detach ordinary capture and retirement IO from the model lock.** The retry task runs in background, but the current canonical implementation still holds that lock. Preserve exact selection, runtime ownership, accepted-state revalidation, newer user intent and joined shutdown. Do not claim interface responsiveness or IDM latency parity from this build.
2. **Add bounded large-cache batches/indexes.** Current bounds remain 4,096 files and 65,536 directories; media enumeration now stops at 16,384 inspected entries. Refusal preserves history/bytes. Do not raise limits blindly or truncate accepted inventories.
3. **Complete special/containing cleanup integration.** Original-response, duplicate-owned and containing-transaction paths retain their own publication authority. Containing removal skips premature raw cleanup; their complete recovery/cleanup integration remains open.
4. **Coordinate older-writer deployment.** The tested 11.44 refusal is a specific compatibility result, not a universal migration solution.
5. **Install and validate visible parity.** Reconnect/unlock the Usama desktop before input; at its last check it was disconnected. Then measure actual completion/File Info focus, exact size, browser handoff, requests and full background work against IDM. No installed or overall parity acceptance is claimed here.
