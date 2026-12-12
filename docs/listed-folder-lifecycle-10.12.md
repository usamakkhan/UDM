# Listed-folder queue and Exit lifecycle — 10.12

The existing 10.12 implementation passes **22 additional UI assertions**, across light and dark configurations, without a product change or version increment. The separate fixture includes the production App.cpp and links the qualified 42 core objects. All personal catalogs and installed executables remain outside the fixture.

The checks establish the following behavior:

- A listed request queued behind an existing handoff resolves a relocated download to its current Unicode folder. A second download removed before its read is rejected and never reaches the launcher. The valid handoffs retain their order.
- A removed-target error can be acknowledged while a new modal is active, then appears exactly once after the modal releases ownership.
- Sixty-four listed requests can remain queued behind a modal. The sixty-fifth is rejected without replacing an accepted request. All 64 accepted requests subsequently drain once in each theme configuration.
- Explicit Exit returns while the folder reader is waiting for the catalog lock. The window stays alive, accepted work remains owned, and integration remains running. After the lock releases, one folder handoff completes, the window closes and integration stops exactly once.

Both recorded Exit dispatches fall below the timer's measurable tick and are reported as 0 ms by GetTickCount64. This does not mean execution took zero time. The assertion limit is 250 ms. No real Explorer startup or IDM timing comparison is included: an injected folder launcher observes the handoff, and the fixture uses only its own download records.

The initial passing pilot is preserved. The final fixture additionally holds worker callback data by value or shared ownership so its observed state remains valid during exceptional cleanup. It passes the same 22 assertions. The actor, final source, result file and referenced production core/input hashes are verified; the final run has a 45-second process deadline. No application behavior was changed to obtain the result.

[Results](validation/listed-folder-lifecycle-10.12/results.json), [run bindings](validation/listed-folder-lifecycle-10.12/run.json), [verification](validation/listed-folder-lifecycle-10.12/verification.json) and [source/evidence manifest](validation/listed-folder-lifecycle-10.12/manifest.json). Verification rechecks all recorded main inputs, all 42 core objects, the main executables and nine protected installed-file hashes.

These results close the specific pending lifecycle gates from [the 10.12 change](listed-folder-10.12.md). They do not prove installed Explorer behavior, visual equivalence, every shell failure mode, browser-to-dialog timing or complete IDM parity. C: satisfies the build reserve; D: still fails the unchanged workspace reserve, so release qualification remains false. No installer, installation, release, commit, push or explicit artifact deletion was performed.
