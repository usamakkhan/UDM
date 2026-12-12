# Exact duplicate and batch generations — 11.74

Implementation follow-up **11.92 / browser sources 0.75.56**: [top-level acknowledgement requirements](root-position-11.92.md) bind opted-in exact rows to the Downloads top level in the actual duplicate/enclosing save path. This closes the scoped logical-position gap; durable acceptance/retirement and physical root/alias/adoption authority remain open. Prior findings below retain their historical scope.

Desktop **11.74**, browser sources **0.75.38**. No extension runtime or permission change. No installation, installer, release or paired IDM timing is implied.

## Why this was needed

The existing control proof intentionally binds changed fields, selected identity/status fields and requested ancillary records. That is appropriate for a selective control. It cannot prove a complete accepted restart generation: an unchanged field, an additional field or a nested value could differ without failing that selective match.

`PublicationCatalogProof::ControlRow` now has an opt-in `exact` mode. It stores the complete expected serialized row instead of a delta. Matching compares typed JSON structurally, including unchanged and additional/absent members, nested values and array order. Integers and floats remain distinct; signed/unsigned representations of the same integer remain equivalent. Unsupported binary/discarded/nonfinite values refuse before enrollment. Sign-aware integer comparison prevents a high unsigned value from wrapping into an equal negative signed value; the existing typed root matcher receives the same correction. A native boundary test reproduced the previous comparator failure at assertion 39 before the fix.

Exact positive rows also enumerate the actual `Video`/`Audio` descendant graph. IDs must be valid and unique within the expected graph. Their identities join the pending owner's controlled identities. Catalog capture counts them across the entire download forest, refusing missing or duplicate appearances even outside the owned parent. This is an ownership/membership check, not permission to use or delete their files.

## Active integrations

The real duplicate catalog helper selects exact mode for its positive rows. Existing/Cancel decisions still bind candidate absence; selecting Existing now captures the surviving job's full serialized snapshot rather than a minimal identity subset. Restart, Numbered and completed Replace bind the complete affected rows. Remembered policy and browser-routing bindings retain their existing explicit contracts.

The actual outer batch publication also selects exact mode for all affected positive rows. This includes restart-containing batches. Unchanged unrelated jobs are not newly enrolled. Nested work and canonical rows are checked against the actual snapshot captured by the existing save path, not a later status or sequence.

Exact absence retains the existing whole-forest ID-absence rule and needs no invented removed-job body or destination. Other delta controls remain selective; the new mode is explicit rather than a global reinterpretation of their promises.

## Verification status

**1,405 assertions pass**: 1,357 across eleven focused native suites and 48 native-host checks, including 37 process-loss/reopen cases. All five programs build at 11.74.0.0. The 435 production source pins, test closures, 42 Core objects, prior build artifacts and 91 installed files were verified. No installation, installer, release or paired IDM timing.

The new suite passes 43 assertions. It compares exact/selective behavior, complete nested values and graph identities, conflicting descendant owners, actual pre/post save reply faults, absence, refused preparations without leftover owners and signed/unsigned extremes in both directions. The initial 39th assertion reproduced the integer wrap bug; the final suite passes all 43 after sign-aware comparison. Existing tests were not weakened or replaced.

[Sanitized qualification and reconstructable numeric correction](validation/exact-control-rows-11.74/results.json) record source/binary hashes, each check, resource versions and the initial failure. A small exact byte replacement can reconstruct the failing header from the final source after checking its hash, without publishing another full source copy. Media tools/assets are junctions to existing installed tools; no FFmpeg copy was added.

| Suite | Assertions |
| --- | ---: |
| Exact control rows | 43 |
| Duplicate save publication | 288 |
| Batch publication | 307 |
| Restart draft creation | 30 |
| Root publication | 53 |
| Scheduler startup | 22 |
| Other controls | 135 |
| Project publication | 103 |
| Restart chains | 218 |
| Restart ownership | 81 |
| Acceptance descriptions | 77 |
| Native host | 48 |

## Remaining authority gates

This is an in-process witness of an exact serialized job row and its descendant membership, not a persisted source or acceptance protocol. As with existing controls, row membership is matched across the whole download forest; the position of an otherwise identical complete row beneath a different parent is not an independent placement binding. A final acceptance-specific disposition must validate the required placement/containing operation as well. It does not prove a draft was created by this writer, retain a source fingerprint in accepted rows, validate an acceptance descriptor or prevent every later containing rollback from erasing retained decisions. Ownership lasts for the existing lease/capture lifetime; no durable retention floor is added.

Original writer-to-reader creation receipts from 11.73 remain separate. Immutable acceptance creation/anchoring, original draft bindings, retained/retired ancestry and the fresh higher-format contract remain open. Catalog formats 1–4 remain supported, five remains refused, and destructive recovery remains under the model lock. No lower latency or IDM parity claim follows from these focused correctness checks.
