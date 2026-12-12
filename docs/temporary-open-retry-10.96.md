# Temporary-file lock recovery and mixed decisions — UDM 10.96

Native **10.96**, extension source manifests **0.74.60**. Five native programs build; **26,519 native assertions across seventeen current actors** and eight unchanged-JavaScript browser receipt cases pass. [Sanitized current qualification](validation/temporary-open-retry-10.96/results.json). This candidate is not installed or released.

## Problem and resulting behavior

The expanded 10.95 concurrent suite stopped during fixture setup with “Cannot write state temporary file.” C: still had 1.66 GiB free. That run completed 134 groups and 4,337 checks before failing; it is retained as failed evidence, not acceptance. Its Windows error code was not captured, so its specific cause remains unattributed.

A controlled reproduction on unchanged 10.95 holds the exact temporary file with a real exclusive Windows handle. An independent open with the catalog's flags returns sharing error 32; the old atomic writer fails immediately with the same generic text and zero retries. Three negative-baseline assertions prove the old primary remains intact. This reproduces a real unsupported failure condition; it does not identify a scanner, filter or competing process in the earlier spontaneous failure.

10.96 retries temporary-file creation only for `ERROR_SHARING_VIOLATION` (32) and `ERROR_LOCK_VIOLATION` (33). It keeps the exclusive handle policy. There are at most six backoff waits of 25, 50, 75, 100, 125 and 150 ms: 525 ms of scheduled backoff, not a bound on filesystem syscall or total wall-clock time. Normal successful opens have no retry wait. Permission/invalid-path errors fail immediately. Terminal open errors include the Windows code.

No failed open truncates the primary or acknowledges a catalog operation. Writes still use the existing temporary-write, flush and atomic replacement sequence. Retry observer failures propagate without publishing anything. The timing build closes its atomic-open interval on both success and failure; both tracing configurations syntax-check, without claiming a new physical trace.

Real New, Review replacement and Discard workers are tested behind an actual locked catalog temporary file. The model stays available, original progress stays intact and no accepted/discarded receipt is exposed prematurely. Close-style advisory cancellation does not abandon an accepted choice. A released lock allows its exact operation to complete; exhaustion retains the protected request and requires another explicit current-view retry.

## Mixed operation qualification

Six profiles cover the selected ordinary GET, retained POST, HLS, failed prepared HLS, DASH, direct-video, SABR video/audio and direct-audio combinations. Each profile runs all six start orders for New/Refresh/Discard and twelve scenarios: own success, uncontained failure, containing success, later real temporary-flush failure, parent/control conflict, normal ordinary/media admission, unrelated/original file moves, move rollback and reserved-destination refusal.

All **432 groups / 14,004 assertions** pass on 10.96. A containing save publishes all three exact dispositions together. A Refresh conflict preserves accepted New/Discard and retains its own protected capture. Normal two-phase ordinary and media capture can publish alongside held native decisions. Every owner settles and retires without depending on another owner's live installation; newer metadata and shared routing survive.

Actual same-volume `relocate` calls use tiny synthetic completed records. Destination ownership rejects a move into pending New before touching a file or journal. Successful moves verify final file placement, hash, catalog location, journal removal and active-operation cleanup before returning. A deliberately failed history save restores the original file/location and publishes no held decision. Late New installation preserves an original that was explicitly renamed while its save waited. These are real Windows file operations with synthetic 7/8-byte contents, not complete video or physical disk-drain benchmarks.

The mixed crash actor passes **216 actual process terminations / 6,936 assertions** across all six profiles, six orders and six boundaries: unpublished, containing acceptance, containing conflict, only New installed, completed move and rolled-back move. It terminates only its own exact-created child handle. The parent inspects raw primary bytes before constructing recovery, checks all original IDs/counters/partial hashes and new receipt/job identity, then exercises actual grouped presentation restoration and cancellation.

After restart, an accepted New is Paused by normal startup recovery. Cancelling that restored notice preserves the Paused job and historical acceptance; it does not delete history whose prior activity is uncertain. Refresh cancellation remains token-only. Unpublished/conflicting captures remain reviewable. Completed/rolled-back moves have correct final paths and no leftover operation journal before the process is terminated. This is process-crash evidence, not power-loss or storage-device fault evidence.

## Current checks and provenance

| Fixture | Assertions | Scope |
| --- | ---: | --- |
| Temporary-file open | 87 | Seven direct cases: normal, released locks, exhaustion, retry-hook failure, directory and read-only errors; six real New/Refresh/Discard lock/retry cases |
| Mixed decisions | 14,004 | 432 groups across six profiles, all start orders and twelve IO/concurrency/file-move scenarios |
| Mixed abrupt exits | 6,936 | 216 raw-primary/recovery/grouped cancellation cases |
| Maintained 10.95 feature actors, rerun on 10.96 | 5,492 | Task, New/Refresh decisions, reservation/registry, 100 native review cases, sixteen MainWindow Exit cases, 77 individual decision crashes, early-media UI, browser route and protected POST regression |

All 390 production input pins, 42 object hashes, five product hashes/version resources and seventeen actor include closures verify. Four core units are recompiled: Core, Transfer, DashManifest and Bridge; unchanged objects are borrowed by verified hash. UI actors use `/Od`; production/console use `/O2`. Both extension source versions advance while JavaScript and permissions stay unchanged. Nine installed-file hashes and retained browser input pins match their preserved baseline. Eight browser receipt cases pass in both families; this is not live-browser acceptance.

The initial three-profile mixed and crash runs passed on 10.95 before scope expansion. The expanded crash run also passed on 10.95, while the expanded concurrent run failed as described above. Neither preliminary totals nor the three negative-baseline assertions are included in 26,519 current positive assertions. The first isolated test link lacked its resource file and was corrected by linking the verified resource; the atomic fixture's first compile used a deleted Handle assignment and was corrected before its baseline was run. Failed setup/build attempts are not acceptance evidence.

The source build entry point parses and registers the three new opt-in fixtures: `AtomicTemporaryOpenTests`, `CaptureReviewMixedTests`, `CaptureReviewMixedCrashTests`. The bounded compiler driver avoids rebuilding another complete core tree; full `build.ps1` execution is not claimed. Old trace/installed/IDM evidence remains version-scoped.

Before building, verified compression of ten inactive compiler objects reclaimed **336,208,517 stored bytes**, with SHA-256, logical size, file identity, link count and modification time preserved. The latest 10.95 folder and every borrowed core path were excluded. No files were deleted. Current tools/assets remain junctions; no FFmpeg copy, installer, installation or Git publication is created.

## Remaining work

The selected mixed decision and same-volume file-move gates are now qualified. Broader mixed traffic, cross-volume and publication/recovery interleavings, large-catalog lifetime/DPI and special OriginalResponse/Replacement/manual/protocol-one routes remain open. Legacy/nested saves can still hold the model during IO/backoff; this is not a claim that every Manager save is asynchronous.

At an installation milestone, compare actual browser handoff, foreground behavior, exact final pre-Start size and complete media integrity with responsive IDM. Rebind/requalify the physical observer and obtain a fresh bounded recording before assigning the remaining sequential/split finishing delays to a component. No normal-path millisecond parity or hardware-speed claim follows from these controlled checks. The [full execution plan](parity-current-10.69.md) remains active.
