# Recovery cleanup acknowledgement repair — UDM 12.29

Development target **12.29 / browser 0.75.93**. The native fix and paired versions are implemented. The clean Windows build passes **2,421 native assertions across 28 suites**, verifies 1,379 complete input pins and the actual 12.29 native-host handshake, and leaves 91 installed hashes unchanged. [Final qualification](validation/cleanup-reply-12.29/results.json) | [Windows run](https://github.com/usamakkhan/UDM/actions/runs/49895192783). Published 12.28 and the installed app are separate states.

## Problem and required behavior

Independent inventory resolution and source-journal retirement each publish typed containing dispositions. A catalog save can publish and record its successful checkpoint, then throw while delivering its reply. Manager records that exception as storageError. The native caller proves its exact disposition was durably acknowledged and returns success, but these older paths leave the diagnostic behind. A final Stop consequently cannot use its clean-checkpoint fast path and can rewrite the same primary. At a saved source intent, a caller pausing before deletion can also retain the false error until some later save happens to clear it.

Clear that save exception only after the exact typed proof resolves as acknowledged. Rejected saves must retain the error, restore unaccepted pending state and require an actual retry. A pre-existing durable disposition alone must not erase unrelated errors. Keep the original source, final acceptance, root admission and two-phase retirement contracts unchanged.

## Executed old-code failure

The original cleanup implementation fails five assertions in a 34-check integration control: two inventory diagnostic/shutdown checks, immediate intent diagnostic state, and two outcome diagnostic/shutdown checks. There is no fixture runtime error. The baseline actor initially refused a stale grouped-record header input record; affected Core inputs were rebuilt and verified before the control ran. The source fix was applied only after the completed original-code control. [Actual control](validation/cleanup-reply-12.29/before-12.28.json).

## Updated local result

The same 34-check control now passes against the rebuilt 12.29 Core inputs and current native headers. Both rejected-write branches retain genuine errors; acknowledged inventory/intent/outcome saves have clean diagnostics immediately. Counts include the same owner retry and final Manager Stop, and the original final acceptance and exact durable primary survive unchanged. [Local result](validation/cleanup-reply-12.29/local-fixed.json). The matching five-program clean build and all 28 suites now pass separately; local and old-code counts are not added to the current clean total.

## Executed validation

Use a genuinely created final acceptance on a fresh format-seven root. Exercise independent inventory and both source-intent/outcome stages with cuts after temporary flush and after actual control acknowledgement. Inspect the error immediately at the intent boundary, deliberately pause before deletion, then retry. Count actual catalog writes through complete Manager Stop; compare actual primary bytes and original final acceptance. Record the old-code failure separately from the updated build. Do not add old and current assertions together as current coverage.

## Remaining execution plan

After this correction, implement grouped source retirement together with its pending/completed reader under a separate explicitly announced root contract. Preserve genuine covering-head partitions, acquire every original source claim before the first deletion and require durable outcome coverage for readonly retired ancestry. Do not manufacture independent per-source acceptances or intents. Existing format-eight inventory closure alone does not grant source retirement. Remaining caller migrations, activation, installed desktop/browser validation and complete IDM-relative timings are still open.

## Cleanup and retained evidence

After preserving the old-code failure, current local pass and clean qualification, exact ordinary-file cleanup removed 30 fixture files (56,200 logical bytes; 131,072 measured bytes freed). It preserved 60 protected files, code, programs and reports, with no linked-folder traversal, ACL change or elevation. [Cleanup record](validation/cleanup-reply-12.29/fixture-cleanup.json).

Automatic approval review rejected preparation of a separate four-file test actor/compiler cleanup with “blocked by policy” and no additional reason. Those two test executables and two object files remain intact; no alternative route was attempted. This is not complete removal of all test files. [Retained products and limit](validation/cleanup-reply-12.29/cleanup-limits.json). The five final clean programs, generated type library and current Core/resource remain preserved. No installer or media-tool copy was created.
