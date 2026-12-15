# Durable original source retirement and recovery — 12.16

Local **UDM 12.16**, Chromium/Firefox source **0.75.80**. Published release remains **12.15 / 0.75.79**. This milestone implements actual opt-in source-record retirement, separately durable intent/outcome maps and fresh recovery across missing or foreign source nodes. It does not install, package, commit, push or publish a new release.

## Gap and delivered transition

12.15 retires exact original partial inventories and retains the acknowledged resolution, but deliberately preserves the immutable source/acceptance cohort. Its original-only reader rejects a missing source. Deleting those sources without another protocol would break fresh recovery and could allow an old name's later occupant to inherit deletion rights.

`RestartSourceRetirement::prepare` opens a private complete independently accepted cohort. Require every ancestor's own saved preparation and exact original final acceptance. Each original inventory must already have its durable resolution. Before enrolling a new source intent, read the actual original source, match its full fingerprint, independently recompute Parts/Files digest and require the original file count to equal Deleted + Missing + Foreign. Well-shaped saved JSON with the wrong count or inventory digest refuses before intent publication or source deletion.

The owner retains actual source/acceptance/root pins and a pointer-aware current consumer image. Retain the Manager lock, reject active jobs, pending/captured publications, a pending File Info decision, current graph/metadata changes, saved target aliases and unavailable provenance. Capture current input digests separately from historical inventory input hashes. A pending intent whose captured current consumer scope changed defers; completed outcomes remain permanent and never rearm a right when current jobs evolve.

## Fresh format-seven compatibility barrier

12.15 writers preserve only inventory resolutions, so adding source state as an optional format-six field would let an older save erase it. Add explicitly fresh `CatalogFormat::RetiredRestart=7`, RootProtocol 1 and RestartProtocol 3. Sealed origin and readiness both identify this exact birth contract. Announce minimum schema seven and these four exact features before publication:

- `origin-bound-root-v1`
- `immutable-restart-acceptance-v1`
- `restart-inventory-resolution-v1`
- `restart-source-retirement-v1`

The catalog requires three bounded maps, including empty maps: `RestartInventoryResolutions`, `RestartSourceRetirements` and `RestartRetiredSources`. Default fresh creation remains four. Existing roots are not promoted or converted. Formats five/six retain their previous supported contracts and cannot add source retirement through mutable fields. Current native host reads ready six and seven; the actual preserved 12.15 host refuses seven, accepts supported six and honors the announcement when primary state is absent.

## Two separate acknowledged containing writes

The first map contains immutable retiring intents bound to origin/job/attempt, original source and acceptance fingerprints, exact preparation and resolution digests, original inventory digest/count and current input digest. The second map contains immutable source outcomes bound to that original intent hash. Both layouts are closed schema-one records, at most 4 KiB each, 128 rows and 512 KiB per map. Reject unknown fields, future schemas, invalid/fractional counts, changed original bindings and detached outcomes.

Generalize the private exact native resolution enrollment to identify its own ledger key. Domain-separate live floor keys by ledger/attempt; the three ledgers cannot collide. The actual captured containing writer retains the native owner and acknowledges only its exact disposition, preparation digests, root contract and current inputs. A generic root proof and copied JSON cannot enroll a new intent or outcome.

Only actual publication accepts a floor, before fallible observers. Rejected writes restore the prior field and grant no acknowledgement; accepted writes with lost replies retain their real success. Live floors restore mutable omissions and reject replacement. Startup independently validates/imports the actual saved ledgers and gives them the same non-rearming retention. Keep mandatory empty maps through omission, scope floors to actual Manager lifetimes and retain the original per-map bounds.

## Native original-object claims and actual source retirement

After intent acknowledgement, transfer only this private cohort's original body-free read pins into `RecoveryJournal::PinnedRetirement`. Clone the held native object into a read/delete-sharing bridge before releasing the local stable pin. Never create a source owner from a name, fingerprint or parsed metadata. Other independent read pins still block DELETE.

