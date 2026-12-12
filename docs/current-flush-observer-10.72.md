# Current finishing-path attribution — UDM 10.72

December 8, 2026. **Research only:** native source remains **10.72**, extension sources **0.74.36**. No production behavior, installed file, installer or release changed in this investigation.

Current-tool migration: the [10.79 qualification](current-flush-observer-10.79.md) requires a native-report fingerprint. The original 10.72 large-control record lacks it and is rejected by the stricter analyzer. A separate present-day archive regression compares its retained tracked frames/durations before explicit rebinding; the original evidence and version scope below remain historical.

## Current reference and observation limits

The installed IDM binary still matches `03CC62E9ADB77A380F9DC12F67CCAAEE5106F12844AA73CE32C914DDD16D607C`, the binary in the retained [REA/runtime writeback investigation](idm-writeback-contract-9.95.md). Its process reports responsive and exposes a window, but Windows capture failed with `IGraphicsCaptureItemInterop.CreateForMonitor … 0x80070057`. A refreshed accessibility-only observation exposed no usable controls. No input or forced shutdown was sent to IDM. There is no fresh paired performance comparison.

The older 10.68 app observer cannot establish the current 10.72 path. A new diagnostic executable compiles the unchanged current `App.cpp` source entry, links the 42 verified current core objects and current resource, and observes only its own nonce-scoped imports. It is a diagnostic wrapper, not the ordinary product executable. All 317 native-build inputs and five normal product hashes remain unchanged; nine protected installed files also match their prior hashes.

## File identity before caller attribution

The initial 4 KiB control passed, but a 4 MiB control failed the diagnostic's final-filename association check. Successful flushes used a staging `.data` name. That rejected control cannot support a claim that the body was not flushed.

