# Restart cleanup live-input protection — 11.55

Native UDM **11.55**, Chromium/Firefox source versions **0.75.19**. Protect restart-cleanup inventory against current live job file and cache references, including MediaFolder, containing directories, PreviousPath, default media storage and nested jobs. Preserve direct file identity and hard-link aliases as well as directory ancestry, and permit ordinary pruning after those references end. **882 assertions in ten focused native suites** pass, with **21 surrounding process-loss/reopen cases**. A frozen 11.54 reference reproduces premature retirement in 18 isolated tiny-file cases through 96 separate assertions. All five programs build at 11.55.0.0; previous artifacts and 91 installed files remain unchanged. This candidate is not installed; no installer was created. Browser runtime JavaScript and permissions are unchanged.

## Audit finding and observed scope

Before detaching restart-recovery IO, the audit found that its live ownership check was incomplete. The code recorded exact PartsFolder names and current saved target names. Directory equivalence protected an exact shared parts folder, but the check omitted MediaFolder ownership, containing cache directories, PreviousPath and file-valued cache aliases. Nested jobs were traversed, but the omitted fields remained omitted in their rows too.

The frozen actual 11.54 Core removes its inventoried file name in 18 of 24 isolated cases despite the corresponding current live reference. These are tiny synthetic files created beneath a fresh, test-owned root, not real user downloads. Hard-linked cases preserve their other link; this is not a claim that all file contents are lost. The test demonstrates premature retirement of the original inventory name and receipt. No installed user-file loss is tested or asserted. The previous 11.54 evidence remains unchanged and did not contain these cases.

## Corrected decision

RestartLiveProtection is a read-only helper. While the existing caller retains the model lock, it walks the current Job graph with cycle protection and checks:

- Actual saved targets and nonempty previous saved names.
- Validated retained media outputs when present.
- Explicit or default PartsFolder and MediaFolder ownership.
- Direct normalized path equality, file identity through filesystem equivalence, and component-boundary/identity-based directory ancestry.

Malformed, relative or uninspectable ownership conservatively keeps the inventory. The check runs on the current graph after the existing cleanup observer, rather than relying solely on the earlier graph used to prove restart ancestry. No deletion capability or durable publication authority is given to the helper.

Existing saved-provenance handling remains first: a history record that permanently retires a deletion right keeps that behavior. Other current live references set retained and keep the accepted receipt for a later retry. The existing protected-target, ordinary-path, measured size/timestamp/identity and handle-based deletion checks remain in place. The file format, receipt schema, Manager layout and original restart acceptance/rollback protocol are unchanged.

This is a correctness prerequisite for later IO detachment. Restart recovery, filesystem identity probes and deletion still run under the model lock. This increment does not establish a finishing-speed improvement.

## Verification

- **96 new assertions / 24 cases**: PartsFolder and MediaFolder each use exact folders, containing folders, file-valued inputs and hard-link aliases, at the root and an Audio child. Additional root/child cases cover PreviousPath, existing exact saved-target protection, default media storage and neighboring folder names that share only a textual prefix.
- Every current case checks real accepted restart identity, required byte/receipt preservation, unrelated/link/neighbor bytes, and successful eventual cleanup after the actual owner reference ends. Default media ownership ends by selecting a different media folder; merely erasing its field would retain the same default owner.
- **96 separate frozen 11.54 assertions** bind unchanged previous Core objects/resource and frozen headers. They reproduce 18 premature retirements, preserve four previously protected cases and permit the two genuine prefix-neighbor cases. These are not included in the current 882 total.
- Nine existing targeted suites rerun without assertion-count changes: restart chains, legacy history protection, detached guard inspection, cache-folder aliases, publication ownership, actual Move/Rename exits, duplicate retirement, maintenance responsiveness and staged request-body retention. Existing Video-child parts-sharing and restart marker/process cuts are included.
- The **21 surrounding process-loss/reopen cases** rerun. There is no new durable protocol or process-cut boundary. This increment does not rerun the prior entire 28-suite set, hidden MainWindow tests, a full backend suite, physical browser workflows, cross-volume transfers or installed IDM timing.

[Sanitized validation record](validation/restart-live-protection-11.55/results.json). Five native program versions, 427 production source pins, 42 Core objects, test dependencies, frozen prior artifacts and 91 installed-file hashes are verified. Tools/assets are shared by junction; FFmpeg is not copied. No installation, installer, UAC, commit, push or manual cleanup deletion occurred.

## Execution order from here

The subsequent [source and synchronization audit](restart-recovery-detachment-plan-11.55.md) details the sixteen callers, explicit caller-lock handoff, ownership fence and R1–R5 acceptance gates. Its 12 diagnostic assertions are separate from the 882 native assertions above.

1. Complete the actual restart journal/recovery ownership lifetime audit, including deferred catalog transactions, predecessor chains and callbacks that attach live jobs. Current restart IO remains locked; the new protection is not a license to unlock it.
2. Plan a detached ownership image that preserves live default/explicit caches, saved and previous targets, retained outputs, nested/cyclic graphs and filesystem alias semantics. Avoid copying unrelated request/settings payloads; retain cancellation and stop lifetime.
3. Fence every actual journal producer before a private off-lock guard-removal save. Keep the final locked journal scan until accepted authority, current ownership revalidation, old-writer handling and interrupted installation are proven together.
4. Detach the remaining recovery and staged-body collection IO with bounded work. Verify the actual MainWindow command paths rather than a naked snapshot API alone.
5. Restore the interactive Windows session for installed dialog/focus, prefetch, exact-size and completed-byte checks, then paired IDM timings including final background work. Full inside/outside parity remains open.
