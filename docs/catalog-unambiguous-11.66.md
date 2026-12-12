# Unambiguous catalog adoption — UDM 11.66

Native source version **11.66**, Chromium/Firefox source manifests **0.75.30**. The startup catalog reader now rejects repeated member names before format validation, backup copying, job adoption or recovery. **3,832 assertions in sixteen focused native suites pass**, including **18 process-loss/reopen cases**. All five production programs are built at 11.66.0.0. The previous artifacts and 91 installed files retain their hashes. No installed behavior is claimed.

## Problem and behavior

The previous JSON reader accepted repeated object keys and kept their last value. A catalog containing `"Schema":99` followed by `"Schema":1` could therefore enter the supported classic path. Duplicated Settings, Downloads, Queues or nested job fields were similarly ambiguous. A normal save then serialized only the retained interpretation.

CatalogFormat.hpp now exposes parseCatalogDocument; Core.cpp uses it for actual startup adoption. Its parser callback tracks names separately for each active object. Duplicate decoded names fail, including escaped spellings and identical values. Reusing field names in different nested objects or separate array elements remains valid. Supported catalog formats remain 1–3; this change does not activate format four or migrate existing data.

A refusal leaves primary, backup, forensic files and restart/parts inventory alone. A failed constructor releases root ownership, allowing an explicitly repaired catalog to reopen. UDM does not automatically choose between competing values or rewrite the ambiguous source.

## Verification scope

CatalogAmbiguityTests uses real Managers and isolated tiny catalogs: eight duplicate-member cases and positive schema 1–3 controls. Inventory checks compare hashes, lengths, timestamps and file names before and after refused construction. Explicit repair is fixture-only. A frozen 11.65 Core reference accepts all eight ambiguous catalogs, changes their inventories and fails sixteen of the same 27 assertions.

This increment protects the startup adoption boundary. Other JSON documents and existing pinned on-disk proof/backup-reader parsing are not converted by this change. The concrete follow-up sites are HistoryRemovalPersistence.hpp (both accepted-history reads), Backup.hpp::verifyRecoveryImage (state payload), Bridge.cpp (two direct preference reads), and DesktopUi.hpp::importDownloads (catalog import). Core.cpp byte-for-byte checkpoint comparisons already reject any different text and do not parse a competing interpretation. It does not prove root migration, immutable restart acceptance, detached destructive IO, desktop responsiveness or IDM timing parity. No installer, installation, browser reload, commit or push is included.

## Next work

Extend the same unambiguous-document requirement to actual durable catalog proof and recovery-image validation, with unchanged-file and no-cleanup controls. Then finish the fresh-root/older-writer gate and immutable acceptance publication before enabling a new recovery protocol. Existing legacy restart marker authority limitations remain open.

[Sanitized validation record](validation/catalog-unambiguous-11.66/results.json). All fifteen previous suite assertion sequences are unchanged. Production source pins, 42 Core objects, five product objects, resource, test actors and input hashes verify; runtime tools/assets are shared by junction without another FFmpeg copy. The full backend, hidden MainWindow, physical UI/browser and paired IDM timing tests were not run. Parser overhead has not been benchmarked.
