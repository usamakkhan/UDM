# Original-owner final acceptance publication — 12.10

Native **12.10**, Chromium/Firefox source **0.75.74**. This milestone follows 12.9's physically admitted format-five roots and root-owned reopened descriptor ledger. It completes original live-owner final acceptance publication only. It does not activate the normal immutable recovery producer or authorize cleanup.

## Required authority and commit point

RetainedRestartPublication::publish requires an actual live PreparedRestartAcceptance, that exact operation's containing catalog lease, a non-stopped Manager, and the independently admitted physical format-five root. Enrollment, a higher catalog sequence, an imported startup descriptor, a generic control proof or an unrelated Manager cannot substitute for acknowledgement of the actual captured write.

Authorization checks the Manager and registry lifetime, active lease, actual accepted sequence, live retained row, exact immutable descriptor, admitted root envelope and original stage owner's shared ownership block. The resulting strong owner is the canonical enrolled native owner; a raw pointer wrapped in a different shared control block is refused. A fresh lease over already retained metadata must receive its own actual acknowledgement.

The caller acquires a fail-fast per-owner publication guard before taking the model lock. Concurrent/reentrant publication refuses before it can wait on that lock. The publisher does not wait for an unresolved lease and does not join workers under the model lock. Bounded publication IO remains under that lock until caller/adoption fences permit a separate off-lock coordinator. This is an explicit remaining integration limit, not a performance claim.

Pin both ordinary, non-reparse restart and acceptance namespaces. Match the actual acceptance parent identity, not only its path spelling. Pin the original source names against their actual retained creator identities. Preallocate the returned token before final IO. Before the rename, run the observer/checkpoint, then revalidate stop/cancellation, accepted proof, root/descriptor and original creator pins. An observer cannot release the lease or change the root/descriptor and still authorize publication from an earlier check.

The nonreplacement rename of the original stage object is the commit point. A cancellation before it preserves the exact stage for same-owner retry. A cancellation signaled afterward cannot undo publication or report an invented rollback. The operation finishes binding the actual published object when possible and reports its real state.

## Original object through writer retirement and readback

RecoveryJournal::Prepared retains its original parent, writer, raw bytes, complete captured fingerprint and reader. The new private continuation is accessible only through the typed prepared owner. The public generic publish API remains one-shot, preserving its existing refusal and event contract.

After the original writer renames without replacement, retain an independent handle to that same object before retiring the write handle. Keep this bridge through observer exceptions and allocation failure. Reopen that original handle for a byte-writer-excluding reader, verify volume and full 128-bit file ID, verify raw length, rewind explicitly, and compare every raw byte against the original prepared bytes.

Copy the cached fingerprint before transferring bytes or installing the reader handle. Require its move to be nonthrowing. Install the verified reader only after all fallible fingerprint/buffer operations have succeeded. Retrying an allocation failure cannot encounter a half-transferred byte buffer or a lost original object bridge. Close the redundant bridge only after successful reader installation.

The original object's handle alone is insufficient to prove the final name. Independently pin the final filename and require its actual identity/fingerprint to match the original reader and descriptor. A same-byte foreign successor is a conflict. Neither an equal hash nor an expected basename authorizes adopting or overwriting that foreign object. Restore the actual original object to its final name in the private fixture and the same owner can converge normally.

## Explicit phases and returned ownership

PreparedRestartAcceptance exposes atomic Prepared, Published and Pinned phases. The published phase becomes visible immediately after successful rename, before a fallible reply observer. The pinned phase records successful final-name binding. No reader or writer capability is reconstructed from these descriptive phase values.

The private PublishedRestartAcceptance constructor takes the canonical owning prepared object. The result is non-default-constructible and noncopyable, exposes readonly path/descriptor/fingerprint/source count, and keeps the original final/source pins alive after the caller and containing lease are released. It exposes no cleanup, inventory retirement or source-creator constructor.

Lost replies at rename, write-handle retirement, original-object binding and final-name binding preserve real state. The same owner and valid accepted lease resume the private continuation without a second rename. Repeated successful retrieval returns the same pinned object. Releasing the accepted lease before a later retry refuses new authority; qualified reopening after owner loss remains separate work.

## Current qualification

**1,250 focused native/host/process assertions pass**, plus **76 separate browser Node checks**.

| Scope | Assertions |
| --- | ---: |
| Sixteen registered native suites | 1,154 |
| New original-owner final publication suite (included above) | 147 |
| Separate root process-loss probe | 39 |
| Actual isolated native messaging host | 57 |

