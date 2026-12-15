# Exact restart inventory resolution and retained outcomes — 12.15

Local **UDM 12.15**, Chromium/Firefox source **0.75.79**. Published release remains **12.13 / 0.75.77**. Five native programs build. This milestone adds an explicit opt-in inventory retirement/resolution path and its durable, rollback-resistant catalog acknowledgement. No normal source/acceptance retirement, automatic migration, installer, installation, commit, push or release is enabled.

## Why a new persistence contract is necessary

12.14 proves that every ancestor has its own independently saved preparation and original final acceptance. It does not close the old inventory deletion rights or permit forgetting an immutable source record. Without a durable outcome, a crash after deleting one old partial could lead recovery to reconsider a successor later placed at that name.

A standalone marker is insufficient: its identity and status could be detached from the real containing publication or lost through mutable rollback. Store the outcome in the actual catalog, acknowledge its exact native containing write and retain its immutable data independently of the caller. Startup must import and preserve that same outcome.

Older format-five writers do not retain the new field. They could erase it during a later save even though they currently defer immutable recovery. Therefore this milestone introduces an explicitly fresh **format-six** birth contract, rather than adding an erasable optional field to existing format five. This is a storage format, separate from the app's 12.15 release number.

## Fresh format six and older-reader barrier

Add `CatalogFormat::ResolvedRestart=6`, `RootProtocol=1` and `RestartProtocol=2`. The physical original producer alone creates it. Its sealed origin and readiness metadata both record CatalogSchema 6 and RestartProtocol 2. Its compatibility declaration requires minimum catalog schema 6 and exactly these features:

- `origin-bound-root-v1`
- `immutable-restart-acceptance-v1`
- `restart-inventory-resolution-v1`

The initial catalog contains empty `RestartAcceptancePreparations` and mandatory `RestartInventoryResolutions` objects. Manager admission independently checks the actual physical directory, sealed metadata, compatibility and pinned containing catalog. Missing or unsupported ledgers refuse before normal adoption. Even an empty resolution map is restored when a mutable snapshot omits it.

Existing formats four/five are not converted or promoted. A mutable Schema/RestartProtocol change cannot replace the admitted birth contract. Format five cannot announce resolution support by inserting the new field. The normal fresh-folder default stays **format four**. All existing public format-five acceptance APIs remain supported; their native creation, saved-decision binding, final publication and actual reopening now also recognize the explicitly admitted six contract.

The actual preserved **12.14 native host** refuses a real ready six root. Both current/prior hosts honor the minimum-schema announcement if primary state is absent. The current host rejects future resolution records and uninitialized six roots before media lookup, while a ready six root reaches controlled loopback DASH HTTP. File bytes and write timestamps remain unchanged. This is actual host evidence, not a claim that the old installed desktop UI was exercised.

## Supported scope and native ownership

`RestartInventoryResolution::prepare` accepts a captured shared owner of a complete `AcceptedRestartChain`. There is no public constructor, copy route or JSON-import factory for the native resolution owner. Every required original source and final acceptance is already stable and independently catalog-bound before any partial-file claim is attempted.

Require an idle canonical model scope, no active transfer owner, no pending captured/unresolved catalog writer, and no other physical publication scope. Retain the model lock and a native discovery lifetime throughout the pass. Capture a pointer-aware live input image plus digests of the complete Downloads, Queues, BrowserCaptures and HistoryRemovals representations and the root contract. Unknown/ambiguous current ownership refuses.

The captured shared cohort survives caller abandonment. The returned resolution owner retains that cohort, root, small proof records and input/preparation digests. It retains no Manager pointer, source text, protected request body, complete job/routing graph or mutable partial-file handle after preparation returns.

This is bounded synchronous IO under the model lock. It is not used by a UI timer or ordinary format-four workflow. No background worker, browser request or speed-pacing change is introduced. Off-lock integration still requires explicit consuming scopes, cancellation fences and joins outside the model lock.

## Inventory extraction and all-before-any preflight

Read one original source snapshot at a time and compare its full raw fingerprint with the accepted source node. Strictly parse its known original restart layout. Extract only declared Parts and Files metadata; release the source text and Before/request body before proceeding to another source.

Require the Parts folder to match the original Before generation and belong to a canonical root parts generation or ordinary custom `UDM-parts` generation. Reject alternate streams, non-normal/relative paths, unsupported names, missing original file identities, inconsistent sizes, duplicate names and cross-inventory object aliases. At most 65,536 declared files are supported across the complete pass. Larger/unsupported inventories defer rather than being partially accepted.

