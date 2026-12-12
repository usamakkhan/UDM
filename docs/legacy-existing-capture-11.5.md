# Legacy existing-download receipt ownership — 11.5

December 9, 2026. Native **11.5**, Chromium and Firefox source manifests **0.74.69**. This candidate extends the [11.4 two-stage legacy transaction](legacy-capture-admission-11.4.md) to eligible Existing-policy reuse. Qualification and native build records appear below. No installer, installation, extension activation or release is included.

## Runtime change

Legacy Add already published an opaque pending ownership barrier outside the model, but a matching existing job still used synchronous canonical final saves. receiveLegacyBrowserCapture now captures the canonical known-target observation during its deferred admission probe. It admits receipt-only reuse only when the original job snapshot and all other catalog state are unchanged, the job list is unchanged, and the offer bookkeeping has exactly the expected Existing-policy effect. OriginalResponse, unconfirmed targets, pending replacements and ambiguous duplicate targets retain their existing fallback.

A typed ExistingReuse reservation owns the protected request fingerprint, projected original target and one presentation intent. CatalogAdmissionReservation now accepts the explicit protocol-one pending barrier for this receipt mode; it does not reinterpret it as protocol-two preparation. The projection binds original request/session, destination, restart and child identities while excluding mutable transfer progress. No job snapshot is detached or installed for reuse, and no exclusive file destination is invented.

The temporary pending presentation marker is not an accepted route. Final persistence releases the catalog; containing writes can publish the same conditional receipt. Canonical Pause/Resume/removal can retire that marker, while request, destination and session changes fail the target comparison. Acceptance retains the historical ID but suppresses a superseded presentation. Current counters, speed, metadata and removal remain authoritative. An unproved failure removes only the exact transient marker and leaves the durable opaque pending barrier for explicit legacy recovery.

Registry reservations permit two receipt-only ExistingReuse owners for the same job, because each merges only its own token. Append and proposal mutations remain exclusive against another owner of that job. Existing selection-coalescing rules are unchanged. Independent containing proofs and exact token acknowledgements prevent a failed older writer from discarding a newer capture or resurrecting removed history.

The legacy admission probe also rechecks catalog-transaction ownership after pending publication, and its classification allocations now stay within the rollback boundary. These retain the phase transition's transaction contract on exceptions or intervening work.

## Qualification

All five native programs built with version **11.5.0.0 / 11.5**. Final qualification verifies 396 production input hashes, 42 core objects, seven final actors and their input hashes, all five output hashes and 91 unchanged installed-file pins. **987 native assertions pass**: new legacy Existing 394, legacy append 155, registry 62, reservation 189, modern Existing 62, accepted-route preparation 40 and prepared GET 85. Eight browser receipt cases and the build-script parser pass. The previous five 11.4 products remain unchanged.

A new concurrent-owner oracle reproduced an actual failure before the fix: a retired older owner replaced the newer token’s automatic cancellation context. Both legacy and modern final installation now remember reuse context only when that exact accepted token still owns a presentation. Legacy Pause/address/removal races and a distinct modern-token Pause race protect the correction. The [sanitized pre-fix failure](validation/legacy-existing-capture-11.5/retired-context-failure.log) remains evidence of the defect, not a passing result.

[Sanitized results](validation/legacy-existing-capture-11.5/results.json) include forty GET/POST/browser-session cases covering actual flushed-file IO, unproved failure, containing proof, progress, Pause, Resume, removal, address, headers, folder, session rotation, token acknowledgement, successive captures and shutdown. Four additional concurrent-token cases cover unchanged originals, newer Pause, changed requests and removal followed by an explicit new capture. Existing and new ownership can both be accepted without duplicating the original history.

One POST fixture initially supplied a new URL while retaining an old URL-bound body and was correctly rejected. The fixture now supplies a coherent protected newer POST request; production URL/body validation was preserved. The [sanitized refusal log](validation/legacy-existing-capture-11.5/post-address-fixture-rejection.log) is retained.

Four new child-process-loss boundaries exercise detached reuse, final temporary flush, an independent containing publication before owner installation, and accepted installation. Restart must retain the same original ID and bytes, distinguish pending from accepted ownership, and restore the protected existing route only after proof. These process-loss checks do not establish power-loss or filesystem-corruption behavior.

The actual-transfer fixture starts an authenticated 1,048,647-byte download against an owned loopback origin and holds its response. Legacy reuse must return that active job without another request. BrowserRoutePreparationTask must select its Progress route without another Resume. Releasing the origin must complete the exact original payload and SHA-256 through one authenticated response. This is native worker/transport acceptance, not physical browser or installed window timing.

Existing legacy new-download/process-loss, modern registry/reservation, protocol-two Existing reuse, accepted-route worker and prepared GET fixtures remain regressions. The metadata matrix uses owned fixture records; it does not stand in for arbitrary partial-file resume or media decode coverage.

Build native/build.ps1 with an absolute OutputRoot, -BackendTestsOnly -OmitDebugSymbols and BackendTestNames LegacyExistingCaptureTests. The registered actor takes a fresh private directory and terminates only its own crash children. Media tools/assets are shared through links; FFmpeg is not copied.

## Next work

The [follow-up legacy refresh probe and execution design](legacy-refresh-admission-architecture-11.5.md) now reproduce its synchronous three-publication path and four crash/recovery boundaries on unchanged 11.5. Legacy armed refresh still needs a separately bound proposal mode and defined uncertainty/recovery handling; duplicate/restart and non-confirmation final admission remain canonical. OriginalResponse and replacement-specific legacy reuse require their own lifetime/identity coverage. Provisional legacy File Info, mixed mutating owners, wider storage-fault and process-loss groups, installed browser/media workflows and the complete IDM total/finishing/background-IO comparison remain open in the [ordered parity plan](parity-current-10.69.md).