Current production input pins: **458**. All five production programs report **12.10.0.0**.

The new registered RestartFinalPublicationTests exercises native chains of 1, 2, 8 and 128 generations, immutable payload preservation, unchanged source/catalog objects, exact ordered events, original-owner lifetime, idempotence, byte-write/rename exclusion, premature publication, fresh-lease acknowledgement, format-four refusal, foreign Manager/lease/owner and borrowed control-block refusal.

It also covers five pre-rename observer mutations, early/late precommit cancellation, postcommit cancellation, four lost-reply boundaries, foreign/equal-byte final collisions, a same-byte final-name successor, concurrent publisher refusal and stopped Manager refusal. Thirty-three allocation budgets inject failure after actual write-handle retirement; every case preserves the actual original published object and converges using the same original owner.

Five actual child processes exit at code 197 without stack unwinding: before final publication, after rename, after write-handle retirement, after original-object binding and after final-name pinning. Reopen the actual Manager, verify the admitted descriptor and unchanged original source, and refuse to resurrect a publisher from imported data. These are controlled process-loss tests, not power-failure durability tests.

The separate current-Core root process-loss probe runs fifteen additional child exits across fresh-root creation and readiness. The generic staging suite keeps its exact previous 144-assertion sequence, including its one-shot public API behavior. All fifteen overlapping 12.9 native assertion sequences are compared exactly. Historical totals are not added to the current release count.

Actual isolated native-host checks cover malformed/pending root refusal, request identity preservation, unchanged metadata and successful controlled-loopback DASH access. Three browser Node fixture scripts cover receipt errors, paused POST capture and exact request-context handling; they do not establish installed browser behavior.

Verify current source pins, all 42 Core objects, actor/product dependencies, resource and five 12.10.0.0 program versions. Verify previous production inputs through unchanged bytes or exact before-source archives, all previous actor/program artifacts, and 91 unchanged installed file hashes. Reconstruction patches and the private process probe source preserve their raw bytes in tracked evidence. [Sanitized results and input/artifact records](validation/restart-final-publication-12.10/results.json).

## Storage and operational scope

Build and fixture output stay on D: with a 256-MiB target-volume reserve. The private checks parent receives current-owner full-control inheritance for the existing ownership fixture; production root permissions are unchanged. Additional cached compiler/SDK libraries, tools and symbols are compressed losslessly, with raw hashes, complete file IDs and timestamps verified. The second library pass stopped at its strict post-compression assertion; only its preceding 92 verified entries are counted. The retained failed pass is not presented as a completely successful cleanup. No old rejected deletion is retried, no user download is removed, and no additional FFmpeg payload copy is created. Package staging reuses verified static/runtime payloads through links.

Publishing this milestone does not install UDM or reload browser extensions on this PC. No full backend suite, installed browser/UI, external media download, physical DPI/accessibility or paired IDM timing claim follows from these focused tests.

## Remaining execution gates

1. Add qualified artifact/source reopening after process loss, independently anchored to the admitted root and exact volume/file identity/raw length/hash. Never construct an original creator from JSON, path spelling or an equal-byte successor.
2. Require each ancestor's catalog-bound preparation and matching final acceptance before retiring any inventory. Publishing a head with a complete source chain does not publish every ancestor's independent acceptance.
3. Define durable resolved/retired ancestry, safe bounded pruning and tombstone rules. Missing files are not accepted retirement evidence.
4. Integrate normal producers and all caller/adoption lifetimes. Keep default fresh-root format four and existing-root conversion disabled until the entire protocol is qualified.
5. Move destructive IO off model locks only with original-owner/adoption fences and outside-lock cancellation/joins; reuse typed pinned observations to avoid duplicate startup parsing without weakening root verification.
6. Resume full installed browser/UI/accessibility and paired IDM performance acceptance separately. Complete parity is not established by protocol qualification.

## Exact checkout-byte audit

A post-commit Windows checkout audit found 28 inherited inputs whose Git newline conversion did not reproduce their qualified build bytes: 23 LF-only files and five existing mixed-ending files. Add narrowly scoped checkout attributes: preserve LF for the former and exact raw bytes for the latter. Stage the existing qualified bytes for the five mixed-ending inputs; comparison ignoring line-ending whitespace finds no source logic change. No historical tag or executable is rewritten. The already built programs and package remain qualified because their actual compiler input files are unchanged. The final release commit is checked against all 458 production input hashes and exact raw reconstruction patches/source snapshots before push.
