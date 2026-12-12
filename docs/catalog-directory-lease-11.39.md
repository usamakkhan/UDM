# UDM 11.39: desktop and recovery data-folder ownership

Native **11.39**, Chromium and Firefox source manifests **0.75.3**. Desktop and recovery entry now retain a kernel file-sharing lease in addition to the existing session-local compatibility mutex. This removes dependence on a named local mutex for cooperating current processes. Unpatched older writers remain an explicit activation gate.

## Ownership and entry order

`RecoveryDataLease` first canonicalizes its absolute data path, then constructs `CatalogDirectoryLease`. The latter opens the ordinary data directory without delete sharing and opens `.udm-data-owner.lock` with read/write access and no sharing. It checks the opened handles, refuses final-component reparse points and non-ordinary or multiply-linked owner files, and retains both handles for its lifetime. Failed acquisition refuses entry; it never removes an owner file to force a retry.

The existing `Local\UDM.RecoveryData.<path hash>` mutex remains unchanged. This preserves same-session refusal with the qualified prior implementation. Construction failure unwinds the new handles, so a failed legacy check does not strand ownership. A separate current owner is also refused on the same thread, where recursive Windows mutex ownership alone previously permitted another lease.

Application entry already acquires `RecoveryDataLease` before constructing Manager, starting queues or exposing browser IPC. Recovery holds it through pending-restore reconciliation and the recovery center. These exact include paths are compiled into the new App object; Manager layout is unchanged. Direct headless Manager construction is not silently changed to acquire the new entry lease.

The owner file is newly created at zero length and is never rewritten during acquisition/release. It stays on disk after release: it is neither a PID claim nor a stale-file deletion protocol. Existing ordinary contents also remain unchanged. Windows closes the owning handles after normal or abrupt process exit. The implementation uses the documented no-sharing behavior of [CreateFileW](https://learn.microsoft.com/en-us/windows/win32/api/fileapi/nf-fileapi-createfilew); Windows keeps sharing restrictions for the life of an open handle. A physical second-session run remains unverified.

## Qualified evidence

**174 current checks** pass: 40 entry-lease checks, 59 restore checks, 52 catalog-format checks, 10 recovery-IO checks and 13 actual-program startup checks. [Sanitized provenance and results](validation/catalog-directory-lease-11.39/results.json).

The entry-lease actor covers ordinary reuse, a recursive same-thread open, another thread, canonical aliases, independent directories, rewrite/delete/rename refusal, real independent raw/full owner processes, normal release, one abrupt child process exit, a frozen 11.38 legacy owner, failed-constructor release, hardlinked/directory owner-file refusal and existing-content preservation. An actual reviewed recovery transaction replaces a damaged fixture catalog while maintaining exclusion through its durable marker and committed result.

The actual-program probe holds a real external no-sharing handle and runs the new desktop and recovery entries with isolated data directories and silent failure reporting. Both refuse the owner before parsing the deliberately invalid catalog and leave its bytes unchanged. The qualified 11.38 desktop binary reaches catalog parsing despite that file-only owner; it does not implement the new file protocol. This is not a physical cross-session run or a full old/new desktop timing comparison.

All five native programs build at **11.39.0.0**. The 416 production inputs, 42 core objects, resource, current actors and product outputs are hash-qualified. The prior artifacts and 91 installed baseline files are unchanged. Assets and tools use existing junction targets; no FFmpeg copy, installer, installation or manual generated-file deletion is performed. Browser JavaScript and permissions are unchanged; source version increments do not activate installed extensions.

## Remaining activation work

1. Establish a quiescent migration from unpatched older instances, including other Windows sessions. The old local mutex and a new file unknown to old code cannot prove this by themselves. The actual prior-program probe demonstrates why that distinction matters.
2. Verify supported installed entry points and broker ownership during upgrade, including executable identity/version and access-denied cases. Do not infer that no writer exists merely from closed windows or a missing lock marker.
3. Exercise the new lease from a second real Windows session and verify ordinary startup, browser handoff, recovery, shutdown and relaunch with isolated reviewed data.
4. Review direct headless writer/restore callers separately before treating all Manager use as globally exclusive. Keep unsupported legacy copies and hostile parent-path replacement outside any claimed guarantee.
5. Complete special captured-response ownership, generic removal/response-file retirement, installed UI/browser acceptance and paired IDM measurements. This startup prerequisite does not establish full inside/outside parity or reduce measured File Info/completion latency.

## 11.40 follow-up

[Initial File Info size fidelity](file-info-initial-size-11.40.md) preserves known recorded output bytes during preparation. Startup/older-writer gates above remain open; the supported desktop helper currently fails before initialization, so physical UI/IDM acceptance is not claimed.
