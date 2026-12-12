# UDM 11.41 live QA: runtime recovery and Windows-session gate

On **2026-12-10**, the supported JavaScript runtime was recovered, desktop inventory/capture became available, and the isolated **UDM 11.41** main window and address-entry dialog were observed. Keyboard input still fails while the tools run in a disconnected Windows session. No test download or paired IDM timing result was completed. Application source and the **0.75.5** extension source version are unchanged; this is an environment/verification update, not a new application build.

## Recovered runtime

A minimal JavaScript call, without importing desktop control, failed with `failed to write kernel assets: The system cannot find the path specified. (os error 3)`. Configured Node paths and the ordinary temporary roots existed. Resetting the kernel had previously not repaired this condition.

Read-only process inventory identified the ordinary JavaScript runtime, distinct from the browser-required runtime. A bounded read-only scan of that one process extracted only matching LocalAppData temporary-directory paths, with no raw memory dump retained. It found two exact cached paths whose directories were absent. Process image and creation identity were revalidated; both paths were ordinary direct children of the verified temporary root, with the expected generated names. Only those two empty directories were recreated. No process restart, permission change, runtime replacement, installer or deletion was used.

The next minimal supported JavaScript call succeeded. The documented `@oai/sky` initialization and app/window inventory then succeeded. One restored directory now contains kernel assets; the other remains empty. Their individual necessity was not isolated by deleting an active runtime directory. The process that removed them is unknown; no user cleanup or Windows cleaner is blamed.

This corroborates the missing-owned-directory mechanism reported in [Codex issue 52969](https://github.com/openai/codex/issues/52969#issuecomment-6314830139). The public report supplied a hypothesis; local process/path checks and successful subsequent initialization establish this host's outcome. The [official troubleshooting guide](https://learn.chatgpt.com/docs/reference/troubleshooting) was consulted, without changing app configuration or sending diagnostics externally. Preserve in-use runtime temporary directories during future cleanup.

## Live observations and corrections

The installed reference returned a window titled **Internet Download Manager 6.43**. Its main window was captured after explicit activation. The source candidate was started with a unique instance tag and a separate zero-job test catalog. Its actual **UDM 11.41** main window was captured, and an explicit left-button, single-click call opened **Enter new address to download**.

Earlier calls using default click arguments did not establish that either application was unresponsive. Those observations must not be treated as product latency or freeze evidence. The isolated candidate's main-thread stack sample showed `win32u!NtUserGetMessage` / `USER32!GetMessageW`, rather than a demonstrated clipboard or catalog blockage. Earlier freeze descriptions were withdrawn. The pending IDM-restart request was superseded; IDM was not stopped.

Indexed value-setting for the owned address field failed at the tool cache boundary. Subsequent literal typing failed with `GetCursorPos failed: Access is denied. (0x80070005)`. Windows session inventory independently reports the tools' **Usama session 2 as Disconnected**, with another console session active. An accessibility action or capture is not proof that physical desktop input is available. Stop interactive input until Usama is reconnected and unlocked; do not use another automation client to work around this gate.

## Test isolation and cleanup

The loopback fixture offered a deterministic 256 KiB binary, but received **zero requests**. The candidate catalog has **zero downloads** and its test destination contains **zero downloaded files**. No exact-size, completed-file hash, video completeness, or paired timing claim follows from this attempt.

Only the owned candidate process was stopped, after checking its pinned process identity, exact executable, creation timestamp, unique instance tag and zero-job catalog. The first cleanup guard safely refused because JSON timestamp conversion had been compared as a string; comparing the verified UTC ticks corrected that guard. The owned loopback server received its stop marker and its original execution handle reached terminal exit. Existing IDM and other user processes were left alone. Obsolete window bindings were cleared from the repaired JavaScript session.

The hand-seeded test catalog represented a legacy profile: its Images node was not evidence of a fresh-default defect. After stopping it, the next-run fixture was explicitly aligned to IDM-style category defaults and the reference's observed dark theme. Those changes affect only the private test catalog. No installed configuration was changed.

[Sanitized results](validation/desktop-runtime-recovery-11.41/results.json). The prior 150-check native qualification remains prior evidence; it was not rerun or added to new live acceptance. All 416 qualified production inputs still match, and no new application version or build was produced.

## Next action and remaining scope

Reconnect and unlock the **Usama** Windows session, then reply **ready**. Recheck session state, enumerate fresh windows, and resume the small real-download comparison using the corrected explicit input parameters. Observe File Info size before Start, finish both files, verify their full length/hash and compare completion presentation under aligned conditions. A repeatable timing comparison including background work remains a later gate.

Installed browser handoff, other media qualities/formats, completion painting, foreground behavior, older-writer migration, physical cross-session ownership, special captures and generic removal/response-file retirement remain open. Full inside/outside IDM parity is not established by runtime recovery or by the earlier focused native suites.
