# Unambiguous restart recovery — 11.70

Native **11.70**, Chromium/Firefox source manifests **0.75.34**. All five programs build at 11.70.0.0. **4,428 assertions pass**: 4,335 across twenty-two native suites, 48 native-host checks and 45 fresh-root controls, including 61 process-loss/reopen cases. The new suite contributes 99 assertions. [Sanitized validation record](validation/restart-records-11.70/results.json).

## Concrete problem and resulting behavior

Canonical restart recovery decoded source journals with the ordinary last-member-wins JSON parser. A raw record containing Schema=99 followed by Schema=1 could become an accepted schema-one record and retire inventoried partial files. Duplicate Committed, Id, Parts, Files and nested Before/inventory/identity members were similarly ambiguous. Strict catalog parsing did not cover this source of cleanup authority.

RestartRecord.hpp now uses scoped duplicate-key decoding, then checks the exact known envelope: Schema, Id, Attempt, Parts, Files, Before and Committed. Schema must be integer one, Committed a boolean, Id/Attempt hexadecimal identities, Before the same job, and Parts a bounded absolute path without an embedded null. Decoding alone grants no acceptance or deletion right.

Inventory entries require Name/Size/Stamp and optional Identity. Names are recognized partial-file names and cannot repeat under case folding. Size is a nonnegative bounded integer and Stamp an integer. A non-null identity requires the known Volume/Id/Size/Created/Written layout, typed integer fields and a nonzero sixteen-byte file ID. Known legacy entries without Identity remain supported; null identity retains existing uncertain-ownership behavior. Unknown or malformed entries preserve the whole record rather than retiring a guessed subset.

Refused named predecessors remain unavailable and block affected descendants. Recovery preserves their raw JSON, catalog and inventoried bytes through repeated recovery and actual startup. Explicit repair to an unambiguous supported record permits cleanup on a fresh pass.

## Windows names and ancestry

Canonical recovery and the scheduling probe now recognize .json extensions case-insensitively. Named attempts, by-attempt lookups, unavailable predecessors and rejected-child indexes use lowercase keys. RestartAncestry expects those normalized indexes from its canonical caller. Original generation values still undergo the existing structural checks.

A present ambiguous predecessor with an uppercase extension/stem, or referenced by an uppercase ancestry token, cannot become a genuinely missing predecessor. Three new controls cover these variants and their repaired positive paths. No independent case-sensitive-directory, network filesystem, owner or integrity-level matrix is claimed.

The scheduling probe remains a bounded read-only hint, not a cached receipt or cleanup authority. Canonical recovery rereads current objects through the strict parser under the model lock.

## Verification boundaries

Qualification verifies 434 production source pins, 42 Core objects, five products and their input closures/resources, current test actors and frozen reference inputs. Prior 11.69 artifacts and 91 installed files retain their hashes. Tools/assets use existing junctions with no FFmpeg duplication. The 4,236 prior native assertions retain their exact sequences; distinct crash coverage remains 61, with no new cut in this increment.

The 99 new assertions cover 22 ambiguous/malformed inputs through canonical recovery, retry, Manager startup and explicit repair, plus predecessor propagation and case variants. They include equal duplicate values, escaped/nested keys, fractional schema/size/stamp and malformed identity bytes.

A frozen **11.69 Core/resource** linked to the current regression fixture/scheduling probe reproduces the first duplicate-schema counterexample: the original tiny partial and receipt are gone before explicit repair. It intentionally stops at that failed assertion. This is one verified counterexample, not a complete historical executable or all-case reference run; it is excluded from passing assertion totals.

The first new run passed forty assertions before a fixture error: JSON numeric equality equated integer 1 with floating 1.0, so the intended fractional-schema case serialized the valid integer form. Comparing serialized forms corrected it. The failed run/source/binary remain separate. The first baseline wrapper refused an obsolete full-source manifest after compilation and executed no reference test; the corrected frozen-Core harness records its actual mixed inputs and resource.

[Test source](../native/RestartRecordTests.cpp), [strict decoder](../native/RestartRecord.hpp), and [next catalog-bound acceptance plan](restart-acceptance-catalog-binding-plan-11.70.md).

## Remaining work

The fresh Committed writer still needs its original-writer transition replaced by catalog-bound immutable acceptance. Format five is design only; supported formats remain 1–4 and default new roots remain classic format one. Implement exact descriptors/draft fingerprints, bind the created acceptance object through a real accepted catalog proof, then qualify no-replacement publication and ordered retirement. Migrate the sixteen caller families and input-adoption fences before detaching destructive cleanup.

No installer, installation, browser reload, full backend suite, physical UI or paired IDM timing result is claimed. Parsing overhead is unmeasured. This is cleanup correctness work, not a claimed speed improvement. Extension runtime JS/permissions are unchanged. No commit, push or manual test-file deletion was performed.
