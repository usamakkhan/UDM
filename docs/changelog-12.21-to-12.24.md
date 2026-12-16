# UDM 12.21 → 12.24: cumulative release changelog

Desktop **12.24**; Chromium and Firefox **0.75.88**. This release includes every committed development change after v12.21, including milestones 12.22 and 12.23. Those intermediate versions describe recorded development deliveries; this release does not create retrospective release tags or relabel their binaries.

## Version and delivery ledger

| Milestone | Browser version | Work included |
| --- | --- | --- |
| 12.21, previous release | 0.75.85 | Genuine exact-byte proposed-catalog observations and native enclosing ownership; baseline for this comparison. |
| 12.22 | 0.75.86 | Retain original co-created source ownership and prepare flushed acceptance candidates from the actual enclosing observation. |
| 12.23 | 0.75.87 | Integrate all-head preparation into one containing publication; fix acknowledged-reply-loss checkpoint ordering; reject invalid scope calls before locking or writing; make clean Windows builds reproducible. |
| 12.24 | 0.75.88 | Add and qualify the native read-only accepted-parent/unsaved-BEFORE capture component. It is groundwork for a later continuation bridge, not activation of repeated independent-parent restarts. Package the cumulative source and matching programs. |

All five production programs must carry 12.24.0.0: UDM, NativeHost, Monitor, SetupHelper and Automation. The two extension manifests advance together. Browser JavaScript, styles, permissions and capture algorithms have no functional changes in this interval; their version increments account for the paired desktop improvements.

## 12.22: prepare acceptance from the actual native observation

### Preserve the original creators

The enclosing restart frame and the prepared acceptance owner now share ownership of the same native source objects. The code does not reconstruct a creator from saved JSON, a descriptor or a source file. Preparing a selected final head follows its complete co-created chain and keeps every original source pinned independently of the enclosing stack frame.

This covers one or several selected jobs and multiple generations created within one containing operation. An intermediate generation cannot impersonate the final head. A chain created by an earlier independently completed operation does not acquire co-created status merely because its identifiers match.

### Bind preparation to genuine serializer evidence

Preparation uses the actual proposed serializer bytes and their observed native file identity. It creates/opens the acceptance directory relative to the already admitted, pinned physical root, rejects reparse/non-directory substitutions, holds the namespace against replacement and verifies that the prepared writer has the same physical parent.

The existing acceptance preparation path writes and flushes the original candidate. Its descriptor records the original acceptance fingerprint and disposition. Native row, routing, root, source identity and BEFORE ownership checks continue to apply. A copied JSON object is insufficient authority.

### Refusal and retry rules

Reentrant, duplicate, late, foreign-context and namespace-substituted preparations refuse. A successful preparation consumes that head's preparation slot. Failed candidate creation/flush leaves the original scope ownership usable and releases the attempted slot for a valid retry. Prepared ownership survives scope release until its last actual owner is released.

Preparation alone supplies no containing acknowledgement, final-file publication, input-adoption permission or source-retirement permission. Milestone 12.22 deliberately stopped before normal admission enrollment; 12.23 supplies the next integration step.

## 12.23: publish the whole native group in one containing write

### Separate proposal bytes from final containing bytes

An acceptance descriptor contains the fingerprint of the catalog used for its decision. Adding the descriptor changes the catalog hash. The final catalog therefore cannot recursively fingerprint itself.

The new coordinator uses two explicit native serializer roles:

1. Run the actual snapshot, admission, duplicate and proof overlays and bounded serializer to obtain a proposal. This proposal performs no physical primary-catalog write and acknowledges no writer sequence.
2. Observe that genuine proposal and prepare every selected head's complete closed cohort from its original native owners.
3. Register one private native group identity on the actual containing control. Only the coordinator can bind retained owners to this group; unrelated overlapping controls remain invalid.
4. Enroll descriptors one at a time using the actual proposal projection, including browser-routing overlays. Preserve the original model metadata and all row/root/routing fences.
5. Freeze a new immutable containing image with the authorized descriptor additions and publish that exact image in one primary write.

There is no preliminary primary save. The proposal fingerprint and final containing fingerprint intentionally describe different objects. An arbitrary projected snapshot is rejected unless accompanied by the genuine private native ownership group.

### Resolve acknowledgement before rollback

All selected bindings must be included in the same containing publication. Before acknowledgement, failure restores the owned metadata map and lets the caller restore its original producer graph. After acknowledgement, a lost reply preserves the accepted state instead of rolling back a generation that was actually saved.

Fallible final acceptance-file rename/publication is kept outside that acknowledged stack rollback window. Existing managed publication can finish each genuinely retained stage separately. Group acknowledgement must remain atomic; the implementation treats a contradictory mixed acknowledgement as an invariant failure, rather than reporting a false success.

