# Fresh-root publication research and implementation contract — 11.67

Implementation follow-up **11.69 / browser sources 0.75.33**: [safe opt-in fresh-folder creation](fresh-catalog-root-11.69.md) now provides the real producer and a narrowly scoped command. Live sealed/published admission races with frozen Managers pass; 4,329 total assertions and five native builds are qualified. Normal roots remain classic; existing-root conversion and the immutable acceptance ledger remain disabled. Earlier scope statements below describe 11.68 or older evidence.

Implementation follow-up **11.68 / browser sources 0.75.32**: [origin-bound reader and recoverable initialization](catalog-origin-11.68.md) now implements the record/security contract on isolated fresh fixtures. 4,236 assertions pass and five native programs build. The production folder creator, actual older-writer creation race, existing-root migration and immutable acceptance ledger remain open. Earlier research below describes its historical state.

Research follow-up on **unchanged UDM 11.67 / Chromium and Firefox sources 0.75.31**. The diagnostic prototype passes **26 assertions**, including **two actual process-loss cases**. Production still supports catalog formats **1–3**. No new-format root, initializer, migration, acceptance ledger, installer or installation is enabled. These results resolve primitive choices; they do not close the older-writer deployment gate or establish IDM timing parity.

The previous product qualification remains 4,111 assertions, not a suite rerun in this investigation. All 431 production source pins, 42 Core objects, five production programs/product objects/resource, and 91 installed files were checked against that qualification and remain unchanged. [Sanitized research evidence](validation/fresh-root-publication-research-11.67/results.json).

## Why this is on the responsiveness path

The remaining restart cleanup cannot safely move destructive IO out of the model lock while fresh Committed markers have an unbound writer-to-reader transition. An immutable acceptance ledger needs exact disposition, ancestry and file-object authority. A new root/format is also needed to keep an older, already cached classic writer from overwriting the new contract. The 11.64 mixed-version control remains an explicit failure; its Global event does not fence older binaries.

The first supported activation route should create an empty root privately and publish it to an absent destination. An older Manager that creates that destination first must make publication fail. An older Manager arriving after publication must encounter a complete unsupported catalog, never an empty final folder it can adopt. Existing roots and shared old partial inputs must not be migrated merely to exercise the new protocol.

## Observed platform constraints

