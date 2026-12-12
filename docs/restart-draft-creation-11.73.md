# Original restart draft publication — 11.73

Desktop source **11.73**; browser manifests **0.75.37**. Runtime extension code and permissions are unchanged. No installation, release, live browser result or paired IDM timing is implied.

## Corrected behavior

`restartDuplicate` formerly used `atomicText` for a newly named draft. That helper can replace an existing final name. Rejected rollback removed the named file without proving it was still the created original, potentially removing a foreign successor.

`RecoveryJournal::createNew` pins the actual parent directory and refuses a reparse-point parent. It creates a random `.udm-restart-<nonce>.stage` relative to that directory with native create-new semantics, writes bounded chunks, flushes and renames that handle to the final component with replacement disabled. A conflicting final and the completed stage are preserved. Stages are not legacy `.json` recovery inputs.

The writer ID is captured from its handle. Reopening uses that object rather than selecting the final pathname. Windows sharing requires a brief bridge permitting byte writers while the writable handle closes. The final reader denies writes and verifies the complete volume/file identity, length and every raw byte before producing the original fingerprint. Same-object changes, changed lengths and overlapping writers refuse binding. A renamed original with a foreign successor cannot rebase the receipt onto that successor.

Canonical rejected rollback now claims its held original. Missing, busy or foreign final names are preserved. Successful restart releases the creation reader before the existing committed-marker recovery path. Legacy marker rewrite and containing transaction semantics otherwise remain unchanged.

## Bounds and interruptions

Bodies are limited to 32 MiB before file creation; writes and readback use chunks of at most 1 MiB. Fingerprints retain the raw BOM and length; parser text removes one leading UTF-8 BOM. Empty bodies have the real empty digest. Relative paths and stream destinations refuse.

Exceptions before publication leave the stage. Exceptions after publication leave the final record. This introduces no prefix cleanup or automatic stage deletion. Stage flush ordering is explicit; this does not establish arbitrary power-loss durability.

## Validation

The new suite passed 30 assertions: no-replacement publication; raw/BOM/empty/chunked fingerprints; writer exclusion; changed bytes, lengths and live writers during rebinding; renamed originals with foreign successors; three exception interruption points; bounds; same-object retirement; and an actual duplicate restart's unpublished catalog rollback after final-name substitution.

**1,091 assertions pass**: 1,043 across seven focused native suites and 48 native-host checks, including 21 process-loss/reopen cases. All five programs build at 11.73.0.0. All 435 production source pins, test closures, 42 Core objects, previous outputs and 91 installed files were verified. Not installed; no installer, release or paired IDM timing.

[Sanitized build and validation record](validation/restart-draft-creation-11.73/results.json) includes each assertion, program and source hash. The first batch attempt lacked media-tool links; its identical executable passed all 307 assertions after linking the existing installed tools/assets. The first host runner lacked its origin-fixture pointer; a fresh isolated probe passed all 48 controls after restoring that metadata. No tool binaries were copied.

| Suite | Assertions |
| --- | ---: |
| Restart draft creation | 30 |
| Duplicate save publication | 288 |
| Batch publication | 307 |
| Restart chains | 218 |
| Restart ownership | 81 |
| Restart input images | 42 |
| Acceptance descriptions | 77 |
| Native host | 48 |

## Remaining protocol work

This receipt proves the object created and verified in the current operation. It is not yet persisted in an accepted job row or containing transaction disposition. A fingerprint is not an accepted-decision witness. This guards the rejected writer rollback itself; later legacy recovery still lacks the persistent creator/catalog binding needed to distinguish an otherwise valid foreign clone. Share exclusion assumes ordinary Windows file writers and does not cover privileged writes or pre-existing writable mappings. Parent pinning here does not establish the full admitted root or retain a catalog decision against later rollback.

Immutable acceptance, durable catalog binding/retention, anchored reopen classification, larger/retired ancestry and the fresh format-five contract remain open. Formats 1–4 retain their existing cleanup behavior; five stays unsupported. Destructive recovery remains under the model lock. No IDM speed or visual parity claim follows from these checks.
