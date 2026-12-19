# Media track migration in UDM 12.42

An eligible paused browser media job can be copied with its saved completed tracks and local or configured external media workspace. The new profile receives independent track files. Each completed track must match its recorded length and any saved SHA-256 value. Unaccounted workspace files, an active job and ambiguous paths block migration.

A paused child track with retained range parts uses its copied media workspace. The migration retains its segment map and redirects the saved parts path. An empty parts directory can also be copied. The final download destination still points to the original location, so use one profile to finish the job.

Prepared assembled output is currently rejected because it may live beside the final destination. Live recording and other media forms remain outside this workflow.

## Qualification

The [clean build](https://github.com/usamakkhan/UDM/actions/runs/50457990012) at commit `c04e5d33` passed 2,650 checks in 29 suites. [Verification](validation/managed-recovery-12.42/results.json) covered five executables and 1,383 source inputs. The [backend run](https://github.com/usamakkhan/UDM/actions/runs/50457980464) passed [315 registered cases](validation/managed-recovery-12.42/backend.json). All [88 browser tests](validation/managed-recovery-12.42/javascript.json) passed.

FreshCatalogRootTests passed 138 checks including reopening copied local completed tracks and external paused track parts. Clean desktop binaries passed [startup](validation/managed-recovery-12.42/first-launch.json), [ordinary migration](validation/managed-recovery-12.42/migration.json), [mixed partial storage](validation/managed-recovery-12.42/mixed.json), [both part layouts](validation/managed-recovery-12.42/partial.json) and [interrupted recovery](validation/managed-recovery-12.42/desktop.json). These were disposable profiles. End to end completion of a migrated media job and visual dialog operation remain unverified. Installed files were unchanged.
