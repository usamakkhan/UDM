# Migrating downloads from a configured temporary folder

UDM 12.41 extends [Recovery Center](managed-recovery-12.39.md) and the [automation command](managed-recovery-12.38.md) to paused ordinary downloads stored outside the classic profile. A single profile may contain local and external partial downloads.

## Before you copy

Stop queues and make sure the destination volume has space for the partial files. The saved external path must match the current temporary folder followed by `UDM-parts` and the download ID. Use the Windows account that owns the job folder. This workflow requires local NTFS storage. A path from a previous setting, a link or an unexpected file inside the job folder can prevent migration. Preserve the original files if that happens.

## Where files go

UDM copies each eligible job into the new profile under `parts` and its download ID. It applies the [segment and payload checks](managed-recovery-12.40.md) to both layouts. It does not copy unrelated jobs from the shared temporary area.

The new profile uses its own default temporary storage, even when no jobs currently have partial files. This keeps later retries and new transfers independent. If you need another temporary drive, choose a separate folder for the new profile. The original retains its saved location. Final download paths still point to the same destinations, so use only one profile to finish downloads.

Staged media and permanent profile switching remain outside this workflow.

## Qualification

The [clean build](https://github.com/usamakkhan/UDM/actions/runs/50335237253) at commit `c2214c23` passed 2,644 checks in 29 suites. [Verification](validation/managed-recovery-12.41/results.json) covered five binaries and 1,383 source inputs. The [backend run](https://github.com/usamakkhan/UDM/actions/runs/50335235502) passed all [315 registered cases](validation/managed-recovery-12.41/backend.json), including NativeSuite with 3,312 checks. All [88 JavaScript tests](validation/managed-recovery-12.41/javascript.json) passed.

FreshCatalogRootTests passed 132 checks including loopback HTTP resume from a 256 KiB prefix for both storage layouts in local and configured external folders. The final 1 MiB payload hashes matched. The HTTP tests used a single volume. A separate [cross-volume migration](validation/managed-recovery-12.41/cross-volume.json) copied external parts from C: into a profile on D: and verified both desktop launches, hashes, identities and source preservation.

The clean automation and desktop binaries migrated a [mixed profile](validation/managed-recovery-12.41/mixed.json) and reopened it twice. The copied files had different IDs and matching hashes. The original catalog and external inventory remained unchanged. Other checks covered [local parts](validation/managed-recovery-12.41/partial.json), [interrupted recovery](validation/managed-recovery-12.41/desktop.json), [startup](validation/managed-recovery-12.41/first-launch.json) and [ordinary migration](validation/managed-recovery-12.41/migration.json).

These tests used disposable profiles. The visual dialog flow remains unverified. All 91 installed file hashes stayed unchanged.
