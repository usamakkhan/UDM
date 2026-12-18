# Recovery Center migration in UDM 12.39

Use this workflow to try recovery on a copy of an eligible classic catalog. Both profiles reference the same downloaded files. Deleting or replacing a download can affect both histories. Keep the original as a fallback and use only one profile at a time.

## Copy a profile

1. Stop queues and close UDM. Open backup and recovery for the original profile.
2. Choose **Migrate profile...** and check the original path. Enter a new folder name. UDM places the copy beside the original on the same volume.
3. Choose **Create copy**. Wait until the operation finishes. UDM verifies the new catalog before offering to open it.
4. Choose **Open copy** for one session or **Stay here** to return to Recovery Center. **Open UDM** in Recovery Center opens the original. The browser connector and default launch settings stay unchanged.

Keep the destination path if you want to reopen it later with the [explicit data directory command](managed-recovery-12.38.md).

## Eligibility and recovery

The [classic migration restrictions](managed-recovery-12.38.md) still apply. Additional storage, retained parts, active queues and pending restores can prevent a copy. Preserve the original files if migration fails. If a destination already exists, choose a new name. Never delete recovery files to force eligibility.

The worker reuses the recovery session's exclusive directory lock after matching the physical directory identity. The independent catalog writer check remains in force. External migration must still acquire its own lock. The worker checks readiness and matches the origin against the publication receipt. Activation applies only to the newly published copy.

## Qualification

The [clean Windows build](https://github.com/usamakkhan/UDM/actions/runs/50322807380) at commit `1cbbfd6e` passed all 2,596 checks in 29 suites. [Verification](validation/managed-recovery-12.39/results.json) covered five binaries and 1,383 source inputs. The 84 profile checks include a migration on a worker thread under the open recovery lease. They compare records exactly before startup and compare both migration paths after the desktop supplies its default confirmation flag.

The [full backend run](https://github.com/usamakkhan/UDM/actions/runs/50322805062) passed all [315 registered cases](validation/managed-recovery-12.39/backend.json), including NativeSuite with 3,312 checks. All [88 JavaScript tests](validation/managed-recovery-12.39/javascript.json) passed against the matching native host.

Disposable desktop tests covered [two interrupted recoveries](validation/managed-recovery-12.39/desktop.json), [five startup scenarios](validation/managed-recovery-12.39/first-launch.json) and [migration and reopen](validation/managed-recovery-12.39/migration.json). Secondary launches were exercised only for the new and migrated scenarios. Other rows with `secondLaunchExited` set to false had no secondary launch. The desktop integration used the automation command for migration. The visual dialog and its Open copy action remain unverified because the Windows control helper failed to initialize.

No installed files or live profiles were migrated. The 91 installed file hashes were unchanged.
