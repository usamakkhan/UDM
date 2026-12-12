# Announced catalog compatibility — 11.65

Native UDM **11.65**, Chromium/Firefox source manifests **0.75.29**. Check optional announced compatibility before catalog adoption and publication, then recheck after the temporary flush. Refuse unsupported minima/features, malformed or ambiguous records and lower-schema snapshots; keep refusal sticky for that writer while allowing transient IO retries. **3805 assertions in fifteen focused native suites** pass, with **18 process-loss/reopen cases**. A frozen 11.64 reference has thirty failures in 52 separate assertions. All five programs build at 11.65.0.0; prior artifacts and 91 installed files remain unchanged. No installer or installation; browser runtime code and permissions are unchanged. No compatibility-record producer, catalog upgrade or new marker protocol is enabled.

## Reader contract

The optional data-root file is `.udm-catalog-compatibility.json`. Legacy roots do not have one and remain unchanged. A supported record is a JSON object with integer Schema=1, integer MinimumCatalogSchema in 1–3, and optional RequiredFeatures as an empty array. Unknown keys, duplicate keys, noninteger/invalid minima, unknown record schemas and any unimplemented required feature are refused. The current binary still supports only catalog formats 1–3; reading this record does not add format-four support.

The record must be an inspectable regular, non-reparse disk file with stable identity, at most 4,096 raw bytes. UTF-8 BOM and trailing whitespace are supported within that bound. Reads use a data-read pin excluding normal byte writers and namespace replacement. Only the small record is read; publication does not reread or parse the whole catalog to perform this compatibility check.

## Actual publication integration

Core.cpp checks compatibility after catalog-format validation and before forensic backup copying or job adoption. New roots are checked against their initial classic schema before startup recovery too. No source compatibility bytes are created, rewritten or removed.

The actual catalog coordinator checks the detached snapshot's schema before atomic file IO. The atomic writer's checkpoint wrapper invokes the existing caller checkpoint, then rechecks compatibility after the temporary file is flushed and before primary replacement. A compatible record stays pinned across publication; an observed change of a previously pinned object is refused rather than silently rebased.

CatalogAdmissionRegistry retains an atomic lifetime refusal after observing unsupported compatibility. Removing the record does not let that stale Manager resume writes; actual destruction/reopen is required. Temporary sharing/read failures preserve the primary but do not poison a compatible writer, so a later explicit retry can succeed. This state is runtime-only and introduces no automatic root migration.

## Verification

CatalogCompatibilityTests passes **69 assertions**. The first 52 assertion names match the frozen 11.64 reference, which ignored the proposed record and has thirty failures. Cases cover future minimum, malformed metadata, unknown features, a supported minimum higher than the cached snapshot, a record introduced at the temporary-flushed boundary, compatible and absent controls, startup refusal, unknown schemas/keys and oversized input.

Seventeen additional checks cover duplicate minima/schema rejection, pinning against writes/rename, temporary read-conflict refusal followed by successful retry, compatible schema-three loading and monotonic saves, UTF-8 BOM and exact 4,096-byte boundaries. Raw hashes bind metadata byte preservation. Refused saves preserve primary and backup bytes; refusal survives record disappearance and destructor attempts, and repaired compatible fixtures reopen under a fresh owner.

All fourteen suites from 11.64 rerun with exact prior assertion sequences. Current total: **3805 assertions**, fifteen native suites, **18 process-loss/reopen cases**. Frozen-reference failures are separate. [Sanitized validation record](validation/catalog-compatibility-11.65/results.json).

Five programs have version 11.65.0.0. All 431 production source pins, 42 Core objects, five product objects and the resource verify. Prior 11.64 artifacts and 91 installed files retain their hashes. Tools/assets are shared by junction without copying FFmpeg. No setup, installation, browser reload, commit, push or manual deletion was performed.

## Authority limits and next work

This is announced catalog-publication compatibility, not atomic migration, a compare-and-swap against arbitrary external catalog changes, or a general native filesystem mutation fence. The final-check-to-replacement interval is not declared closed if a record was absent and an unsupported actor creates it afterward. Arbitrary unannounced primary edits and older clients that ignore this file still need the root/deployment protocol. The prior 11.64 mixed-version control remains evidence of that gap; it was not rerun or presented as fixed here.

No current code produces this record or raises a catalog schema. The [marker authority plan](restart-marker-authority-plan-11.63.md) still requires supported older-writer drain/publication authority, strict higher-format semantics, create-new immutable acceptance records and exact writer-object binding. Containing dispositions, full ancestry/input fences and detached destructive IO also remain open. Existing marker writes retain their legacy path.

The entire backend, hidden MainWindow/installed browser/UI, network-root and paired IDM startup/finishing tests were not run. Missing-file checks and small-record reads add metadata IO whose timing is unmeasured. No overall performance or complete-parity claim follows from these functional results.