The experiments use the documented user-mode [NtCreateFile](https://learn.microsoft.com/en-us/windows/win32/api/winternl/nf-winternl-ntcreatefile) entry point to create new objects relative to a held directory. FILE_CREATE is used, not open-or-create. A conflicting staged child is refused without opening or rewriting it. Directory and file creation return their original handles; there is no create-by-path followed by an unbound pathname reopen.

The Win32 relative-parent FileRenameInfo call returned error 87 on this host. The [native rename information contract](https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/ntifs/ns-ntifs-_file_rename_information), applied through [NtSetInformationFile](https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/ntifs/nf-ntifs-ntsetinformationfile), did perform same-parent, no-replacement directory publication when child handles were closed. A pre-existing final directory caused collision status `0xC0000035`; its bytes survived.

Open-child variants failed here with `0xC0000022`, including a child allowing delete sharing, a simple-name native rename, POSIX flags, broader parent access, and a by-ID read pin. Opening by ID succeeded, but did not make the directory rename succeed. These are recorded host observations, not proof that every Windows/filesystem/API variation behaves identically. [OpenFileById](https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-openfilebyid) is an object-opening facility, not a demonstrated solution to this publication handoff.

Closing child handles made rename possible, but ordinary sharing pins no longer protected child names/bytes in that interval. The successful prototype therefore uses a restricted access profile during that interval, then reopens and verifies the original child identity before releasing protection. Unknown operations do not get permission to replace an existing target.

## Successful diagnostic sequence

1. Create a new directory with a restrictive security descriptor and retain its native handle. Deny deletion of children; allow the current owner enough access to populate it. The source handle itself excludes competing write/delete opens. The controlled test parent is separately held.
2. Create the catalog with create-new semantics and an initially restrictive descriptor. Write its complete bytes, flush, capture its physical file identity, and change it to the intended read-only initial-file profile using the creator handle. A caller that wins the child name first causes refusal, not adoption.
3. Restrict the directory to readable, nonmutating access. Close the child writer. At this boundary the tests attempt a byte writer, child rename, extra child creation and source-directory rename; all fail.
4. Rename the owned directory handle relative to the held parent, with replacement disabled. The foreign-final control leaves both its existing bytes and the private stage intact.
5. Reopen the published child read-only, exclude writers/deletion, and compare the original physical identity. Equal content is insufficient. Hold that pin while restoring the controlled prototype directory's normal access.
6. Release the diagnostic handles. The unchanged real Manager then loads, saves and stops successfully with the initially read-only catalog; ordinary atomic catalog replacement remains usable.

The test catalog is schema one with no jobs. It does not contain a proposed origin record, compatibility requirement or ready record. The prototype deliberately copies its controlled test parent's current DACL during completion. **That is not a production permission policy**, and this diagnostic must not become a general repair or setup command by simply exposing it.

## Process-loss and identity results

| Boundary | Observed result | Required production interpretation |
|---|---|---|
| Before directory publication | Child actually exits with code 197; final root is absent and staged bytes remain | Preserve the private stage; never infer that a requested root was created |
| After publication, before access completion | Child actually exits with code 197; complete published catalog remains readable | Published does not yet mean ready; initialization needs a recoverable disposition |
| Ordinary Manager open at that incomplete state | Forensic-copy creation is denied; catalog bytes/timestamp and inventory remain unchanged | Do not report a usable installation or silently open a different/default root |
| Explicit same-owner prototype completion | Directory ID/volume and child ID/hash are checked; permission completion and actual Manager save succeed | Bind any production completion to the exact minted root and a defined immutable security policy |
| Identical payload in another directory | Completion is refused before ACL mutation; bytes, timestamps, ACL and inventory remain unchanged | Never rebase authority from equal JSON or an equal hash |

Each of the eight qualified native child invocations disables enabled token privileges except an already enabled ordinary SeChangeNotifyPrivilege. No privilege is enabled. Account and group membership remain unchanged, so this is not an independent Windows-user, integrity-level or app-container test matrix. No UAC request was made. Disabling the normal traversal privilege too caused the unchanged Manager's volume-path resolution to fail; that induced condition is not a diagnosis of existing GUI or transfer delays.

Ordinary byte and namespace operations are the tested interference model. Changing security descriptors as the owner, privileged takeover, process-handle theft and kernel actors are outside it. This is not a security boundary against arbitrary code controlling the same account. The proposed producer must state that assumption instead of claiming a universal filesystem fence.

## Production contract to implement next

### 1. Exact format and feature contract

Define the root-origin contract before adding a supported format. Candidate **format four** would describe origin-bound initialization only; the immutable restart acceptance protocol needs its own explicit later format/feature contract. Neither is enabled now. Do not silently teach a cached format-four reader a new filesystem cleanup protocol through an advisory file it may only check during saves.

A candidate root catalog must require a typed protocol version and a 32-hex origin nonce. Its mandatory compatibility record must announce the exact supported minimum/required feature; missing, malformed, duplicate, unknown, unavailable and incompatible records must refuse before backup or job adoption. A bare Schema=4 fixture must continue to be refused until every required contract is present.

The origin record should contain only bounded proof: record/protocol schema, nonce, creator/owner identity, local volume identity/serial, full directory file ID, directory creation identity, and the exact initialization-security policy version. Do not copy request bodies, complete job graphs or unrelated preferences into it. Bind it to the original created directory handle, not a later pathname lookup. Directory IDs alone do not prove creation by the supported producer.

### 2. Supported fresh-root producer

Require a new destination beneath an existing inspectable local parent. Initially support ordinary local NTFS paths only; reject network/unidentifiable roots, reparse ancestry and ambiguous/device filenames. Pin and inspect every relevant parent component, and create children relative to the held parent capability. Creating or changing unrelated parent folders is not part of this operation.

Use an unpredictable private stage and create-new semantics for every required file. Generate origin proof from the created directory itself. Flush all required bytes. Seal mutations before closing writers, enumerate the exact expected children through a held directory capability, and reject extra/unavailable/reparse objects. Then publish through the original directory handle with a held destination parent and no replacement. No existing directory, file or junction is disposable because its name matches the requested destination.

Do not automatically retire a failed stage by prefix. Preserve uncertain files and any foreign conflict. A later stage-inspection/reclamation operation needs its own creator binding and declared inventory. The prototype has no such garbage collector.

### 3. Recoverable initialization disposition

Permission restoration cannot be treated as an invisible final detail. A crash after publication left a readable but not ordinarily writable root in the real experiment. Before exposing the producer, define a loadable pending state and an exact, bounded completion procedure.

One candidate is an immutable origin/security-policy record plus a create-new readiness record. Startup would acquire root ownership, pin and validate origin/compatibility, then inspect the readiness disposition **before any forensic copy, job adoption or cleanup**. Missing and unavailable readiness differ. Unknown/conflicting records must be preserved and refused.

If readiness is absent, completion may proceed only for the exact origin-bound directory, owner, children and recognized initial security profile. A recognized already-final profile can resolve a lost reply without rebasing identity. An unrelated/custom profile must not be overwritten to make a test pass. Once readiness is valid, subsequent starts must respect later user ACL changes instead of repeatedly restoring the factory policy.

Choose and test the security policy explicitly: captured inherited permissions or a documented private-data policy. Never copy an arbitrary current parent's ACL after a crash as the production recovery rule. The implementation must not request new host-wide privileges or silently enable administrative token privileges.

### 4. Reader, floor and proof integration

Retain the origin pin for the Manager lifetime in the registry, separately from mutable state. A save, rollback or private overlay must not lower the schema or substitute the origin nonce. Check the final promoted snapshot before publication. Direct host preference readers must use the same supported-root requirements rather than bypassing them.

Audit these actual higher-format hazards before activation:

- CatalogFormat.hpp currently assigns HistoryRetirements for a nonempty history ledger; preserve the strongest format instead of downgrading a higher contract.
- PublicationCatalogProof.hpp has two exact schema-three comparisons; DuplicateRetirementInventory.hpp and HistoryRemovalPlan.hpp contain further exact comparisons. Broaden capability checks only together with strict higher-format and origin validation.
- Generic recovery-image export, verify and restore need an explicit origin/initialization authority rule. Until supported, refuse the new root format before publishing an image or writing restore targets. A copied root must not silently adopt a different physical identity.
- Preserve normal catalog export/import as a separate, paused-record workflow. It does not transfer root identity or grant authority over shared old partial inputs.

### 5. Older-writer gate and later acceptance protocol

Use actual older binaries for both sides of the creation race. If an older Manager creates/adopts the final directory first, publication must fail without changing its catalog or cached work. If publication wins, an older reader must see a complete unsupported format and refuse before adoption or cleanup. The 11.64 cooperating event alone is still insufficient.

Only after this supported route is executable and qualified should the immutable acceptance ledger be enabled on fresh roots. Existing roots, older cached Managers and shared old PartsFolder/MediaFolder references still need an explicit migration/drain protocol. Do not import them into a supposedly private new root as a shortcut.

The later ledger must bind original immutable draft identity/content, exact accepted catalog disposition, complete ancestry, root origin, create-new acceptance object identity and ordered durable retirement. A new root does not itself solve containing rollback, native input adoption or the sixteen caller-family lifetime gates in the detachment plan.

## Required execution order and remaining checks

1. Implement the bounded origin/initialization types and exact parser fixtures, without activation on existing roots.
2. Integrate constructor, registry, promoted snapshots, direct preference reads and monotonic history proofs.
3. Add the recoverable fresh-root producer and a narrowly scoped opt-in command only after its incomplete/reopen states are supported.
4. Kill real producer processes after each file flush, seal, rename, access transition, readiness publication and lost reply. Reopen through the real Manager; verify exact bytes, metadata disposition, refusal/retry and joined work.
5. Inject ordinary competing writers, foreign/identical records, pre-existing files/directories/junctions, parent substitution and callback failures. Retain unknown stages. Add unsupported filesystems and ancestry controls.
6. Run the actual older-writer race in both orders. Test copied origin/ready records, downgraded schemas, mutable rollback, private history operations and explicit recovery-image guards.
7. Implement the immutable acceptance writer and reader under the new contract; migrate caller families only when exact acceptance/disposition and consuming-input fences are proven.
8. Install a qualified major candidate, verify actual desktop/browser commands during pending IO, and compare with IDM including publication, flush, joins and background work. The 26 diagnostic assertions do not replace that acceptance.

## Artifacts and reproduction

[Diagnostic C++ source](../benchmarks/speed/root_publication_probe.cpp) and [bounded driver](../benchmarks/speed/check_root_publication.py). The driver requires a new absolute test root and refuses linked ancestry; it performs no deletion, installation or process takeover. It launches only its own probe children. Keep it separate from normal user download data.

On this development PC, after building the diagnostic against the recorded 11.67 Core object set:

```powershell
$lab = Join-Path $env:LOCALAPPDATA 'UDM-Development\fresh-root-probe-11.67'
python .\benchmarks\speed\check_root_publication.py --probe "$lab\RootPublicationProtocolProbe.exe" --root "$lab\new-review-run"
```

Use a different new directory for another run. The evidence records source/driver/executable hashes and exact compiler arguments. Exploratory failures are separate from the 26 qualified assertions. An initial fixture tried atomic rename to inject a staged conflict; that rename was itself refused, so the fixture was corrected to direct create. A too-specific error-prefix check and an unavailable Get-Acl module were corrected; ACL comparisons now use the ordinary read-only Windows security API. Earlier results and artifacts are retained privately, not relabeled as successful runs.
