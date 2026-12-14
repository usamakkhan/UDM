# UDM 12.4 → 12.8 — complete accumulated release changelog

Release **12.8**, Chromium/Firefox integration **0.75.72**. Base: published **v12.4**, commit `8685e2e7b8fb7bbffe3e95d8e91426cdddfa9e62`. Includes every local milestone since: **12.5 / 0.75.69**, **12.6 / 0.75.70**, **12.7 / 0.75.71**, **12.8 / 0.75.72**. Intermediate versions were locally built and qualified, not separately published. No historical executable is retrospectively restamped.

## Delivered scope

Strengthen the restart/recovery protocol foundation with native stage ownership, exact containing catalog proofs, live retained metadata and an owning captured-writer handoff. This release does not add a media format or redesign the extension. Browser scripts, permissions and capture algorithms are unchanged from v12.4; paired manifest versions advance with development. Normal recovery producers do not activate the new immutable acceptance protocol. Catalog formats remain compatible, normal format-five admission stays disabled and no new cleanup authority is granted.

## Current checks versus historical evidence

| Scope | Passing checks | Qualification |
| --- | ---: | --- |
| Ten native suites | 664 | Current 12.8 actors and native writer |
| Actual isolated messaging host | 48 | Current native host, controlled loopback |
| Browser Node memory/VM fixtures | 76 | Fresh release preparation |
| Full installed UI/browser/IDM comparison | Not run | No such claim |

**712 native/host checks** plus **76 separate browser checks** (788 assertions across these limited scopes). The stage suite includes five actual process-loss children, not power-failure tests. Historical 12.5 (594), 12.6 (493), 12.7 (455) results overlap and must not be added. Tracked reports include input/artifact hashes, reconstruction patches, assertion names and retained failures.

## Complete per-milestone records

The following records preserve their original qualification chronology. “Local only,” “published release remains 12.4” and “no publication” describe those original milestones; this accumulated release now publishes them together. No-installation statements remain true for this release preparation.


---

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


---

# Containing restart generation and routing — 12.6

Local native candidate **12.6**, Chromium/Firefox source **0.75.70**. Published release remains **12.4 / 0.75.68**. The preceding 12.5 source changes remain local. This milestone adds an opt-in serialized-snapshot requirement to the actual publication proof; it does not activate final acceptance publication, retained/reopen acceptance authority or format five.

## Why exact root metadata was insufficient

The existing generic root-field proof can require a preparation record's exact JSON in a catalog write. That alone does not require the same write to contain the expected complete restart generation, top-level placement, queue/capture routing or observed root envelope. A record containing hashes is descriptive unless the writer's actual snapshot is checked against those hashes.

RestartCatalogDisposition is a small immutable requirement value constructed privately by PreparedRestartAcceptance. It holds only root/job/attempt identities, the captured schema and three digests: complete generation, queue/capture routing and exact preparation descriptor. It stores no Manager pointer, creator pointer, source body, preference copy, request body or complete job graph. A copied requirement can outlive an observer safely, but remains data rather than creator or IO authority.

The descriptor digest is computed only after the original acceptance stage has been created/flushed and its descriptor parsed. Thus the requirement cannot combine one stage's descriptor with another preparation's generation/routing merely because their visible rows match. Construction finishes before successful source-cohort transfer; the existing failure/retry ownership guarantee and compile-time nonthrowing transfer checks remain in place.

## Checks against the actual detached snapshot

The requirement validates the exact observed schema, supported protocol fields and root origin. RestartDecisionSnapshot now retains its captured schema as private descriptive metadata; serialized descriptor/payload schema and decision shapes are unchanged. A schema-four observation does not match a snapshot promoted to five through mutable JSON. Manager's independent root admission still applies.

The snapshot must contain this attempt's exact descriptor under RestartAcceptancePreparations. Its bounded normalized JSON hash binds numeric types, identities, raw source/acceptance fingerprints, stage/final names, complete chain and recorded decision. This does not validate every other entry as a future retained ledger; the existing root-field proof independently binds its complete requested root delta.

The selected job must occur exactly once at the Downloads top level. The full job/track forest needs supported, comparison-case-unique hexadecimal identities and valid child types. Hash the complete typed selected row, including unchanged and opaque fields, and require its recorded attempt. Queue/routing validation reuses the original decision snapshot's framed digest, unique queue-name and selected-queue rules. Missing, null and empty capture representations remain distinct.

