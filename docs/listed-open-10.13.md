# Nonblocking listed Open preparation — 10.13 / browser 0.73.77

All five native programs are built as 10.13; both source browser manifests advance to 0.73.77. Listed **Open** and **Open with** now prepare their catalog state through an owned background reader. This removes catalog-lock waits from command admission. Physical file checks and the Windows handoff remain unchanged on the UI thread, so this is not a claim that every source of opening delay is resolved.

## Implementation

The command captures the displayed download identity without synchronously validating deferred history. The existing DownloadMenuTask reads current membership, eligibility and destination under the catalog lock, without retaining a window in its result. When presentation is allowed, the UI tries the lock without waiting and rechecks membership, active/relocation state, scanner state and destination. A changed destination causes another read; a removed or newly ineligible record is discarded.

The actual file-presence warning, Open and Windows app chooser still use the existing helpers, which are byte-identical to 10.12. No scanner policy or physical-file check is bypassed. Modal ownership defers dispatch. Close/Exit cancels a read that has not reached Windows, and a new Open is rejected while Exit is waiting for existing folder handoffs. Pending clicks are coalesced while the current preparation owns admission.

## Qualification

A frozen 10.12 App-source control reproduces 515–516 ms command dispatch with a 500 ms held catalog. The current App fixture reports 0 ms on all four corresponding light/dark Open/Open-with observations using GetTickCount64: execution fell below that timer's measurable tick, not literally zero elapsed time.

The current fixture passes 42 assertions, including duplicate pending clicks, current Unicode targets, a destination change after snapshot admission, scanner Pending/Running transitions, record removal after snapshot admission, rejection during folder-driven Exit and cancellation before shutdown. The frozen control passes ten scoped assertions. Windows Open and chooser entry points are replaced with owned observation functions, while the real file-presence helpers inspect the fixture's tiny files. No personal downloaded file, external program or real chooser is launched. The frozen driver is pinned to its original source; the final driver adds a current-only closing-admission assertion.

The native build verifies 767 source inputs, 42 core objects and 21 executables, including the five 10.13 product executables. Bridge and Transfer are freshly compiled for the version; 40 qualified core objects are retained. Current canonical-header and User-Agent controls pass over 16 and 14 actual wire requests. Nine protected installed-file hashes are unchanged. The full build entrypoint, complete test suites and installer packaging are not exercised.

The first owned build was intentionally cancelled before App compilation to add the closing-admission guard. Only that exact Python builder was stopped; its active compiler was allowed to finish. The completed core objects and partial targets were hash-checked and reused when the build resumed. The interrupted stage is retained and is not presented as qualification. No user browser, installed UDM or IDM process was stopped.

[Verification](validation/listed-open-10.13/verification.json), [current UI results](validation/listed-open-10.13/current-ui.json), [frozen control](validation/listed-open-10.13/frozen-ui.json) and [source/evidence manifest](validation/listed-open-10.13/manifest.json).

## Required next work and delivery limits

1. Distinguish repeated clicks on the same pending action from a different selected download or Open/Open-with action. Current admission coalesces every request while preparation is pending; distinct intents need an explicit queue or clear availability behavior. This is a source-confirmed remaining workflow gap, not a passed multi-action test.
2. Measure uncontended command-to-handoff time against the frozen route. Catalog-contention responsiveness does not prove that every normal opening path is faster.
3. Move potentially slow physical-file inspection and noninteractive Windows launch work off the UI thread without removing fresh-path, scanner or modal checks. Preserve the interactive chooser's ownership and cancellation semantics.
4. Repeat actual Windows and IDM observations after supported desktop input and storage capacity permit. Current evidence does not establish installed appearance, browser-to-dialog timing, Explorer/chooser startup or complete IDM parity.

C: passes the build reserve. D: remains below the unchanged 1 GiB workspace reserve, and the remaining workflow gates above are open. Combined acceptance and release qualification remain false. No installer, installation, release, commit, push or explicit artifact deletion is included.

## Distinct-intent follow-up

The source-confirmed pending-intent gap is corrected in [10.14](listed-open-queue-10.14.md), with a frozen/current runtime counterexample, FIFO checks and queue-capacity/Exit validation. Uncontended timing and physical-file/Windows launch work remain open.
