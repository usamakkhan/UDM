# Native-owned acceptance preparation — 12.5

Local native candidate **12.5**, Chromium/Firefox source manifests **0.75.69**. Published boundary remains **12.4 / 0.75.68**. This milestone creates a typed unpublished preparation owner; it does not activate a recovery format, publish a final acceptance, authorize cleanup, install the app or publish another release.

## Gap addressed

12.4 supplied the actual original-writer create/flush/nonreplacement-publish/rebind mechanism. Acceptance descriptions and payloads were still parser prototypes assembled by callers. Parsed JSON, an arbitrary supplied fingerprint or a successful tuple comparison must not manufacture the live source ownership needed by the eventual containing transaction.

PreparedRestartAcceptance now constructs the candidate payload and descriptor together from an actual live original-creator cohort, a captured decision catalog and the actual newly flushed acceptance-stage writer. Its constructor is private; it is noncopyable and returned as one native owner. The underlying writer and original creators are private. There is deliberately no public final-publication command until the containing durable proof and retention contract exist.

## Preparation and lifetime

The factory takes a caller-owned vector of unique original creators by reference, in newest-first order. It validates the supported absolute acceptance namespace, a nonempty bounded cohort, every publication pin and restart namespace, consecutive same-job/parts-generation ancestry, and a closed tail. Missing or retired ancestors continue to require a separate durable disposition; they are not inferred from a missing filename.

RestartDecisionSnapshot captures the exact saved top-level generation, source, root-envelope token and queue/capture-routing digests while the original head creator is pinned. The existing strict payload parser validates the closed chain, identities, field types and 64 KiB bound before any candidate file is created. No caller supplies an acceptance file fingerprint, stage basename, payload body or generation/routing digest to this factory.

The factory then uses RecoveryJournal::prepareNew with the acceptance-candidate purpose. Descriptor stage/final names and the complete acceptance fingerprint come from that actual writer; source and decision fields come from the owned cohort and captured observation. Strict descriptor validation and decision matching finish before ownership transfers.

Only success consumes the caller's creator vector. Validation errors, cancellation, write/flush failures, descriptor construction errors and allocation failure before owner construction leave the caller's original capabilities in place. Member transfer is nonthrowing, with a compile-time check on descriptor move construction. This matters because a reader snapshot cannot recreate a lost original-creator capability. The caller can retry using the same original creators; it need not rebase a fingerprint onto a reopened path.

An interrupted stage remains on disk. The retry creates another original stage; it neither adopts the abandoned one nor deletes it by prefix. A successfully returned owner retains every source pin and the live stage writer until its own destruction. Destruction closes handles and preserves original files and the unpublished stage. Existing final records, including foreign ones, are untouched during preparation.

The namespace comparison is a placement check, not independently trusted physical-root admission. RootOrigin and decision hashes remain captured observations. Keeping the source creators and stage alive is not proof that a containing catalog write accepted them.

## Actual focused checks

PreparedRestartAcceptanceTests passes **99 assertions**. Positive cases build actual native-created chains of **1, 2, 8 and 128** generations. The fixture checks closed ancestry, names from the writer, the actual file's full volume/file identity and raw digest, payload/descriptor agreement, request-body exclusion, retained write exclusion, caller ownership transfer only on success, and unchanged original bytes/timestamps after abandonment.

Thirteen refusal cases cover empty/null/released cohorts, foreign origin, foreign placement, missing tail, reversed ancestry, a distinct job within the same restart namespace, a foreign-root creator, changed generation, missing routing queue, ambiguous saved rows and 129 supplied slots. Every refusal preserves existing bytes/timestamps, original pointer identities and all still-live source pins.

Four cancellation cuts cover validation, native creation, flush and descriptor construction after flush. Each retains the original caller creator and write exclusion, preserves any created stage without a final record, and successfully retries with the **same** original creator capability. A separate case preserves a foreign final record.

The first fixture incorrectly tried to use a stable RecoveryJournal snapshot while the stage's original writer remained open. Windows correctly refused after the first four assertions. Production sharing was preserved. The fixture now performs a share-compatible observational read, independently queries the complete actual file identity and raw hash, and explicitly verifies stable snapshot refusal. An attempted rerun then correctly refused the preserved nonempty output directory; a fresh root with the matching actor passed. The original failed result/source/actor remain retained.

