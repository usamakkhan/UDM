# Classic profile migration in UDM 12.38

This is an explicit, same-account copy of a closed classic profile. It does not change the default profile or switch the browser connector. Keep the original as a fallback and use only one profile for future work. Both histories point to the same downloaded files. Removing or replacing files in either profile affects the other.

## Eligibility

Use a classic schema-one catalog on local NTFS storage. Close UDM and Recovery Center first. Stop queues and finish downloads with retained parts. Only completed and paused ordinary records are eligible. The source can contain its state file, state backup, first-load backup and inactive data-owner lock. Additional folders, links, recovery journals, staged forms and media storage can prevent migration. Do not remove those files to force eligibility.

## Running from PowerShell

Use the matching 12.38 binaries and absolute paths. The destination must be an unused sibling of the source. These example paths are placeholders.

```powershell
$source = 'D:\Profiles\Classic'
$target = 'D:\Profiles\Recovery'
& '.\Udm.Automation.exe' --migrate-recovery-root $source $target
if ($LASTEXITCODE -ne 0) { throw 'Migration failed. Keep the source and inspect the destination.' }
& '.\UDM.exe' --data-dir $target
```

The migration holds the source writer guard and reads a pinned catalog. It publishes the new catalog under a distinct physical identity. If publication succeeds but initialization is interrupted, reopen the destination with the matching desktop build. Repeating migration against an existing destination is refused. If a check fails, keep both folders for inspection.

A recovery image remains bound to its original profile. Create a new backup after migrating. The migration command does not transfer recovery journals or authorize cleanup of earlier partial downloads.

## Qualification at aae7f395

The first Windows run rejected a synthetic profile under the ownership check. The corrected fixture explicitly assigns the current Windows user when creating its test directories. Production ownership validation remains unchanged.

- The [clean Windows build](https://github.com/usamakkhan/UDM/actions/runs/50316999484) passed [29 suites and 2,589 checks](validation/managed-recovery-12.38/results.json). All five program hashes and 1,383 input hashes were verified. The 91 recorded installed files were unchanged.
- The [full Windows backend](https://github.com/usamakkhan/UDM/actions/runs/50316998405) passed [315 cases](validation/managed-recovery-12.38/backend.json), including 3,312 NativeSuite assertions and 77 fresh-profile checks. The focused suites overlap this registry. [JavaScript](validation/managed-recovery-12.38/javascript.json) passed 88 tests.
- [Migration observations](validation/managed-recovery-12.38/migration.json) used the production automation and desktop binaries with two synthetic records. Source hashes, file identities and timestamps stayed unchanged. Download rows, projects, settings and queues matched before launch. The completed file, job IDs and new profile origin survived reopening. A second migration refused to replace the destination.
- [Five first-launch scenarios](validation/managed-recovery-12.38/first-launch.json) and [two interrupted-journal cases](validation/managed-recovery-12.38/desktop.json) passed. Background test processes were terminated after observation. No installed profile was migrated, and interactive exit and live browser switching remain unverified.