### Remove the redundant shutdown write

The executed old witness saved the containing catalog once, then saved it again during Manager::stop after an acknowledged lost reply. The model and saved bytes already agreed, but the cached checkpoint had not been installed before the optional reply callback threw.

The fix installs the proven checkpoint and publication evidence before invoking optional reply observers. The existing infallible staged post-body adoption hook retains its ordering. The corrected witness records **one total physical catalog write including Stop**, compared with **two before the fix**, and confirms agreement between the live model and saved bytes. This is a measured write-count improvement; it is not a new claim about wall-clock download speed.

### Reject invalid scopes before side effects

An executed direct-coordinator counterexample previously rejected a foreign/empty scope after one catalog write. The coordinator now requires the original Manager and nearest current-thread scope before model locking, followed by an active nonempty immutable cohort before enrollment.

The corrected same witness refuses with **zero catalog writes**. Dedicated cases cover foreign, empty, expired and wrong-thread scopes. The thread case holds the model lock while joining the other thread so an accidental lock-before-refusal would be exposed as a deadlock.

### Actual ordinary-admission result

The unchanged admission audit now passes its desired assertions. A fresh experimental format-seven root saves one native preparation descriptor in its first containing catalog write, retains the original source receipt and preserves original partial bytes. Default format-four behavior remains unchanged. Independent accepted-parent continuation remains refused; the audit does not establish otherwise.

## 12.24: capture the real accepted parent and live BEFORE

The new CapturedAcceptedRestartParent component holds a genuine read-only ReopenedRestartAcceptance together with the exact selected native producer, owning Manager, root, thread, lifetime and saved primary-catalog fingerprint. It captures the producer's live raw metadata, which may legitimately contain unsaved progress/description changes, without adding an extra preliminary save.

The capture verifies a unique saved producer row, matching restart identity and generation parts path, actual reopened acceptance/source artifacts and an acyclic bounded native child graph. Validation rejects a changed saved catalog, changed live BEFORE data, changed child links, another Manager/thread or a replacement Job object with equal JSON.

A genuine newly created draft can be checked against that capture: it must have its actual generation pin, job identity, previous accepted attempt, original journal namespace and exact source fingerprint. Its recorded BEFORE must match the captured native BEFORE digest. The operation neither publishes a catalog nor retires original input bytes.

**Integration boundary:** this component is not yet connected as a consuming independently accepted-parent continuation in the ordinary containing coordinator. It does not recreate the parent's original creator capabilities, grant adoption/retirement permission, bridge retired sources or lift the existing experimental-root continuation refusal. Seven focused component assertions cover the implemented contract; release qualification also rebuilds/runs it with the production Core.

## Build and development infrastructure

### Source map for review

| Source area | Change and review focus |
| --- | --- |
| `native/RestartDraftScope.hpp` | Shared original native source ownership, private capture guard, coordinator declaration and routing of immutable nonempty cohorts. Legacy/empty paths retain their existing route. |
| `native/EnclosingRestartCatalogObservation.hpp` | Genuine final-head selection and preparation-window enforcement; keep the complete same-operation source chain. |
| `native/PreparedRestartAcceptance.hpp` | Retain the same shared native creators rather than reconstructing them; preserve existing unique-owner preparation paths. |
| `native/EnclosingRestartCatalogImage.hpp` | Explicit proposal/containing roles, private checkpoint access and frozen-image capture lifetime. |
| `native/EnclosingRestartPublication.hpp` | One all-head coordinator: validate context, prepare proposals, enroll the exact group, publish once and resolve acknowledgement-aware restoration. |
| `native/PublicationCatalogProof.hpp` | Private native group identity and guarded projected-snapshot enrollment; ordinary ungrouped retained publication keeps its previous restrictions. |
| `native/Core.cpp` | Include the coordinator implementation, avoid physical IO for proposal images and install checkpoint evidence before optional reply callbacks. |
| `native/CapturedAcceptedRestartParent.hpp` | Read-only native parent/live-BEFORE capture and genuine next-head verification; no consuming continuation integration yet. |
| `native/EnclosingRestartPreparationTests.cpp`, `EnclosingRestartPublicationTests.cpp`, `CapturedAcceptedRestartParentTests.cpp` | Real batch/cohort preparation, actual one-write publication/refusal/rollback/reply-loss and isolated parent-capture contracts. |
| `native/RestartBeforeOwnershipTests.cpp`, `EnclosingRestartCatalogImageTests.cpp` | Update the saved-binding expectation after integration and correct explicit-argument private-access detection. |
| `native/backend-tests.json` | Register all three added focused suites with bounded timeouts. |
| `native/build.ps1` | MIDL compiler-path handling for clean builds with spaces in the Visual Studio installation path. |
| `tools/ci-windows-native.ps1`, `.github/workflows/windows-native.yml` | Production build, complete tracked-input inventory, bounded native execution, output hashes and temporary evidence artifacts. |
| `native/Version.hpp`, both browser manifests | Paired progression through desktop 12.22/12.23/12.24 and browser 0.75.86/0.75.87/0.75.88. |
| `.gitattributes`, `docs/validation/` | Preserve original evidence/snapshot/reconstruction bytes and separate historical failures from qualified runs. |
| Architecture, execution, pending-admission and next-release documents | Record the newly closed containing-publication gate and the remaining parent/adoption/retirement/default-format/live-acceptance gates. |

