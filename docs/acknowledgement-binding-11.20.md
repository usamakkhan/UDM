# UDM 11.20: borrowed live acknowledgement binding

Native source version **11.20**, Chromium and Firefox source manifests **0.74.84**. This increment removes whole-model snapshots and whole-state replacement from acknowledgement preparation/installation. The actual Existing/Cancel UI remains canonical until original control, policy and presentation/resume coordination is complete.

## Source of lock-held work

The qualified 11.19 factory built its private before/after receipt pair under the model lock, copied the entire catalog through `Manager::snapshot`, then applied acknowledgement to that temporary copy solely to validate acceptance. Installation repeated that snapshot/application and copied all of `manager.state` before changing one decision. Histories and large protected requests therefore increased unrelated allocation, copying and destruction inside the model lock. This attribution concerns the new native coordinator; it does not establish the cause of an installed dialog delay.

## Borrowed binding

`NativeAcknowledgementBinding::validate` inspects the supported catalog metadata, current live job identities and exact before/after decision by reference. Live jobs are authoritative; stale or malformed serialized `state.Downloads` is ignored in the same way `Manager::snapshot` replaces it. Nested live job shapes are checked without constructing their snapshots. A resurrected top-level candidate, unsupported format, changed receipt or invalid required metadata rejects the transition.

For an already acknowledged receipt, validation preserves snapshot-pruning semantics. A historical browser receipt or presentation retains the decision; an uninspectable reference inventory retains it conservatively. A definitely unreferenced acknowledged decision is unavailable for a new acknowledgement, matching the prior pruned snapshot. The helper returns a binding phase, not deletion, save or acknowledgement authority. The originating completed result and manager-lifetime capability checks remain in the factory.

## Preparation and installation

The factory builds its private immutable receipt pair outside the model lock. It then acquires the lock with cancellation-aware waiting, rechecks the catalog root and borrowed live binding, and enrols the exact operation. An additional local reference keeps rejected or replaced private entries alive until after the lock is released, so their large payload destruction also stays outside that lock.

Installation copies the accepted replacement receipt outside the lock. After reacquiring it, the installer revalidates the current binding and swaps only the existing decision row. Unrelated history, original progress and settings are not cloned or replaced. The old receipt leaves the critical section in the local replacement value and is destroyed after unlocking. Actual publication proof, durable orphan handling and containing-writer semantics remain unchanged from 11.19.

The retained acknowledgement worker no longer wraps private preparation in an outer recursive model lock. Native preparation observers mark the private-pair and installation-copy boundaries outside the lock. Cancellation before enrolment cannot publish or acknowledge a request; an already durable owned publication continues to settle through the existing shutdown protocol.

## Attribution and acceptance scope

`native/fixtures/AcknowledgementBindingReference11_19.hpp` redirects only the signature of the exact qualified 11.19 `applyAcknowledgement` body. Its reference path calls the unchanged `Manager::snapshot`. The comparison therefore attributes removed allocation work within the same current native cohort; it is not a whole old-binary performance comparison.

`AcknowledgementBindingTests` compares 22 supported, changed and malformed state interpretations. Six allocation measurements cover 0, 128 and 1,024 history downloads, each with a nested track, and small versus 4,194,327-byte protected retired payloads. The ordinary C++ allocation gate includes only the synchronous measured helper calls while the caller holds the model lock. Fixture construction, IO, result serialization and timer setup remain outside the gate. Timing is diagnostic; no machine-specific microsecond threshold defines correctness.

The real acknowledgement suite also holds actual private and installation preparation, confirms that independent catalog readers proceed, changes current receipt ownership to reject stale work, and checks that unrelated metadata survives successful single-row installation. Earlier failed-write, containing-writer, staged-body, shutdown and process-loss schedules are rerun against the final sources.

Five native programs build at resource version 11.20.0.0. **2,030 native assertions** pass across sixteen actors; 409 production inputs, 42 core objects, five program objects and all actor/output hashes are pinned. The rerun records 45 process cuts. Qualified 11.19 artifacts and 91 installed files are unchanged. The six borrowed binding measurements request zero ordinary allocations; their qualified reference requests up to 18,696,766 bytes.

Final-source qualification is recorded in [sanitized evidence](validation/acknowledgement-binding-11.20/results.json). Allocation attribution is not full save latency, installed browser/dialog acceptance, physical power-loss durability or paired IDM speed including background IO. Browser JavaScript and permissions are unchanged. No installer or installation is part of this increment.

## Next work

1. Finish original controls, remembered policy and exact presentation/resume ownership for Existing/Cancel.
2. Move the actual audited dialog worker onto the coordinator after these interaction gates pass; keep unfinished Restart journal IO on its canonical path until separately owned.
3. Measure complete coordinator/save latency with large real catalogs and requests. The common snapshot writer and staged-body collector still have their own copying/IO costs; this change does not remove those paths.
4. Exclude older writers, install a reviewable candidate, then validate actual browser prompts and complete files against IDM through final background IO.


## Follow-up: Existing intent in 11.21

[11.21 / browser sources 0.74.85](existing-offer-intent-11.21.md) guards the actual presentation gap against newer successful original/queue controls and changed identity. A reference control reproduces the old unconditional-resume race. Existing/Cancel final save remains canonical; detached coordinator handoff, automatic policies/scheduling and canonical control failure publication proof remain separate gates.

## Follow-up: 11.35 selected Existing/Cancel saving

[Selected canonical/dialog-worker save recovery](existing-cancel-publication-11.35.md) now reconciles actual candidate absence, capture presentation and remembered policy, while preserving newer Pause intent. This has separate current evidence. The actual worker still uses canonical model-locked IO; detached retirement/acknowledgement and installed IDM acceptance remain open.