Reject binary/discarded/nonfinite values before hashing the selected row, routing and descriptor. In particular NaN/infinity must not serialize as null and accidentally match an originally null field. Ordinary signed/unsigned JSON integers retain the same canonical integer representation; float values remain distinct.

The new candidate catalog need not have the old Decision.Catalog file identity: publication legitimately replaces that earlier captured object. The requirement checks the actual new snapshot's generation, routing, envelope and descriptor, while the existing owned publication ticket observes whether those exact bytes were written. Matching data is still not a retained cleanup grant.

## Native publication integration

PublicationCatalogProof::prepareControl accepts an optional additional RestartCatalogDisposition. Enrollment rejects a live snapshot that no longer matches. The entry owns a const small copy, not a callback borrowing the stage owner's lifetime. containsControl checks it again against the actual detached catalog snapshot, after ordinary admission/routing overlays and before serialization/publication capture. The old root, row, queue, receipt and ownership checks remain independent requirements.

This is additive. Omitting the argument retains existing generic control semantics; passing it cannot weaken the existing bindings. Normal entries add only an empty shared-pointer field and a false branch. Generation/routing hashing happens only for an opted-in owner. No new filesystem reads, timers, pacing delay, generic callback or background worker is added to ordinary controls.

The source-owned fixture uses actual freshly minted and initialized origin-bound format-four roots and the actual catalog writer. It writes a prototype preparation root delta only inside those private fixtures. No normal recovery producer is switched to that field, no existing root is upgraded, and normal Managers continue to refuse format five. PreparedRestartAcceptance still exposes no final-publication operation.

## Retention remains an explicit gate

An accepted generic control lease proves one exact containing publication, including lost-reply recognition. It does not retain that preparation through subsequent mutable rollback, another ordinary save or process restart. The fixture deliberately demonstrates that releasing the accepted lease allows a later save to omit the root delta. That passing observation is evidence of the remaining gap, not successful durable retention.

Next implement acceptance-specific retained dispositions with a lifetime floor independent of mutable Manager state, qualified startup reconstruction, bounded descriptor merging/conflict refusal, source/inventory resolution and retained ancestry. Do not expose final publication or inventory retirement based on this lease or its sequence. Fresh format-five production/admission and all-acceptances-before-retirement still require separate qualification. The [execution plan](restart-acceptance-catalog-binding-plan-11.70.md) retains the full authority chain and caller-family work.

## Completed qualification

Seven native suites pass **445 assertions**: containing disposition 73; prepared owner 99; saved decision snapshot 79; generic root controls 53; exact control rows 43; catalog commit coordinator 46; catalog format compatibility 52. The actual isolated native messaging host passes **48**, for **493 total**. Prepared-owner, decision-snapshot and format assertion sequences match 12.5 exactly. No historical UI or other milestone totals are added.

The 73-check writer cohort covers 25 changed-snapshot modes; independent root-delta checks; allowed unrelated changes; actual save; prepublication failure; accepted lost reply; same-stage retry; rollback; copied metadata naming a different acceptance object; a foreign Manager; and overlapping root ownership. It also proves the unresolved retention limitation: a later ordinary save may omit a released accepted generic root record. That is not a successful retained ledger test.

A frozen exact 12.5 PublicationCatalogProof header and its matching 42 Core objects run the same observation fixture with the new optional requirement omitted. The first assertion matches; the second fails because changed generation metadata can still capture the old root-only proof. This demonstrates the original generic scope, not a claim that every old control needed restart semantics. The public Manager/creator/format ABI is unchanged; current fixture/typed-stage code and resource are used. This is not a historical application reconstruction.

The first current actor stopped without a final result after creating the lost-reply case. Its source, executable and partial files remain; the original native exit code/cause was not captured. The final fixture releases its historical catalog read pin immediately after preparation, before subsequent catalog/backup writes, and records cleanup failures rather than throwing them from a destructor. Per-check diagnostics now remain in its private log. The corrected actor passes; the evidence does not isolate the original exit cause. Production writer/sharing rules were not weakened.

All five programs report **12.6.0.0**. Verify **455 source pins**, **42 Core objects**, final actor/product inputs and artifacts, all **454 previous source pins** with seven exact changed-input archives, previous production artifacts and **91 unchanged normally installed file content hashes**. Ten Core units rebuild: Core, Queue, FileWorkflows, Duplicates, Transfer, Adaptive, DashManifest, Bridge, OfflineSite and CaptureAdmission. Compiler/linker run separately with the existing flags, runtime and system libraries. All new outputs use the ignored D: build area and existing media/asset junctions; no FFmpeg copy is made.

