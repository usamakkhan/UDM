# Exact root outcomes and Scheduler startup — 11.71

Native **11.71**, Chromium/Firefox source manifests **0.75.35**. All five programs build at 11.71.0.0. **4,638 assertions pass**: 4,545 across twenty-five native suites, 48 native-host checks and 45 fresh-root controls, including 69 process-loss/reopen cases. [Sanitized validation record](validation/root-control-11.71/results.json).

## User-visible correction

Starting configured queues at application startup previously used a plain save. If an independent prepared control caused a post-publication observer to report failure, the catalog already contained the enabled queues, queued jobs and new completion epoch, but startQueuesOnStartup rolled their live state back. Closing or later saving could overwrite the accepted startup decision.

Startup now owns one exact publication proof covering every selected queue, its job deltas and the shared CompletionWorkEpoch. A write that never publishes still rejects and restores the group. A physically published group remains accepted after reply loss. Empty startup queues are covered, unrelated queues remain unchanged, and another call after successful return performs no additional save/cycle.

The ordinary queue Start/Stop path also explicitly owns its epoch field. The existing containing catalogTransaction branch retains its outer transaction authority. This is native-model evidence, not an installed Scheduler UI measurement.

## Proof API

PublicationCatalogProof::RootRow adds a canonical root outcome alongside existing job, capture, settings, project and history bindings. A pointer binds a present JSON value; nullptr binds absence. A pointer to JSON null therefore differs from nullptr. The proof copies the expected value during preparation; the pointer is not retained for asynchronous use.

Root fields bind whole top-level values. Invalid/repeated names and the reserved schema/origin/protocol and existing typed catalog families refuse. These are outcome bindings, not a generic mutation endpoint, descriptor validator or filesystem capability. Callers still hold the model lock and own their actual decision.

Root comparisons distinguish integer from floating values, object membership, array contents/order, scalar types and absence. Signed/unsigned representations of the same JSON integer are equivalent. Nonfinite numbers, binary and discarded JSON values cannot prove a serialized JSON outcome. Structured values are compared without serializing a second body; scalar epochs avoid a traversal allocation.

The optional queueNames group extends the previous single-queue binding. Each selected name must identify exactly one actual queue; duplicate/missing group members refuse. The entire selected queue records and their shared epoch must appear in the same captured snapshot as the owned job/root/capture outcomes.

## Ownership and acknowledgement

An explicit root owner excludes overlapping pending preparations, even for equal values or an absent field. A released owner with an undecided captured writer still reserves that field until the last capture retires. Disjoint root fields can resolve together. Compatible implicit queue epoch observations may coexist; an explicit epoch owner conflicts with those dependencies in either order.

Acknowledgement still comes from the existing exact snapshot ticket through the real writer. A matching model value, unrelated publication, sequence or capture without physical publication cannot acknowledge it. controlsPublished runs before the fallible post-publication observer, so the canonical resolver can distinguish a lost accepted reply from a rejected write.

This API does not retain a new root store independently of later mutable rollback after the lease ends. An immutable acceptance protocol still needs its own validated descriptor type, lifetime floor, original-writer binding and ordered retention/retirement. No format-five reader, acceptance record or detached destructive restart cleanup is enabled here.

## Evidence

Qualification checks 434 production source pins, 42 Core objects, five products/input closures/resources, current test actors and frozen reference inputs. All twenty-two prior native suites retain their exact assertion sequences; the existing control suite adds 135 passing assertions and six real cuts to this focused run. Previous 11.70 artifacts and 91 installed files retain their hashes. The frozen failed reference is excluded from passing totals.

RootControlPublicationTests exercises changed/omitted/numerically different root values, nested arrays, null versus absence, non-JSON values, reserved fields, overlapping/disjoint ownership, abandoned captures and combined root/job/browser-routing outcomes. It publishes through the actual Manager writer and injects pre-write and post-publication reply faults.

StartupQueuePublicationTests exercises two selected queues plus an unrelated queue, with and without jobs. An independent settings control supplies the containing post-publication observer, while startup must resolve its own proof. Two actual child-process terminations cover temporary-flushed and control-catalog-written; the real Manager reopens and saves the complete old or accepted group.

The frozen 11.70 Core/resource and byte-identical 11.70 proof header reproduce the first accepted-startup live/disk rollback. The reference uses the current startup fixture, verifies unchanged header dependencies and stops at that failed assertion. It is not a full historical app or all-case reference run. The observed accepted disk state, rolled-back live state and independent accepted sequence are recorded before unwinding can save again.

Source review added non-JSON representation controls before the first new-suite run. The intermediate native preparation is not used as final build evidence; final actors use the corrected header. No new test failure is attributed to that unqualified preparation.

[Root test source](../native/RootControlPublicationTests.cpp), [startup test source](../native/StartupQueuePublicationTests.cpp), and [acceptance execution plan](restart-acceptance-catalog-binding-plan-11.70.md).

## Next implementation

Define bounded exact acceptance descriptors and raw draft fingerprints, then use this root-outcome proof to bind the original created acceptance object and accepted rows/routing through the catalog. Add a lifetime retention floor and crash-safe original-writer publication/reopen/retirement before activating a new format on fresh roots. Continue the sixteen caller-family adoption fences before unlocking destructive cleanup. See the execution plan for every required intermediate state.

No installer, installation, browser reload, full backend suite, physical UI test or paired IDM speed result is claimed. Extension runtime JS/permissions are unchanged. Build objects are compressed on C: and tools/assets are shared through existing junctions. No FFmpeg copy, manual test-file deletion, commit or push was performed.
