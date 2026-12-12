# Changed queued download followed by a valid action — 10.15

The existing 10.15 implementation passes **40 additional UI assertions across eight cases**, with no app change or version increment. Each case submits three distinct actions through the real main-window command route while another thread holds the catalog lock. The middle download changes before its queued read starts. The main timer remains disabled, so completion depends on owned wake messages.

Both light and dark configurations cover:

- Scanner Running: skip the middle download and execute the following valid action.
- Removed catalog record: retain the pointer safely until validation, reject it, and continue to the valid follower even though its old physical file still exists.
- Paused record: reject the non-complete middle download without losing the next action.
- Relocated record: preserve all three actions, resolving the middle one to its updated Unicode folder.

Every case verifies admission while the lock is held, retirement of all reader/result/queue state, exact handoff count, first/last path and action kind, and either rejection of the middle path or use of its new destination. Three actions are accepted per case: the first three scenarios make two handoffs, while relocation makes three. The final follower uses Open with, so its action kind cannot be confused with the first Open.

Windows Open and chooser calls are replaced by owned observers. The unchanged file-presence helpers inspect tiny fixture files, and no external application or personal download is opened. This qualifies current catalog eligibility transitions; it does not simulate a physical inspection error, failed Windows launch or real chooser behavior.

[Results](validation/listed-open-invalid-queue-10.15/results.json), [verification](validation/listed-open-invalid-queue-10.15/verification.json) and [source/evidence manifest](validation/listed-open-invalid-queue-10.15/manifest.json). Verification rechecks the recorded main inputs, all 42 core objects, main executable hashes and nine protected installed-file hashes. C: satisfies the build reserve; D: still fails the unchanged workspace reserve, so release qualification remains false. No installation, installer, release, commit, push or explicit artifact deletion is included.

## Physical-I/O follow-on

The queued-ineligibility gate from [10.15](listed-open-fast-10.15.md) is now qualified. The remaining file-inspection/handoff work needs a separate owned operation:

1. Keep model snapshots and final eligibility checks separate from potentially blocking filesystem and Windows calls. Never hold the catalog mutex across those calls.
2. Do not put blocking file inspection on ModelMaintenance: that worker also services model ticks and dispatch. Do not treat AsyncFileStatus's advisory results as authoritative freshness checks; its interface explicitly requires real operations to revalidate the filesystem.
3. Preserve original job/action identity, queue order, current path and scanner revalidation across the new boundary. An invalid or failed action must not clear later eligible intents.
4. Own cancellation and shutdown acknowledgement until background work ends. A responsive dialog or Exit is not proof that all background work has completed; do not detach work to improve the displayed timing.
5. Preserve fresh missing-file/error reporting and the interactive chooser's modal ownership. Distinguish cancellation before launch from an external launch already handed to Windows.
6. Compare uncontended command-to-handoff latency with the retained controls as well as deliberately held probes. Retain raw distributions and failures; the warm-path regression found in 10.14 must not be reintroduced silently.

Actual Windows/browser/IDM timing and visual acceptance remain open alongside these implementation gates. This follow-up closes the named queue-transition scenario, not complete IDM parity.
