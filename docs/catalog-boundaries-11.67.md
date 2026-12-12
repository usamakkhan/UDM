# Unambiguous cleanup, recovery and import boundaries — UDM 11.67

Native **11.67**, Chromium/Firefox source manifests **0.75.31**. This increment extends the startup safeguard from 11.66 to actual accepted cleanup proofs, recovery-image validation, serialized import preparation and the browser host's direct preference reads. **4,111 assertions** (4,085 in nineteen focused native suites plus 26 actual native-host assertions), including **46 process-loss/reopen cases** pass. All five programs build at 11.67.0.0. Prior artifacts and 91 installed files retain their hashes. No installed or physical browser behavior is claimed.

## Runtime changes

HistoryRemovalPersistence.hpp uses parseCatalogDocument for both accepted on-disk proof reads: the canonical caller under its existing lock and the retained maintenance actor outside its model lock. A conflicting field now stops before inventory execution and acknowledgement. It does not change the caller's locking, durable receipt protocol or file-retirement capabilities.

Backup.hpp uses the strict reader for both the recovery manifest and its state payload. An image with conflicting fields is refused even when its size and SHA-256 entries correctly match its payload. restoreRecoveryImage performs that validation before creating the transaction journal or writing destinations. This prevents a verified image from selecting the last of competing schema, preference or file-list values.

Catalog.hpp exposes parseImportedCatalogDocument as the serialized preparation boundary used by DesktopUi.hpp before its import dialog. It rejects repeated decoded names, enforces the existing 16 MiB input and 10,000-record limits, and checks the import format/version before presentation. Existing Json-valued import callers already provide decoded objects and retain their API. Normal exported files still import as paused records through importCatalog.

Bridge.cpp uses the strict reader and supported catalog-format/layout validation before the direct dash-live-period and youtube-player preference lookups. It no longer silently consumes competing preferences or an unsupported catalog schema on these paths. Catalog bytes are not rewritten by the host.

## Regression evidence

The frozen 11.66 reference fails twenty of 28 assertions. It accepts ambiguous catalog proofs in both cleanup paths and retires their declared temporary files. It also verifies and actually restores four hash-consistent recovery images with conflicting state or manifest fields. Repaired-proof and ordinary-image controls remain separate from those failures.

The new CatalogBoundaryTests passes 43 assertions: the same 28 baseline assertions plus fifteen import-preparation controls. It compares exact hashes, lengths, timestamps and inventory names on refusal, tests repaired pending cleanup, verifies normal images before mutation, and checks actual restore refusal before journals or target writes. Import cases include top-level/nested/escaped/equal duplicates, unchanged live and durable history, a valid paused import, oversized text and future versions.

The initial fixture omitted declared partial Segments and was corrected; its earlier source, report and artifact are retained separately. A missing OptionsModel include in the expanded import fixture was fixed before the passing run. Neither diagnostic failure is presented as passing qualification.

## Remaining limits and next work

Only the named catalog-bearing readers are changed. Other request messages, transaction journals and protected subdocuments retain their existing parsers. Optional announced compatibility is still not a universal reader/external-writer fence. No format-four root, migration or immutable restart ledger is enabled. Keep those deployment and containing-disposition gates open in the marker-authority plan. The next protocol step is a privately prepared fresh root published without replacing an existing destination, together with an exact supported higher-format contract. Do not activate new-format data on existing roots or treat the cooperative root event as exclusion of older cached writers.

Physical import-dialog/browser interaction and IDM latency remain unverified. Native host probes use an isolated configuration and tiny loopback response, not a live browser or complete external video. No installer, installation, browser reload, commit or push is included. Runtime tools/assets are shared and the process probe links the host executable without another FFmpeg copy.

## Qualified artifacts and process probes

The sixteen prior suites retain their exact assertion sequences. HistoryRetirementTests passes 166 assertions with 28 additional process-loss cases, and HistoryMaintenanceResponsivenessTests passes 44 assertions. All 431 production source pins, 42 Core objects, five product objects, resource and current test inputs verify.

The actual built native host passes 26 assertions through framed native messaging in an isolated configured directory. Twelve DASH/YouTube negative cases refuse duplicate/escaped/nested fields, future schemas or invalid layouts without rewriting catalog bytes/timestamps; none sends a loopback media request. A valid catalog reaches the loopback DASH HTTP path, and the hello reply reports 11.67. This positive control is an HTTP handoff, not a completed DASH video or live browser test.

[Sanitized validation record](validation/catalog-boundaries-11.67/results.json). No universal parser-overhead, responsiveness or IDM timing claim is made.