An initial preparation stopped before compilation at the existing 256 MiB free-space reserve. Lossless standard NTFS compression of two exact inactive compiler objects and completed report/log files verifies bytes, full queried file IDs and timestamps for **42 files**; none are deleted. Free-space deltas include background host activity. One owned intermediate compiler was deliberately stopped to add exact descriptor binding; its logs/header snapshot remain, and all final input/object hashes are independently verified. No partial object is treated as a final pass.

[Sanitized final build, current reports, frozen counterexample, prior input verification and storage record](validation/restart-catalog-disposition-12.6/results.json). No full backend/UI, physical DPI/accessibility, installed browser/media or matched IDM timing run is included. No setup, install, commit, push or publication accompanies this development milestone.


---

# Live accepted-preparation floor — 12.7

Local native candidate **12.7**, Chromium/Firefox source **0.75.71**. Published release remains **12.4 / 0.75.68**. This is an opt-in **live Manager lifetime** retention mechanism. It does not import a trusted ledger on restart, enable format five, publish a final acceptance or grant inventory deletion rights.

## From an acknowledgement to a retained record

The 12.6 containing proof validates one actual serialized generation/routing/descriptor snapshot. Releasing that generic lease intentionally permits later changes. The new prepareRetainedRestart path adds an explicit, separate retention contract; existing generic controls and the 12.6 non-retaining path keep their semantics.

Before any IO, allocate a bounded provisional floor row containing only this native factory's exact descriptor and small immutable disposition. Register its containing proof under the existing model/registry ownership rules. The sealed descriptor, recorded original identities, complete generation/routing and captured root envelope must match at enrollment and snapshot capture. Pending same-job/descendant and whole-ledger root owners cannot silently overlap this operation.

Only the actual captured writer's publication acknowledgement activates the floor row. Activation occurs under the same registry lock as the durable control flag, before a fallible post-publication observer, and needs no allocation. A later sequence alone, caller callback, raw stored field or unrelated successful save cannot activate a provisional row. Rejection releases an unaccepted row after its last owner/capture retires; a real retry still requires its own acknowledgement. Re-enrolling an already accepted descriptor does not forge acknowledgement for the new lease.

The floor is independent of the released control entry and mutable Manager state. After acceptance, discard the control owner normally while retaining only its small descriptor/disposition row. Full old jobs, protected requests, queue/capture bodies and preferences are not retained in the floor. The accepted descriptor records historical generation/routing digests; current job metadata and progress remain free to evolve.

## Snapshot projection and writer ordering

Manager snapshots and mutable publication capture restore omitted accepted descriptors. Conflicting replacements, invalid maps and changed root envelopes refuse. A read-only detached publication must already contain the complete accepted floor. Validation precedes mutation; any needed merge is built privately and swapped only after all retained records have been checked. Unknown or merely persisted-looking entries are not promoted into the native floor.

The latest successful writer reconciles only retained root metadata into live state alongside its checkpoint cache. This avoids repeated dirty automatic writes after an ordinary rollback/save. With no retained rows anywhere, snapshot projection takes a zero-count fast path without a registry lock or descriptor copy. Ordinary application callers do not opt in yet.

Writers captured before enrollment rely on the existing monotonic catalog coordinator: they cannot overwrite a newer accepted sequence. Writers captured while a native owner is pending must still satisfy that owner's complete snapshot condition. A matching newer writer can acknowledge the same enrolled preparation, but only after its actual validated bytes publish. Pending captured writers retain registry ownership until their own publication/retirement finishes.

Floor registration is bounded to 128 descriptors and 8 MiB of normalized descriptor data per Manager. Each descriptor already has the strict 64 KiB limit. This bound is not garbage collection: resolved/retired ancestry and safe pruning remain unimplemented. Manager shutdown performs its final normal save before removing its registry floor; another physical root at the same Manager address must not inherit those records.

## Deliberate activation boundary

Format-four persisted fields are not imported as trusted native retention at startup. Their presence cannot recreate an original creator or prove the earlier native writer. The restart fixture explicitly retains this refusal boundary. Qualified startup reconstruction must be delivered with an independently admitted new root/format contract and older-reader refusal before enabling the normal producer.

PreparedRestartAcceptance still has no final-publication method. Legacy fresh-marker rewriting remains unchanged. All required acceptances before retirement, immutable original drafts, resolved/retired ancestry, current consumer/provenance checks, caller adoption fences and safe off-lock ownership remain separate gates. This milestone closes live rollback retention, not the entire durable acceptance chain or IDM parity. See the [full execution order](restart-acceptance-catalog-binding-plan-11.70.md).

