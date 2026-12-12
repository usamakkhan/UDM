# Reclaim inactive compiler-object storage — December 8, 2026

Compressed 35 reviewed, inactive `.obj` files under older development-area `objects` folders using Windows NTFS compression. Windows-reported storage usage fell by **1.71 GiB**. No file was deleted. Logical size, SHA-256, file identity and last-write timestamp match for every file after compression. The first six-file pilot was followed by four bounded batches; each review capped logical input near 512 MiB.

The latest 10.76 build area, all 42 borrowed core objects, five latest native products, multiple-hardlink files and reparse paths were excluded. All core/product hashes and nine installed-file hashes were rechecked. FFmpeg, shared runtimes and executable reference binaries were untouched. Only old compiler intermediates were compressed; no app version changes for this maintenance operation.

[Per-file evidence](validation/compiler-compaction-10.76/results.json) records relative development paths and unchanged content hashes. Reported storage is measured with [GetCompressedFileSizeW](https://learn.microsoft.com/en-us/windows/win32/api/fileapi/nf-fileapi-getcompressedfilesizew); free-drive changes can differ because other processes write concurrently. Free space after verification was about 6.48 GiB on C: and 5.29 GiB on D:. The latter drive's runtime/build files were not compacted.

This operation preserves content and avoids deletion. It does not establish that old reference artifacts have identical cold-read performance if reused; actual runtime executable references were excluded. No installer, installation, service change, elevation or download-body workload was included.
