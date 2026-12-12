# Development storage compression — 2026-12-10

Older compiler and test artifacts were compressed in place using standard NTFS compression. No files were deleted, moved or replaced. Each selected file was checked against its reviewed size and modification time, pinned against namespace replacement, and checked by SHA-256 before and after compression. Linked paths, shared files, recent artifacts and the latest build were excluded.

C: recovered 1.67 GiB of measured file allocation across 180 files. D: recovered 0 bytes across 25 files. The D: candidates did not yield useful compression savings. Runtime FFmpeg hard links were excluded; apparent duplicate file lengths do not represent independent physical storage.

All 428 production source pins, 42 Core objects, five production programs, five product objects, the resource and 91 installed files retain their recorded hashes. Latest build: UDM 11.58, extension source manifests 0.75.22. Environment-only compression does not change the product version.

Free space at verification: C: 2.00 GiB; D: 80.9 MiB. Volume space may change independently of this operation. D: still needs headroom before further large builds. No installation or live IDM comparison was performed.

See [machine-readable summary](validation/development-compression-20261210/results.json). Detailed file inventories and private paths remain local.
