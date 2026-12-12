# Keep queued File Info decisions on one frozen draft — 10.80

## Reproduced gap

On the qualified 10.79 baseline, expand File Info, hold prefetch admission and choose Start. The basic fields/buttons freeze, but the queue selector and More/Less remain enabled. A queued intent is applied only later, so those editable advanced values can diverge from the draft the user confirmed. The focused baseline reaches that exact enabled-selector failure; its binary, fixture source and production UI fingerprints are retained separately. Its original manifest omitted the local origin header, a limitation retained in the record.

The accepted-binding branch also restored the basic fields before the queued intent ran. Asynchronous name/category merges and prefetch acknowledgement could change individual enablement while an intent remained queued.

## Change

Freeze the complete native editable/button cohort while Start/Later is queued, keeping Cancel available by its actual window identity rather than a caption comparison. Save each field's original enabled state and restore it once; preserve fields that were disabled before the action. Apply fresh admission-dependent availability after restoration. More/Less and conflicting queued Start/Later/Schedule callbacks cannot replace a waiting intent.

Acceptance in the same File Info window keeps the draft frozen when an intent is pending. Name/category merges and prefetch acknowledgement reapply that freeze before returning to user input. Retry for a proven admission rejection remains an explicit exception: it discards the old intent using the existing recovery semantics rather than becoming blocked by the new More/Less guard.

The canonical worker-side draft validation, decision persistence, receipt/fingerprint rules, prefetch reuse and cancellation ownership are unchanged. Cancel remains actionable until accepted cleanup begins; the cleanup still joins owned work before closing.

## Qualification

The 10.79 reproduction fails at its expanded queue selector. The final focused 10.80 fixture passes 262 checks across Start, Later, provisional binding and preparation-error recovery in both themes. The new fixture observes zero HTTP requests and no publication; it cancels every queued action. The provisional case uses an already committed awaiting-confirmation fixture offer to exercise UI binding; it does not simulate durable admission ordering. The separate existing pending UI suite has passed its real admission/retry/cancellation controls. **4,822 assertions pass:** 13 decision, 43 prefetch, 262 focused draft UI, 259 existing pending UI and 4,245 shell UI checks. [Tracked evidence](validation/file-info-draft-freeze-10.80/results.json) records all individual checks, baseline/failure scope and final fingerprints. All 330 production inputs, 42 core objects, five products and the actual quoted dependencies of all five actors verify. Every final UI actor also matches all declared inputs. Nine protected installed-file hashes and four retained browser/test pins remain unchanged. All product tuples are 10,80,0,0.

An initial provisional fixture incorrectly created a Paused job; binding correctly refused it. That test setup was corrected to Awaiting confirmation. An intermediate actor qualification also rejected an edited declared UI input; the input was repinned only after verifying it was outside every core object's quoted include closure, then the affected actor cohort was rebuilt. Final dependency audit also found the local origin header absent from two test manifests. The builder now pins extra quoted dependencies before compilation, and both actors were rebuilt and rerun with those pins. These intermediate attempts are not counted as final passing checks.

## Build and remaining scope

Native **10.80**, both extension source manifests **0.74.44**. Five native products build. Browser JavaScript remains unchanged from the retained 10.72 content; shared assets/tools remain junctions. No installer, installation, browser activation, Git publication or fresh IDM comparison is included.

The [10.79 finishing observer](current-flush-observer-10.79.md) and its binaries remain intact for that retained cohort. Its source-admission check must not be presented as current 10.80 qualification; rebuild/requalify it before tracing this candidate. Kernel attribution, paired finishing/total-time results, installed exact-size/prefetch media coverage and remaining File Info admission variants remain open in the [ordered backlog](parity-current-10.69.md).