A first 78-check preparation cohort passed before the retry lifetime was strengthened. That intermediate implementation consumed creators on failure; it is superseded. The final 99-check actor and six rebuilt regression actors use the final source pins. Historical passing counts are not added to the final total. [Sanitized final build, results and retained intermediate evidence](validation/acceptance-stage-owner-12.5/results.json).

## Integration status and next work

This typed factory is a protocol prerequisite, exercised through native fixtures. Normal restart recovery does not yet invoke it, and normal Managers still refuse format five. Legacy fresh-marker rewriting remains unchanged. No installed-browser or IDM speed claim follows from these tests.

Next, bind this exact original stage and source cohort through an acceptance-specific containing publication proof that validates the serialized root delta, complete accepted rows and routing. Retain that disposition independently of mutable Manager rollback and later writes. Only then add a typed publication gate, fresh-format producer/reader compatibility, all-acceptances-before-retirement and durable resolved/retired ancestry. Caller-family adoption fences and safe off-lock lifetime work remain necessary. See the [full execution order](restart-acceptance-catalog-binding-plan-11.70.md).

### Next implementation gates

1. Add an acceptance-specific containing proof rather than exposing the generic lease as a publish token. Bind this owner's complete descriptor, exact top-level generation, relevant routing and admitted envelope to the actual serialized snapshot. A passed `resolve()` on some other lease or a newer sequence cannot satisfy it. Rejection must leave the stage and caller source ownership retryable; reply loss must resolve the same actual writer.
2. Extend retention independently of the ordinary control lease. `PublicationCatalogProof::captureLocked` currently skips already durable control entries, and `retire` can erase a released entry after its captures finish. Thus retaining the generic lease, keeping a descriptor in live Manager state or checking `acceptedSequence()` does not prevent a later rollback/save from losing the accepted preparation. The acceptance floor needs its own persisted merge/validation rule and startup reconstruction from a qualified root.
3. Exercise the real catalog writer with omitted/changed descriptor, generation, queue, capture route and root-envelope cases; before-write failure; successful publication with a lost reply; an overlapping writer; containing rollback; and a later unrelated save. Check actual durable bytes and source/stage pins, not merely callbacks. Retained decisions must stay bounded and body-free. Do not restore stale full catalog snapshots to keep one preparation alive.
4. Add final publication only through that typed retained outcome, retaining the original writer/parent and source cohort. Existing stage collision, original-object rebind and exact readback rules remain mandatory. An equal-byte foreign final record is a conflict. A partial chain must not publish or retire only the convenient subset.
5. Deliver fresh format-five admission and all its older-reader refusals before enabling the coordinator in normal recovery. The mutable live schema cannot promote an already admitted format-four Manager. Existing roots remain unconverted. Durable resolved/retired ancestry and current-consumer/adoption validation must precede the first inventory retirement.

These gates are intentionally still open. The final owner in this milestone cannot call publication or cleanup, so the new factory does not bypass them through a convenient parser result or generic save.

## Completed build qualification

Seven final native suites pass **546 assertions**: owner 99, original-writer stages 144, draft creation 30, saved decision snapshots 79, acceptance descriptors 77, current-anchor matching 65 and catalog formats 52. The actual isolated native messaging host passes **48**, for **594 total**. Six regression assertion sequences match 12.4 exactly. The stage suite includes five actual child-process exits; these are not power-loss tests.

All five programs report **12.5.0.0**. Verify **454 source pins**, **42 Core objects**, current actor/product inputs and artifact hashes, all **453 previous source pins** using four exact archives for changed inputs, previous production artifacts and **91 unchanged installed file content hashes**. Retain eight intermediate actor artifacts, the failed first fixture and the superseded 78-check reports. Full backend/UI, physical DPI/accessibility, installed browser and matched IDM measurements were not rerun.

Transfer, DashManifest and Bridge rebuild for the version/include closure. Compiler and linker run sequentially in separate processes with the existing flags, runtime and system libraries. New intermediates and program/test outputs reside in the ignored build area on D:, reached through a private development junction; an empty new output directory was moved before linking. Existing installed media/assets are referenced through junctions. No extra FFmpeg copy, file deletion, installer or user-app modification is included.