The floor owns proof data, not the original stage writer or creator guards. The source-owned fixtures keep PreparedRestartAcceptance alive through their writes. Before a normal producer uses this path, its persistence owner must retain that actual capability through every captured writer and terminal outcome, including an abandoned caller. A copied disposition alone is not a substitute. An owning handoff and qualified startup reconstruction remain required before exposing final publication or cleanup.

## Completed qualification

Seven native suites pass **407 assertions**: live floor 41; containing disposition 73; prepared owner 99; generic root controls 53; exact control rows 43; catalog commit coordinator 46; catalog format 52. The actual isolated native messaging host passes **48**, for **455 total**. The six overlapping regression assertion sequences match 12.6 exactly. Historical totals are not added, and no full backend/UI, installed browser/media, physical DPI/accessibility or IDM timing result is implied.

The floor fixture uses real origin-bound private roots and the actual native writer. It covers accepted rollback, seven conflicting field/envelope modes, detached immutable snapshots, non-adoption of unknown persisted entries, failed/lost-reply outcomes, same-stage retry, both captured-writer orders, a fresh lease over an already accepted row, 128 distinct native preparations with a 129th refusal, one containing publication acknowledging all 128, and same-address Manager reuse. Repeated unchanged automatic checkpoints cause no additional write observations. It also explicitly demonstrates that format-four reopen still does not self-adopt stored fields as a native retention floor.

The exact frozen 12.6 proof and its matching 42 Core objects run the identical final fixture with the old non-retaining containing path. Its first assertion matches; the second fails after owner release and model rollback. This is a source-level counterexample using current fixture code/resources and unchanged public Manager ABI, not a historical application reconstruction. The shared test fixture extraction preserves all 73 containing-disposition assertion records.

All five programs report **12.7.0.0**. Verify **455 source pins**, **42 Core objects**, final actor/product inputs and hashes, all **455 previous production inputs** with seven exact changed-input archives, seven previous actor artifacts, previous production programs, and **91 unchanged installed file content hashes**. [Sanitized build, current results, counterexample and storage records](validation/restart-live-floor-12.7/results.json). Eight public source-reconstruction patches preserve the previous runtime inputs and pre-extraction test source; their hashes accompany the record.

## Storage and development output

Preserve the original C: build metadata and copy only its top-level files/syntax logs to a new ignored D: metadata directory, verifying copied hashes. Recreate output links without traversing media/runtime folders. Native test roots resolve to ordinary D: paths so fresh-root ancestor admission is not weakened by the development junction. Compiler/linker/temp/test outputs stay on D:, with the same **256 MiB free reserve on the actual output volumes**. C: remains constrained; its free-space fluctuations are not attributed to this build.

Lossless compression verifies raw hashes, file IDs and timestamps for **262 reviewed documents/reports**: 98 tracked validation JSON files on D: and 164 completed private reports on C:. Standard compression was unsupported on D:'s filesystem/cluster configuration; the first ignored-error attempt reclaimed nothing. The corrected pass verifies WOF LZX stored sizes there. WOF backing attributes change, while contents/identities/timestamps remain; runtime catalogs and source code are not compressed. C: uses verified standard NTFS compression. Free-space deltas include background activity and are not allocation benchmarks.

Automatic approval review rejected deleting 36 exact obsolete test compiler objects with “blocked by policy.” The command did not run. All 36 objects and their corresponding executables are still present and hash-verified. No alternate deletion was attempted. The safe alternative retains those files and compresses completed validation documents. No files were deleted, no setup generated, and no user installation, commit, push or release was performed.

Next add an owning stage/source persistence handoff through every captured writer, then qualify startup reconstruction under the new root/format contract. Keep final publication, resolved/retired ancestry, adoption fences and destructive recovery disabled until their complete chain is proved.


---

# Captured-writer native ownership — 12.8

UDM **12.8**, Chromium/Firefox **0.75.72**. This closes the live ownership handoff left open in 12.7; it does not activate normal restart acceptance, trusted startup reconstruction or final publication.

## Ownership through actual persistence

RetainedRestartPublication requires a shared original PreparedRestartAcceptance. Before enrollment it checks the stage writer and every original creator pin. It binds the disposition before transferring the strong reference, avoiding a reference through an already moved argument. The helper takes the existing model lock and delegates to private proof enrollment; a copied disposition can no longer call that data-only path publicly.

