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
