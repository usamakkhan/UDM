# UDM 11.25: reconcile canonical captured-link review

Native source **11.25**, Chromium and Firefox source manifests **0.74.89**. Canonical New/Refresh review now proves its job tree and changed capture receipts were published together before deciding whether to retain or roll back the choice. Supported detached review remains the normal UI path; this increment covers canonical callers and production fallback cases such as original-response refresh.

## Attributed old failure

A maintained actor uses qualified 11.24 core objects and unchanged headers. An independent native duplicate-removal outcome shares the actual catalog snapshot with a canonical New or Refresh decision. The snapshot publishes the accepted capture, download/proposal and presentation. Throwing at duplicate-choice-catalog-written makes 11.24 restore its old review receipt and jobs/proposal. A later save overwrites the accepted notice.

The identical current actor retains acceptance and the exact new job or refresh proposal, preserving original partial bytes and later saving. Twelve assertions per actor cover both choices. Independent removal resolution proves actual containing publication. The old actor does not include the changed PublicationCatalogProof header, avoiding mixed private entry layouts. This is native attribution, not IDM timing.

## Binding exact capture changes

PublicationCatalogProof accepts borrowed ReceiptRow inputs: the capture token and expected current row, or an explicit absent-row predicate. Preparation validates token syntax, unique ownership and current inventory, then owns immutable copies. Snapshot capture requires the exact changed receipts and rejects reappearing removed entries. Unrelated capture rows can change independently. Another unaccepted control witness cannot own the same token.

The canonical saveBrowserReviewCatalog helper snapshots the admitted job tree, binds a new job from identity-only before state or the prior original data, and collects every changed, added or removed BrowserCaptures row. This includes an older media refresh notice whose presentation was superseded by the accepted proposal. Job/receipt/presentation predicates are captured together by the real catalog writer and marked published before fallible observers.

Both canonical protocol-two and protocol-three New/Refresh branches use this helper. A proven saved choice survives reply loss, retains live acceptance and clears its own stale storage error. An unproven write retains the existing rollback of jobs, target data, receipts, offers and routing. Explicit New remains an unstarted Awaiting confirmation job. Refresh retains original bytes and presents a proposal; it does not silently start downloading or replace partial data.

Existing detached New, Refresh and Discard protocols are unchanged. Canonical review still holds its existing outer model lock. The helper copies the admitted tree for correctness; this is not a claim of faster installed dialogs or acceptable large-catalog allocation cost.

## Qualification

[Sanitized evidence](validation/capture-review-publication-11.25/results.json) records **3,524 current assertions**:

| Coverage | Assertions |
| --- | ---: |
| Canonical CaptureReviewPublicationTests | 244 |
| Existing detached CaptureReviewNewTests | 1,023 |
| Existing detached CaptureReviewRefreshTests | 1,500 |
| Nine control, project, response, queue and lifetime suites | 745 |
| Current containing-publication comparison | 12 |

The separate qualified-11.24 actor passes twelve assertions reproducing the failure and is excluded from corrected current behavior. The maintained 208 OriginalResponseTests checks belong to 11.24 and are not rerun or counted here. No complete backend rerun is claimed.

The canonical suite covers 30 before/after-publication fault cases across ordinary, retained POST, adaptive HLS, DASH, SABR, direct media, audio media, retained direct-audio and interrupted original-response inputs, with only eligible New/Refresh choices. Initial 186-assertion coverage was expanded with DASH and SABR, rebuilding the changed actor and running a fresh root; final qualification uses 244 current assertions.

The original-response fixture writes real partial bytes through the durable response sink and invokes refresh with BrowserAdmissionContext enabled. It therefore reaches the canonical fallback because the original has OriginalResponse metadata. The retained review input is a native fixture, not a verified live driver/browser handoff. Every applicable case preserves original partial hashes, current browser routing, exact accepted presentation and live/disk agreement; a later save cannot republish rollback state. Superseded protocol-three refresh notices are retired in the same proved snapshot.

Receipt-binding checks reject wrong or missing notices, overlapping token ownership and reappearing absent rows. Captured-but-unpublished snapshots never grant acceptance. Six new process-exit/reopen cases cover ordinary New/Refresh and original-response fallback on each side of publication. Together with previous response/project/control cases, **28 process-exit/reopen cuts** pass. These do not establish physical power-loss durability.

All 411 production inputs, 42 core objects, twelve current suite actors, comparison actors and five program hashes are pinned. Seven affected core units were rebuilt. Five numeric program versions are 11.25.0.0. Qualified 11.24 artifacts and 91 installed files retain their hashes. Browser JavaScript and permissions are unchanged; both source manifest versions advance. Candidate runtime uses shared assets/tools junctions without new FFmpeg copies.

## Space preservation

Five exact older generated objects from 10.14-10.17 were losslessly compressed. Their 328,652,940 logical bytes occupy 38,162,432 stored bytes: **290,490,508 bytes (277.03 MiB) saved**. SHA-256, logical lengths and modification times are verified unchanged. No generated files were manually deleted.

## Next gates

1. Reconcile legacy canonical discard/saveCaptureStore operations with their receipt/input ownership; preserve the existing detached discard protocol.
2. Finish the remaining audited outer routes: synchronization journals, scheduled/batch/CLI admission, redownload and independent top-level offline creation. Site Grabber and published original-response reservation were migrated in 11.23/11.24.
3. Finish the detached Existing/Cancel final-save coordinator with exact original presentation and conditional resume. Keep its current canonical saving until those gates are accepted.
4. Profile large selections and model-lock allocation, exclude old writers, and validate installed capture identity, complete real files, dialog focus/latency and paired IDM total/background work.

No installer, installation, release, live browser acceptance or IDM speed-parity claim is included in 11.25. Unreferenced pre-publication response files still require separate identity-bound retirement.


## 11.26 follow-up: canonical capture-store saving

[Receipt save reconciliation](capture-store-publication-11.26.md) now preserves proven preparation/release/discard/reconciliation/pruning outcomes after lost replies. Deferred saves retain outer ownership, and historical keys can be retired without weakening primary-token validation. File-backed fault and local POST checks pass. Other audited outer transactions, response-file retirement and detached Existing/Cancel final saving remain separate gates; earlier pending descriptions are historical.