The publication Entry retains that actual owner with its original deleter. A caller may keep its shared reference or abandon both its reference and lease: every previously captured writer keeps the same Entry, stage handle and original source handles alive. No creator is reconstructed from JSON; no source is reopened to manufacture ownership; no stage bytes are copied. Existing capture counts and terminal retirement govern release. No new thread, timer, pacing delay or background operation is added.

Actual accepted publication activates only the small retained metadata floor. The floor does not retain native handles forever. After the last lease and captured write finish, the weak owner expires and original handles close; descriptor data persists independently for the remaining Manager lifetime. Rejected writes cannot leave accepted metadata. A lost post-publication reply still retains acknowledged data. Overlapping writers cannot release one another's guard early. An uncaptured abandoned owner cannot be promoted by an unrelated save.

This wrapper is opt-in protocol groundwork. Ordinary recovery producers do not use it yet. Generic controls, catalog wire format, immutable root admission and normal format-five refusal remain in place. No final publication, recovery deletion or retired-ancestry pruning is exposed.

## Qualification

Ten native suites pass **664 assertions**: ownership 34; live floor 41; disposition 73; prepared owner 99; root controls 53; exact rows 43; coordinator 46; format 52; original stage 144; saved decision 79. The actual isolated native messaging host passes **48**, giving **712 focused native/host checks**. Separately, **76 Node browser fixtures** pass for release preparation. Historical totals overlap and are not added.

The new fixture uses real private origin-bound roots and native writes. It verifies live write exclusion, complete actual file IDs and raw SHA-256 bytes. Cases cover no capture, null/released sources, success, rejection, accepted lost reply and two overlapping captured writers. Final acceptance names remain absent. Bounded promise gates pause only fixture writers after capture. Workers join before fixture shutdown.

Frozen exact 12.7 proof plus its matching 42 Core objects runs the current ownership fixture through the old data-only path: the first enrollment check passes; the second fails because dropping the caller releases the original source/stage owner. This is a source-level missing-ownership counterexample using current fixture types/resources, not a historical application reconstruction.

All five programs report **12.8.0.0**. Current source/object/product/actor inputs and previous sources/products/actors are hash checked. The installed 91-file content baseline remains unchanged. Metadata, compiler scratch and private test roots use D:. Large unchanged media/network helpers are linked and hash verified without another FFmpeg copy. No fixture deletion is claimed.

[Sanitized reports, pins, frozen counterexample and qualification](validation/restart-writer-owner-12.8/results.json).

## Remaining authority and acceptance gates

1. Independently admit a fresh-root protocol with older-reader refusal before trusted startup import. Persisted-looking format-four fields cannot supply authority.
2. Reconstruct qualified retained decisions without minting original creators from self-authored JSON.
3. Bind immutable final acceptance publication and all ancestors before retirement; retain resolved/retired ancestry and qualify pruning.
4. Integrate normal caller lifetimes/adoption fences; move destructive IO off model locks only after its complete guard chain exists.
5. Requalify installed browser/media, dialogs, physical DPI/accessibility and matched IDM timing through all background work.

Focused checks are not full backend/UI acceptance, power-failure durability, installed browser downloads or IDM speed parity.


## Packaging, compatibility and limits

All five native executables are current 12.8.0.0 outputs. The setup uses unchanged verified media/network helpers, automation type library, third-party licenses and repository assets. Payload hashes are tracked. Both browser variants and project license/notice are included in a ZIP checked byte for byte. Firefox remains a development distribution, not a Mozilla-signed store add-on. Setup is unsigned. SHA256SUMS.txt covers setup, browser ZIP and the attached detailed changelog. Publishing does not install or reload user applications.

Trusted startup import, a compatible admitted root/protocol, immutable final publication, all-ancestor retirement, durable resolved/tombstone records, pruning and normal caller adoption fences remain open. Legacy fresh-marker rewriting is unchanged. Installed end-to-end media acceptance, exhaustive UI/reference suites, physical DPI/accessibility, elevated setup lifecycle and matched IDM timing through all background work remain separate gates. There is no universal speed-parity claim.

Storage cleanup was not part of this release request. Earlier rejected deletion commands did not execute; old objects/reports remain. Lossless compression and links avoided extra media copies. Private compiler, scratch, fixture and packaging files are ignored and excluded from Git.

## Release preparation details

