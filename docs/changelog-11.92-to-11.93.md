# Detailed changelog: 11.92 to 11.93

This source push follows [`29b0674c`](https://github.com/usamakkhan/UDM/commit/29b0674cae8cccd7e6ebb77477ef1b90c0a7f3f0) on **content-recognition-phase-a**. Native source and all five built programs advance from **11.92 to 11.93**. Chromium and Firefox source manifests advance together from **0.75.56 to 0.75.57**. This is a source commit, not a published release or an installation.

The preceding [10.9–11.92 detailed changelog](changelog-10.9-to-11.92.md) retains the 130 documented candidate entries from the earlier push. This document covers only the newer changes; historical version counts and test totals are not added together as unique coverage.

## Problem and observable effect

Publication acknowledgements previously indexed job identities by exact letter case. An unchanged controlled job could therefore coexist with another record containing the same 32-character hexadecimal track ID spelled with uppercase letters. Windows job/parts namespaces can refer to the same identity under either spelling. The acknowledgement must refuse such ambiguous ownership rather than treating the second record as unrelated.

The fix counts case aliases during publication membership checks and pending-owner overlap. It also refuses duplicate aliases in expected row groups and descendant graphs before enrollment. Stored IDs and full typed row values remain exact; this change does not normalize imported catalogs or merge records.

## Implementation details

- **Shared comparison policy:** ASCII A–F folding is limited to owned hexadecimal identifiers. Ordered sets and the hash index use consistent equality. Hashing compares string views without allocating a normalized string for every visited row.
- **Ordinary publication and recovery:** matching counts all equivalent spellings when proving a row present exactly once or proving it absent. Recovery's two-row group rejects equivalent identities.
- **Exact controls and explicit top-level rows:** expected graph sets, requested row uniqueness, root membership and whole-forest descendant counting share the case-aware policy. Full typed values must still match; equivalent ID spelling alone never grants acknowledgement.
- **Live ownership:** retirement identity sets and related-job comparisons detect an alias owned by another pending publication. Releasing the original lease releases its conflict; descriptive metadata does not become permanent authority.
- **History-removal integration:** its existing identity collection is inserted into the new comparison-aware set. No new cleanup authorization or history-removal filesystem operation is introduced.
- **Versioning and registry:** both browser manifests and native version resources advance. The new native regression suite is registered with a 240-second timeout. Browser runtime code, permissions and installed extension activation are unchanged.

## Regression evidence and build

The identical new test source against the frozen 11.92 Core passes seven checks, then fails check eight: an uppercase-only track alias elsewhere in the catalog escapes the old case-sensitive index. Earlier parent-copy cases also duplicate an unchanged lowercase child, so they already refuse on the old implementation. This distinction is preserved rather than attributing all alias rejection to the new code.

The current alias suite passes all **28** checks: unchanged capture; aliases at root and nested locations; explicit root requirements; expected-graph ambiguity; another owner's descendant; absence proofs; unrelated uppercase identities; actual writer refusal with prior disk bytes preserved; restored subsequent save; and pre/post-publication reply loss.

**1,744 targeted checks pass:** 1,696 across 19 native suites and 48 actual native-host assertions. Seventeen prior native suites retain identical assertion sequences and outcomes. An additional 73-check recovery suite passes. All five production programs build and report **11.93.0.0**. Qualification verifies 446 production source pins, 42 Core objects, test/product input and artifact hashes, previous outputs and 91 unchanged installed files. Ten affected Core compilation units are rebuilt.

### Broader failures and unrun checks

- `PublicationCommitTests` stops after nine successful checks with “Another UDM instance already owns this data folder.”
- `HistoryRemovalPublicationTests` stops after eleven successful checks with the same message.
- Their fixtures call `stop()` and attempt to construct another Manager before destroying the first; the root writer lease belongs to the first Manager's lifetime. This diagnosis is based on source/error inspection. No corrected-fixture rerun is claimed. Both reports remain in the sanitized evidence and are excluded from the passing total.
- `PublicationOverlapTests` was not run. The full backend registry, native UI fixtures and installed browser/media workflow were not rerun.

[Per-suite results, frozen baseline, artifact/input hashes and blocked reports](validation/identity-alias-11.93/results.json) · [Implementation and exact suite counts](identity-alias-11.93.md) · [Changed-file SHA-256 inventory](validation/identity-alias-11.93/push-inventory.json).

## Delivery limits and remaining work

Desktop control was retried but failed before window enumeration because its kernel assets could not be written (path not found, OS error 3). No desktop input, live browser selection or paired IDM completion/background-work timing occurred. This commit establishes scoped implementation and targeted validation, not full IDM parity.

The change adds no filesystem pass, network request, serializer pass, media-helper copy or stored-ID rewrite. Physical-root/hardlink aliases, adoption/namespace authority, unowned global catalog repair, immutable accepted/retired ancestry and durable retention remain separate work. Catalog format five remains disabled for normal Manager use. No installer, installation, release tag or manual temporary-file deletion is included.

## Changed-file inventory

The following inventory covers the implementation, version bumps, architecture updates and sanitized evidence. The JSON inventory records SHA-256 and byte length for each listed file; it excludes itself and this changelog to avoid a self-referential hash.

| File | Bytes |
| --- | ---: |
| `CHANGELOG.md` | 645,886 |
| `browser/README.md` | 32,215 |
| `browser/chromium/manifest.json` | 2,251 |
| `browser/firefox/manifest.json` | 2,485 |
| `docs/architecture.md` | 139,049 |
| `docs/file-info-pending-admission-architecture.md` | 343,078 |
| `docs/identity-alias-11.93.md` | 5,724 |
| `docs/idm-parity-architecture-plan.md` | 178,880 |
| `docs/idm-parity-execution-plan-20261107.md` | 414,505 |
| `docs/next-major-release.md` | 511,322 |
| `docs/restart-acceptance-catalog-binding-plan-11.70.md` | 18,648 |
| `docs/root-position-11.92.md` | 6,147 |
| `docs/validation/identity-alias-11.93/results.json` | 2,194,272 |
| `native/PublicationCatalogProof.hpp` | 54,226 |
| `native/PublicationIdentityAliasTests.cpp` | 7,583 |
| `native/README.md` | 321,261 |
| `native/Version.hpp` | 125 |
| `native/backend-tests.json` | 22,884 |
