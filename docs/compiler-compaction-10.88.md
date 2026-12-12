# Inactive compiler-file compression — 10.88 follow-up

Lossless NTFS compression reclaimed **1,460,972,524 allocated bytes (1.36 GiB)** from **32 inactive compiler object files**, in four bounded batches. **No files were deleted.** [Sanitized evidence](validation/compiler-compaction-10.88/results.json).

Selection was restricted to regular, uncompressed, single-link `.obj` files in older development `objects` directories, with App/UI/scratch names. Reparse points and linked ancestors were refused. The latest build directory and every borrowed current core path were excluded. Executables, FFmpeg, source files, installed files and user downloads were not selected.

Every selected file retained its SHA-256, logical byte count, file identity, link count and modification timestamp after compression. The latest 42 core object hashes and five product hashes were verified afterward, along with nine installed-file hashes. Compression preserves older artifacts for inspection or reuse without retaining their original allocation.

After the crash qualification build, the recorded free space was approximately **3.17 GiB on C:** and **5.25 GiB on D:**. This operation reclaimed space on C:; it made no cleanup changes to D:. Shared tools/assets junctions remain in use, and the new crash fixtures contain only small catalogs and seven-byte partial files.
