# Move/Rename journal ownership — 11.54

> Subsequent audit: [11.55 corrects omitted live references in restart cleanup](restart-live-protection-11.55.md). Its isolated reference tests reproduce premature retirement in older code. The 11.54 results below remain historical evidence for their stated coverage; this candidate was not installed by its development increment.

Native UDM **11.54**, Chromium/Firefox source versions **0.75.18**. Register actual Move/Rename work with publication ownership before any recovery journal can appear. Retain its job, source, destination and journal through verification, publication, cancellation and rollback. **2,831 current assertions** pass (2,813 focused native and 18 hidden MainWindow), including **131 surrounding process-loss/reopen cases**. Sixty separate frozen 11.53 assertions reproduce the missing registration in six move scenarios. All five programs build at 11.54.0.0; prior artifacts and 91 installed files remain unchanged. This candidate is not installed; no installer was created. Browser runtime JavaScript and permissions are unchanged.

## Gap found in actual native work

Move/Rename used active-job and destination fields to exclude other user operations. Its preliminary replacement-recovery pass registered discovery, but that lifetime ended before the actual file move began. Source verification, file-operation.json creation, Windows move/copy, saved-history publication and rollback were absent from the publication registry used by detached history inspection.

The frozen 11.53 reference confirms the distinction: an actual move is active and protects its destination through the old relocation mechanism, yet has no publication job/path owner and permits an isolated discovery claim. The reference does not demonstrate lost files or an accepted unsafe cleanup. Existing active flags and the final locked journal scan still matter; neither is removed by this change.

## Corrected lifetime

After validating the requested move and before creating destination directories, the operation acquires PublicationOwnership for its selected job graph and three names: original saved source, requested destination, and the per-catalog move journal. The existing registry applies path normalization, collision checks and parent-directory protection. No new registry, file format, Manager field or durable receipt is added.

This ownership is acquired under the model lock before detached filesystem work. It lasts through source handle verification, durable journal creation, Windows move/copy, final byte/identity verification, history save and rollback. Existing active/cancellation/destination bookkeeping remains. On unwind that bookkeeping clears under the model lock before the publication lease releases. A failed attempt cannot silently create and retire its journal without first participating in ownership discovery.

Same-name no-op behavior remains before ownership acquisition. Case-only renames deduplicate their source/destination key normally. This is ownership correctness groundwork for later detachment, not a measured finishing-speed improvement.

## Validation and actual coverage

- MoveJournalOwnershipTests: **73 current assertions** across eight real tiny-file moves. Gates observe source verification, a durable journal, destination verification, cancellation before moving, an injected catalog-save failure with verified rollback, a case-only filename change, a denied source handle, and actual shutdown while move preparation is gated.
- The observer only signals/waits. Another test thread inspects Manager under its lock; the callback does not re-enter Manager. Test gates have deadlines and unwind release.
- Current checks require the job owner, exact source/destination/journal reservations, journal-parent protection, non-isolated discovery, expected journal presence, exact saved hashes, matching live/persisted names, and complete lease release after success/cancellation/rollback or a denied source open. The additional shutdown case confirms that Stop is admitted, waits for the actual move, cancels its preparation and joins without leaking ownership.
- **60 separate frozen-reference assertions** run the original six scenarios against unchanged qualified 11.53 Core objects and resource. Prior success/cancellation/rollback still work, while ownership registration is absent. These assertions are excluded from the current total.
- PublicationOwnershipTests: **186 assertions**. One previous expectation assumed an empty publication registry during Move/Rename; the initial current run failed there. Its replacement requires exactly the move's source, destination and journal reservations while rejecting a competing publisher. The original failed run is preserved privately; the corrected entire suite passes.
- RelocationOwnershipTests: **33 assertions** for same-volume media publication stage/source substitution. This suite tests a different relocation path; it is not evidence of cross-volume Move/Rename coverage.
- All 25 previous focused suites retain their exact assertion counts, including the 11.53 cache-folder alias protection. The existing **131 process-loss/reopen cases** and **18 hidden MainWindow assertions** rerun. No new durable protocol or crash boundary is introduced; no new power-loss cut is claimed.

[Sanitized validation record](validation/move-journal-owner-11.54/results.json). Five native program versions, 426 source pins, 42 Core objects, dependency hashes, previous artifacts and 91 installed files are verified. Both browser source versions advance; installed extension activation is separate.

## Remaining execution order

1. Audit restart journal creation/recovery lifetime, including deferred catalog transactions and chained restart cleanup. Its locked implementation cannot simply be unlocked around IO.
2. Validate identity/containment interactions and all journal producers against an eventual private guard-publication fence. Runtime path registration alone does not prove filesystem identity or external-writer isolation.
3. Implement that private publication only when exact acceptance, ownership revalidation, stop/cancellation and interrupted-install recovery are all supported. Keep the final locked journal scan and canonical prune-save until those requirements are met.
4. Detach remaining recovery and staged-body collection IO, then verify actual MainWindow command paths. A faster naked snapshot API is insufficient to establish GUI responsiveness.
5. Restore the interactive Windows session for installed desktop/browser tests and paired IDM timing, including all final background work. Check exact pre-Start sizes, prefetch, dialog focus and completed bytes separately from offline checks.

No installer, installation, UAC, commit, push or manual cleanup deletion occurred. Runtime tools/assets are shared by junction; FFmpeg was not copied. Cross-volume moves, installed physical workflows, paired IDM timing and complete parity remain unverified.
