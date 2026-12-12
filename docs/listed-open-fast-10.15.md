# Keep the free-catalog Open path fast — 10.15 / browser 0.73.79

All five native products are built as 10.15; both source browser manifests advance to 0.73.79. A free catalog now uses a nonblocking, immediate metadata snapshot instead of starting a worker for every Open/Open-with request. A busy catalog or unfinished File Info transaction retains the owned background reader. FIFO admission, duplicate collapse and current scanner/path checks remain in place.

## Measured problem and correction

The first warm-path comparison found a regression that the held-catalog tests could not reveal: 10.14's unconditional worker increased median command-to-Windows-boundary time by roughly 0.5 ms. The original 10.12 route was fast when free but blocked under catalog contention. The correction retains the useful behavior of each path.

The fast snapshot tries the catalog mutex once and performs no filesystem or Windows handoff work while holding it. After the lock releases, the same presentation and authoritative revalidation path is used. If another writer acquires the lock before that revalidation, the action returns to an owned reader and resumes through its acknowledgement, rather than waiting on the UI thread or relying on the main timer. File Info transaction eligibility is checked again under the revalidation lock.

## Final warm comparison

Nine processes ran in alternating order after the owned compiler and functional-test processes finished. Each role has three runs. Each run records 50 measured samples for each of Open and Open with in each light/dark configuration, after five warm-ups per configuration/command. There are 1,800 measured samples and 180 excluded warm-ups in the final comparison. Raw samples and every outlier are retained.

| App-source route | Open median / p95, ms | Open with median / p95, ms |
| --- | ---: | ---: |
| Original 10.12 | 0.08870 / 0.12150 | 0.12640 / 0.16800 |
| Always-worker 10.14 | 0.60145 / 0.74000 | 0.63330 / 0.83330 |
| Conditional-reader 10.15 | 0.08615 / 0.12560 | 0.12025 / 0.16700 |

The 10.15 medians recover the earlier normal-path latency and remove the measured 10.14 regression. This is not an every-sample speed guarantee: its Open p95 is 0.0041 ms above the original route in this set, and its Open-with maximum is higher than the original maximum. Host scheduling and filesystem/cache conditions can vary. No pacing or sleeps are added to make either control lose. A preceding comparison that overlapped other owned work is preserved as pilot evidence, rather than used as the final timing set; the initial 10.14 regression research is also retained.

The metric runs from command start to an owned replacement for the Windows Open/chooser entry point. The unchanged real file-presence helpers inspect a tiny local fixture file. This does not measure launching the associated application, opening a real chooser, a remote drive, whole-download finishing or IDM. It does not prove installed performance or visual equivalence.

## Functional qualification

The current production App fixture passes **68 assertions**, with **52 frozen 10.14 assertions** retained as controls. Besides the existing FIFO, scanner, membership, changed-destination, capacity and Exit checks, new checks establish immediate worker-free dispatch when free, deferral of a fast snapshot behind an owned modal, its release wake with the main timer disabled, and transition back to a worker when a writer acquires the lock after snapshot preparation. Tests that require a pending snapshot now hold the mutex on another thread; recursive ownership by the UI thread would not represent contention.

All 21 native build targets are present, including five 10.15 product executables. The build pins 767 main source inputs and 42 core objects. Bridge and Transfer are freshly compiled for the version; the other 40 objects retain their qualified hashes. Three supplemental actors cover frozen/current UI behavior and warm timings, while two frozen warm-reference executables are retained by hash. The current canonical-header and User-Agent controls pass over 16 and 14 wire requests. Nine protected installed-file hashes remain unchanged. Full suites, the complete build entrypoint and packaging are not exercised.

[Verification and complete timing summary](validation/listed-open-fast-10.15/verification.json), [final timing run bindings](validation/listed-open-fast-10.15/warm-comparison.json), [current UI assertions](validation/listed-open-fast-10.15/current-ui.json), [frozen UI assertions](validation/listed-open-fast-10.15/frozen-ui.json) and [source/evidence manifest](validation/listed-open-fast-10.15/manifest.json).

## Remaining work and delivery

Potentially blocking physical-file inspection and noninteractive Windows launch work still run on the UI path. Move those operations to owned work without dropping fresh-path, scanner or modal checks. The ineligible queued action followed by a valid action now passes the [40-assertion queue-transition follow-up](listed-open-invalid-queue-10.15.md). Qualify actual Windows/browser/IDM behavior when desktop input and storage capacity permit. The current small-file local probe is not a substitute for those scenarios.

C: passes the build reserve. D: remains below the unchanged 1 GiB workspace reserve, leaving combined acceptance and release qualification false. No installer, installation, release, commit, push or explicit artifact deletion is included. Complete IDM parity remains unproven.
