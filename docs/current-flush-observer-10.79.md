# Current finishing-path qualification — UDM 10.79

December 8, 2026. **Research only:** native remains **10.79**, extension sources **0.74.43**. No production runtime behavior, installed file, installer, browser activation or release changed. A diagnostic executable was rebuilt; this does not create a new app version.

## Exact current build and a tiny real control

The retained 10.72 observer was stale for current App source. The new console wrapper compiles unchanged current `App.cpp` and links the 42 verified current core objects and resource. All 330 declared production inputs match the qualified 10.79 cohort. The observer source is byte-identical to the retained wrapper and is now consumed directly from its tracked [source](../benchmarks/speed/finish_app_flush_observer.cpp). Five normal product hashes and nine protected installed-file hashes remain unchanged. Tools/assets are shared junctions, including FFmpeg; no runtime copy was made.

One normal-token 4 KiB sequential control to D: completed and exited normally. Its loopback origin records one connection, one GET and exactly 4,096 sent body bytes, with no rejection or drop. This narrow control has no duplicate body request; it does not qualify browser/media request amplification. Its independently expected SHA-256 matches, its body flush matches the final output's volume/file-index identity, and its six owned flush records have no drops or active calls left. The import hook was restored. READY/DONE and independent process exit were observed by the controller. This is a hidden, nonce-scoped owned process, not an attachment to IDM or the installed UDM.

The seven body-call stack frames validate against the exact diagnostic PE64 unwind metadata and release map. They resolve through `publishedWriteback<PublishedWritebackOps>`, its wrapper and `transfer`. The API interval in this individual control is **20.0416 ms**. The analyzer now labels this family **PublishedWriteback**, distinct from optional PrefinishWriteback and prepared-commit final writeback.

This identifies the current own code path for this control. A 4 KiB observation neither reproduces the large sequential/split delays nor identifies a disk queue, filesystem, driver, filter or scheduling owner. Instrumentation adds metadata/stack/logging work; this diagnostic cannot rank normal-product speed against IDM. Own imports during the MFC entry do not cover all CRT/system background work after that entry returns.

## Admission and evidence integrity

The [stack analyzer](../benchmarks/speed/analyze_app_flush_stacks.py) now requires the native report to match the controller's recorded SHA-256 and requires a positive captured QPC frequency. `--expect-published` checks the ordinary publication family explicitly. Existing wrong-identity, dropped-record, unrestored-hook and invalid-frame controls remain.

The new tracked [admission-control harness](../benchmarks/speed/check_current_flush_admission.py) passes **16 controls**, alongside **seven malformed-stack controls** in the current analysis. The harness never starts an app or recorder, requests elevation, queues a trace or deletes files. It invokes five owned Python analyzer processes and inspects its own real process for the unrelated-worker rejection. Cases cover changed app/map/core/source/worker/collector inputs, failed integrity or unconfirmed exit, expanded trace scope, an unrelated live process, missing/altered report fingerprints, invalid frequency and incorrect caller counts. It also records the actual worker admission result. Diagnostic qualification is separate from the retained 4,695 native/UI assertions for the functional candidate.

The actual read-only recorder input preflight passes. `--require-live` returns the expected **exit 75**: the prepared queue has no readiness record. This establishes no qualified live recorder; missing metadata alone does not prove every possible worker process is stopped. No elevation request or kernel recording was started. The bounded contract remains one hour, 35 seconds per recording, a 65,536-record inventory cap, no service, no scheduled task and no UAC-policy changes. These are limits, not evidence that the collector has run successfully.

Example current-cohort admission check, using the exact private build/control/recorder records:

```powershell
python benchmarks/speed/check_current_flush_admission.py `
  --app-build <iat-build-result.json> --normal-app <UDM.exe> `
  --tiny-control <iat-control-qualified.json> --prepared <prepared-session.json> `
  --output <fresh-control-folder> --expect-published 1
```

## Archive boundary

The old 10.72 C: 4 MiB control did not pin its native report hash. The stricter analyzer rejects that original record instead of silently trusting it. For a compatibility check only, its three matched frame lists and durations were compared exactly with the retained tracked attribution, then the present archive report was explicitly fingerprinted in a separate rebound control. Reanalysis retains two PrefinishWriteback calls, one PreparedTransferCommit call, 18 frames and seven malformed-stack refusals. This is a present-day archive binding, not a claim that its original controller recorded that fingerprint or that the archive establishes current behavior.

## Next required work

Qualify the larger recorder with a fresh normal-token 8 KiB fixture in an authorized live diagnostic session. Check selected scheduling-prefix linkage, exact collector/fixture identities, lost/capped data, complete target IO and stopped logger. Then bind that same session to the current observer and correlate the demonstrated long body flush with target-thread scheduling and linked physical IO. Do not use the successful tiny input preflight as a substitute for this live fixture.

After attribution, change the demonstrated blocking owner while preserving final durability, publication/recovery ownership and first exclusive output availability. Compare normal current/prior/IDM products with compilation stopped, alternating sequential/split 4/16/64 MiB samples on the same volumes and all samples retained. Record exclusive output availability, full process completion and background writeback separately. The installed IDM binary still matches the retained REA/runtime analysis hash; no fresh IDM desktop interaction or paired performance result was obtained here.

The 4 KiB payload remains inventoried because current read-only admission verifies its size and hash. No large new body workload or deletion is claimed. [Sanitized evidence](validation/current-flush-observer-10.79/results.json) · [current parity backlog](parity-current-10.69.md).
