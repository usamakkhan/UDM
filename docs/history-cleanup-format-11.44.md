# History cleanup compatibility barrier — 11.44 / browser sources 0.75.8

This is the compatibility and preservation prerequisite for recoverable ordinary history removal. **Normal removal does not yet generate this inventory, and automatic generic history retirement is not enabled.** The complete cleanup feature remains an active implementation task.

## Why a format barrier comes first

Removing a visible history row before deleting its owned temporary files leaves an orphan if the process exits between those steps. Recovery needs a durable private inventory in the same accepted catalog as the row's absence. A reader that understands only duplicate-choice retirement cannot safely interpret this different protocol.

Catalog format **3**, named `HistoryRetirements`, is now recognized separately from classic format 1 and duplicate-removal format 2. A nonempty `HistoryRemovals` inventory requires format 3. An empty unactivated inventory does not upgrade a classic catalog. A declared format 3 remains 3 after every pending entry has retired.

The manager-lifetime floor now uses an atomic maximum. A simultaneous or later format-2 requirement cannot overwrite an established format-3 floor. Duplicate removal planning also preserves the newer root format; duplicate retirement and acknowledgement accept supported formats at least 2, while unknown future root versions remain refused.

This is not proof that an arbitrary ancient or already-running writer is excluded. Installed owner/migration coordination remains a separate deployment gate.

## Distinct receipt contract

`HistoryRemovals` is an object keyed by the selected 32-character lower-case native ID. Every pending entry has:

| Field | Required value |
| --- | --- |
| `Version` | Integer 1 |
| `Kind` | `HistoryRemoval` |
| `Id` | Exact inventory key |
| `Operation` | Fresh 32-character lower-case native operation ID |
| `Removed` | Boolean true |
| `CleanupPrefetch` | Boolean describing the requested temporary-input cleanup |
| `RetiredJob` | Nonempty protected serialized selected job/track snapshot |
| `Inventory` | Nonempty protected serialized file/directory identity inventory |

Shape validation borrows protected strings without copying or decrypting them. It rejects wrong types, mismatched IDs, unsupported receipt versions and malformed containers. A duplicate-style acknowledgement flag cannot dismiss this inventory. Shape validation alone grants **no deletion capability** and does not establish that the protected inventory is semantically valid.

## Preservation implemented now

- Same-account recovery images include declared retired history destinations, retained outputs, external parts/media/previous files and nested tracks through the same validated visitor used for other retired inputs. Unreadable ownership refuses a partial image.
- Sealed POST-body reference discovery includes protected history jobs. Undecipherable or malformed ownership marks the reference inventory uncertain, preserving sealed inputs conservatively.
- Duplicate inventory retirement protects file/directory references held by pending history jobs. This prepares cross-protocol sharing checks; it does not certify every older canonical cleanup call site.
- Existing duplicate decisions keep their own outcome and acknowledgement protocol. No synthetic Existing/Cancel receipt is created for ordinary history removal.

## Qualification

[Sanitized qualification](validation/history-cleanup-format-11.44/results.json) verifies 417 production input hashes, all 42 core objects, actor dependency closures, resources, five product objects and all five executable hashes/versions (**11.44.0.0**).

| Suite | Current assertions |
| --- | ---: |
| HistoryCleanupFormatTests | 43 |
| CatalogFormatTests | 52 |
| ExistingCancelPublicationTests | 298 |
| PendingDuplicateRecoveryTests | 100 |
| StagedPostBodyRetentionTests | 47 |
| Total | 540 |

The five suites include 9 surrounding process-exit/reopen cases. The new 43-check suite covers malformed contracts, concurrent format-floor requests, actual current save/reopen and same-account backup/restore, sealed input references, a real format-3 duplicate Cancel and preservation of a single-link file referenced by pending history. Shared cleanup leaves the different history record and pending duplicate outcome intact; no acknowledgement is invented.

A tiny reader entry links the actual prior 11.43 core objects/resource with unchanged Core ABI/header closure. **Four separate prior-reader assertions**, excluded from the current total, prove refusal of both pending and sticky-empty format-3 profiles and preservation of every fixture file's bytes, name and modification time. This does not prove that every ancient or already-running writer is excluded.

