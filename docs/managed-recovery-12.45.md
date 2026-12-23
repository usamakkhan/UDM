# Verified media track digest in UDM 12.45

Classic profile migration reads each completed browser media track from a pinned source handle. UDM now records that observed SHA-256 in the copied catalog even when the old catalog had no saved hash. If a saved hash exists and differs from the bytes, migration still refuses publication. The copy and publication steps verify the copied bytes independently, and the original profile stays unchanged.

The local `FreshCatalogRootTests` suite passed [145 assertions](validation/managed-recovery-12.45/local-media-transfer.json), including a completed M4A track with an empty source digest, its migration, final audio transfer, and preservation of the source track. This branch requires ffmpeg beside the test executable. The clean native runner does not currently include it, so its separate result reports 142 assertions and does not exercise the media-transfer branch.

The [clean native build](https://github.com/usamakkhan/UDM/actions/runs/51291167515) passed [2,654 checks in 29 suites](validation/managed-recovery-12.45/results.json). Its five programs and 1,383 source inputs were hash verified, and the native host handshake succeeded. The [full backend run](https://github.com/usamakkhan/UDM/actions/runs/51291175722) passed [all 315 cases](validation/managed-recovery-12.45/backend.json). All [88 browser tests](validation/managed-recovery-12.45/javascript.json) passed against the clean native host.

The browser manifests advance to 0.76.9 without browser behavior changes. This source build does not establish a real browser media download or a visual Recovery Center check. The installed desktop app remains unchanged.
