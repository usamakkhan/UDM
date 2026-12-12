# UDM 11.38: final synchronization result publication

Native **11.38**, Chromium and Firefox source manifests **0.75.2**. The final synchronization checkpoint now binds the exact original record and, where distinct, its replacement. The earlier reservation checkpoint remains a separate operation.

## Behavior

The final checkpoint includes the outcome, timestamp, retry/error metadata, cleared check/start ownership and paired previous-version history. The predecessor binding explicitly names cleared start/check/connection fields, so a containing snapshot must also preserve their absence where cleared. A physically published snapshot whose reply fails is recognized through the native control publication proof. Its stale save error is cleared only after that exact result is proven accepted.

A rejected final checkpoint preserves its storage error and the real live result for the ordinary periodic retry. Already published downloaded bytes, their digest, and the previous version are retained. This does not turn a metadata failure into a transfer failure or launch another request. The existing completion event still describes the actual completed file; it does not assert that a rejected metadata save succeeded. The event now also requires a non-null incoming job.

There is no new persisted pending flag, schema, Manager layout, browser permission or runtime JavaScript change. A native result-save proof is not physical power-loss verification.

## Validation

Five focused suites pass **400 current assertions**: final-result publication 122, reservation publication 44, synchronization probing 83, replacement recovery 16 and native control publication 135. The control suite includes six process-exit/reopen cases; the eight new final-result scenarios use exception injection, not process exits. All five native programs build at 11.38.0.0. The 11.37 artifacts and all 91 installed baseline files are unchanged. [Sanitized evidence](validation/synchronization-result-11.38/results.json).

The focused native scenarios exercise unchanged content, a new replacement, restoration of a missing destination and an unsupported-source failure. Each is observed at the real final save with a rejection before replacement and a lost reply after publication. They inspect the saved catalog before normal retry, verify actual output bytes and SHA-256, invoke the ordinary periodic checkpoint, and reopen the history.

The first test attempt armed on the transfer earlier previous-version save. The observation was corrected to require cleared start ownership at the final checkpoint. Only final-source passing results count. The normal periodic checkpoint is invoked directly, without a forced save or shutdown first, to verify recovery and absence of new network requests.

## Remaining work

This change concerns final synchronization metadata. It does not establish IDM throughput/timing parity, reduce File Info latency, or verify installed desktop/browser behavior. Startup exclusion of older writers, special captured-response ownership, generic removal/response-file retirement and broader visible parity remain open. No installer or installation is part of this increment.

## 11.39 follow-up

[Desktop/recovery directory ownership](catalog-directory-lease-11.39.md) adds a session-independent kernel file-sharing lease for cooperating current entry points while retaining same-session legacy compatibility. Actual prior execution still ignores a file-only owner; unpatched older writers must remain excluded during activation. Physical second-session acceptance is still open.
