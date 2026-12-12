# Immutable restart input image — 11.57

Native UDM **11.57**, Chromium/Firefox source versions **0.75.21**. Capture normalized restart file inputs once on demand and reuse their stored paths throughout canonical inventory checking. Retain Job identity and graph roles without copying unrelated request caches; reject relative and embedded-NUL paths during pure capture. **1,005 assertions in twelve focused native suites** pass, with **22 process-loss/reopen cases**. Twelve separate frozen protection-header comparisons agree on path decisions and observe ten per-file JobPtr traversal allocations reduced to zero in a controlled 127-owner/ten-file probe. All five programs build at 11.57.0.0; previous artifacts and 91 installed files remain unchanged. This candidate is not installed; no installer was created. Browser runtime JavaScript and permissions are unchanged.

## Captured data and guarantees

RestartLiveProtection::capture creates a read-only Image from the current root and reachable Job graph. It stores each owner's object identity and Id, Video/Audio roles, saved target, previous saved target, validated retained output, and explicit/default PartsFolder/MediaFolder. Shared/cyclic nodes are deduplicated; retained Job pointers prevent object-address reuse while the image exists.

Capture copies only those fields and graph references. It performs path conversion, absolute-path checks and pure Windows path-key validation, including embedded-NUL rejection. It opens no files, queries no filesystem identities and copies no whole Job JSON, protected request payload or settings cache. Invalid images protect inventory and cannot match; a valid empty graph invents no ownership.

Image::protects reads stored paths, not later mutable Job fields. It retains the existing normalized path, file-equivalence and directory-ancestry rules, including direct identity for file-valued folder fields. Uninspectable protection probes retain the candidate. Capture validity is a metadata property, not a successful filesystem identity check or deletion permit.

Image::matches captures a fresh relevant view and compares root, node object/Id identity, child roles and stored paths. Unrelated descriptions/request caches may change without invalidating file-input metadata. Default folders are derived during capture; stored path spelling remains exact for comparison. Case or alias-spelling changes may conservatively invalidate matching even when protection still recognizes the same file. It compares **the projected input fields**, not exact source JSON: absent and empty default cache strings can describe the same default owner. It does not prove current filesystem identity, restart ancestry, durable acceptance or exclusion of future input adoption. It is not yet used to authorize off-lock deletion.

## Actual canonical integration

Canonical recovery retains the existing history/saved-provenance precedence and exact saved-target protection. A lazy optional Image is captured only when a candidate still needs live-input inspection, after restart-cleanup-ready and the current protection graph have been observed. Remaining files reuse that one image for the rest of the pass.

The existing outer model lock still excludes mutation throughout capture, inspection and handle-based deletion. No new observer callback is inserted after capture. The previous occupied-parts, ordinary-path, history, size/timestamp/identity and handle-deletion checks remain. The image does not weaken them or grant asynchronous cleanup authority.

The convenience protects(root,jobs,path) API remains available and creates a fresh image for a single decision. The canonical hot loop uses the reusable Image API. Capture/revalidation still allocate their own scoped metadata and retain owner references; this is not a zero-allocation implementation.

## Measured scope

A test-process allocator observes the exact 2,032-byte JobPtr traversal vector for 127 root owners. Across ten otherwise identical unowned candidates, the exact frozen 11.56 protection header allocates that vector ten times. Reusing the current Image allocates it zero times in the per-file checks, with identical decisions. The one-time capture and metadata revalidation also copy no synthetic multi-megabyte request payload.

This proves removal of repeated graph traversal-vector allocations in the tested API path. It does **not** measure disk latency, total download time, installed UI response, finishing speed or IDM parity, and does not mean all per-file allocations disappear. The canonical single-capture control flow is compiled and regression-tested, but no production capture-frequency counter or installed timing instrumentation is added.

The frozen-header bridge binds the original 11.56 protection header bytes and compiles that class under a distinct private name against unchanged Core ABI/target implementation, RetainedMediaPath and WindowsPath. It links the current test Core/resource to compare the two read-only APIs. This is not a full prior-version executable benchmark.

## Validation

- **42 new assertions** cover saved/previous/retained/cache and hard-link/boundary decisions; immutable paths after live mutation; root and owner identity; child role changes; shared/cyclic graphs; strong-reference release; default/explicit paths; malformed/null/relative/NUL inputs; empty graphs; locked-file capture; and allocation observations.
- **Twelve separate header-reference assertions** cover eleven actual path decisions and the repeated-traversal allocation comparison. The private reference program also repeats 42 current assertions; those repeated checks are excluded from the current total.
- The initial test expected an absent unrelated candidate to be protected merely because another file had an exclusive data handle. That fixture did not establish a failed identity probe and the expectation was wrong. The original failed report is retained. The corrected test requires no invented ownership of the absent name, and a separate embedded-NUL case verifies conservative rejection through pure capture validation. No ACL or app behavior is changed to satisfy the invalid assumption.
- All previous eleven targeted suites retain their exact assertion counts (**963**), including actual restart lifetime/rollback/process loss, live-input alias protection, chain markers, saved-file guards, Move/Rename exits and staged bodies. The same **22 process-loss/reopen cases** rerun. No new durable protocol, receipt format or process-cut boundary is introduced.

[Sanitized validation record](validation/restart-input-image-11.57/results.json). Five program versions, 427 production source pins, 42 Core objects, test dependencies, header-reference bytes, prior artifacts and 91 installed-file hashes verify. Hidden MainWindow, the previous entire 28-suite set, full backend, physical browser/UI, cross-volume and paired IDM timing tests do not rerun in this increment.

## Remaining architecture work

This supplies the normalized **live-input component of R1b** in the [explicit handoff plan](restart-recovery-detachment-plan-11.55.md). The immutable restart ancestry/receipt image and the containing acceptance/restoration lifetime after a producer returns still need separate authority. The 11.56 call-lifetime enrollment remains in place.

Next, prepare receipt/chain bindings without filesystem work under a known caller lease, then detach read-only discovery through the maintenance path. Before any destructive IO unlocks, prove native input-adoption/publication fences, current filesystem/ancestry binding, old-writer/root exclusion, accepted durable authority, cancellation and interrupted installation together. Keep canonical nested callers and the final locked journal/guard publication checks until their replacement is proved.

Restart IO remains under the model lock. Actual MainWindow/browser workflow and paired IDM finishing comparisons, including all final background work, remain open. Tools/assets are shared by junction; FFmpeg is not copied. No installation, installer, UAC, commit, push or manual cleanup deletion occurred. Complete inside/outside parity remains unverified.