Clean Windows builds exposed MIDL splitting a Visual Studio preprocessor path containing spaces. The build temporarily prepends the chosen compiler directory, passes the compiler basename to MIDL and restores PATH afterward. This fixes clean automation/type-library generation without changing the selected toolchain.

The Windows development workflow uses a Microsoft-hosted windows-2022 runner, pinned checkout/upload actions, read-only repository contents permission, a 45-minute job cap and one-day temporary artifact retention. It builds all five production programs and the generated Automation type library, then builds/runs the registered focused suites using their bounded timeouts. A timed-out owned test process tree is stopped; unrelated applications are not targeted.

The source inventory covers complete tracked native/browser/assets/driver roots, linked libraries, IDL/manifests, attributes, license/notice and the build recipe/workflow. Inputs are hashed before and after the build. Earlier filtered inventories and incomplete/failed attempts remain historical evidence rather than being substituted for final qualification.

Production outputs, per-suite assertion reports, compiler logs, version/hash records and source pins are retained as release evidence. The package reuses unchanged media/network runtime bytes only after checking their recorded hashes; it does not make additional full FFmpeg source/build copies.

## Validation history and interpretation

- 12.22: 580 focused assertions, comprising 523 native and 57 actual native-host checks, with five matching programs and 91 unchanged installed hashes. Its separate ordinary-admission gap witness was still failing at that milestone.
- 12.23: 1,098 native assertions across 15 suites plus 57 actual native-host checks on this PC, totaling 1,155. All five programs, 1,368 committed build inputs and 91 unchanged installed hashes were verified. Separate ordinary-admission, shutdown-write and scope-side-effect witnesses also passed; they were not added again to the suite total.
- 12.24: 1,105 focused native assertions across 16 suites pass in the fresh production build, including all seven parent-capture checks. All five programs are 12.24.0.0; 1,370 build-input pins match, the actual native-host version handshake succeeds and 91 installed hashes remain unchanged. The final clean-build report, source pins and per-suite counts are published in [release verification records](validation/release-12.24/qualification.json). The separate 12.23 host assertions are not added again to this total.

Preserved development failures include the initial missing acceptance directory, an obsolete expected-missing-binding assertion, the corrected empty-map assertion and local C1060/C1002 compiler failures under low Windows commit headroom. An MSVC access-detection trait using default arguments gave a false positive; explicit-argument detection and an actual forbidden caller rejected with C2248 establish the private boundary. These failures are not counted as passing checks.

## Remaining parity and recovery work

1. Connect the new saved/live BEFORE capture to independently accepted live-parent continuation without inventing old creators or intermediate acknowledgements.
2. Finish the separately typed retired-parent bridge, including unsaved-progress evidence.
3. Complete consuming input adoption/retirement and migrate all remaining caller families.
4. Qualify provenance pruning, higher-format activation/conversion and recovery across each applicable process-loss boundary.
5. Install a qualified build separately and repeat real desktop/browser media completeness, exact-size, dialog/focus and IDM timing comparisons, including final background work.

Default format four remains the ordinary root format. This release does not establish complete inside/outside IDM parity, faster GUI/download performance, new live-browser acceptance or a new IDM timing comparison. Experimental immutable-root independent-parent restarts continue to preserve/refuse unsupported transitions.

## Package and update details

The release provides the x64 Windows setup, the paired browser ZIP, this cumulative changelog and SHA-256 checksums. The setup contains the matching five native programs, generated Automation type library, extension files, assets, required runtime/media tools and applicable licenses/notices. Source and detailed validation remain available at the release tag.

The Windows setup is unsigned. Firefox packaging is an unpacked distribution, not a Mozilla-signed store release. Reload unpacked extensions after updating and confirm **0.75.88**. Publishing does not install or replace the application on this PC; installation and live UI/browser acceptance remain separate from build/release qualification.

For detailed milestone evidence, see [12.22 preparation](enclosing-restart-preparation-12.22.md), [12.23 containing publication](enclosing-restart-publication-12.23.md), and [12.24 release notes](release-v12.24.md).
