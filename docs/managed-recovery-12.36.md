# Desktop recovery activation in UDM 12.36

## First launch

After normal desktop instance selection, UDM prepares grouped recovery for a missing data folder on a fixed local NTFS drive. It creates missing parent directories, publishes a sealed format-nine catalog and verifies the pinned catalog, origin and compatibility under physical ownership before the ordinary directory lease creates its lock file. A failed publication does not fall through to creating an unsealed classic catalog. A published but pending root can finish initialization on retry. The restore marker takes precedence over pending initialization.

An existing folder, including an empty one, is never selected for new format-nine creation. Classic and explicit format-four catalogs keep their format. The separate recovery center and automation creation commands retain their existing behavior. Non-fixed and non-NTFS drives stay on the pre-existing path. Errors identifying storage or opening an unsupported local path can stop startup. No upgrade of existing catalogs is included. Browser 0.76.0 updates both manifests without adding permissions.

## Validation of ba9f4fc0

- [Clean Windows build](https://github.com/usamakkhan/UDM/actions/runs/50244978552) and [suite and program records](validation/managed-recovery-12.36/results.json). Five programs, 1,383 inputs and 29 suites with 2,573 checks verified. The fresh-root suite passed 64 checks. All 91 recorded installed hashes remained unchanged.
- [Backend run](https://github.com/usamakkhan/UDM/actions/runs/50244977315) and [per-case results](validation/managed-recovery-12.36/backend.json). All 315 cases passed, including 3,312 assertions in NativeSuite. Counts overlap focused coverage. [JavaScript tests](validation/managed-recovery-12.36/javascript.json) passed 88 of 88.
- [First-launch checks](validation/managed-recovery-12.36/first-launch.json) used the clean desktop executable in isolated NTFS directories. The native diagnostics endpoint confirmed the selected data path and zero downloads. A second launch with the same tag exited while the owner remained available. The new profile kept its origin after reopening. An empty existing directory saved format one, reopened as format one, and an independently created format-four root remained format four. The first empty-folder read preceded the background save. The rerun waited for the catalog.
- [Interrupted journal checks](validation/managed-recovery-12.36/desktop.json) recovered both three-source scenarios and preserved final and active file identities and contents. Development fixtures seeded the interruptions.

The desktop checks used tagged background processes terminated after observation. They do not establish interactive shutdown, installed browser behavior, migration, live unsupported-volume behavior or timing parity with IDM. Verify those separately before broader rollout.
