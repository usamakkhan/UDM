# Conditional captured-address proposals — UDM 10.88

Native **10.88**, extension source manifests **0.74.52**. Browser JavaScript and permissions are unchanged. Five native programs build; **702 focused assertions pass**. [Tracked qualification](validation/refresh-proposal-admission-10.88/results.json). This candidate is not installed or released.

## Implemented scope

Ordinary protocol-2 HTTP/HTTPS GET captures with a saved, matching address-refresh context can persist their proposal without holding the model through serialization and disk IO. Eligibility still uses the canonical browser/session/proxy validation and filename matching. The detached path requires a plain original target and proves that canonical receive changed only `ProtectedRefreshOffer`, its own receipt and the expected transient routing state. Original-response, replacement and media targets, POST, ambiguous page-only matches and legacy/nested callers retain their prior workflows.

`RefreshProposal` is a separate reservation disposition. It owns no appended job or exclusive output destination. Its private immutable plan binds the original request/destination/generation key, exact presence/value of the previous proposal, proposed ciphertext, expected preparation, accepted receipt and exact older refresh presentations eligible for supersession.

After staging, the live original still has its old request, proposal, files and progress. The receipt remains prepared and exposes no accepted dialog. No provisional new-download File Info view or rejection callback is emitted for this existing-record action. The admission registry owns its lifetime and containing-publication proof.

## Persistence and conflicts

A qualifying catalog snapshot overlays only the proposal field and its accepted receipt. It never appends or restores an original job. Live installation copies current state under the model lock and changes only the proposal value; it does not install the saved pre-write job snapshot. Runtime progress and unrelated records/settings survive.

A changed request, destination, generation, prior proposal, completed target, removed target or consumed staging marker defers the capture to the existing review workflow. The review receipt retains the exact protected prepared envelope and original target ID. The newer canonical writer succeeds with its own current history; it is not forced to roll back merely to preserve an older proposal. Review does not automatically resurrect a target or reapply the proposal if values later happen to match again.

An interrupted originating writer can still resolve through a successful containing writer. Acceptance includes either an exact proposal/accepted-receipt pair or a protected review transition. If all captured writers fail, only the exact staged preparation is restored, leaving newer state untouched. Final catalog durability barriers are unchanged. A pure proposal creates no restart journal, so it does not trigger an unrelated global restart-recovery walk after commit.

## Supersession, routing and cancellation

When a newer proposal is accepted, only previously captured, exact matching refresh-presentation rows lose their `presentation` field. Their acceptance history remains. Changed rows and later-arriving tokens are preserved. A conflicted proposal retires none of those older presentations. This prevents a known older proposal binding from blocking the latest sequential capture without blindly acknowledging an unseen token.

Accepted proposal receipts carry protected target and proposal digests. The owned route worker from 10.87 checks both before opening refresh recovery. A late newer candidate or edited request refuses stale automatic routing. The original address remains unchanged until the user accepts recovery's current candidate. The existing recovery worker retains its shown-cohort and candidate-revision checks.

Cancelling an accepted proposal retires only its token. It does not pause, delete, reset or end prefetch on the original job. Cancelling an older superseded token preserves the newer proposal and its pending dialog.

## Evidence

| Current suite | Assertions | Scope |
| --- | ---: | --- |
| Proposal reservation | 43 | Conditional field overlay, no resurrection, capacity/conflict rejection, idempotence, exact supersession |
| Refresh admission | 130 | Held writes; successful containing writes after originating failure; progress, Pause, Resume, removal, properties, sessions, newer proposals and added jobs; rollback, replay and lost reply |
| Existing reuse | 62 | Existing-record receipt regression |
| Generic reservation / registry | 92 / 55 | Append/ownership, publication and registry regressions |
| Recovery task | 118 | Current recovery views, decisions and lifecycle |
| Accepted route preparation | 40 | Original-job routing and command ownership |
| Prepared POST / receipt cleanup | 42 / 24 | Protected form and detached-receipt regressions |
| Prepared GET File Info UI | 96 | Real owned File Info/binding regression |

The integration suite checks published proposal/receipt or protected-review bytes before shutdown, verifies original partial-file integrity, and reloads retained accepted/review history. Restart cases use ordinary shutdown and injected checkpoint/reply failures; they are not abrupt process-death tests. The [later 115-assertion crash follow-up](refresh-crash-qualification-10.88.md) separately qualifies nine abrupt ordinary-refresh cases on unchanged source/products. The UI fixture uses `/Od`; production and console fixtures use `/O2`.

Qualification verifies 382 production input pins, 42 core object hashes, the five products' hashes and 10.88 version resources, and each actor's declared inputs and quoted include closure. Six affected core units were rebuilt; the supersession correction rebuilt three of those units. Nine installed-file hashes and the four retained browser JavaScript pins are unchanged. Tools/assets junctions avoid duplicating FFmpeg. No installer was created.

## Remaining gates

- Early typed refresh presentation while persistence is pending; this increment still opens the accepted refresh workflow after durable resolution.
- Media/special target proposals, protocol 1 and remaining manual/legacy synchronous paths, including exclusion-settings acceptance.
- Generic mixed stale/newer groups beyond the exact known refresh supersession implemented here.
- Abrupt ordinary-refresh publication cases are covered by the separate follow-up above; power-loss and media/special crash coverage remain open. Installed/browser acceptance, including modal timing and foreground behavior, is still unproven.
- Full qualities/containers/exact-size media verification and paired IDM total/finishing/background-writeback measurements.

These controlled ownership tests do not establish installed timing parity with IDM or resolve the remaining physical writeback delay. Rebind and qualify the observer for current source before tracing, and retain final durability guarantees.
