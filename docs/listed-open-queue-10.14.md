# Preserve distinct pending file actions — 10.14 / browser 0.73.78

All five native programs are built as 10.14; both source extension manifests advance to 0.73.78. Open preparation now keeps distinct file/action intents in FIFO order instead of treating every request as a duplicate. Repeating the same pending download and action still collapses to one handoff.

## Behavior and ownership

One action owns the current background read. Up to 64 additional distinct actions can wait. Duplicate current or queued pairs do not consume capacity, while overflow reports a bounded-admission error without replacing accepted work. The queue holds download identities and action kinds, rather than paths that can become stale.

Each action independently passes the existing membership, current destination, scanner and physical-file checks. A removed or ineligible action retires without clearing the remaining queue. A changed destination is reread in the same position. Retirement posts an owned wake so the next action can progress with the main timer disabled. Modal ownership still defers the actual Windows dispatch. Close/Exit cancels the current unlaunched read and every waiting action; accepted folder handoffs retain their separate existing shutdown contract.

## Frozen/current evidence

The same fixture submits Open for file A, Open for file B, Open with for file A, then another pending Open for B while catalog ownership is held. The frozen 10.13 App-source control reaches only the first handoff in both themes, reproducing the documented defect. Current 10.14 reaches all three distinct handoffs in order and collapses the repeated B action.

The frozen control passes 46 scoped assertions, including assertions that intentionally require the known dropped-intent defect. This is counterexample evidence, not a claim that the old behavior is correct. The current fixture passes 52 assertions in light/dark configurations, including FIFO dispatch, duplicate collapse, scanner/membership/destination revalidation, 64-entry capacity preservation, overflow rejection and cancellation of all waiting actions before shutdown. Capacity entries are fixture-owned download records; they are cancelled before physical-file or shell dispatch, so this is not a 64-file launch test.

Both current and frozen catalog-contention command samples report 0 ms with GetTickCount64, meaning below its measurable tick. This does not establish identical microsecond latency or uncontended command-to-handoff timing. Real Windows Open and chooser entry points are replaced by owned observers, while the unchanged file-presence helpers inspect the fixture's tiny positive files. No external program or personal downloaded file is opened.

The native build verifies 767 source inputs, 42 core objects and 21 executables. Bridge and Transfer are freshly compiled for the new version; 40 qualified core objects are retained. All five product version resources read 10.14. Both UI actors are separately built and hash-checked, and the current HTTP identity controls pass over 16 canonical-header and 14 User-Agent wire requests. Nine protected installed-file hashes remain unchanged. The full project suites, complete build entrypoint and packaging are not exercised.

[Verification](validation/listed-open-queue-10.14/verification.json), [current UI assertions](validation/listed-open-queue-10.14/current-ui.json), [frozen dropped-intent control](validation/listed-open-queue-10.14/frozen-ui.json) and [source/evidence manifest](validation/listed-open-queue-10.14/manifest.json).

## Remaining work

The distinct-intent gate from [10.13](listed-open-10.13.md) is closed by this change. Next measure uncontended command-to-handoff latency and move potentially blocking file inspection/noninteractive Windows launch work off the UI thread, preserving the current checks and chooser ownership. Also qualify a queued action that becomes ineligible followed by a still-eligible action through the full UI route; current guards are retained and the separate current-action revalidation tests pass, but that exact multi-action transition has not been exercised here.

Installed Explorer/chooser behavior, browser handoff, paired IDM timings and complete visual parity remain open. C: passes the build reserve; D: remains below the unchanged 1 GiB workspace reserve. Combined acceptance and release qualification are false. No installer, installation, release, commit, push or explicit artifact deletion is included.

## Uncontended-path follow-up

Warm research identified an unconditional-worker regression in 10.14. [10.15](listed-open-fast-10.15.md) restores an immediate free-catalog snapshot while retaining worker ownership under contention, with final alternating timing records and functional controls. Physical-file and Windows launch work remain open.
