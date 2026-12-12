# Private removal confirmation preferences — 11.50

Native UDM **11.50**, Chromium/Firefox source versions **0.75.14**. Publish the two requested Remove/Clean confirmation flags outside the model lock using a private settings delta. Preserve live preferences until exact acceptance, merge with current unrelated settings, recover interrupted installation and skip writes for already-saved flags. **2,346 current assertions** pass (2,328 focused native plus 18 hidden MainWindow), including **119 process-loss/reopen cases**; three actual 11.49 reference assertions are separate. All five programs build at 11.50.0.0; previous artifacts and 91 installed files remain unchanged. This candidate is not installed; no installer was created. Browser runtime JavaScript and permissions are unchanged in this increment.

## Verified prior gap

11.49 moved ordinary initial removal publication outside the model lock. Remembering the completed/incomplete confirmation choices still copied the whole live settings object, called general setSettings and retained the outer model lease through its save. A frozen actual 11.49 reference reproduces a blocked concurrent snapshot at that preference save. Those three reference assertions are separate from current tests and are not an IDM timing measurement.

## Implementation and ordering

1. After every selected removal succeeds, enter RemovalPreferencesPersistence with the requested completed/incomplete choices. Partial failed selections retain their accepted row count and do not save unfinished batch preferences.
2. Under the model lease, the existing private history owner checks shutdown/containing transaction state. Its private check avoids exposing Manager internals or changing Manager layout.
3. The friend-only preference factory accepts only the two native confirmation flags and only a requested true value. Capture the exact prior value or absence for affected keys. Already-true flags and empty requests create no publication entry and perform no metadata save.
4. Enroll an immutable private settings delta. Live confirmation flags remain old. Mutable catalog capture overlays the exact requested keys and enrolls the writer ticket in the same registry critical section; disk serialization/publication run outside the outer model lease.
5. Validate affected current values against their captured before state or exact requested outcome. Preserve unrelated settings. Pending private preference ownership also participates in overlapping native settings-control rejection. This is a reserved two-key change, not a general replacement of settings or a new runtime options mechanism.
6. Resolve actual matching publication before installing the flags into a copy of current settings and swapping it into live state. Accepted proof never clears storageError on another writer's behalf. A failed unaccepted write leaves live flags unchanged; a lost accepted reply still installs its exact flag delta.
7. If accepted live installation is interrupted, report a warning and retain native orphan ownership. Subsequent mutable saves and shutdown snapshots still project the accepted flags. The managed history worker checks for preference orphans even without a HistoryRemovals ledger and installs before ordinary cleanup selection.
8. Teardown forgets only inactive private owners. A new Manager at the exact same address cannot inherit a previous owner's flags or registry entry. No file deletion, replayed download or wider settings side effect is authorized by this protocol.

The audit also caught and corrected an initial C++ private-member access error before qualification. The final helper goes through the existing owner's private check; Core.hpp and Manager layout remain unchanged. Root storage format and history receipt version remain unchanged.

## Current validation

- **65 new focused assertions** run actual preference publication at held private-prepared, snapshot-prepared, temporary-flushed and before-install boundaries. Readers remain responsive and normal live snapshots keep old flags until acceptance.
- Concurrent current settings writes complete before release at the pre-write/install boundaries and their unrelated values survive installation. During temporary flush, only reader responsiveness is required; another writer may correctly wait for the disk write coordinator.
- Rejected and accepted-lost save replies are distinguished, including actual Remove integration after row acceptance. Preference failure cannot resurrect a removed row or delete its saved bytes; a matching accepted preference reply is not reported as unaccepted.
- Accepted orphan recovery runs without a history ledger, preserves newer settings and releases its worker. No-op requests generate zero snapshot/save callbacks.
- Shutdown keeps accepted private flags on disk. Placement-new reuse at the exact Manager address proves inactive ownership does not leak into a fresh native owner.
- **12 new actual process terminations/reopens** cover both flag choices at private preparation, snapshot preparation, temporary flush, published catalog, before installation and after installation. These are process loss rather than physical power-loss tests.
- The surrounding 21 native suites and 18 actual hidden MainWindow assertions are rebuilt and rerun. All five programs and their source/dependency hashes are verified; previous artifacts and installed-file hashes remain unchanged.

[Sanitized validation record](validation/removal-preferences-11.50/results.json). Full backend registry, installed physical workflows and live browser/IDM comparisons were not run. A fresh Windows session query still reports the tools’ session disconnected; no input was sent to the other active session. Held-boundary checks establish synchronization/order, not zero real-world latency or speed superiority over IDM. Build/fixture products remain on C:, sharing tools/assets by junction without duplicating FFmpeg.

## Next execution steps

1. Detach acknowledged-guard pruning and remaining recovery IO using exact accepted deltas, preserving saved-file provenance until acceptance and refusing broad rollback. Reserve provenance paths and revalidate potential owners so a newly admitted temporary alias cannot be published after its saved-file guard has been dropped.
2. Validate large staged initial-removal input retention, bounded large-cache and multi-selection behavior. Current preference fixtures are small; surrounding staged-body tests do not prove every initial-removal interleaving.
3. Finish special/containing response and duplicate owner integration, repeated fallback-discovery removal and older-writer migration/deployment gates. Canonical alternate removal UI and general settings saves still need their own work.
4. Verify the interactive Usama session, then install a qualified candidate when requested and run paired actual IDM desktop/browser comparisons, including final background work. Preserve user files and use only fixture-owned cleanup.

Full inside/outside IDM parity remains an active project goal.
