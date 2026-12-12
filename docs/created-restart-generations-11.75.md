# Created restart generation guards — 11.75

Desktop **11.75**, browser sources **0.75.39**. Extension runtime code and permissions are unchanged. No installation, installer, release, live browser or paired IDM timing is implied.

## Native ownership and expected generation

`CreatedRestartDraft` can only be constructed by its native factory. It cannot adopt an arbitrary reader snapshot or reconstruct its live owner from JSON. The factory validates the known original record, its job/attempt/previous identity, original parts association and the proposed next generation before creating a file. The expected job must use an attempt-named absolute parts generation logically distinct from the old generation, a paused/queued outcome and a valid destination. The canonical caller retains its existing absence check; this factory does not physically reserve the parts directory. A previous identity equal to the new attempt is refused case-insensitively.

The factory calls the actual create-new writer, retains its verified original object and exposes only seven small descriptive fields: Schema, Kind, Job, Attempt, Previous, Source and GenerationSha256. Source is the complete created-object fingerprint. GenerationSha256 hashes the canonical compact serialized complete job snapshot, including unchanged metadata and nested tracks. This is a value-generation digest, not the raw catalog hash or an accepted-decision witness. Private request bodies are not copied into the reference. Source operation and generation values reject binary/discarded/nonfinite JSON; each serialized body is bounded to 32 MiB. Cancellation propagates before and during bounded preparation.

## Direct publication and rollback

The real duplicate restart constructs its expected serialized generation before the journal-written callback. It releases that temporary full-generation copy and the extra operation JSON after native creation. Before saving, the actual job snapshot must match the created owner's generation digest.

`RecoveryJournal::pinRead` opens the canonical source read-only, checks the full actual object identity and raw length against the original snapshot, and reuses its captured fingerprint without rereading or copying its body. Its share mode excludes byte and namespace writers. It requests no DELETE access, so an ordinary reader denying delete sharing can coexist. The read pin itself cannot retire a record or become an original snapshot.

The direct canonical caller retains that pin through the actual exact-row save/proof from 11.74, including lost replies. It releases before legacy committed-marker recovery, so the existing marker rewrite remains possible. An identical-byte pathname successor cannot satisfy the original object check.

Rejected rollback first releases the read-only pin, then obtains an actual same-object exclusive claim from the original creation snapshot. Foreign, missing, busy or reader-blocked records are preserved. Closing the blocking reader allows a safe retry. Cancellation after pin adoption still leaves a live owned read pin that rollback can release and claim correctly. Releasing or retiring the owner leaves only descriptive metadata; it cannot regain a live right from that metadata.

## Verification status

The new native suite passes **51 assertions**, including non-constructibility from metadata/readers, body-free references, complete generation changes, healthy readers, read-pin/no-retirement separation, identical-byte foreign sources, release and rollback, invalid pre-creation relationships, nonfinite and oversized input, cancellation before and after pinning, and actual accepted/rejected canonical saves with byte/namespace writers blocked during publication.

**4,336 assertions pass**: 4,288 across fourteen focused native suites and 48 native-host checks, including 37 process-loss/reopen cases. All five programs build at 11.75.0.0. The 436 production source pins, test closures, 42 Core objects, prior 11.74 artifacts and 91 installed files were verified. No installation, installer, release or paired IDM timing.

[Sanitized qualification record](validation/created-restart-generations-11.75/results.json) includes every assertion, resource version, source/binary hash and compression integrity record. The prior eleven suite sequences remain intact; two additional legacy suites exercise the shared journal/discovery modes. No old test has been weakened.

| Suite | Assertions |
| --- | ---: |
| Created generation guards | 51 |
| Exact control rows | 43 |
| Duplicate publication | 288 |
| Batch publication | 307 |
| Draft creation | 30 |
| Root publication | 53 |
| Scheduler startup | 22 |
| Other controls | 135 |
| Project publication | 103 |
| Restart chains | 218 |
| Restart ownership | 81 |
| Acceptance descriptions | 77 |
| Recovery journals | 85 |
| Recovery discovery | 2,795 |
| Native host | 48 |

## Disk maintenance

Two reviewed batches compressed 60 direct older generated binaries/resources/objects using Windows LZX compression. Each retained identical bytes, file identity and modification time. No file was deleted. Neither batch traversed fixtures, source, media tools, installed files, the verified 11.74 folder or the current build. This preserves old evidence and build inputs without adding FFmpeg copies. All 60 compression attempts reduced allocation; **478,599,680 bytes (about 456 MiB)** were reclaimed. Every recorded file hash, byte length and modification time was reverified during final qualification. Measured free space can change independently as Windows and other processes run.

## Remaining protocol gates

The reference is not persisted in an accepted job row or containing disposition. A deferred containing transaction releases this local guard before its outer catalog decision; it does not yet retain the creator owner through that decision. The direct pin proves source stability during that direct save, not permanence after release or process loss. It does not bind root origin, every placement/routing semantic or a future acceptance descriptor.

Legacy committed-marker rewriting and its fresh-marker writer/read gap remain after release. Immutable acceptance, retained decisions against later rollback, higher-format fresh roots, closed/retired ancestry and all consumer adoption fences remain open. Read-only pins assume ordinary Windows share-respecting file writers; privileged writes and pre-existing writable mappings are outside this guarantee. Logical path association is not physical parts-root ownership or inventory deletion permission. Destructive recovery remains under the model lock; format five stays unsupported. This increment is not complete IDM parity or a measured speed improvement.