The observer now records volume/file-index identity for each owned call. The controller independently opens the final output for metadata and requires matching identity, successful calls, normal App/process exit, correct final bytes/hash, restored import slot, zero dropped records and zero active calls. Matching volume and file index is the Windows method for checking whether paths name the same object. [Microsoft API contract](https://learn.microsoft.com/en-us/windows/win32/api/fileapi/nf-fileapi-getfileinformationbyhandle).

Fresh 4 KiB and 4 MiB controls pass. Original arguments, Boolean results and LastError remain preserved. The observer adds metadata lookup, stack capture and logging overhead; its durations cannot rank normal-product speed.

## What the current captures establish

Two **identity-only**, single-connection 4 MiB controls use the same diagnostic binary and independent expected output hash:

| Destination | Matched body calls | Last matched API call | App-recorded publication flush | Staging route |
| --- | ---: | ---: | ---: | --- |
| C: | 3 | 4.871 ms | 5.395 ms | hard link / prepared commit |
| D: | 1 | 78.455 ms | 78.563 ms | write buffer / ordinary publication |

These are individual instrumented observations, not a volume-wide speed result, matched IDM comparison or reproduction of every earlier long stall. A last matching call is not automatically the whole finishing interval. App phase measurements include wrapper overhead that the inner API interval excludes. Concurrent operation durations must not be summed as independent elapsed time.

A subsequent **stack-enabled** C: control associates all three calls with the exact final object and resolves their own-image frames:

- Two calls are on `PrefinishWriteback::run` through its HTTP callback: optional drainage during transfer.
- One call is on the prepared final-writeback task from `PreparedTransferCommit::startWriteback`.

Thus three observed calls are not three final publication barriers. Removing the optional calls is not justified; the earlier [suppression experiment](publication-critical-path-9.60.md) already failed its finishing/total-time gates.

Eighteen own-image frames validate against the exact binary and link map. One frame uses two chained unwind regions before its root function; accepting only the nearest symbol without following that chain would be insufficient. The analyzer checks PE64 bounds, supported unwind format/flags, runtime function coverage, chained roots, exact mapped root symbols, matching build/control identities and successful lifecycle/integrity. Seven malformed-evidence controls reject wrong file/volume identity, dropped records, unrestored hooks, unknown identity and invalid frame addresses. These are release-map function aliases, not PDB source lines or kernel attribution. [Microsoft x64 unwind format](https://learn.microsoft.com/en-us/cpp/build/exception-handling-x64?view=msvc-170) · [Linker map contents](https://learn.microsoft.com/en-us/cpp/build/reference/map-generate-mapfile?view=msvc-170).

## Reusable tools and next work

The [own-process observer](../benchmarks/speed/finish_app_flush_observer.cpp) links with the current compiled MFC entry/core/resource cohort as a console diagnostic. It requires an owned nonce, report marker and the controller's READY/DONE handshake. It never attaches to another process. The original 10.68 wrapper and failed controls remain distinct from the qualified current build.

The [analyzer](../benchmarks/speed/analyze_app_flush_stacks.py) accepts a pinned build record and independent normal-exit/hash control. Binary, map and report locations may be overridden for an archived capture while their pinned digests remain enforced. For the current three-call control:

```powershell
python benchmarks/speed/analyze_app_flush_stacks.py `
  --build-record <build-record.json> --control <control.json> `
  --output <fresh-analysis.json> --expect-prefinish 2 --expect-prepared 1
```

Next qualify the prepared larger kernel recorder with a fresh tiny fixture, bind it to this current observer, and correlate the actual final call with scheduling and physical IO. The legacy capture preflight's Frida/10.68 prerequisites must not be silently bypassed. The new prepared queue has no ready record; no elevated worker or kernel recording was started in this turn. Its existence is not proof of a live session.

### Current preflight and rejected ordering shortcuts

The [current observer preflight](../benchmarks/speed/preflight_app_flush_capture.py) now independently validates the normal app, current observer/App entry/resource/core inputs, pinned tiny-control report and output, bounded recorder and worker-script identities. It contains no process launch, elevation request, queued trace or deletion operation. The current input-only check passes and the actual live gate returns false: the prepared queue still has no ready record. `--require-live` returns exit 75 rather than reporting a successful capture. [Twelve controls and actual gate](validation/current-flush-preflight-10.72/results.json).

For a future live session it requires a real running PowerShell process with matching creation time and unexpired scope, plus a fresh matching 8 KiB fixture. The fixture must prove selected scheduling-prefix qualification, normal-token native calls, exact collector/fixture binaries, linked physical flushes, zero lost/capped data, complete target IO and stopped logger. This live branch has not been positively qualified on a new session; a static pass does not close that gate. Prefix-control metadata is an explicit argument, not a hidden ignored-file dependency.

Two source-reviewed proposals are not promoted:

1. Moving copied D: output wholesale onto prepared publication would put its final writeback before the rename/checkpoint. The current ordinary copied route publishes before post-publication metadata and writeback. Overlapping more work is insufficient if first path availability regresses; the required comparison must keep that endpoint.
2. Extending advisory-hash overlap cannot explain the healthy non-range sequential finishing case. In `transferHttp`, a fresh, non-confirmation single-writer response without ranges hashes successful writes inline. `transfer()` finishes that complete hash before selecting its advisory fallback. A separate fallback optimization must not be presented as a fix for this case.

The preflight's twelve controls reject changed app/map/core/source/worker/recorder inputs, failed integrity or normal-exit evidence, altered report data, an expanded deadline and an unrelated live process, and distinguish the actual absent worker. The first module-based control driver needed its benchmark import path corrected; the final controls pass. No production change or new app version follows from this research.

After attributing the remaining wait, compare normal current/prior/IDM products with compilation stopped, all samples and request bytes retained, and output availability, full process exit and post-exit durability reported separately. Own-import coverage during the MFC entry does not cover all CRT/system background work. The kernel owner, original sequential/split finishing gaps and universal parity remain unresolved.

[Sanitized evidence](validation/current-flush-observer-10.72/results.json). Approximately 16.016 MiB of generated payloads are inventoried for manual cleanup and remain retained; no deletion is claimed. Shared tools use junctions, with no FFmpeg copy.
