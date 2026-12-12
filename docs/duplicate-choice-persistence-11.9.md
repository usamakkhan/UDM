# UDM 11.9: private numbered-copy persistence

Native source version **11.9**; Chromium and Firefox source manifest versions **0.74.73**. This candidate moves the actual owned duplicate worker's Numbered decision persistence outside the outer catalog lock. It does not migrate Existing, Cancel, completed Replace final saving or unfinished Restart journal IO.

## Behavior and ownership

The native worker revalidates its displayed candidate before enrolling a typed Numbered intent. That intent remains private: normal catalog readers continue to see the pending duplicate and its existing remembered policy until durable acceptance. Publication ownership reserves the selected job, its descendants and destination, and joins shutdown. Selected mutation/removal is refused before it can change that job. A conflicting remembered-policy change waits; unrelated settings remain writable. A once-only decision does not reserve the remembered policy.

Every participating writer overlays the intent onto its detached current snapshot. Only DuplicateOf, DuplicateQueue and Status change on the candidate. The current snapshot preserves newer notes, unrelated settings, incoming browser tokens and receipt metadata. A versioned native DuplicateDecisions record carries the operation GUID, candidate ID, Numbered choice and remember intent. Historical browser receipt IDs and presentation targets are not rewritten for this mode. Decision records are pruned from snapshots when their job leaves history.

The exact snapshot ticket is acknowledged only after its actual primary publication. A sequence number, temporary flush or unrelated save cannot prove acceptance. A containing writer can accept the decision even if its origin fails or is superseded. Resolution freezes new uncommitted captures and waits for captured writers outside the model. Live installation prepares allocating values first, then swaps the accepted delta under the model lock. It preserves current unrelated state. A lost install reply can be reconciled by an exact retry using the same operation GUID. Manager teardown retires abandoned runtime ownership after its publication lifetime drains; a new manager at the same address cannot inherit that ownership, while the saved decision remains on disk.

The opt-in context is consumed at the actual DuplicateDecisionTask boundary; nested observations gain no unlocking authority. Unowned/manual/nested calls retain the existing canonical path. The completed Replace verification improvement from 11.8 remains enabled, while its final save and the three other choice types keep their existing transaction behavior.

## Verification scope

The registered DuplicateChoicePersistenceTests actor gates real native storage at snapshot preparation, temporary flush and accepted publication. The suite covers remembered and once-only choices; private-plan failure; pre-publication failure; containing-writer acceptance and origin failure; lost save reply; exact live-install reconciliation; queued presentation failure; normal history removal; shutdown; and native protocol-2 same-job browser capture/replay.

An independent authenticated loopback transfer completes all **1,048,647 bytes**, matches its stored and measured SHA-256, and uses one accepted response without extra requests while the origin Numbered snapshot remains held before IO. This demonstrates transfer/catalog integration, not physical browser or media decode acceptance. Ten owned child exits cover private intent, prepared snapshot, temporary flush, accepted catalog publication and choice-saved, with and without Remember. These prove process-loss recovery, not storage/power-loss behavior.

The hold is injected. It demonstrates that catalog readers and containing writers can proceed; it is not a measurement of natural disk latency, dialog first paint or speed relative to IDM. The [11.8 diagnostic baseline](duplicate-choice-persistence-architecture-11.8.md) establishes the previous outer-model hold under the same actual worker; its archived 90 assertions are not a current-version rerun.

**2,460 native assertions** pass across ten actors, including **185** new numbered-choice assertions. All five native programs build with resource version 11.9.0.0. The 400 production inputs, 42 core objects, five retained program objects and 91 unchanged installed-file pins are verified. Build and qualification counts, pinned inputs and outputs are recorded in [sanitized results](validation/duplicate-choice-persistence-11.9/results.json). Source manifests advance with the native improvement; extension JavaScript and permissions do not change in this increment. No installed extension reload is implied by a source manifest update.

## Next implementation

Follow the [full duplicate-choice design](duplicate-choice-persistence-architecture-11.8.md). Completed Replace needs a typed final choice including the pinned original, dependency hash and absent backup reservation. Existing and Cancel require separate candidate-removal and presentation/outcome proofs, current original binding and explicit handling of arriving tokens. Restart additionally needs immutable parts inventory and a generation-bound journal/cleanup handoff. Do not route those choices through the Numbered-only intent or merely unlock their canonical saves.

Physical UI focus/paint, installed browser handoff, media quality/container coverage and paired IDM total/finishing/background IO remain separate open gates. No installation, installer, release or universal speed parity is claimed here.


## Implemented follow-up: 11.10 / 0.74.74

[Completed replacement persistence](duplicate-replacement-persistence-11.10.md) adds the typed completed-file Replace migration, retains its verified original pin and routes pending/orphan claims through the shared publication queries. Numbered remains supported. This document preserves its earlier version scope; removed-row decisions still require extended outcome retention and incoming-capture/presentation ownership, and unfinished Restart still needs its journal/inventory migration.
