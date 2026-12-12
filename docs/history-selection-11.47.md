# Asynchronous Remove/Clean and detached inventory capture — 11.47

Native UDM **11.47** and Chromium/Firefox source versions **0.75.11** move confirmed main-window Remove/Clean work off the window thread. Ordinary inventory capture also runs outside the model lock. All five production programs build at 11.47.0.0. This candidate is not installed; no installer was created. Browser JavaScript and permissions remain unchanged from 0.75.10.

## User flow and ownership

Existing completed/incomplete confirmation groups and optional Windows recycling remain on the owner thread. Only approved targets, their expected completion states and remembered-confirmation flags enter the owned command. Repeated identities are refused before mutation. No controls or owner-window pointers enter the worker; completion posts the existing weak, generation-bound task wake, with the main timer as fallback.

The real main-window Remove and Clean commands submit this draft instead of running every Manager removal synchronously. A result reports the number actually removed and any remaining error. Partial success is retained; confirmation suppression is remembered only after the accepted batch finishes. Remembered flags merge with current settings while holding the model lock, preserving unrelated settings rather than installing an earlier preference snapshot.

The command uses the established window-owned FileInfoDecisionTask and its competing-decision gate. It is not a new Manager-retained worker. MainWindow defers close while the command is active, joins before Manager shutdown, and finishes the task in its destructor. Callers outside this owner must maintain equivalent lifetime ordering.

## Ordinary removal sequence

1. Reconcile affected file/replacement recovery using existing protocols. Under the model lock, validate membership, inactivity, expected completion state and replacement dependencies. Special protocols or unusable legacy destinations retain canonical fallback.
2. Snapshot the exact selected graph. Reserve that graph and its final/previous destinations with a committing discovery-selection lease.
3. Release the model lock while capturing bounded temporary-file identities and binding the existing version-2 history receipt. This does not hash/copy the download payload. Empty inventories retain minimal acknowledged saved-file provenance.
4. Reacquire the model lock, release the capture lease while still holding that lock, and revalidate membership, activity, completion state, exact snapshot and temporary-path reservations. The lease is released before canonical activity checks so the operation does not mistake its own reservation for an active transfer.
5. Borrow an exact synchronous context for this Manager/job/snapshot/cleanup scope. The canonical removal reuses the prepared receipt, binds row absence and browser-presentation retirement to the same accepted catalog save, and retains existing lost-reply/rollback rules. Nested or different selections do not inherit it.
6. Skip immediate file retirement and staged-input pruning for that prepared path. Accepted history absence returns with durable cleanup ownership. After the UI consumes the result and releases its decision gate, the 11.46 maintenance worker can retire only the declared files, acknowledge and prune ownership.

Default Remove keeps its prior cleanup policy: retained temporary output is eligible; unrequested partial inputs and saved final/previous files remain. Recycling is still an explicit existing user choice. Rejected preparation/save preserves the selection and files. Accepted saves with lost replies retain accepted absence, without replaying a download request.

## Exit review and actual main-window tests

Review found an uninstalled 11.47 prototype placed removal-result polling after a quitting-state return in the maintenance handler. Its task could finish while the main window ignored the wake. The final source consumes ready removal before the quitting/other-poll gates in both the matching maintenance-wake and timer handlers.

Seven separately counted assertions reproduce the earlier behavior using its frozen MainWindow source. Fourteen current assertions execute actual hidden MainWindow OnClose, matching-wake and WM_TIMER handlers, inspect result consumption while quitting, and then run normal production teardown. Those inspection cases temporarily clear the pending-close flag to keep the owner alive for assertions.

A further four current assertions test the uninterrupted deferred-Exit path: keep the production pending-close flags intact, disable the main timer, release the held command, and dispatch owned messages until the real main window destroys itself. Accepted history absence, final-file hash, released decision ownership and zero retained model work are checked after shutdown. These fixtures create only their own hidden windows/private catalogs; they do not operate the user's open apps.

## Qualification

[Sanitized source/build/test record](validation/history-selection-11.47/results.json) contains hashes, actor scopes and actual program versions.

| Scope | Result |
| --- | --- |
| Fifteen focused native suites | **1,686 assertions passed** |
| Actual hidden MainWindow tests | **18 assertions passed** |
| Current total | **1,704 assertions passed** |
| Surrounding actual process termination/reopen cases | **67** |
| New Remove task | 63 assertions, including **10** new process cuts |
| Actual prior 11.46 canonical Core reference | 3 assertions, separate |
| Uninstalled pre-review 11.47 MainWindow prototype | 7 assertions, separate |
| Production programs | Five at 11.47.0.0 |
| Installed baseline | 91 files unchanged |

New native coverage holds capture while concurrent snapshots/settings saves finish, checks graph/path reservations, native message-only notification/dispatch, remembered preferences, partial failure, repeated drafts, legacy fallback, accepted/rejected save replies and joined task lifetime. Ten actual process cuts cover capture, prepared receipt and pre/post catalog publication for paused/completed records; fresh startup follows actual committed membership, settles declared retained output and preserves saved/unrequested bytes.

The prior reference uses actual 11.46 Core/resource with its exact unchanged owning Core header/dependencies. It demonstrates a blocked reader at the canonical inventory/publication boundary; its entry includes no current history/task implementation. It is not an installed app or IDM timing comparison.

The final App.cpp polling correction does not change the fifteen CLI actors' compiled code: their include closures exclude App.cpp, and their Core objects/resource are unchanged. Their original broad source metadata retains the pre-review App.cpp hash with an explicit qualification record. Final production App and the separate current hidden-window actors compile the corrected source. The pre-review prototype is never installed and is counted separately.

RemovalSelectionTaskTests is registered in backend-tests.json. The standard/full backend runner was not rerun; the reported execution uses qualified focused native actors and separate hidden-window builds. Held boundaries prove ordering, not natural disk milliseconds, visual paint timing or physical power-loss durability.

## Remaining work in execution order

1. **Detach remaining publication IO.** Affected recovery, the canonical accepted catalog save, remembered settings, acknowledgement and pruning can still hold the model lock. Preserve exact accepted publication, newer user intent, partial batch results and containing authority when moving them. Main-window command availability/other model readers can still contend during those phases.
2. **Classify fallback before repeating recovery discovery.** Unsupported/special/legacy paths preserve the canonical protocol; current fallback can repeat the helper's earlier recovery lookup. Remove that duplication without bypassing affected owners.
3. **Batch larger native caches.** Bounds remain 4,096 files, 65,536 directories and 16,384 inspected media entries. Refuse rather than truncate; add sealed bounded progress/index ownership before broad large-cache deployment.
4. **Finish special/containing cleanup and older-writer migration.** Their protocols and data-folder compatibility remain separate. Root/receipt formats and Manager layout are unchanged here.
5. **Install and measure visible parity when desktop access is available.** The last Usama-session evidence was disconnected. Natural File Info/completion latency, exact size/focus, extension handoff/request counts, recycling UI, actual total time and final background work still need installed/browser comparisons with IDM.

Builds and small native fixtures use C:. Tools/assets are shared junctions, with no FFmpeg copies. No installer, installation, UAC request, commit, push or manual cleanup deletion occurred. Full inside/outside IDM parity remains unaccepted.
