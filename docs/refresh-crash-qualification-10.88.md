# Ordinary refresh publication crash checks — UDM 10.88

**115 additional assertions pass across nine abrupt process-death cases.** The application runtime source, five native programs and extension sources remain unchanged at **10.88 / 0.74.52**. The [original 702-assertion qualification](refresh-proposal-admission-10.88.md) remains a separate retained cohort. [Crash evidence](validation/refresh-crash-qualification-10.88/results.json).

The fixture creates and terminates only its own hidden child process. It inspects primary catalog bytes before constructing a restarted Manager, so normal shutdown or startup repair cannot conceal a missing proposal/receipt pair. Each original partial file is seven bytes; no large download body or installed application is involved.

| Actual interruption boundary | Primary receipt before restart | Required recovery |
| --- | --- | --- |
| Temporary opened | Prepared | Preserve original request/proposal; retry the saved capture |
| Bytes written, before flush | Prepared | Ignore uncommitted temporary bytes; retry without another job |
| Temporary flushed, before replacement | Prepared | Preserve primary ownership despite a complete abandoned temporary |
| Containing writer published acceptance | Accepted | Restore the paired proposal before the original owner ever installs it |
| Containing writer saved a newer request | Review | Preserve the newer request and exact protected captured envelope |
| Containing writer removed the target | Review | Retain the capture without resurrecting the removed job |
| Containing writer saved a newer proposal | Review | Preserve that proposal and retain the superseded capture for review |
| Containing writer published sequential supersession | Accepted | Preserve old acceptance history, retire only its prior presentation, restore the newer proposal |
| Committed, before reply | Accepted | Replay the accepted identity without repeating mutation |

For containing publications, the original admission worker waits at `detached-ready` before its own save. Another writer publishes through the actual registry overlay. A marker proves that the live receipt remains prepared and the owner future is waiting; accepted cases also prove the old proposal is still live. Only after checking published primary bytes does the parent terminate its exact created process handle. Supersession additionally verifies that the old presentation had not yet been retired in live state.

Every child exits with forced code 197, without normal Manager shutdown. Restart checks cover request/proposal binding, original partial-file integrity, accepted/review replay, duplicate prevention and cancellation of an older superseded token. The review and removed-target cases remain reviewable. The source, actor binary, complete quoted include closure, declared inputs, 382 production input pins, 42 core objects and five native products are hash-verified. Nine installed-file hashes and retained browser JavaScript pins remain unchanged.

This closes these bounded abrupt ordinary-refresh publication cases. It does not simulate power loss, filesystem/device failure or all media/special/legacy paths. It is not an IDM timing comparison. Early typed refresh presentation and installed/browser acceptance remain open.

## Repeating the diagnostic

The maintained native builder exposes this fixture explicitly, outside ordinary backend runs. It requires no installed-app update or administrator session. From the repository root, use a fresh output directory:

```powershell
$caseRoot = Join-Path $env:LOCALAPPDATA ('UDM-Development\refresh-crash-' + [guid]::NewGuid().ToString('N'))
.\native\build.ps1 -BackendTestsOnly -BackendTestNames RefreshProposalCrashTests -OmitDebugSymbols -OutputRoot $caseRoot
if ($LASTEXITCODE) { throw 'Crash fixture build failed.' }
& (Join-Path $caseRoot 'release-native\Udm.RefreshProposalCrashTests.exe') (Join-Path $caseRoot 'results')
if ($LASTEXITCODE) { throw 'Crash qualification failed; inspect results.json.' }
```

The diagnostic source/binary and explicit builder registration are recorded in the evidence. This qualification linked the actor against the hash-verified current core objects and resource; the builder registration was syntax-checked. The full builder was not redundantly rerun for that registration.
