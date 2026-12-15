# Admitted restart roots and reopened retention — 12.9

Local native build **12.9**, Chromium/Firefox source **0.75.73**. Published release remains **12.8 / 0.75.72**. The new format is an explicit native API choice for a **fresh empty root**. The normal fresh-root command/API default stays at format four; existing folders are not converted. No installer, installation, commit, push or release accompanies this milestone.

## Physical contract before record authority

Catalog format five requires typed Schema=5, RootProtocol=1, RestartProtocol=1 and a canonical root nonce. FreshCatalogRoot writes an empty preparation map, flushes the original catalog, and seals origin metadata containing both CatalogSchema=5 and RestartProtocol=1. Readiness records retain the same contract. Compatibility announces MinimumCatalogSchema=5 and the exact origin-bound-root-v1 and immutable-restart-acceptance-v1 features before the directory publishes without replacement. The format-four default keeps its original producer layout.

The reader validates this exact birth contract against the actual physical directory, owner, pinned origin/readiness records and compatibility barrier. A format-four or unbound Manager cannot promote itself by changing JSON; refusal precedes any lifetime-floor update, so repairing the mutable input permits a normal retry. The sealed protocol cannot be dropped, changed or downgraded during later saves.

Format-five inspection independently pins this physical root's actual current catalog and compares the provided parsed state. A caller cannot substitute a separately assembled JSON ledger. Initial readiness still requires the original empty catalog hash. Read-only browser inspection refuses pending initialization and never finishes permissions or readiness itself.

This contract assumes supported native writers and the existing owner/filesystem scope. It is not cryptographic authenticity against arbitrary same-owner catalog editing, fabricated security metadata or owner/administrator policy changes. A root record or descriptor alone does not prove the identity of a later stage/source object or grant deletion rights.

## Small admitted ledger, independent live owner

RestartAdmissionLedger is constructed privately by successful physical-root admission. Validate the required map, its 128-entry/8-MiB bound, every strict 64-KiB descriptor, exact attempt key/origin, stage uniqueness and closed ancestry. Shared ancestors must have consistent job/source proofs. Refuse cross-record source/acceptance/catalog aliases, changed fingerprints for one object, and artifacts aliasing the actual containing catalog. Unsupported fields, future layouts, malformed maps and open/conflicting chains refuse before forensic backup, job adoption or maintenance.

Retain only descriptor data with the admitted root's lifetime. Do not copy historical jobs, request bodies, queue/capture bodies or preferences into that retained ledger. The format-five validation read temporarily parses the complete actual containing catalog; reusing a typed pinned observation without weakening independent verification remains a startup-optimization gate.

Publication projection now combines this immutable admitted ledger with actual live accepted rows. Omitted accepted records are restored; conflicting replacement refuses. Historical generation/routing digests remain descriptive, allowing current jobs and progress to evolve. Format-four persisted fields still do not self-adopt as a trusted startup floor.

Every new format-five record must have its original PreparedRestartAcceptance and creator pins. A private, scoped enrollment permits only that exact candidate through snapshot validation; it grants no capture or IO acknowledgement and is removed on every exit. Generic root controls, detached mutable/const snapshots and equally shaped JSON cannot substitute. Validate the combined descriptor/ancestry set once at enrollment; enforce union bounds across imported, live accepted and pending records. Actual captured publication alone acknowledges a new lease. Rejection, caller abandonment and lost replies retain the established distinctions.

Imported data stays attached to the root rather than being rebuilt as original creator objects or assigned a synthetic live-publication sequence in the global address index. Live floor entries also retain their registry-lifetime stamp to reject reused Manager addresses. The zero-opt-in path uses atomic fast checks; no new timer, worker, HTTP request or pacing delay is introduced.

## Deliberate recovery boundary

Normal immutable restart producers and final acceptance publication remain disabled. For an opted-in format-five root, recoverRestarts defers legacy Committed rewriting and inventory retirement; it cannot fall through to the old mutable marker path. The old image export/verifier refuses all origin-bound formats, including five, before emitting or restoring an incomplete image. Existing formats and portable record export remain separate.

The stage/source owning handoff remains the 12.8 capability: accepting or reopening descriptor data does not reopen a creator, publish its final name, authorize parts deletion or settle all ancestors. Source and stage bytes remain unchanged in the new actual save/shutdown/reopen tests. Independent same-object claims and current consumer/provenance checks are still required before destructive IO.

## Current verification

**1,103 focused assertions pass**, counted without adding historical overlapping totals:

| Scope | Assertions |
| --- | ---: |
| Fifteen registered native suites | 1,007 |
| Actual process-loss probe | 39 |
| Actual isolated native messaging host | 57 |

