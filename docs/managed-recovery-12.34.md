# Managed recovery qualification through 12.34

## Production behavior

12.32 avoids comparing an absent parts directory with every live folder when a previously committed restart receipt has an empty inventory. The worker must first claim the exact receipt and validate the expected path. Only file or path absence permits this shortcut. Ambiguous errors preserve the receipt. In a local fixture with 5,000 completed jobs and 500 receipts, the previous core took 59,069 ms. Three runs with the updated 12.33 core took 1,211, 1,075 and 1,069 ms. [Local measurements](validation/managed-recovery-12.33/startup.json) cover the synthetic manager lifecycle.

12.33 installed the proven checkpoint before delivering a publication reply. [Its backend run](validation/managed-recovery-12.33/backend.json) exposed two regressions in control error reporting. 12.34 limits the exception handling change to the file publication reply. Callers still receive the exception. Control and duplicate decisions retain independent error reporting.

## Qualification

At 48c6ce03 the [clean build](validation/managed-recovery-12.34/results.json) passed 2,565 checks across 29 suites. [JavaScript](validation/managed-recovery-12.34/javascript.json) passed 88 tests. [Two desktop launches](validation/managed-recovery-12.34/desktop.json) recovered interrupted three-source groups with intact final and current files. The [backend registry](validation/managed-recovery-12.34/backend.json) passed 314 of 315 cases. NativeSuite stopped after 833 successes and seven failures. Counts overlap across runs.

The follow-up e6b72879 exercises parallel transfers above the 4 MiB threshold, checks fallback from a deliberately corrupted helper body, verifies the resume overlap, checks the first-load backup on the reopened copy and releases the settings writer before reopening.

Use Udm.Automation.exe --create-recovery-root with a fresh absolute local directory and launch UDM with --data-dir pointing to it. Format nine remains opt-in. Existing roots stay unchanged. Default activation, migration, installed browser testing and paired IDM timing remain open.

## Recheck at e6b72879

The [Windows build](https://github.com/usamakkhan/UDM/actions/runs/50225916377) passed all [29 suites and 2,565 checks](validation/managed-recovery-12.34-recheck/results.json). Five executable hashes and 1,383 source inputs matched. [JavaScript](validation/managed-recovery-12.34-recheck/javascript.json) passed 88 tests and [desktop recovery](validation/managed-recovery-12.34-recheck/desktop.json) passed both interruption scenarios. The 91 installed files remained unchanged.

The [eight-part run](https://github.com/usamakkhan/UDM/actions/runs/50225915891) passed [314 of 315 cases](validation/managed-recovery-12.34-recheck/backend.json). NativeSuite reached 1,784 passing checks before stopping. The earlier range, backup and settings errors cleared. Six assertions failed on bounded whole-file retries, Digest challenge coverage, HTTP manifest verification, deferred hash persistence, completion notification ordering and repeated form-token finalization. An unhandled missing form body then stopped the suite after last-reference cleanup. Investigate staged body lifetime across the fixture restart first. Later checks remain unverified. Do not enable format nine by default on this evidence.

## Form and HTTP recheck at 9aad8b94

The [clean build](validation/managed-recovery-12.34-forms/results.json), [88 JavaScript tests](validation/managed-recovery-12.34-forms/javascript.json) and [desktop recovery scenarios](validation/managed-recovery-12.34-forms/desktop.json) passed. The [registry](validation/managed-recovery-12.34-forms/backend.json) passed 314 of 315. NativeSuite passed 2,206 assertions before an exclusive writer conflict in the lost browser capture reply test. The previous form, update, queue and authentication failures cleared. The follow-up scopes the original writer to end before replaying the accepted token on the same catalog.

## Capture replay at 108b864d

The [clean Windows build](validation/managed-recovery-12.34-capture/results.json), [JavaScript tests](validation/managed-recovery-12.34-capture/javascript.json) and [desktop recovery checks](validation/managed-recovery-12.34-capture/desktop.json) passed. The [backend run](validation/managed-recovery-12.34-capture/backend.json) passed 313 of 315 cases. NativeSuite passed capture replay and reached 2,423 successes with five checkpoint failures and an invalid queue role change. TerminalActionTests stopped in a JSON assertion. Its underlying cause remains unconfirmed. The follow-up synchronizes model access and waits for worker release before examining the resumed file.
