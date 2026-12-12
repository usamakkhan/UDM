# Cache-folder saved-file identity protection — 11.53

Native UDM **11.53**, Chromium/Firefox source versions **0.75.17**. Restore direct saved-file identity protection before directory ancestry checks for PartsFolder/MediaFolder inputs. Preserve guards for file-valued cache-folder aliases, hard links, previous saved targets and nested jobs; allow pruning after the conflicting reference ends. **2,539 current assertions** pass (2,521 focused native plus 18 hidden MainWindow), with **131 surrounding process-loss/reopen cases** rerun. A frozen 11.52 reference reproduces 16 lost-provenance cases in 64 separate assertions. All five programs build at 11.53.0.0; prior binaries and 91 installed files remain unchanged. This candidate is not installed; no installer was created. Browser runtime JavaScript and permissions are unchanged in this increment.

## Regression and observed impact

The detached inspector introduced in the uninstalled 11.51 candidate treated directory-valued temporary inputs differently from ordinary retained files. It tested directory ancestry but omitted the legacy protector's direct path/file-identity check. A PartsFolder or MediaFolder string can refer to the saved file itself or a hard link to it, including malformed/legacy file-valued folder metadata. Such an input must retain saved provenance rather than authorize pruning.

The frozen actual 11.52 reference confirms the defect: historyProtectsPath with saved-only/storage-folder protection recognizes the alias, but the old inspector reports eligible and the real maintenance actor removes the guard from live state and the persisted catalog. Sixteen distinct file-alias cases reproduce this lost-provenance behavior. Four directory-ancestry cases remain protected in the prior code, separating the regression from ordinary folder handling.

No saved-file deletion was attempted or observed in this reproduction. The defect is loss of a safeguard used by later cleanup, not a demonstrated deleted download. Neither 11.51 nor 11.52 was installed by its development increment; the installed files remain unchanged. Those development candidates are superseded by this fix, and their historical evidence is retained with explicit documentation warnings.

## Corrected rule and authority

The inspector now checks direct identity for every temporary input, then adds ancestry protection when the input is a folder field:

`same(input, savedTarget) || (folderInput && folderOwns(input, savedTarget))`

This restores the legacy rule for both ordinary final targets and PreviousPath targets. It applies throughout the captured Video/Audio graph, not just the visible parent row. Lexical equality, differently named hard-link identity and valid directory ancestry are independent reasons to keep a guard. A cache-field name is never evidence that its filesystem object is a directory.

All identity probes remain outside the model lock. The inspector still has no deletion/publication capability. Exact ownership revalidation, discovery watermark, cancellation and canonical accepted metadata publication retain their existing behavior. No file format, receipt version or Manager layout changes are introduced.

## Validation

- **80 new current assertions** exercise 20 cases. Sixteen combine both folder fields, root/nested jobs, primary/previous saved files, and direct/hard-linked names. Four additional cases retain valid directory-ancestry behavior.
- Every case checks the real filesystem object kind and legacy protector before inspecting. Current native maintenance must finish without an inspection error while preserving the exact live and persisted guard. Saved, previous and unrelated file hashes remain unchanged, and all managed work joins.
- Removing the alias field permits a fresh maintenance attempt to prune metadata normally while preserving all saved bytes. The fix does not keep every guard forever or disable pruning.
- **64 separate frozen-reference assertions** reproduce the 16 unsafe metadata-prune cases and verify the four prior-safe directory cases. No import hook or synthetic timing gate is used for this reference; its qualified 11.52 headers/Core objects/resource are hash-bound.
- The surrounding 24 native suites and 18 hidden actual MainWindow assertions are rebuilt and rerun, including the existing 131 process-loss/reopen cases. No new durable protocol or crash boundary is introduced by this predicate correction.
- The preceding scoped-snapshot allocation probes still report zero large unrelated-payload copies, and all 17 ownership views match the previous qualified normalization output.

[Sanitized validation record](validation/guard-folder-alias-11.53/results.json). Five programs, 426 source pins, 42 Core objects, dependency hashes, frozen production artifacts and installed files are verified. This is not a live installed browser/IDM timing comparison or proof of complete parity. New work remains on C:, sharing tools/assets by junction without copying FFmpeg. No installation, installer, UAC, commit, push or manual cleanup deletion was performed.

## Remaining execution plan

1. Finish private guard-removal publication with a fence spanning actual file-owner preparation and durable restart/replacement journals. Journal capture can precede catalog publication; excluding only later metadata writes is insufficient.
2. Audit relocation/restart lifetime enrollment before removing the final locked journal scan. Model active flags and snapshot equality alone cannot prove that a transient journal never appeared.
3. Detach remaining recovery, journal and staged-body collection IO. The final canonical guard save still holds the model lock. A shared read-view idea was investigated but not implemented; pure API responsiveness would not by itself prove actual MainWindow command-path improvement or preserve all authority callers.
4. Keep bounded ownership/cache batches, special/containing owner and older-writer deployment gates open. Restore the interactive test session before installed desktop/browser and paired IDM comparisons, including final background work and fixture-owned cleanup.

Full inside/outside IDM parity remains an active project goal.
