# Indexed queue labels and dynamic-menu language binding — 10.76

## Problem and implementation

The 10.75 Spanish queue-label helper compared each custom label against a vector of every previously reserved label. Each comparison converted both strings to UTF-16 and called Windows ordinal comparison. A large catalog therefore produced quadratic comparisons and repeated allocations on the UI path.

`OrdinalUiLabelLess` uses the same case-insensitive Windows ordinal comparison over cached UTF-16 strings in an ordered set. Every proposed label is converted once per insertion attempt. Role labels remain reserved first; repeated custom aliases, duplicate imported roles and saved-name ordering retain the existing behavior. Comparison/length errors are reported rather than inventing an ordering. English continues to use the established catalog alias map.

`localizedQueueLabels` creates an owned role/name view from a detached queue catalog. Start and Stop menus copy catalog data under the existing model lock, then compute labels before populating native menu items. Download-context Add/Move choices use the already captured full catalog, retaining aliases consistent with navigation even when eligibility restricts the offered subset. Numeric menu commands continue to map to original saved names. Actual invocation revalidates the live queue.

The Start, Stop and Move overflow entries use the existing localized chooser resource. Download-context Add, Move and Delete-from-queue captions have explicit resources. Other context-menu text remains to migrate; this does not claim a complete translated download context or Scheduler dialog.

## Frozen helper comparison

The benchmark retains the 10.75 helper as a small reference header and runs both algorithms against the same current catalog/resource/core cohort. An instrumented Windows comparison wrapper counts ordinal calls. Each size uses frozen/current/current/frozen order. Complete alias maps match, including Greek case variants, accented Spanish collisions, repeated suffixes and literal ampersands. The indexed path must stay below a nonquadratic comparison envelope, while the frozen control must reproduce its quadratic workload.

| Custom queues | Frozen ordinal calls | Indexed ordinal calls | Frozen median ms | Indexed median ms |
| --- | --- | --- | --- | --- |
| 100 | 5,150 | 932 | 1.581 | 0.082 |
| 1,000 | 501,500 | 15,516 | 146.878 | 0.850 |
| 4,096 | 8,394,752 | 79,968 | 2398.010 | 4.406 |

These are two instrumented samples per algorithm/size in a helper process. They establish the comparison-work reduction and those local samples, not normal installed UDM latency, overall download throughput or IDM parity. The retained header is a source-level control, not a retained 10.75 production executable.

## Qualification

All five native programs build. **1,436 assertions pass: 32 scale/oracle checks, 18 collision/identity checks, 336 locale/resource/persistence checks and 1,050 production UI checks.** Nine protected installed-file hashes remain unchanged. Source/product fingerprints, all helper samples and individual checks are recorded in [tracked evidence](validation/queue-menu-language-10.76/results.json). Existing resource/persistence and collision checks are retained. The owned production UI fixture checks actual Start/Stop/Move menu text, flags, IDs, escaped ampersands, full-catalog alias consistency, queue membership captions and the 1,000-command bound/overflow labels in both languages and themes. It invokes native Start/Stop routing against an empty test queue to verify the intended saved identity; it does not download a file or claim transfer scheduling acceptance.

Existing menu ownership, single-construction startup, preserved main-window state, durable language retry/reload and tip workflow checks remain in the fixture.

## Build and remaining scope

Native **10.76**, extension source manifests **0.74.40**. Browser JavaScript remains unchanged from the qualified 10.72/0.74.36 bundle. Native objects are borrowed by verified hash or recompiled when affected; app/test inputs are frozen and rechecked. Shared assets and tools remain junctions, without FFmpeg copies. No download bodies are required.

No installer, installation, browser activation or fresh IDM comparison is included. Remaining F088 work includes other dynamic/context captions, transfer-row/status presentation, full dialogs, help, browser and eventual RTL layouts. Installed runtime, final writeback attribution and current-cohort tracing still require their own evidence. See the [active parity backlog](parity-current-10.69.md).
