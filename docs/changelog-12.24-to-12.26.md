# UDM 12.24 to 12.26 — complete cumulative release changelog

Desktop **12.26**; Chromium and Firefox **0.75.90**. This release includes both development milestones since v12.24: 12.25 / 0.75.89 and 12.26 / 0.75.90. The browser version advances with each native milestone; browser scripts, permissions and capture UI have no functional change in this interval.

## Source history included

| Commit | Scope |
| --- | --- |
| `c729f542` | Previous v12.24 release baseline; not counted as a new change. |
| `00324316` | 12.25 live-parent continuation, real BEFORE binding and no redundant body reads. |
| `7402f953` | 12.25 clean-build qualification, reports and remaining-gate documentation. |
| `cd4527cd` | 12.26 mixed live/retired ancestry, managed finalization and the new 157-check suite. |

The final release documentation/package-record commit follows the compiled code commit. Compiled input roots are checked unchanged; qualification records identify the exact build commit rather than implying a documentation-only commit was recompiled.

## User-visible scope and compatibility

A matching Replace batch on an explicitly admitted immutable recovery root can now continue an earlier independently accepted generation. It also continues after that earlier generation's source journals have been genuinely retired. Repeated live prefixes and multiple replaced heads are published in one containing catalog write. Original current partial files, unsaved progress and descriptions survive preparation and interruptions.

These changes close recovery integration gates. Ordinary default roots remain format four. This release does not activate experimental higher formats for everyone, establish new video-capture behavior, or demonstrate improved IDM-relative download/UI speed. Destructive input adoption and retirement for atomic co-created prefixes remain separate work.

## 12.25 / 0.75.89 — independently accepted live parents

### Before and after

The released 12.24 control refuses a second matching ordinary Replace batch with `The enclosing cohort cannot invent an independent or retired parent.` The refused operation writes nothing and preserves the saved catalog and live model. 12.25 connects the genuine previously captured parent to the ordinary enclosing coordinator, retaining the original acknowledged suffix alongside the newly created source prefix.

### Capture before mutation

- Distinguish a source already created in the same native scope from an external independently accepted parent.
- Capture the external parent from the exact selected producer before its new journal or live-model mutation.
- Retain genuine reopened acceptance/source pins, the owning Manager and lifetime, native thread and producer/child identities, and the actual saved catalog fingerprint.
- Bind the captured raw live BEFORE graph to the actual oldest new source. Unsaved Description and Received may differ from the saved row without requiring a preliminary save.
- Require agreement on accepted attempt, saved/live generation parts path and final path component. Support custom temporary folders without accepting unrelated parts generations.
- Bound the live graph to 256 nodes and 32 MiB aggregate metadata. Refuse null/aliased/cyclic graphs, duplicated producers and changed object, thread, lifetime, namespace or root.

### Avoid redundant catalog-body IO

Hold the actual read-only saved catalog object, record its fingerprint and discard its text. Validation briefly opens a metadata-only name pin and checks volume, object identity and length; it does not repeatedly read or hash the body. Equal bytes in a different file object cannot inherit the old observation. The short name pin closes before actual replacement. After containing acknowledgement, an infallible private handoff releases the obsolete held catalog snapshot.

The genuine BEFORE binding already proves the source operation bytes match the original creator fingerprint. Its private match uses those proven bytes; the final observed preparation independently checks the actual oldest new source. This avoids repeated journal-body reads without weakening the source identity contract.

### One complete containing acknowledgement

Walk the real final head through the complete newly co-created prefix. Append the independently acknowledged suffix only through the parent attached to that prefix's actual oldest BEFORE owner. Retain read-only parent ownership separately from original new creators. Keep the parent's existing descriptor unchanged. Enforce the existing 128-source and 64 KiB descriptor limits. Do not invent separate descriptors or acknowledgements for intermediate co-created nodes.

The all-head coordinator prepares every candidate, enrolls only the exact authorized descriptor delta, then publishes once. Pending validation requires the original saved object; retained validation checks the current actual containing catalogue after acknowledgement. Lost replies preserve the committed state; final Stop avoids a redundant save.

### Validation and corrected experiments

12.25's clean build passed 1,467 native assertions across 18 suites, including 318 new independent-parent assertions. Coverage includes formats five/six/seven, staged/final parents, multiple heads, repeated prefixes, unsaved data, custom paths, cancellation/retry, lost replies, fresh admission and four real child-process exits. Five programs, 1,371 complete build-input pins, the actual native-host handshake and 91 unchanged installed hashes were verified.

Earlier compile failures and unmatched startup experiments remain separately documented. Assertions from old and current builds are not added together as independent current-release coverage. See [12.25 implementation and evidence](accepted-parent-enclosing-12.25.md).

## 12.26 / 0.75.90 — completed retired suffixes and mixed ancestry

### Executed old refusal

The corrected 12.25 control genuinely accepts/finalizes two generations, resolves their inventories and durably retires their original source journals. Its next matching GET batch refuses because the strict live reader cannot reopen those retired journals. It records zero containing writes and preservation of saved and unsaved BEFORE state.

The initial control retained a protected-request fixture marker while submitting GET; those requests correctly did not match. That invalid control is identified separately. Duplicate matching was not changed to force the experiment to pass.

### Read-only ancestry qualification

`ReopenedRestartAncestry` classifies the actual saved descriptor into an original live prefix and completely retired suffix. It requires the actual admitted physical root, original final accepted file for every independent historical node, exact chain tails, and completed intent/outcome records tied to existing preparation/resolution/inventory proofs.

