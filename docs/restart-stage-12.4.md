# Original-writer restart staging — 12.4

UDM **12.4**, Chromium/Firefox source **0.75.68**. This milestone separates stage preparation from publication while retaining the original native file object. Release packaging and publication are recorded separately in [release notes](release-v12.4.md). Historical 12.2 and 12.3 documents retain their original local-candidate status.

## Problem and implementation

The existing createNew operation performed creation, writing, flush, rename and reader binding in one call. A future catalog-bound acceptance coordinator needs a live prepared writer that can be retained before deciding whether publication is authorized. A pathname, matching content hash or successfully parsed record cannot substitute for that ownership.

RecoveryJournal now exposes prepareNew and a noncopyable Prepared capability. Preparation pins the immediate ordinary parent directory, creates a unique stage with CREATE_NEW relative to that handle, writes the bounded original bytes, flushes them, verifies the writer's length and captures the original volume/file identity and raw fingerprint. Prepared owns the parent, writer, intended final name, stage name and payload. Its descriptive fingerprint does not grant acceptance or cleanup authority.

Two closed purposes choose the stage namespace: RestartDraft retains `.udm-restart-<guid>.stage`; AcceptanceCandidate uses `.udm-restart-acceptance-<guid>.stage`. Unknown purposes refuse. AcceptanceCandidate names a possible future object; it does not validate an acceptance descriptor or prove that a catalog committed it. Both retain the existing 32 MiB bound and reject relative paths, alternate streams and unsupported destinations.

Publication renames the original writer relative to its pinned parent with replacement disabled. A foreign final file, even one containing identical bytes, remains intact. A collision before the rename leaves the original prepared writer available for an explicit retry. Successful rename marks the capability published before invoking observers, preventing a callback exception from permitting a second publication.

A read bridge retains the original object while the writer closes. The final reader is reopened from that bridge with byte-write exclusion; volume/file identity, length and every raw byte are checked. Only after exact readback does the reader adopt the previously computed fingerprint and payload. Namespace replacement cannot silently bind a different file. Same-size mutation, growth or a competing writer during the close boundary refuses binding.

The existing createNew API delegates to prepareNew followed by publish. Original legacy event names and ordering remain creation, flush, publication, writer close and binding. Acceptance-purpose events use their separate prefix. The normal original-draft producer therefore exercises the shared mechanism without enabling a new on-disk recovery format.

Destruction closes held handles and preserves abandoned stages. It does not delete by prefix, infer ownership from a name or retire an inventory. Post-rename failures preserve the published record; pre-rename failures preserve the stage. This favors retained evidence over unauthorized cleanup.

## Focused validation

RecoveryJournalStageTests passes **144 assertions**, covering both purposes and empty, embedded-NUL, UTF-8 BOM and 1,048,585-byte bodies. It checks raw fingerprints, original identities, writer/rename exclusion, parent retention, event order, one-shot publication, foreign and identical-byte collisions, same-stage retry, simultaneous preparations, abandoned stages and an existing-directory target.

Observer exceptions are injected at all five boundaries. Writer-close cases exercise same-object byte mutation, growth, a competing writer and namespace replacement. Five separate native child processes exit with code 197 at creation, flush, publication, writer close and binding, without C++ stack unwinding. The parent verifies the exact observed object, fingerprint, bytes and stage/final namespace afterward. These are actual process-loss tests; they do not establish power-loss or storage-controller durability.

The current run also covers draft creation, created generations, enclosing publication scope, live identity eligibility, committed/rejected receipts, ancestry chains, restart records, acceptance descriptors/anchors, decision snapshots and catalog-format compatibility. See [sanitized results and complete build input hashes](validation/restart-stage-12.4/results.json). The release notes give final verified totals; historical 12.2 UI counts are not represented as a current UI rerun.

## Build and remaining authority

The native build retains 42 Core objects with exact source/include hashes and produces all five version-stamped programs. Queue, FileWorkflows, Duplicates, Transfer, DashManifest, Bridge and CaptureAdmission rebuild for the changed header closure. Compiler and linker run separately with the existing optimization, runtime and system-library settings; completed objects are retained and verified. Objects and compiler scratch use the repository's ignored local media-cache area to reduce pressure on C:. No new FFmpeg copy is required.

The fingerprint's hash is computed once before publication and reused only after exact readback. This adds an explicit writer-length query and a prepared-owner object; it is not a demonstrated speed optimization. There is no paired IDM timing result for this milestone.

Still required: independently trusted physical roots; exact catalog-bound preparation and retained committed disposition; immutable acceptance publication; durable resolved/retired ancestry; all required acceptances before any retirement; caller-family adoption/publication fences; safe off-lock ownership and shutdown. Existing legacy fresh-marker rewriting remains separate. Normal Managers still refuse format five. Full backend/reference, installed browser/media, physical accessibility/DPI and matched IDM measurements remain open. The [acceptance plan](restart-acceptance-catalog-binding-plan-11.70.md) remains the execution authority.