Pin ordinary directory ancestry through native handles without following reparse points. A linked namespace is not an owned inventory directory. Distinguish a genuinely absent path from unavailable/denied metadata. Current live paths, physical aliases and history/saved provenance protect files; any such protection or uninspectable provenance defers this pass. Permanent closure based specifically on proved saved provenance remains a future typed outcome; the current code does not label an unknown boolean protection result as completed cleanup.

Acquire every still-original file claim before the first deletion. Each claim requests DELETE with read-only sharing and verifies the complete recorded volume/file ID, size, creation time and write time through that same handle. A busy writer, incompatible reader, pending/linked file or unsupported identity aborts preflight, releasing its partial claims without deleting any inventory.

Recheck current inputs after observations and before each handle retirement. The discovery lifetime, retained graph pointers and input digests reject reentrant input changes, even when a caller later restores similar JSON. There is no prefix enumeration, recursive directory removal, unknown-neighbor cleanup or path-based replacement of an already claimed object.

## Terminal rights, not a claim that every name is absent

Each original declared right has one of three terminal outcomes:

| Outcome | Meaning |
|---|---|
| Deleted | Native disposition and this owner's handle close succeeded for the exact claimed original. Other delete-sharing external readers may still determine final kernel reclamation. |
| Missing | The old named object is genuinely absent. Permanently withdraw this original right; do not infer authority over a later occupant. |
| Foreign | The current name identifies a different object or file generation. Preserve it and permanently withdraw the old original right. |

Withdrawn rights are not renewed if the old original itself is later restored. They also do not prove an absent file was previously deleted by this app. Current/provenance protection, missing identity, malformed input, busy objects and unknown metadata are deferrals, not one of these terminal outcomes.

Only after all declared rights have completed does preparation return a native candidate. If cancellation or process loss interrupts a partial pass, all immutable sources/acceptances remain present and pinned until the executing owner retires. Fresh recovery can re-read those exact original inventories, classify genuinely absent/foreign old names and continue without deleting successors. No source record is removed merely because its partial files are absent.

## Durable resolution record

The containing `RestartInventoryResolutions` map uses canonical attempt keys. Each closed schema-one record has:

| Field | Binding |
|---|---|
| Schema / Kind | Integer 1 / `UDM resolved restart inventory` |
| RootOrigin, Job, Attempt | Exact independently saved preparation identities |
| Source / Acceptance | Full original fingerprints from that preparation |
| PreparationSha256 | Digest of the exact typed preparation |
| InventorySha256 | Digest of original Parts and Files metadata |
| InputSha256 | Digest of the captured current-input digest set |
| Counts | Exact bounded Deleted, Missing and Foreign outcomes |

Each record is at most 2 KiB; the map contains at most 128 records / 256 KiB of record data. Reject unknown/future fields or schema, invalid kinds, foreign fingerprints, changed preparation bindings, unsupported digests and negative/fractional/oversized counts. Duplicate decoded JSON names still fail the existing catalog parser. Counts/digests are durable data, not an exposed deletion capability.

## Exact containing acknowledgement and lifetime floor

`commit` captures the actual native resolution owner, independently revalidates the physical accepted chain and exact input scope, and enrolls its typed disposition before the real save. Its serialized proof binds the proposed records, each preparation digest, root contract and complete captured current-input digest set. A generic root-control proof plus identical copied JSON is insufficient.

Allocate each provisional floor before publication. The actual captured catalog writer retains the native owner/cohort. Only its exact successful control publication marks the floor accepted, before fallible post-publication observation. An unrelated writer, rejected save, changed generation/routing/current-input snapshot or borrowed JSON cannot acknowledge the outcome.

Rejected publication restores the owner's prior resolution field and releases unaccepted floors; the immutable source cohort remains retryable. An accepted write with a lost reply remains actually accepted. Mutable omission is projected back from the accepted floor; conflicting replacement refuses without changing primary bytes. Releasing caller/lease/native handles cannot erase accepted data. Root-lifetime reconciliation and shutdown remove only the corresponding process-local floor. Fresh actual admission validates/imports persisted resolution rows and supplies the same retention floor without the old caller or process-local owner.