An existing test used root format 3 to represent an unknown future format. That fixture now uses 4; duplicate-outcome version 3 remains unsupported. The first incomplete run is excluded. The new suite was subsequently expanded to cover actual cross-protocol file protection; its final 43-check report replaces the earlier 37 checks. Unchanged passing actors were retained only after executable and full input hashes matched.

Both extension manifests advance to **0.75.8**; runtime JavaScript and permissions are unchanged from 0.75.7. Prior candidate artifacts and all 91 baseline installed files remain unchanged. Build/fixtures use C: and share installed runtime tools/assets through junctions. No installer, installation, manual file cleanup, full backend suite or installed/browser/IDM timing acceptance is claimed.

This candidate remains a prerequisite, not a released automatic cleanup implementation. Normal removal does not generate these records; direct cleanup and special-owner integration must pass the activation audit below.

## Execution plan for completing generic retirement

1. **Inventory capture and selection ownership.** Audit every `removeAfterRecovery` caller. Keep containing catalog transactions and `RemovalPublicationContext` authority distinct. For ordinary removal, retain the selected inactive root and descendants. Capture only recognized native artifacts under plain, pinned directory ancestry; record stable volume/file identity, generation, size and times before publishing absence. Never include the selected final destination or previous completed file. Handle malformed legacy destinations without inventing path authority; preserve uninspectable artifacts and report the constraint.
2. **Atomic absence and pending ownership.** Add exact per-entry `HistoryRemovals` bindings to the native catalog proof. Publish selected row absence, exact browser presentation retirement, receipt and format 3 in one snapshot. An unrelated save, another operation or another ledger kind must never grant acceptance. Restore live selection/captures/inventory only when publication is unaccepted. Consume runtime offers only after acceptance. Fault before replacement and after physical publication, and retain accepted lost-reply results.
3. **Retirement capability.** Generalize the identity-checked inventory mechanics without relabeling a duplicate choice. Require exact accepted physical catalog evidence, manager lifetime, data root, selected absence, operation and protected snapshot/inventory binding. Protect all current jobs, descendant tracks, pending duplicate/history owners, final/previous paths, hard-link aliases, required directories and special captured-response owners. Audit existing direct cleanup routines before activating the new inventory. Preserve provenance when an artifact is recognized as somebody's saved final/previous file: later removal of that owner's history must not retroactively authorize its deletion as an old temporary file. Separate permanent saved-file preservation from temporarily busy/shared inputs in retry and acknowledgement rules.
4. **Deletion and retry.** Close obsolete capture handles, acquire exclusive identity-matched file handles, and delete only still-owned single-link ordinary objects. Recheck ancestry and generation at use. Missing files are already retired; changed/shared/linked/busy files remain pending. Do not reinterpret a changed file as newly authorized. Use bounded inventory and retry/backoff rather than unbounded folder sweeps. Keep live input, request bodies and special response protocols protected until their owning protocol retires them.
5. **Exact acknowledgement.** After every declared artifact is absent/retired, publish the exact pending entry's absence under its own proof. A failed unaccepted acknowledgement keeps the receipt for retry; accepted reply failure must retain acknowledgement. Crash after deletion and before acknowledgement must recover through missing-file recognition. Keep format 3 sticky after final acknowledgement.
6. **Desktop lifecycle.** Integrate one lazy managed recovery task into existing maintenance, with weak manager identity, immutable snapshots, round-robin selection, per-operation backoff, bounded error reports and joined shutdown. No dialog, offer, transfer resume or completion action is replayed by cleanup. Keep disk work outside the UI thread; avoid holding the outer model lock during detached inventory/deletion.
7. **Acceptance.** Cover normal/cleanup-requested removal, paused/completed media and tracks, accepted/rejected replies at removal and acknowledgement, actual process exits at each boundary, reopen and automatic maintenance, changed identities/directories, hard links/junctions, new owners and shared inputs, special responses, newer Pause/settings/capture state, cancellation/shutdown/address reuse, backup/restore and older-reader refusal. Verify saved files byte-for-byte. Only then activate generation of these receipts in normal removal.
8. **Installed parity.** Reconnect/unlock Usama, install an explicitly qualified candidate when requested, and repeat File Info/completion/focus/browser acceptance and IDM comparisons including all background work. The last supported runtime check still found that session disconnected; native checks do not substitute for this gate.
