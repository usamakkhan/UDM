# 11.81: reject restart transactions without a retaining owner

Native candidate **11.81**, Chromium/Firefox source manifests **0.75.45**. Extension runtime code and permissions are unchanged. No installer or installation is included.

## Reproduced failure

`restartDuplicate` previously ignored the boolean returned by `RestartDraftScope::retain`. Inside `catalogTransaction`, a missing, foreign-Manager or already released scope therefore allowed replacement to return successfully while its local source guard was destroyed. The live row described the replacement even though the containing transaction had not published it. A subsequent canonical recovery could accept that live row and retire the previous partial inventory.

The unchanged `UnownedRestartTransactionTests.cpp` actor, linked against the pinned 11.80 Core objects and resource, reproduces all three cases. None rejects the unowned replacement; all three lose the previous partial bytes after recovery. This is a native synthetic transaction reproduction, not a claim that every public UI command reaches such a state.

## Fix

Native restart creation now requires successful retention whenever the enclosing transaction owns publication. A missing active same-Manager owner throws inside the existing rollback boundary. That boundary restores the original job, candidate list and capture rows, then uses the still-owned actual source to roll back only its own draft. A foreign scope is never used to retain another Manager's source; a closed scope is never silently reused.

Direct nontransactional duplicate decisions still publish their exact rows with the local source guard held. Enrolled batch, canonical browser and synchronization paths continue using their actual enclosing guards. This rejection does not replace required enrollment of a legitimate restart-producing caller.

## Caller audit

| Path | Current restart handling |
| --- | --- |
| Direct duplicate Replace | Local created source held through exact canonical save. |
| Automatic ordinary/browser fallback | `CanonicalAdmission` owns the enclosing restart scope. |
| Batch offers and canonical CLI Replace | Batch owns the scope; CLI Replace routes through that batch. |
| Synchronous ordinary and direct-audio capture | Actual capture admission owns the scope; legacy automatic Replace routes through canonical admission. |
| Missing-destination synchronization | Enrolled in 11.80; complete final rows and discarded candidate absence. |
| Explicit review New | Ordinary path uses `add`; media path clears refresh routing and requires a new job. Any unexpected restart must reject without an owner. |
| Review Refresh | Proposes a protected replacement address/session; does not intentionally restart partial storage. |
| Site Grabber, offline append, configured add and redownload copy | Use `add`/`addOfflineProject`, not duplicate replacement. Their other publication/lifetime gates remain separate. |

This is a call-path audit of current native source, not completion of all sixteen recovery lifecycle families. Durable source provenance, immutable accepted/retired ancestry, root/adoption/alias fences and destructive off-lock recovery remain open. Catalog formats 1–4 remain supported; no format-five writer is enabled.

## Validation

The frozen failing baseline is preserved separately. **1,548 assertions pass**: 1,500 across thirteen affected native suites and 48 actual native-host checks, including forty process-loss/reopen cases. All five programs are built at **11.81.0.0**. Qualification verifies 437 production source pins, 42 Core objects, current test/product inputs, previous artifacts, both source manifests and 91 unchanged installed files. All eleven selected suites already present in the preceding 11.80 qualification retain the same check sequences; CLI publication adds its own 137 passing checks. The new owner-refusal actor contributes 18.

The first batch run passed 150 checks, then failed at its first media case because the isolated release folder had no tools/assets links. The failed run is retained. After adding junctions to the existing installed helper directories, the identical actor passed all 307 checks. No FFmpeg copy was made and no assertion was removed.

[Sanitized qualification and retained baseline](validation/restart-owner-refusal-11.81/results.json). This is targeted qualification, not a full backend registry run. No manual temporary-file deletion, installer or installation occurred. No installed browser workflow, paired IDM timing, physical power-loss result or full parity is claimed.