The first development launcher encountered an existing-folder error through the C: development junction. Resolving the actual D: metadata root fixed that launcher path; fresh-root admission was not relaxed. The first package staging attempt refused a cross-volume hard link for a small third-party license file. The corrected packager copies only sub-1-MiB non-executable top-level support files on that specific error; production executables remain verified hard links and media/runtime trees remain links. No application change or version increment was needed for these private packaging corrections. All final five resource versions, 456 source pins, 42 Core objects and product/actor inputs are checked again before commit.

Git checkout normalized generated reconstruction patches from CRLF to LF. Preserve those patches as exact bytes through `.gitattributes`, restore their recorded hashes, and verify all sixteen patches. This release-record correction changes no native behavior, browser code, binary or version.

## Changed-file inventory

- `.gitattributes`
- `CHANGELOG.md`
- `README.md`
- `browser/README.md`
- `browser/chromium/manifest.json`
- `browser/firefox/manifest.json`
- `docs/acceptance-stage-owner-12.5.md`
- `docs/architecture.md`
- `docs/changelog-12.4-to-12.8.md`
- `docs/file-info-pending-admission-architecture.md`
- `docs/idm-parity-architecture-plan.md`
- `docs/idm-parity-execution-plan-20261107.md`
- `docs/next-major-release.md`
- `docs/release-v12.8.md`
- `docs/restart-acceptance-catalog-binding-plan-11.70.md`
- `docs/restart-catalog-disposition-12.6.md`
- `docs/restart-live-floor-12.7.md`
- `docs/restart-writer-owner-12.8.md`
- `docs/validation/acceptance-stage-owner-12.5/results.json`
- `docs/validation/release-12.8/artifacts.json`
- `docs/validation/release-12.8/browser-checks.json`
- `docs/validation/release-12.8/package.json`
- `docs/validation/restart-catalog-disposition-12.6/results.json`
- `docs/validation/restart-live-floor-12.7/baseline/reconstruct-browser__chromium__manifest.json.patch`
- `docs/validation/restart-live-floor-12.7/baseline/reconstruct-browser__firefox__manifest.json.patch`
- `docs/validation/restart-live-floor-12.7/baseline/reconstruct-native__Core.cpp.patch`
- `docs/validation/restart-live-floor-12.7/baseline/reconstruct-native__PublicationCatalogProof.hpp.patch`
- `docs/validation/restart-live-floor-12.7/baseline/reconstruct-native__RestartCatalogDisposition.hpp.patch`
- `docs/validation/restart-live-floor-12.7/baseline/reconstruct-native__RestartCatalogDispositionTests.cpp.patch`
- `docs/validation/restart-live-floor-12.7/baseline/reconstruct-native__Version.hpp.patch`
- `docs/validation/restart-live-floor-12.7/baseline/reconstruct-native__backend-tests.json.patch`
- `docs/validation/restart-live-floor-12.7/results.json`
- `docs/validation/restart-writer-owner-12.8/baseline/reconstruct-browser__chromium__manifest.json.patch`
- `docs/validation/restart-writer-owner-12.8/baseline/reconstruct-browser__firefox__manifest.json.patch`
- `docs/validation/restart-writer-owner-12.8/baseline/reconstruct-native__PreparedRestartAcceptance.hpp.patch`
- `docs/validation/restart-writer-owner-12.8/baseline/reconstruct-native__PublicationCatalogProof.hpp.patch`
- `docs/validation/restart-writer-owner-12.8/baseline/reconstruct-native__RestartCatalogTestFixture.hpp.patch`
- `docs/validation/restart-writer-owner-12.8/baseline/reconstruct-native__RestartLiveFloorTests.cpp.patch`
- `docs/validation/restart-writer-owner-12.8/baseline/reconstruct-native__Version.hpp.patch`
- `docs/validation/restart-writer-owner-12.8/baseline/reconstruct-native__backend-tests.json.patch`
- `docs/validation/restart-writer-owner-12.8/results.json`
- `native/Core.cpp`
- `native/PreparedRestartAcceptance.hpp`
- `native/PreparedRestartAcceptanceTests.cpp`
- `native/PublicationCatalogProof.hpp`
- `native/README.md`
- `native/RestartCatalogDisposition.hpp`
- `native/RestartCatalogDispositionTests.cpp`
- `native/RestartCatalogTestFixture.hpp`
- `native/RestartDecisionSnapshot.hpp`
- `native/RestartLiveFloorTests.cpp`
- `native/RestartWriterLifetimeTests.cpp`
- `native/RetainedRestartPublication.hpp`
- `native/Version.hpp`
- `native/backend-tests.json`