Acquire every still-original source claim before deleting the first source. Reopen the actual bridge with DELETE and read-only sharing, then compare the named object with its held original volume/full file ID/length. Keep original bridges and acquired claims through cancellation/retry; do not reopen an already retained DELETE claim. A transient publication that starts and disappears invalidates the isolated discovery scope even if mutable inputs look restored afterward. Recheck pointer-aware current inputs, physical root identity/owner and provenance after callbacks and before each native disposition. Independently validate the actual containing catalog and all selected preparations/intents once for this pass, then hold a body-free native read pin that denies byte writers and namespace replacement. Pin compatibility and retain the original sealed origin/readiness and acceptance namespaces. Release this actual catalog pin before outcome publication. The guard is scoped to this synchronous claim window; it is not reusable permission over a later catalog.

Retire the exact claimed original through native file disposition and handle close. Preserve every foreign name. Record native phases before fallible post-action observations; captured execution survives the caller dropping its final shared reference. No prefix enumeration, recursive removal, neighbor cleanup, source creator resurrection or acceptance deletion is introduced.

| Outcome | Meaning |
|---|---|
| Deleted | This owner disposed/closed the exact original source link. External delete-sharing readers may still delay final kernel reclamation. |
| Missing | A durable intent exists and the old named source is actually absent. Do not claim this process deleted it. |
| Foreign | A durable intent exists but the name is now a different source generation/object. Preserve it and permanently withdraw the old right. |

Persist the separate outcome only after native handling. If a process dies after deletion but before that write, fresh recovery uses the acknowledged intent and final acceptance evidence to recognize missing/foreign nodes. It never infers authority from absence alone. A durable completed outcome permanently closes the old right, including if the exact old original is later restored through a retained hardlink.

## Separate original-only and retirement-aware readers

Public `ReopenedRestartAcceptance::open` and `AcceptedRestartChain::open` remain original-only: a missing source still refuses. A private retirement-aware opening path is available only to the native coordinator. It may leave a source pin absent only when an independently admitted exact intent backs that node. Completed outcomes skip probing the old source occupant entirely. Missing/foreign pending sources require that intent; all final acceptance artifacts, their independent saved suffixes and actual current containing preparations remain required and pinned.

Validate the actual saved retirement intent again with the physical root and accepted preparation chain. The private path does not manufacture a creator, permit ordinary adoption or remove ancestor evidence. It preserves the source and acceptance namespaces and returns no general deletion capability.

## Qualification

**1,862 focused checks pass**: 1,739 across twenty-two native suites, 39 separate current-Core root process-loss checks, 57 actual current-host checks, 22 actual current/prior host checks and five fresh-process assertions against the actual interrupted 128-generation root. The new source suite passes **150**. All twenty-one overlapping 12.15 native assertion arrays match exactly.

Exercise real 1-, 8- and 128-generation independent accepted chains with previously resolved original inventories. Qualify before deletion, acknowledge intents, retire actual original sources, acknowledge outcomes and retain all final acceptance identities/bytes/timestamps. Cover mandatory maps, live/startup rollback floors, conflict refusal, the strict public original-only reader, private retired-node recovery, successors and restoration of the actual original, missing/foreign/busy/unresolved sources, independent readers, saved hardlink aliases, changed inputs, discovery interference, caller abandonment, cancellation and actual rejected/lost-reply saves for both publication phases.

Fifteen malformed/future/detached record cases exercise actual fresh Manager admission without rewriting the rejected primary. A separate retained future root exercises actual current-host refusal. Thirteen actual exit-197 children cover preparation, before/after intent publication, original claims, before/after source retirement and before/after outcome publication. Fresh native recovery preserves a post-crash foreign successor and every original final acceptance. Thirteen additional actual exits cover format-seven birth/readiness; retry preserves all abandoned stages. The separate prior-contract probe includes fifteen actual exits. These are process-loss tests, not physical power-failure qualification.

All five programs report **12.16.0.0**. Recompile 24 affected C++ Core units and reuse 18 unchanged vendor C objects by verified hashes. Verify 466 production pins, all 42 objects, every current product/actor closure, resources and hashes; verify 464 previous pins through unchanged inputs or 20 exact archives, twenty-one prior actors, five previous programs and **91 unchanged installed hashes**. [Sanitized complete reports and reconstruction evidence](validation/source-retirement-12.16/results.json).

