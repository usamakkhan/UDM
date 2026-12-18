# Migrating paused downloads in UDM 12.40

Use [Recovery Center](managed-recovery-12.39.md) or the [automation command](managed-recovery-12.38.md) to copy an eligible classic profile. This version also accepts paused ordinary downloads with retained progress under the original profile’s `parts` folder.

## Before copying

Stop queues. Ensure enough free space for an independent copy of each partial file. A preallocated data file can be as large as the full download. Wait for verification to finish. If a copy fails, keep the source and any preserved stage until the failure is understood.

The profiles keep separate temporary files. They still refer to the same final destinations, so use only one profile to finish the downloads. A server can refuse resume or change its content after migration. Normal transfer validation still applies.

## What UDM checks

- Segment indexes, ranges, progress totals and file lengths must agree. The sorted ranges must cover the declared file without gaps or overlaps.
- Only local numbered parts and a job-specific data file are supported, one layout per job. An explicit parts folder must match the local job folder. UDM redirects it to the new profile.
- Source handles remain open while UDM copies the bytes into the staged profile. UDM rejects links, unexpected files and conflicting writers. It flushes the copies, compares SHA-256 values and checks identities and hashes after publication.
- External temporary folders, media workspaces and pending recovery transactions still require separate handling. No permanent profile switch is made.

## Qualification

The [clean Windows build](https://github.com/usamakkhan/UDM/actions/runs/50329411051) at commit `6a87be83` passed 2,624 checks in 29 suites. [Verification](validation/managed-recovery-12.40/results.json) covered five executables and 1,383 inputs. The [full backend run](https://github.com/usamakkhan/UDM/actions/runs/50329408705) passed [315 registered cases](validation/managed-recovery-12.40/backend.json), including 3,312 NativeSuite checks. All [88 JavaScript tests](validation/managed-recovery-12.40/javascript.json) passed.

FreshCatalogRootTests passed 112 checks. For each layout the transfer engine resumed a 1 MiB loopback HTTP download from a retained 256 KiB prefix with a 64-byte overlap. The final SHA-256 matched and the source inventory stayed unchanged. Negative cases included truncation, overlapping ranges, incorrect progress, external folders, extra files, hard links and a conflicting writer.

The [clean automation and desktop binaries](validation/managed-recovery-12.40/partial.json) migrated separate disposable profiles and reopened each twice. Each run checked the secondary instance, file identities, payload hashes, segment map, validator and original inventory. The desktop checks validated startup independently of the transfer engine tests. Other checks covered [interruption recovery](validation/managed-recovery-12.40/desktop.json), [startup](validation/managed-recovery-12.40/first-launch.json) and [ordinary migration](validation/managed-recovery-12.40/migration.json).

The visual dialog flow remains unverified. The 91 installed file hashes remained unchanged. No live profile was migrated.
