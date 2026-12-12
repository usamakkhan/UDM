# Cooperating catalog-root ownership — 11.64

Native UDM **11.64**, Chromium/Firefox source manifests **0.75.28**. Prevent cooperating updated Managers from adopting and writing the same physical local catalog root concurrently. Bind ownership to volume/directory identity across casing, lexical and junction aliases, retain it through destruction, and release it after crashes or cross-thread destruction. **3736 assertions in fourteen focused native suites** pass, with **18 process-loss/reopen cases**. The frozen 11.63 reference has 22 failures in 42 separate assertions and reproduces cached catalog overwrite. All five programs build at 11.64.0.0; prior artifacts and 91 installed files remain unchanged. No installer or installation; browser runtime code and permissions are unchanged. **This is cooperating-client isolation, not a completed older-writer or migration fence.**

## Confirmed stale-writer corruption

Each Manager previously had its own catalog writer mutex and cached model. Two Managers could adopt the same root, publish different rows, then overwrite one another from those independent caches. A frozen 11.63 executable demonstrated this through the same path, casing and lexical variants, a junction alias and a separate child process. The second row was present on disk before the original owner's later save removed it. An independent-root case is a compatibility control.

That reference has 42 assertions and 22 failures, including five duplicate-writer cases, namespace movement and stopped-but-live ownership. It uses synthetic tiny catalogs only. Its source snapshot, executable and dependencies are bound separately from current passing results.

## Production path

Core.cpp claims the data root through CatalogAdmissionRegistry after creating/opening the directory and before reading or adopting its catalog, copying forensic backups or running recovery. The registry owns CatalogRootLease for its full lifetime; pure admission observation/lease methods do not gain filesystem IO.

CatalogRootLease derives its kernel object name from the local volume GUID, volume identity and actual directory file ID. It uses a Global named event's existence as the cooperative owner, not a signaled-state wait or a thread-owned mutex. Names do not include the application version or user-entered path spelling. A second creator is refused; failure never falls back to an unrelated local/path-string namespace.

Logical and resolved directory ancestry is inspected and pinned with directory-read handles. Reparse components receive tighter write exclusion. The root is rechecked against the original directory identity before ownership is granted. Extended drive/GUID root parents are kept as directory roots rather than traversed as namespace devices. Normal root rename is refused in the actual native cases. Bounds and local identity requirements fail closed rather than pretending to establish ownership.

The event stays owned while the Manager is stopped but still alive: final destructor validation/saving may still occur. Directory pins release before the event closes. No disk lock file, waiting thread, timer delay, background administrator helper or global permission change is introduced. Network/unidentifiable data roots are not supported by this guard and are refused before catalog adoption; download destinations are separate from the catalog root and their code is unchanged.

[Microsoft's kernel-object namespace documentation](https://learn.microsoft.com/en-us/windows/win32/termserv/kernel-object-namespaces) describes Global events and distinguishes their creation from privileged global file mappings. Actual same-account creation and child-process exclusion are verified here; another user's desktop/session was not operated.

## Verification and corrections

CatalogRootOwnershipTests passes **47 assertions**. Six ordinary cases cover the same path, casing, lexical paths, a one-hop junction, a child process and independent roots. They check refusal before another cached catalog can be published, continued exact saves by the owner, root-rename refusal, retention after stop and fresh adoption after actual destruction. Additional cases verify destruction on another thread and a real process exit after a saved row; the next Manager acquires the root with that exact row and no stale disk lock.

The first native gate failed before assertions because an extended drive parent was interpreted as a device rather than a directory. A read-only path-walk probe established the exact failing boundary; it was corrected. The next 47-check gate caught six namespace failures: attribute-only directory handles did not enforce the intended sharing restriction. Directory-read handles corrected those failures. Both failed programs/source snapshots and reports are retained separately; they are not counted as passing evidence.

The broader recovery-discovery run then stopped after 91 passing checks because its shutdown fixture reopened a root while the stopped original Manager still existed. RestartAncestryTests and RecoveryDiscoveryTests now actually destroy the original owner before fresh adoption; the latter releases its observer before destroying the referenced Manager. All prior assertion sequences remain unchanged. The corrected recovery-discovery run passes all 2,795 assertions.

All twelve native suites from 11.63 rerun, plus the root-ownership suite and **52 CatalogFormatTests** covering classic/current formats, future-format refusal, monotonic floors, exact preservation and recovery images. Current total: **3736 assertions**, fourteen native suites, **18 process-loss/reopen cases**. [Sanitized validation record](validation/catalog-root-owner-11.64/results.json).

Five production programs are version 11.64.0.0. All 430 production source pins, 42 Core objects, five product objects and the resource verify. Prior 11.63 artifacts and 91 installed files retain their hashes. Tools/assets are shared by junction without copying FFmpeg.

## Deliberately failing mixed-version control

A separate diagnostic held the new cooperative guard while invoking the frozen 11.63 writer on a fresh synthetic root. The older writer ignored the new event, durably saved a row, and the new owner's cached save subsequently removed that row. This **remaining unsafe outcome was observed**, not treated as a passing migration or parity result. The diagnostic and both executable hashes are in the evidence record.

Therefore no new marker protocol, schema migration or real-root upgrade is enabled. Supported older-writer drain/deployment authority and every direct filesystem restoration/writer path still need their own gate. An event ignored by older binaries is not proof of exclusive authority over them.

The [marker authority plan](restart-marker-authority-plan-11.63.md) remains open: complete the compatibility/monotonic-format contract and older-writer transition, then implement immutable create-new acceptance records and their reopen semantics. Complete ancestry/namespace binding, native input-adoption fences, containing disposition and destructive IO detachment remain unfinished. The guard is not a complete proof against arbitrary filesystem/reparse manipulation.

Actual installed MainWindow/browser workflows, second-launch routing through aliases, network data roots, full backend/hidden-window runs and paired IDM launch/finishing timing remain unverified. Startup metadata overhead is not measured here. No finishing-speed or overall parity claim follows from these functional tests. No setup, installation, commit, push or manual deletion was performed.
