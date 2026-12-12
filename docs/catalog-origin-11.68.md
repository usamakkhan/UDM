# Origin-bound startup and recoverable initialization — 11.68

Implementation follow-up **11.69 / browser sources 0.75.33**: [safe opt-in fresh-folder creation](fresh-catalog-root-11.69.md) now provides the real producer and a narrowly scoped command. Live sealed/published admission races with frozen Managers pass; 4,329 total assertions and five native builds are qualified. Normal roots remain classic; existing-root conversion and the immutable acceptance ledger remain disabled. Earlier scope statements below describe 11.68 or older evidence.

Native **11.68**, Chromium/Firefox source manifests **0.75.32**. Qualification passed: **4,236 assertions**, comprising 4,184 native assertions in twenty suites, 48 native-host checks and four older-reader checks, including 53 process-loss/reopen cases. All five programs build at 11.68.0.0. [Sanitized validation record](validation/catalog-origin-11.68/results.json). This increment implements the format-four reader and initialization recovery on isolated, newly minted fixtures. **No production root creator, initializer CLI or existing-root migration is enabled.** Ordinary new roots still start at classic format one; existing formats 1–3 remain supported. The older-writer deployment gate and immutable restart acceptance protocol remain open.

## Accepted root contract

Format four requires integer RootProtocol=1 and a 32-character lowercase hexadecimal RootOrigin nonce in the catalog. Its mandatory compatibility record announces MinimumCatalogSchema=4 and exactly RequiredFeatures=[origin-bound-root-v1]. Unknown features, missing requirements, malformed/duplicate records and bare schema-four catalogs refuse before adoption.

The immutable origin record is `.udm-root-origin.json`, bounded to 4,096 raw bytes. It contains exactly Schema, Kind, Nonce, OwnerSid, VolumeGuid, VolumeSerial, DirectoryId, CreationTime, SecurityPolicy and InitialCatalogSha256. The reader compares physical local volume, full directory ID, creation identity and actual owner against that record; the actual owner must match the current Windows account. Numeric identity fields must be integers. The catalog and origin nonce must agree. Copying equal catalog/metadata bytes into another directory cannot rebase this binding.

The readiness record is `.udm-root-ready.json`, also bounded to 4,096 bytes. Its exact fields are Schema, Kind, Nonce, DirectoryId, SecurityPolicy and Ready=true. Unknown, unavailable, malformed, copied/conflicting and future records are preserved and refused. Origin and readiness handles exclude ordinary byte writers and namespace retirement for the Manager lifetime. These records introduce no backup of complete protected requests or job graphs.

## Startup order and recovery

Manager first acquires its existing physical-root lease. It then pins the startup catalog against byte writes/deletion while parsing, validating compatibility and establishing origin. This occurs before forensic copying, job adoption or canonical recovery. An origin/readiness record cannot be silently adopted through the classic missing-primary/default-state path.

A valid readiness record does not normalize the folder's later permissions. If readiness is absent, automatic completion requires an empty download list, an initial catalog at most 1 MiB, and a SHA-256 match against the exact pinned initial bytes. The current DACL must match either the declared read-only pending profile or its recognized final private-data profile. A changed catalog or unrelated/custom pending ACL refuses without rewriting either.

Security policy one is explicit, not copied from an arbitrary later parent: the final private-data profile grants full access to the owner, SYSTEM and Administrators. The pending profile grants readable/traversable owner access and denies data/namespace mutation. Generic access masks are compared using their file-specific representation. Completion changes only this validated owner's matching root; it requests no new process privileges or host-wide helper.

Readiness is written to a unique create-new private stage through a native directory capability. Complete bytes are flushed, the new file receives its read-only policy, and the writer's original handle publishes to the absent readiness name with replacement disabled. A reader bridge retains the created object across writer retirement; the final stable pin and named record must match its original file identity and bytes. Equal JSON from a replacement is insufficient. Failed/unpublished stages remain preserved and never grant readiness or cleanup authority.

A crash before readiness publication leaves the final readiness name absent, so a later owned startup can retry without adopting an incomplete file. A crash after publication leaves a complete record that the next Manager can recognize. Neither path deletes unknown stages by prefix. A conflicting readiness name is never overwritten to make initialization succeed.

## Durable format and caller integration

The registry retains the origin independently of mutable catalog rollback. Promoted snapshots and the real writer must retain the matching origin contract. Changing the cached schema back to one cannot lower the lifetime floor; changing/removing the origin refuses publication. A legacy Manager cannot acquire format-four authority merely by assigning schema/root fields in its public state.

The history-format calculation now preserves the strongest format instead of assigning three whenever HistoryRemovals is nonempty. Private history removal, its acceptance proof, inventory retirement and acknowledgement recognize a validated higher compatible format. Their existing receipt and saved-file protections remain required.

Direct DASH/YouTube preference lookups validate the same bound-root records read-only. Pending initialization returns an error requiring desktop startup; the native host never restores permissions. Classic direct reads also honor announced unsupported features, and a missing primary cannot silently default over a higher announced requirement.

Generic recovery images deliberately refuse format four before export publication or restore writes. Physical-origin restoration/rebinding is not implemented, and a complete-looking but unusable image would be misleading. Ordinary paused-record catalog export/import remains a separate workflow and does not transfer root identity.

## Verification and scope

The expanded origin suite passed 99 assertions, including competing readiness names, identical-byte replacement, completed custom permissions and recovery-image refusal before restore writes. The nineteen earlier suite assertion sequences remain unchanged. Build qualification verifies 432 source pins, 42 Core objects, five production executables and 91 unchanged installed files.

CatalogOriginTests exercises actual Manager startup, save, shutdown and reopen; pinned metadata; initial-profile refusal/retry; mutable schema/origin changes; private history removal/acknowledgement; copied roots; unsupported images; and actual process loss during initialization. The crash actor invokes the same initializer under an explicit owned root lease, then the real Manager reopens its result. A production folder creator is still a separate gate.

Frozen 11.63 and 11.67 Core readers are checked against a completed bound root. Their refusal is one side of the future deployment gate, not proof that a cached older writer cannot overwrite a manually upgraded existing folder. No supported API performs that upgrade here.

The initial prequalification volume-prefix check was corrected. The fixture needed read access as well as WRITE_DAC for its security operations. The pending-profile test also exposed Windows' generic-rights expansion: an expected generic read/execute mask must match the actual file-specific mask. The initial unavailable-file fixture used a read handle that coexisted with another reader on this host; the corrected fixture holds a writer and explicitly verifies that it blocks the required read. Those failures and corrected runs remain separate from final passing evidence.

No installed browser/desktop, physical import/dialog, full backend, hidden MainWindow or paired IDM timing result is claimed. Metadata/initialization overhead has not been benchmarked. This work does not prove general filesystem CAS, arbitrary owner/admin exclusion, another Windows-account matrix, network/ReFS support or power-loss durability. It does not enable the new restart acceptance ledger or detach destructive IO from unqualified caller lifetimes.

## Next implementation gate

Implement the quarantined, create-new fresh-folder producer only after its exact origin/readiness records and all interruption states are supported. Qualify the actual older-writer creation race in both orders, parent/reparse substitution, extra children, conflicting files/directories/junctions and lost replies. Keep activation on existing roots and shared old partial inputs disabled. Then implement the immutable acceptance writer/reader and migrate the audited caller families before installed UI/browser and complete IDM comparisons.
