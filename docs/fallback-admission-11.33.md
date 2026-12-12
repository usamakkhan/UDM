# UDM 11.33: complete browser and bare-link admission recovery

Native **11.33**, Chromium and Firefox source manifests **0.74.97**. Canonical bare-link offers and raw browser add/media/sabr/adaptive requests now publish their complete request as one owned group. A lost reply after actual publication preserves the accepted download; an unpublished request restores its previous state. This closes a native recovery gap, with installed browser and IDM acceptance still separate.

## Reproduced failure

These fallback paths previously performed several intermediate saves. Browser metadata, direct-video children, refresh session state, duplicate restart intent or queued status could be attached after the first draft was already published. A later failed reply caused the caller to reject a physically accepted request, restore obsolete live state and overwrite the accepted record during another save.

The maintained comparison actor links qualified 11.32 and current 11.33 core objects with their actual compatible headers and resources. It imports no publication-proof definitions. Six cases cover a bare new link, raw browser metadata, direct video/audio, address refresh, unfinished restart and binary POST. An independent native removal is accepted in the actual containing save; its outcome is installed before inspecting the selected request. The old actor reproduces false rejection/incomplete saved intent and later overwrite. The current actor preserves the complete published request. Each actor passes **36 assertions**, with old-reference results counted separately.

## Implementation

`CanonicalAdmission` provides a scoped, manager-specific owner while the caller holds the model lock. It receives references to existing transaction, pending-presentation, Existing-offer and refresh runtime state; Manager layout and the durable catalog schema do not change. Its thread-local scope is restored on exit. Existing token, batch, CLI and automation transactions retain their own authority; nested calls do not publish early.

The outer owner defers intermediate saves until ordinary browser metadata, HLS/DASH plans, direct/SABR video and audio children, POST bytes, route/session details and refresh intent are complete. The final witness binds new/result records and related originals. It uses full snapshots for new/related trees, deltas for touched existing records and unchanged snapshots for reused Existing rows, without claiming unrelated progress changes.

Existing records are copied lazily before actual mutation. Rejected publication restores their data, child pointers, workers, speed meter and session limit, plus root membership, pending/Existing presentation and refresh runtime. Capture presentation is copied and bound only when a duplicate restart changes it. Rejected restart inventories are reconciled without retiring original bytes. Once actual publication is proven, the owner marks acceptance before retiring retained media and accepted restart ancestry. A failed acknowledgment cannot roll back this accepted generation.

Tokenized media/capture admission keeps its separate protocol. The owner covers the canonical raw handler and ordinary offer overload, not every lower-level `Manager::add` caller or all synchronization/automation workflows.

## Validation

The new suite passes **364 assertions** across 48 pre/post-publication request combinations, two nested-owner checks, eight process-exit/fresh-load cases and an explicitly started local 32 KiB raw-browser download. Every output byte and SHA-256 match. Cases include New, Existing, Ask, Numbered, unfinished and completed Replace, binary POST, proxy/session metadata, reported size/description, HLS, DASH, direct/SABR adaptive video, audio and address/media refresh. Rejected requests preserve original and unrelated files.

Eight focused suites pass **1,694 assertions**: fallback admission 364, duplicate publication 288, restart ancestry 218, batch publication 307, CLI publication 137, capture review 244, scheduled admission 89 and staged POST retention 47. With **36 current containing-save assertions**, the total is **1,730**. The qualified old 11.32 actor's 36 checks are separate. There are **51 process-exit/reopen cases** across the suites. The staged POST suite separately sends all **4,194,321 original binary input bytes** exactly once and verifies the complete response.

These are native ownership and integrity checks. Process loss is not physical power loss. They do not establish installed browser behavior, dialog latency, concurrent installed old-writer exclusion or IDM speed parity. The full backend suite was not rerun.

## Build and storage

Five native programs build at **11.33.0.0**. Four affected core translation units rebuild; the complete build pins 412 production inputs, 42 core objects, resources, product objects and test actors. Qualified 11.32 artifacts and 91 installed files remain unchanged. Both browser source manifests advance; JavaScript and permissions remain unchanged from 0.74.96. No source-manifest edit activates an installed extension.

Lossless compression of three old generated objects recovers **43,819,626 allocated bytes (41.79 MiB)** on C:, preserving exact hashes and modification timestamps. Assets and installed tools are shared through junctions; FFmpeg is not copied. No manual generated-file deletion, installer creation or installation occurs.

[Sanitized qualification and complete assertion results](validation/fallback-admission-11.33/results.json).

## Next gates

1. Reconcile synchronization and any remaining unowned outer admission saves without stealing their existing transaction authority.
2. Complete detached Existing/Cancel final-save ownership and abandoned response-file retirement.
3. Run installed browser handoffs and physical File Info/completion behavior.
4. Compare UDM and actual IDM through final background work; retain separate timing and integrity evidence.

## Follow-up: 11.34 synchronization reservations

[Synchronization replacement/restoration reservation recovery](synchronization-publication-11.34.md) now binds its complete selected/related records and changed capture presentation. Qualified 11.33 execution reproduces lost-reply rollback; current code completes the exact local files. This is separate current evidence. Synchronization result/final saves, detached Existing/Cancel, response-file retirement and installed IDM parity remain open.
