# Same-profile recovery images in UDM 12.37

## When to use this backup

Use Recovery Center to roll back settings, queues, projects, download history and inventoried files in the original desktop profile. Stop other writers first. Review all destinations, including downloads outside the profile. The image contains private files and account-bound credentials.

A version-two image requires the original Windows account, physical profile directory, working identity records and a readable, compatible current catalog. If the profile was deleted, relocated or recreated, or its catalog can no longer be validated, this path refuses restoration. It cannot migrate a profile to another PC. A classic version-one image cannot overwrite an origin-bound profile.

## Restore checks

The writer excludes the live directory lease. Bound images also omit the origin, ready and compatibility records and the pending-restore marker. The desktop retains these objects. Verification checks the image format against the stored catalog schema.

Restore acquires the physical catalog writer lease and inspects the original directory against the current catalog. It hashes and reads the same pinned backup catalog. Settings, queues, projects and downloads may differ. All other top-level records must still match, including the root nonce and restart ledgers. A later capture receipt therefore prevents rollback. The existing transaction code stages file copies, checks hashes and retains prior files for rollback. The recovery session clears its marker after a successful commit.

## Local validation

The incremental restore suite passed 76 checks. It exercised the production session wrapper with a leased format-nine profile, restored file bytes and settings, reopened the catalog, and confirmed that its origin seal was unchanged. A second writer, newer capture receipt, reused path and classic image targeting a marked root were all refused before staging.

## Clean Windows verification at 6b147509

The [first registry run](https://github.com/usamakkhan/UDM/actions/runs/50303588407) surfaced two assertions requiring older origin-bound profiles to reject every export. Both tests now verify successful version-two export and rejection of an attempted downgrade to version one.

- The [clean build](https://github.com/usamakkhan/UDM/actions/runs/50307499873) passed [29 focused suites and 2,576 checks](validation/managed-recovery-12.37/results.json). Five program hashes and 1,383 source inputs were checked.
- The [backend workflow](https://github.com/usamakkhan/UDM/actions/runs/50307499475) passed [315 cases](validation/managed-recovery-12.37/backend.json), including 3,312 NativeSuite checks, 29 backup checks, 76 restore checks and two restore-resume checks. These counts overlap the focused run.
- [All 88 JavaScript tests](validation/managed-recovery-12.37/javascript.json) passed with the clean native host. The [isolated desktop](validation/managed-recovery-12.37/first-launch.json) passed five launch scenarios and [two interrupted journal checks](validation/managed-recovery-12.37/desktop.json).
- The restore tests called the recovery session code directly. They did not drive the interactive Recovery Center or test a live browser installation. All 91 recorded installed hashes remained unchanged.
