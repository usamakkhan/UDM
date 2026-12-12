# Restart generation and recovery lifetime — 11.56

Native UDM **11.56**, Chromium/Firefox source versions **0.75.20**. Register the actual duplicate-restart journal producer and canonical restart recovery with runtime discovery ownership. Keep the lifetime through journal creation, marker publication, cleanup and exception unwinding, and invalidate overlapping negative proofs even when the model and files remain unchanged. **963 assertions in eleven focused native suites** pass, with **22 process-loss/reopen cases**. Forty-seven separate frozen 11.55 assertions demonstrate the prior missing recovery lifetime and transient epoch. All five programs build at 11.56.0.0; previous artifacts and 91 installed files remain unchanged. This candidate is not installed; no installer was created. Browser runtime JavaScript and permissions are unchanged.

## Actual product change

The duplicate-restart producer now acquires PublicationOwnership discovery while its existing caller owns the model lock, before preparing any new restart journal. Its lifetime spans preliminary recovery, inventory capture, journal creation, live generation adoption, containing save/defer, cleanup and exception unwinding. It checks the existing stopping flag before staging a new generation.

Canonical recoverRestarts separately enrolls its whole pass under its own model lease before directory IO. Calls during a containing catalog transaction or after the stopping flag is set return without starting a new pass. Nested producer/recovery leases own separate tokens and release only their own runtime entries.

The registry epoch now records this actual work. An overlapping discovery cannot call itself isolated while production/recovery is enrolled; a recovery pass that starts and finishes without changing any Job/receipt must still invalidate a prior negative proof. This removes an ownership-observation gap before later IO detachment.

Discovery is **not a job/path reservation, input-adoption fence, deletion capability or permission to unlock IO**. It does not freeze existing Job metadata by itself. The existing recursive model leases, containing acceptance/restoration, history/live-input protection, identity/handle checks and durable receipt protocol remain in place. The current implementation still performs restart IO under the model lock; no finishing-speed improvement is asserted.

## Journal observation and recovery

A new optional catalog checkpoint, restart-journal-written, observes an already existing durable boundary immediately after the atomic journal write and before live generation adoption. It changes neither receipt Schema 1 nor the catalog format. Normal execution has no observer to invoke.

An injected failure there is a rejected draft, not an accepted new generation. A containing caller must restore its predecessor and let recovery discard only the rejected journal. Process loss at the same boundary leaves the accepted predecessor and old bytes intact; a fresh Manager must reject the draft without deleting that predecessor's partial generation. No runtime token is persisted or resurrected after process exit.

## Verification and limits

- **81 new assertions**: healthy/repeated containing restarts, unpublished-save rejection, a lost accepted reply, injected failure after the journal write, a transient recovery pass with identical model/file state, the new process-loss observation, and recovery after stopping.
- Observations at actual journal/marker/cleanup boundaries verify registered lifetime and non-isolated independent discovery. They also require that discovery creates no saved Job or path ownership. Exact expected marker counts, batch membership, byte outcomes, live/disk catalog agreement and full lease release are checked.
- A malformed unknown receipt remains unchanged while its read-only recovery pass still advances the epoch. It is not mistaken for a successfully retired operation.
- The first current crash probe failed its exact catalog comparison because the fixture omitted ConfirmationPending, which the existing constructor sets to false on load. The file stayed intact and the draft journal retired. The corrected fixture saves that already-normalized flag before process loss, retains the full equality assertion, and passes all 81 checks. The failed report and exact one-field startup difference are preserved and bound in the validation record; no product workaround for that flag was added.
- **47 separate frozen 11.55 assertions** cover the four previously observable disposition paths and unchanged-pass epoch. Previous recovery permits isolated discovery and can finish unnoticed by that epoch. The new journal checkpoint/cut and stopped-manager behavior are current-only checks; the reference lacks that checkpoint. Its assertions are excluded from the current total.
- All ten prior targeted native suites retain their exact assertion counts (**882**), including restart live-input protection, chain markers, saved-file guards, Move/Rename exits and staged bodies. Existing 21 process-loss/reopen cases rerun, plus one newly covered point after the existing journal write. There is no new durable protocol.

[Sanitized validation record](validation/restart-lifetime-11.56/results.json). Five program versions, 427 production source pins, 42 Core objects, test dependencies, frozen reference artifacts and 91 installed-file hashes verify. No hidden MainWindow, prior entire 28-suite set, full backend, physical browser/UI, cross-volume or paired IDM timing test is claimed for this increment.

## Implementation status and next work

This implements **R1a: producer/recovery call lifetimes** in the [explicit handoff plan](restart-recovery-detachment-plan-11.55.md). A producer lease ends when restartDuplicate returns. A deferred containing transaction can still own an unaccepted draft after that return; its existing outer model lock remains mandatory. The containing acceptance/restoration lifetime and R1's scoped immutable ownership image still need explicit handoff ownership before their IO can detach. The sixteen caller migrations, R2 explicit maintenance handoff, input-adoption/publication fence, old-writer/root gates, bounded detached marker/deletion IO and actual MainWindow/IDM acceptance remain open.

Next, prepare the immutable relevant Job/receipt image without copying unrelated browser-request/settings caches, including all 11.55 default/explicit cache, previous/retained, nested/cyclic and alias semantics. It grants no destructive authority. Only after that can read-only discovery move outside the known maintenance caller's lease. Keep canonical callers, the final locked journal scan and accepted guard publication unchanged until their replacement authority is proven.

Tools/assets are shared by junction; FFmpeg was not copied. No installation, installer, UAC, commit, push or manual cleanup deletion occurred. Complete inside/outside IDM parity remains unverified.