The new registered root-admission suite passes **80**. It covers actual fresh roots, original native stages and writes, unowned/generic/const-capture refusal, enrollment retry, accepted rollback and reopen, rejected and lost-reply outcomes, fourteen malformed/conflicting ledger modes, eight producer cuts and seven readiness cuts. The latter cuts inject observer exceptions; they are not presented as process exits.

A separate current-Core probe passes **39** checks with **fifteen actual child exits at code 197**, without stack unwinding: eight creation boundaries and seven initialization boundaries. Real Manager admission follows published-root cuts; existing metadata and abandoned stages retain full file IDs, bytes and timestamps. These are controlled process-loss checks, not power-failure durability tests. The probe source and input hashes are tracked; integrate it into the ordinary backend runner before default/new-root production activation.

Fresh-root/origin/compatibility/boundary suites pass 52/99/69/43. All ten overlapping 12.8 native assertion sequences match exactly. Actual host checks exercise both DASH and YouTube preference-reader refusal on malformed/pending five roots, and a positive loopback DASH HTTP path from a ready five root. No browser UI, external video download, installed workflow, physical DPI/accessibility, full backend run or IDM timing is implied.

The exact frozen 12.8 root/format headers plus matching 42 Core objects fail the second identical comparison-prefix assertion: that version does not refuse an undeclared restart-protocol marker in a format-four catalog. Its first assertion matches. A separate constructor probe using those exact prior Core objects refuses both a pending and ready actual format-five root, preserving all files before forensic/recovery writes. Current probe/resource code and unchanged public Manager ABI are used; these are not complete historical application reconstructions.

Verify **457 current source pins**, **42 Core objects**, all actor/product inputs and hashes, five **12.9.0.0** resources, all **456 previous production pins** with thirteen changed-source archives, ten prior actors, previous programs and **91 unchanged installed content hashes**. Fourteen source-reconstruction patches include the changed shared fixture; exact patch bytes follow the repository checkout policy. [Sanitized qualification, reports, process probes and source snapshots](validation/restart-root-admission-12.9/results.json).

## Retained development failures and storage

The first origin actor stopped with zero assertions at its fixture directory setup. An independent probe confirmed that normal inspection opened successfully while the fixture's ownership-change access failed with Windows error 5. Grant the current owner full-control inheritance only on this private checks parent; the same actor then passes all 99 checks. Both reports/probes remain. Production root policies and source assertions were not weakened.

Stop the first owned intermediate compile after review found that a refused protocol promotion could poison a format-four lifetime floor. Reject that promotion before changing the floor, and test same-Manager retry. Preserve its completed objects and stopped partial object. Preserve a second completed intermediate cohort while changing startup retention to the root-owned admitted ledger. The final input/object/program receipts refer to the corrected source; no intermediate cohort is counted as qualified.

A later test run stops at the existing 256-MiB pre-operation reserve before starting another compiler. Lossless compression verifies raw hashes, complete queried file identity and timestamps for **347** inactive reports/documents/static libraries. D: uses WOF LZX; C: inactive top-level receipts use standard NTFS compression. Thirty-two SDK/MSVC library cache files retain exact bytes and are subsequently used by successful native links. Reported stored sizes decrease by about **379 MiB**; this is not a controlled drive-free-space benchmark, and C: free-space fluctuations are not attributed to this build or compression. No prior object deletion was retried, no files were deleted by storage cleanup, and no additional FFmpeg copy was created. Compiler, test and metadata output remain on D: through the existing reserve and unchanged compiler flags.

## Next execution gates

1. Publish an original live acceptance stage only through its own exact accepted containing proof and independently admitted format-five root; preserve all collision, reply-loss and cancellation outcomes.
2. Add qualified artifact reopening after process loss as a separate anchored capability. Match actual volume/file ID/raw length/hash, original stage/source names and complete ancestry; do not mint a CreatedRestartDraft from JSON.
3. Require every ancestor's catalog-bound preparation and matching final acceptance before any retirement. Define resolved/retired ancestry and safe bounded pruning; missing names do not invent tombstones.
4. Integrate normal restart producers and all sixteen caller/adoption lifetimes. Keep default root creation at four and existing-root conversion disabled until the complete protocol is qualified.
5. Reuse typed pinned catalog observations to reduce duplicate startup work, preserving root verification. Move destructive IO off model locks only after the actual owner/adoption fences and outside-lock cancellation/joins exist.
6. Register the process-loss probe in the ordinary runner, install a qualified major candidate, and verify actual desktop/browser/media behavior and matched IDM timing through all background work.

This milestone closes fresh-format admission and qualified startup metadata retention. It does not complete immutable recovery, normal activation or overall IDM parity.
