# Responsive listed-download folder command — 10.12 / browser 0.73.76

All five native programs are built as 10.12, and both source extension manifests advance to 0.73.76. The listed-download **Open folder** command now returns without waiting for a busy catalog, then resolves the current destination under the model lock on an owned background reader. This corrects a measured UDM responsiveness defect; no fresh IDM or installed Explorer timing comparison is claimed.

## Before and after

The previous command entered deferred selection validation on the UI thread. With the catalog held for 500 ms, a frozen 10.11 App-source control waits 500 ms before returning. Its later destination read also accessed mutable download data without taking the catalog lock.

The current command captures only the displayed download's shared identity. `ShellFolderReadTask` validates that the same download still belongs to the catalog and reads its current Unicode destination under the lock. Removed records produce an error rather than opening a stale path. The detached folder goes through the existing background Windows handoff, modal deferral, ordered queue, error presentation and shutdown ownership.

Path-only and listed-download requests share the same bounded queue of 64 pending entries. A listed request keeps its place until its read completes, so accepted work remains visible to existing close/exit deferral. The reader retries catalog ownership off the UI thread and supports cancellation/join on destruction. A worker sends only an owned wake; it never accesses a window or invokes Explorer while holding the model lock.

## Qualification

The frozen App-source control passes 16 assertions and reproduces the 500 ms dispatch wait. The current production App fixture passes 32 assertions in light/dark configurations: listed command dispatch returns in 0 and 16 ms while the catalog remains held. After release it launches the newly saved Unicode folder exactly once. Existing fixture checks cover completion-folder dispatch, modal deferral, failure reporting and joined shell work during Exit. These are owned handoffs with an injected launcher, not actual Explorer startup, rendering, browser capture or IDM comparison.

Ten new model-reader assertions cover held-catalog admission, duplicate admission rejection, current path capture, notification join, cancellation without waiting for catalog ownership, missing download validation, notifier failure and single consumption of a result. The suite is registered in the backend test list. Canonical HTTP identity and current-version User-Agent controls also pass: 16 and 14 wire requests respectively, with the current User-Agent reported as UDM/10.12.

All 21 native build targets are present, including the five product executables with 10.12 version resources. Transfer and Bridge are freshly compiled for the native version; the other 40 core objects retain their qualified hashes. Frozen and current UI drivers and the new reader suite are separately built and hash-checked. The full backend/UI suites, full build entrypoint and packaging are not exercised in this increment.

An initial test failed to construct a valid saved download; its compiler error and subsequent invalid-fixture result are retained. An attempted concurrent compiler output shared a scratch object and failed with permission denied; the rerun uses its own output. Correcting the standalone test during the native build caused the original source-consistency guard to reject final qualification even though every native target had compiled. The audit identifies exactly that independently compiled test as changed, with no product compilation input changes. Qualification resumes from hash-checked core objects and completed targets with a fresh source snapshot; the failed guard and corrections remain explicit. No test failure is treated as a product success.

[Verification](validation/listed-folder-10.12/verification.json), [current UI results](validation/listed-folder-10.12/current-ui.json), [frozen UI results](validation/listed-folder-10.12/frozen-ui.json), [reader assertions](validation/listed-folder-10.12/read-task.json) and [source/evidence manifest](validation/listed-folder-10.12/manifest.json).

## Delivery and remaining work

C: passes the build reserve, and nine protected installed-file hashes are unchanged. D: remains below the unchanged 1 GiB workspace reserve, so combined acceptance and release qualification are false. No installer, installation, release, commit, push or explicit artifact deletion is included.

The pending reader/Exit, queued removal/relocation, queue saturation and modal-error gates now pass the [22-assertion lifecycle follow-up](listed-folder-lifecycle-10.12.md). Next resume installed Explorer and paired File Info/progress/completion observations after supported desktop input and storage capacity permit. This closes one responsiveness defect and its scoped lifecycle gates; complete IDM visual and workflow parity remains open.