The initial full source actor passed 97 checks, including actual 128-node retirement, but stopped at fresh recovery after the intent publication. Preserve its exact actor/object/source/header and failed report. A fresh crash replay identifies the sole input difference: native startup adds `ConfirmationPending: false` when a saved paused job omits it. Canonicalize only absent/false idle representations on a detached source-input view; true and nonboolean flags refuse. Keep all other fields exact and retain the unmodified raw-input disposition check for each actual containing write. Add three direct confirmation checks and rerun the complete actor in a fresh root; do not weaken the process-loss assertions.

The first syntax-only probe caught an accidental substitution in the unrelated preparation lookup. Correct it before compiling any current Core object or runtime actor; retain the diagnostic, and count no runtime success from that failed probe. The initial private ACL command lacked the Windows numeric-SID marker and changed no permissions; its corrected grant applies only to the new private checks parent for the existing owner-assignment fixture. Production ACLs remain unchanged.

The corrected-but-unoptimized full actor reached the 128-node durable outcome but timed out at the 600-second whole-suite bound before complete qualification. Preserve its actor/object/header/source and log; do not count that incomplete run. Repeated full actual-catalog revalidation on each source is replaced by the scoped actual read pin above, with byte/name-writer exclusion tested directly. Keep the same 600-second suite bound. The first pin-window run passed three assertions but lacked READ_CONTROL for the owner query; preserve its failed report and inputs, then request the correct read-only handle access and compare its identity with the ordinary namespace pin. Change no ACL or elevation setting. Add monotonic retry-phase checks and expose outcome references only after durable completion.

A separate fresh current process opens the original 128-generation physical root left by the bounded interruption. It recognizes all durable source outcomes, preserves a newly placed foreign occupant and verifies every final acceptance identity, byte hash and timestamp. No root clone or synthetic descriptor is used.

Twenty-one previous-contract actors were built before the new coordinator-only fixes. Their factory records the entire production source set as a conservative context snapshot; that includes this otherwise uncompiled header. Verify every actual actor include closure and every linked Core/resource input against current bytes, retain the old wider snapshot through its exact archive and identify it explicitly as uncompiled. Their executable hashes and original assertion arrays remain preserved. The current 150-check feature actor compiles the final coordinator itself.

Build, compiler scratch and fixtures remain on D: with a 256-MiB target-volume reserve. Losslessly compress new immutable compiler/output artifacts and six frozen static copies with hashes, full physical identities and timestamps preserved; reported stored-byte reduction for those copies is 42,370,503 bytes. Create no new media-helper copy. Do not retry previously rejected cleanup. Historical storage cleanup deletes zero files. Native fixtures deliberately retire their own declared partial/source files; no normal user files or installed catalog is modified.

## Remaining execution order

1. Integrate further generation creation from qualified reopened/retired parents without reconstructing source creators. Preserve independent final acceptance evidence through that continuation.
2. Define bounded safe acceptance/descriptor pruning and permanent typed saved-provenance closure. Current final artifacts are retained; no unknown/unresolved artifact cleanup is enabled. Pending intents with changed consumers need an explicit typed reauthorization transition rather than mutation of old accepted intents.
3. Integrate all sixteen normal immutable producer/current-adoption/caller lifetimes, rollback/cancellation and outside-lock joins before default activation. Existing-root conversion remains disabled.
4. Reuse typed pinned catalog/root proofs and move bounded work off-lock only after consuming scopes and security/current-input fences are explicit. The source pass now reuses one guarded actual catalog during claims; broader typed reuse and off-lock transitions remain separate. This is not a UI hot path or a measured IDM speed improvement.
5. Install a fully qualified candidate, run real desktop/browser/accessibility acceptance and compare with IDM including all finishing/background work.

Actual source retirement and crash recovery across absent/foreign source nodes are implemented and scoped here. Acceptance pruning, normal activation and the full inside/outside IDM parity objective remain unfinished.
