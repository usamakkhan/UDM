# Safe opt-in fresh-folder creation — 11.69

Native **11.69**, Chromium/Firefox source manifests **0.75.33**. All five production programs build at 11.69.0.0. **4,329 assertions pass**, including 61 process-loss/reopen cases. [Sanitized validation record](validation/fresh-catalog-root-11.69/results.json).

## Result and activation

The format-four reader introduced in 11.68 previously had only fixture-minted roots. `FreshCatalogRoot::create` now mints a real empty root privately and publishes a complete unsupported-to-old-readers catalog in one no-replacement directory operation. It returns a pending-initialization receipt; the actual Manager completes initialization using the established origin/readiness contract. No empty final folder is exposed for an older Manager to adopt.

The only product entry point is an explicit command:

```powershell
# The parent must exist on local NTFS; the final folder must be new.
$job = Start-Process -FilePath '.\Udm.Automation.exe' -ArgumentList '--create-origin-root "C:\UDM-New-Data"' -Wait -PassThru
$job.ExitCode
```

The GUI automation executable can also be launched with redirected standard output/error to capture the JSON receipt and diagnostic text. Exit zero means the command published, initialized, saved and stopped its Manager. The command does not change `udm-data.json`, register a COM class, launch the desktop, install an app, move downloads or select the new root for an existing installation. No browser message exposes it. Normal startup/new roots remain classic format one.

A nonzero result does not imply the final path is absent: an interruption/error after publication can leave a complete pending root. Creation always refuses an existing destination; it is not a repair/retry-overwrite command. Actual Manager startup may finish a valid pending root. Unknown stages and conflicting destinations are preserved.

## Publication protocol

1. Require one ordinary absolute drive path with an existing parent. Reject UNC/device/relative syntax, traversal, reserved device names, alternate streams, trailing dots/spaces, control characters and unsupported lengths. Initially support local NTFS only.
2. Open the destination parent and every ancestor without delete sharing. Refuse reparse components. After acquiring ancestry pins, reopen the named parent and compare its full physical ID with the original handle, closing the initial resolution window. Do not create or change parents.
3. Create an unpredictable private stage relative to that held parent, with create-new semantics and an explicit protected owner/SYSTEM/Administrators policy. Retain the original created directory handle. Require its actual owner to be the current account and capture local volume/directory/creation identity.
4. Create each required child relative to that original directory capability: `state.json`, `.udm-root-origin.json` and `.udm-catalog-compatibility.json`. Each create refuses a competing name. Start with default settings and empty jobs/projects, not imported old graphs or shared partial references. Bind the nonce and initial-catalog SHA-256 to the created root. Write complete bytes, flush, record each created child ID and apply the read-only file policy.
5. Seal the root with the recognized pending-initialization policy before closing any child writer. Enumerate through the directory handle and require exactly the three created regular non-reparse objects, matching original full file IDs. Retire writers, then enumerate again. Extra children refuse; no prefix or resemblance grants adoption or deletion authority.
6. Rename the original directory handle relative to the held destination parent, with replacement disabled. Existing files, directories, junctions and late older-created roots all cause refusal. The private stage is retained on failure.
7. While retaining the original directory handle, reopen all three children relative to it and compare original object identities and complete raw bytes. Recheck physical root identity. Return the pending receipt only after verification; readiness is not forged by the producer.
8. The explicit command opens the real Manager, which holds its physical-root lease and runs 11.68 initialization before forensic copy or job adoption. It saves and stops normally. A crash after publication is handled by the same startup path; a crash before publication leaves only an unpublished private stage.

The file-specific pending access masks and fixed final policy are unchanged from [11.68](catalog-origin-11.68.md). No elevated helper, new process privilege, shared service or copied parent DACL is used. This fences ordinary file/namespace IO; arbitrary owner/admin ACL edits, privileged takeover and stolen handles are outside the contract. It is not general filesystem CAS.

## Evidence

- **52 fresh-producer native assertions**, including eight real process terminations: stage creation, catalog/origin/compatibility flushes, sealing, writer retirement, directory publication and final verification. After publication, the actual Manager initializes/saves/reopens; before publication, the requested final path remains absent and the stage is preserved.
- **4,184 earlier native assertions** retain their exact assertion sequences across twenty suites, including 53 prior process-loss cases. The combined native total is 4,236 in twenty-one suites; distinct cut coverage totals 61. Repeating a test actor is not counted twice.
- **48 native-host assertions** preserve direct browser-reader refusal and loopback-positive paths against the new host. These are native messaging checks, not a live browser/UI acceptance.
- **45 reproducible controls**: 17 admission-order checks, 18 live publication-race checks, four pending unsupported-reader checks and six junction checks. Frozen 11.63 and 11.67 readers refuse the complete new format; frozen 11.68 already supports it and can reopen a completed root. All three older Managers can win the destination first, remain alive with cached classic state, and finish saving after the new producer refuses.
- The live gates pause the actual producer after sealing/before publication, then allow an older Manager to create/adopt the final root in another process. Publication refuses and the older inventory is unchanged. In reverse order, an unsupported older Manager attempts admission while the winning producer is still alive after publication; it refuses without changing the published inventory.
- Qualification checks 433 production source hashes, 42 Core objects, five product objects/input closures/resources/executables, current test actors, frozen Core objects and unchanged harness header dependencies. Previous 11.68 artifacts and 91 installed files retain their hashes. Tools/assets are junctions to existing installed files, with no FFmpeg copy.

[Native producer tests](../native/FreshCatalogRootTests.cpp), [reusable admission/race driver](../benchmarks/recovery/check_fresh_catalog_root.py), and [Core-only frozen Manager harness](../benchmarks/recovery/frozen_manager_probe.cpp). The driver accepts an unused absolute output directory, the built opt-in executable/probe, and explicitly supplied older/compatible harnesses. It performs no deletion, installation or process takeover. Frozen binaries/object hashes and source/header identities are recorded; the driver does not obtain older artifacts from the network or reconstruct an entire historical checkout.

The initial producer run passed 50 assertions; two additional device-name controls increased that to 52. Adding a gated test mode did not change the 52 assertions. Final qualification uses the current gated actor; earlier artifacts and independent preliminary control runs are retained separately, not added to the final assertion total.

## Remaining execution order

1. Design the later immutable acceptance format/feature explicitly; format four only describes origin-bound startup and initialization. A reader already caching format four must not silently inherit a new cleanup protocol.
2. Implement a create-new immutable acceptance writer/reader binding original draft identity/content, exact accepted catalog disposition, complete ancestry and durable ordered retirement. Keep the legacy `markedThisPass` acceptance path distinct until its callers migrate.
3. Migrate the audited sixteen caller families with input-adoption/publication fences before detaching destructive IO from model-lock lifetimes. Exercise rollback, lost replies, foreign replacements, cancellation and joined background work at the real boundaries.
4. Qualify broader ownership/filesystem and installed desktop/browser acceptance, then compare full transfer/publication/flush/background timing with IDM. This increment has no installed UI or paired IDM timing result.
5. Keep existing-root conversion, cached legacy writers and shared old partial/media inputs behind a separate drain/migration design. Fresh-folder admission tests do not make in-place schema edits safe.

No installer, installation, browser reload, commit or push was performed. Extension runtime JS and permissions are unchanged. This closes the tested fresh-root producer/admission step, not overall IDM parity or every older-writer deployment condition.