Already durably resolved originals are never re-probed as inventory candidates. A retry preserves the original record and every later successor. A different conflicting outcome is not merged or used to rearm a right; a fresh qualified read must recognize the actual saved resolution instead.

## Current qualification and retained corrections

**1,703 focused checks pass**: 1,589 across twenty-one native suites, 39 in the separate current-Core root process-loss probe, 57 actual current-host checks and 18 actual current/prior format-six host checks. The new inventory suite passes **123**. All twenty overlapping 12.14 native assertion arrays match exactly.

Exercise actual native independent preparation, containing acknowledgement and final publication at chain lengths 1, 8 and 128, with two inventoried original partials per generation. Verify real handle retirement, unchanged immutable source/acceptance identity/bytes/timestamps, no catalog write during candidate preparation, actual resolution publication and no protected request/body in the returned proof records.

Cover live/startup floor retention, mutable omission/conflict, saved aliases, busy readers/writers, missing identities, unmanaged/custom/linked paths, current-input changes and invalid provenance. Missing, equal-byte successor and modified-original cases preserve the other object. Restore the actual old original after resolution and confirm its right remains withdrawn. Four cancellation cuts and rejected/lost-reply saves retry through the actual native path. A structurally correct copied record plus a generic lease is refused.

**Thirteen actual exit-197 children** cover six format-six creation boundaries and seven readiness boundaries; fresh native admission finishes or recognizes readiness and preserves every abandoned stage. **Nine more actual exit-197 children** cover preflight, before/after file retirement, result/enrollment, before save, flushed temporary, real control publication and acknowledgement. Fresh recovery converges and preserves post-crash successors. These are process-loss tests, not physical power-failure validation.

The first inventory actor passed 16 checks but stopped before the 128-node retirement because its private fingerprint helper capped the primary at 1 MiB. Preserve that exact actor/object/source and failed report. Use the production 32-MiB snapshot bound only in the helper, then run a fresh fixture with the final actor; no production limit or assertion is weakened. The initial scope/code-review corrections and all qualified production bytes remain distinguishable through source snapshots and raw reconstruction patches.

Recompile **24 affected C++ Core objects**, reuse 18 unchanged vendor C objects by verified hashes, and rebuild all five production programs as **12.15.0.0**. Verify **464 production pins**, complete program/actor closures, resources and artifacts. Verify 461 previous production inputs through unchanged files or sixteen exact archives, twenty previous actors, five prior programs and **91 unchanged installed hashes**. The actual old host's preserved digest is also verified. [Sanitized qualification and reports](validation/restart-inventory-resolution-12.15/results.json).

Keep build/fixture/compiler scratch on D: with the existing 256-MiB reserve. Grant inheritable full control only on this private checks parent for the existing owner-assignment fixture. Losslessly compress 23 inactive historical compiler/debug files with raw hashes, physical identities and timestamps preserved; reported stored-byte reduction is **1,337,660,611 bytes**. No historical cleanup deletion is attempted. Native tests do create and retire their own declared partial files; that is separate from storage cleanup. No media-helper copies, installed-file changes, full backend/UI/browser acceptance or IDM timing claim accompany this local milestone.

## Remaining execution order

1. Add durable source-retiring/retired states and tombstones with their own older-reader/writer barrier. Before any original source deletion, independently verify its exact source fingerprint, inventory digest and count consistency against the actual resolved record, current consumers and complete accepted ancestry. Missing sources need an explicit durable disposition; the record's JSON alone grants no new IO right.
2. Transfer the actual pinned original source into a private native claim without adopting an equal-byte successor. Persist the retiring disposition before deletion; recognize real deletion/reply loss only from that disposition. Preserve final acceptance/ancestry evidence needed by descendants.
3. Define bounded safe pruning and a typed permanent saved-provenance closure. Do not erase unknown or unresolved sources/stages, replace resolution records, or infer retirement from absence.
4. Support a further generation from a qualified reopened parent without recreating old source creators. Migrate all sixteen normal producer/current-adoption/caller lifetimes, rollback paths and outside-lock joins before enabling a normal new-root workflow. Existing-root conversion stays disabled.
5. Optimize typed pinned-catalog reuse and move bounded work off-lock only after consuming/ownership fences are explicit. Then install a qualified candidate and compare real desktop/browser/accessibility and IDM timing through all finishing/background work.

This closes the scoped original inventory retirement and retained resolution stage. It does not complete source/acceptance retirement, normal immutable recovery activation or the full inside/outside IDM parity objective.
