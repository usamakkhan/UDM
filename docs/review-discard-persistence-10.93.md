# Captured-link Discard persistence — UDM 10.93

Native **10.93**, extension source manifests **0.74.57**. This increment removes the model hold during Discard persistence from the owned captured-link review worker. New and Refresh still use their existing synchronous canonical transaction under the model. The full IDM parity objective remains open. This candidate is not installed or released.

Follow-up: [10.94](review-new-persistence-10.94.md) also detaches explicit New persistence. The evidence below remains scoped to 10.93; Refresh and legacy nested New/Discard remain open.

## Behavior and ownership

The task releases its initial read lock before invoking the canonical resolver through the established outer-lock-free admission context. The resolver waits for a foreign File Info decision, then revalidates the exact displayed receipt and target under its own model lock. Any active decision reservation rejects a competing New, Refresh or Discard for that token. Legacy/nested callers retain synchronous Discard semantics.

An explicit Discard acquires an immutable receipt-only reservation. Its binding covers the exact protected retained receipt and the explicit discard choice. The terminal record contains only creation time, protocol, discarded status and protected binding; request credentials/envelope are removed. It has no job identity, proposed replacement, output path or directory reservation. Independent discards therefore coexist without falsely colliding on an empty job identity.

The live retained receipt stays unchanged until durable proof. Catalog snapshots overlay the exact expected receipt with its terminal replacement; a missing or changed request is rejected without mutating the snapshot. Unrelated receipts, job changes and files are preserved. Serialization, temporary writes, flush and replacement run outside the model on the joined worker. The UI still drains its accepted choice through Close, Enter and Exit.

The owner resolves all captured publications outside the model. A successful containing writer proves Discard even if the owner's own operation fails. Once proved, live installation changes only the exact receipt; it never swaps an old state/catalog/job snapshot over newer work. Without proof, the protected request remains available for a new explicit current-view choice. The transient reservation retires after publication accounting and live installation.

## Qualification

[Sanitized current results](validation/review-discard-persistence-10.93/results.json) record the frozen production inputs, object/product/version hashes, actor include closures, assertions and unchanged installed-file checks. Five native programs build without an installer or another media-tools copy.

- Review task: 260 assertions. Ordinary GET, retained POST recovery input, media review and failed protocol-three preparation each exercise actual flushed-file model availability, failure/retry, containing publication followed by owner failure, and competing decisions. Original partial bytes and progress are checked.
- Actual native review: 770 assertions over 82 cases in both themes. Sixteen added cases hold a real Discard temporary-file flush, verify the UI thread can acquire the model, keep choices frozen and process Close/Enter until the accepted save settles. Earlier construction, New/Refresh, stale/error and hidden-owner checks remain.
- MainWindow Exit: the actual review/main-frame lifecycle is rerun, including successful and failed Discard saves while Exit is pending.
- Reservation and registry: exact expected-row replacement, conflict rejection, immutable snapshot preservation, independent no-job/no-path discards and containing proof are checked alongside the maintained admission regressions.
- Twelve actual abrupt exits cover four retained input kinds at flushed-but-unpublished temporary bytes, containing publication before live installation, and completed live installation. The parent inspects raw primary bytes before recovery. Unpublished requests remain reviewable; published discards remain terminal. All original partial hashes and retained counters match.
- Existing browser restore, early media refresh, route preparation and protected POST regressions, plus eight unchanged-JavaScript browser receipt cases, are rerun against current source/core inputs.

The first task run stopped at a missing shared-tools junction after 41 checks. The junction was added and the same actor passed all 260 checks in a fresh result folder; this was fixture setup failure, not a product acceptance run. UI actors use `/Od`; production and console actors use `/O2`. Fixtures control only their own native windows/processes and use tiny synthetic partial files. Retained POST review is synthesized recovery input, not a claim that normal POST preparation creates refresh context.

## Remaining ordered work

1. Detach New admission with exact explicit-choice reservation, staged output ownership, containing-writer proof and no wholesale rollback after unlock.
2. Detach ordinary and media Refresh decisions with exact current parent/child/proposal ownership. Preserve conflicting captures for another explicit review and retire only exact known superseded presentations.
3. Qualify mixed concurrent choices, large-catalog lifetime/DPI, special original-response/replacement, direct M4A and manual/legacy/protocol-one boundaries.
4. At the installation milestone, compare browser selection-to-visible/data-ready controls, foreground behavior, exact final size and full media integrity against responsive IDM. Continue physical writeback attribution and alternating sequential/split completion comparisons separately.

This increment is not an installed-browser, paired-IDM latency, full-video, physical power-loss or storage-device fault claim. Earlier 10.91/10.92 evidence remains version-scoped. No installation, Git publication or release is performed.
