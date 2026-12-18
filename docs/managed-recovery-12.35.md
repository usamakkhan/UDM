# UDM 12.35 and browser 0.75.99

## Qualification at 3f7975fa

- The [clean Windows build](https://github.com/usamakkhan/UDM/actions/runs/50241452034) passed [29 suites with 2,565 checks](validation/managed-recovery-12.35/results.json). Five program hashes and 1,383 source inputs matched. All 91 installed file hashes were unchanged.
- The [full registry run](https://github.com/usamakkhan/UDM/actions/runs/50241450598) passed [315 of 315 cases](validation/managed-recovery-12.35/backend.json) across eight partitions. NativeSuite passed 3,312 checks. Focused counts overlap the registry. The [previous run](validation/managed-recovery-12.34-checkpoint/backend.json) passed 314 cases with 22 assertions failing in NativeSuite.
- All [88 JavaScript tests](validation/managed-recovery-12.35/javascript.json) passed with the clean native host. The [desktop checks](validation/managed-recovery-12.35/desktop.json) recovered three-source groups after all claims and after one source was handled. Synthetic fixtures and background launches do not verify installed interactive behavior.

## Transfer behavior

On the two-connection fixture, eight requested workers completed eight bounded spans with one rejected open. The Windows result reproduced the [local result](validation/managed-recovery-12.35/capacity.json). A denied bounded range required nine requests including the rejected one. An overlapping video resume used one request and completed audio used one probe. The 32-worker fixture used 128 MiB to cover the 4 MiB admission threshold. Unproven media child files are preserved during cancellation. Only owned cache entries qualify for cleanup.

## Activation boundary

Production automation created fresh formats four and nine and rejected recreation of existing roots. Use the recovery-root command described in [the managed recovery guide](managed-recovery-12.31.md). Ordinary desktop first launch still uses the existing startup path. The next integration is fresh desktop creation before the data lease creates a directory. Exercise concurrent startup, interruption before publication, existing classic and origin-bound profiles, and startup on unsupported storage. Keep migration of existing catalogs separate. No installation, release or IDM timing comparison was performed.
