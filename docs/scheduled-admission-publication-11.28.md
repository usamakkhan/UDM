# UDM 11.28: keep accepted scheduled downloads together

Native source **11.28**, Chromium and Firefox source manifests **0.74.92**. Scheduled single-download creation now reconciles the actual saved job, its one-time queue and the destination preferences changed by that operation before accepting or rolling back.

## User-visible failure addressed

Previously, a scheduled download could reach the catalog on disk, then lose the reply from a containing catalog save. The caller restored its old live jobs, queues and settings. A later successful save erased the already accepted schedule. The corrected canonical path retains the published group and returns the accepted job. A write that never publishes still restores the previous group.

## Ownership and architecture

`addScheduledDownload` keeps its existing model lock, validation and staged admission. After creating and configuring the new job it prepares one runtime publication witness with the complete new record, exact selected one-time queue, completion-work epoch and changed top-level settings. The original settings are available from the existing swap. The witness binds added/changed preference values and removed keys; unrelated unchanged preferences remain outside its ownership.

Settings witnesses reject overlapping fields while their outcome is unresolved. Disjoint settings changes can share an exact containing snapshot. Capturing a snapshot without publishing it grants no acceptance. The witness adds no persisted schema or settings and does not change start/stop windows, UTC handling, retry policy or the existing synchronous locking boundary.

## Attributed previous behavior

The same maintained comparison actor links separately against qualified 11.27 core objects and current 11.28 objects. Its actual header dependencies are pinned and unchanged; it imports no new publication-proof definitions. An independent duplicate-removal operation shares a real saved snapshot with scheduled admission, then its post-publication observer loses the reply.

Six old-reference assertions reproduce accepted job/queue/history loss and later overwrite. Six current assertions retain the actual returned job and all three parts through later saving. Original metadata and saved bytes remain intact. These controls establish the save-recovery difference, not UI speed or IDM equivalence.

## Validation performed

The new suite passes **89 assertions** across HTTP/FTP configuration, remembered-category and destination-history choices, stop/retry fields, unpublished and published faults, destination conflicts and invalid start windows. Six child-process exits occur at real pre/post publication boundaries, followed by fresh native loads of the catalog. A real 32 KiB timed loopback download makes no request before the scheduled start and completes with every expected byte and the exact SHA-256.

Across the current build, **3,987 assertions in sixteen focused JSON suites**, **48 native assertions in the separate Python/native rendered-offline integration**, and **six current containing-save assertions** pass: **4,041 current assertions**. The six old-reference assertions are separate. There are **59 process-exit/reopen cases** across the focused suites. Actual rendered ZIP contents/resources, pause/reopen, captured-archive redownload and an original 4,194,321-byte local POST remain covered.

The first new test attempt used an invalid zero-argument start call and failed compilation. The next attempt passed the recovery assertions but did not initialize Winsock for its local server. The fixture now uses the existing scheduler tick path and explicit scoped socket initialization; the passing rerun uses a separate fixture directory. The old-version comparison also required handling an absent destination-history key in the intentionally restored old state. These corrected fixture attempts are not counted as passing evidence.

## Build and evidence

Five native programs build at **11.28.0.0**. Nine affected core translation units are rebuilt; the remaining qualified core objects are hash-checked before reuse. All 411 production inputs, 42 core objects, program objects, resources and current actors are pinned. Qualified 11.27 artifacts and 91 installed files remain unchanged. Browser JavaScript and permissions are unchanged; both source manifests advance to 0.74.92. Installed extension activation is not implied.

[Sanitized validation record](validation/scheduled-admission-publication-11.28/results.json). Compiler objects/programs are on C:; most bulk fixtures are on D:, with the final POST and rendered integration fixtures on C: to preserve the remaining D: space. Three older generated core objects are losslessly compressed, preserving exact hashes and modification times and saving 40.38 MiB of allocated space. This does not repeat previously recorded compression gains. Assets and installed tools are shared by junction instead of copied. No installer, installation, release or manual generated-file deletion occurred.

## Next work and limits

Continue the outer-transaction audit with batch/CLI and synchronization admission. Keep detached Existing/Cancel final saving, abandoned response-file retirement, installed browser exact-size/quality/focus acceptance and actual paired IDM completion/background-I/O timing as separate unresolved gates. Process termination checks do not establish physical power-loss durability. Native fixture success does not establish installed UI parity or faster performance.

## 11.29 command-line follow-up

[Non-overwrite CLI publication](cli-admission-publication-11.29.md) now retains accepted new membership and current-process Existing presentation after lost replies. Automatic Replace, nested outer admission and batch/synchronization ownership remain separate work.