- Reject pending intents, incomplete outcomes, missing independent final objects and non-closed retired suffixes.
- Hold the genuine independently final historical cohort and exact retirement rows; revalidate them against the actual current root before publication.
- Keep body-free original source pins for all live nodes. A historical slot may be absent only through complete retirement proof.
- Reject equal-byte replacement of original final artifacts. Preserve foreign occupants of retired source names without treating them as old creators.
- Keep borrowed actual-catalog reuse private to the native BEFORE owner. Public callers must open the real primary themselves.
- Preserve shutdown refusal through the existing trusted reader's private active-reader check. Do not grant general Manager access or temporarily clear idle/admission flags.

This grants historical read observation and original acceptance finalization. It grants no recreated creator, current-input adoption right or source-retirement permission. Existing destructive coordinators retain their stronger checks.

### Ordinary capture and managed final publication

The native parent capture now selects the ancestry reader where completed history requires it. Empty retirement maps use the original strict live reader, keeping its catalog-body read count. Actual live BEFORE ownership, saved-object name fences, custom paths, source fingerprints and acknowledgement release remain in force.

The pending worker uses its already inspected real ledger to identify relevant retirement. Ordinary live heads retain their prior strict path. Historical heads use complete mixed ancestry, supporting multiple co-created live sources above a retired tail. The older single-new-source recovery helper could not finalize those repeated prefixes.

The same actual containing coordinator writes once, preserves historical retirement rows and final objects, and finalizes staged acceptance files through managed background work. No intermediate acknowledgement is fabricated.

### New regression suite

157 local assertions cover retired suffix lengths one/two/eight, newly co-created prefix lengths one/three and three repeated batches per case. They exercise staged/final alternation, progressed unsaved inputs and original partials, two independent heads in one batch, managed publication/background drain, and fresh Manager admission.

Interruption tests cover capture, source creation, stage flush and catalog temporary flush; each preserves saved and unsaved state and permits a genuine retry. Acknowledged lost replies preserve the committed generation and avoid another Stop write. Negative tests reject incomplete dispositions and equal-byte object substitutions, preserve foreign source-name occupants, and requalify only after actual valid evidence is restored.

Five real child processes exit without stack unwinding at capture, source, staged-candidate, acknowledgement and final-publication boundaries. Fresh admission follows only the actual saved generation and can continue again while preserving current partial bytes. [12.26 implementation](retired-parent-enclosing-12.26.md).

## Source map for reviewers

| Area | Change |
| --- | --- |
| `CapturedAcceptedRestartParent.hpp` | Actual saved/live capture, original BEFORE binding, phase-specific validation and historical reader selection. |
| `RecoveryJournal.hpp` | Metadata-only check that the current primary name still denotes the held original snapshot. |
| `RestartDraftScope.hpp` | Attach a genuine external parent to the actual oldest newly created BEFORE owner. |
| `EnclosingRestartCatalogObservation.hpp` | Derive the complete new prefix and independently accepted suffix from native ownership. |
| `PreparedRestartAcceptance.hpp` | Retain qualified read-only parent facts separately from new original source creators. |
| `EnclosingRestartPublication.hpp` | Release obsolete saved-parent snapshot after actual acknowledgement. |
| `RetainedRestartPublication.hpp` | Validate the retained parent in the correct pending/acknowledged phase. |
| `ReopenedRestartAncestry.hpp` | New qualified read-only mixed live/retired ancestry service. |
| `AcceptedRestartChain.hpp`, `ReopenedRestartAcceptance.hpp` | Narrow private access for genuine historical qualification and active-reader checking. |
| `PendingRestartPublicationTask.hpp` | Complete staged mixed heads without adding reads to ordinary live-head processing. |
| `EnclosingAcceptedParentTests.cpp` | 318 independent live-parent checks. |
| `RetiredEnclosingRestartTests.cpp` | 157 ordinary retired/mixed-parent checks, managed drain and process exits. |
| `backend-tests.json`, `ci-windows-native.ps1` | Register bounded new suites; clean Windows build and focused checks. |
| Both manifests and `Version.hpp` | Paired progression through 12.25/0.75.89 and 12.26/0.75.90. |
| Architecture/execution documents and validation folders | Current gate status, actual controls, preserved failures and build provenance. |

## Release qualification and packaging

The clean Windows build passes **1,624 native assertions across 19 suites**, with five matching 12.26.0.0 programs, 1,373 verified build-input pins, an actual native-host 12.26 handshake and 91 unchanged installed hashes. Final clean 12.26 qualification and artifact hashes are recorded in [release qualification](validation/release-12.26/qualification.json), [package inventory](validation/release-12.26/package.json) and [artifact digests](validation/release-12.26/artifacts.json). The release distributes matching five native programs and Automation type library in x64 setup, both paired browser trees, this cumulative changelog and SHA-256 checksums. Unchanged runtime/media files are reused only after recorded hash verification; no new FFmpeg source/build copy is required.

The native workflow uses a clean Microsoft-hosted Windows runner, bounded test timeouts, complete tracked input hashes before/after compilation and preserved assertion reports. Qualification does not count historical failures as passes or substitute local partial builds for clean production evidence.

The setup is unsigned. The Firefox archive remains an unpacked distribution rather than a Mozilla-signed store release. Publishing does not install this PC. Reload unpacked extensions after updating and confirm 0.75.90. There is no new installed browser/UI, actual video-completeness or IDM timing claim in this release.

## Remaining work, in execution order

1. Implement consuming adoption/retirement for atomic co-created prefixes without manufacturing independent acknowledgements.
2. Migrate remaining caller families while preserving cancellation, rollback and exact original-byte ownership.
3. Qualify provenance pruning, higher-format activation/conversion and applicable process-loss boundaries.
4. Install a qualified build separately; compare dialog/focus behavior, media completeness, exact sizes and IDM timing including final background work.

Default format four remains unchanged. Completion of these recovery integration milestones is not complete inside/outside IDM parity.
