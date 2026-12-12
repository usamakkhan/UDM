# 11.77: exact control outcomes for pending browser captures

Follow-up: [11.78](capture-preview-cost-11.78.md) measures and removes the idle preview's whole-history copy. Active projection costs and broader caller audits remain open.

Native candidate **11.77**, Chromium/Firefox source manifests **0.75.41**. No installer or installation is requested by this increment.

## Reproduced problem

Both 11.76 and frozen 11.75 fail the extended ExistingCaptureAdmissionTests and RefreshCaptureAdmissionTests. Diagnostic actors report the actual first conflicting action as Remove. The old capture writer is held at `temporary-flushed`, while a second worker removes the original history and captures a containing snapshot. A failure injected into the old writer must not lose the second worker's accepted outcome.

Remove deletes the temporary presentation from the live prepared receipt and binds that intermediate row as a complete control receipt. During the actual save, the native admission reservation transforms that row: existing reuse becomes accepted without a presentation; a superseded refresh retains its protected request for review. The exact control proof then rejects the projected snapshot because its intermediate prepared receipt no longer matches. This is a conflict between two native owners' expected outputs, not a reason to remove exact containment checks.

The unmodified existing fixture can report the older writer's injected error before retrieving the containing writer's exception. Separate diagnostic copies collect both futures: reuse reports the injected old-writer error and the pending-publication mismatch; refresh identifies that mismatch in its second worker. Both diagnostics preserve their source, binary hashes, logs and isolated fixture roots.

## Correction

`CatalogAdmissionRegistry::controlCaptureOutcomes` computes the same live native reservation projections used by a real save. It does not publish anything, enroll a write ticket, install a job, or acknowledge acceptance. The caller retains the canonical model lock. A resolving uncommitted capture with outstanding publications is refused under the existing rule.

`PublicationCatalogProof::prepareControl` first checks that every supplied receipt still exactly matches canonical live state. It then binds the native-projected receipt outcome. The actual serialized snapshot must contain that complete exact outcome; the separate job absence, queue, settings, history and root bindings remain unchanged. A receipt requested absent cannot be reintroduced by a pending reservation. This is not an arbitrary caller-supplied alternate row or an ID-only match.

The expected-outcome preview may change between attempts; it never proves durability. A save that does not contain the bound output still fails. Only the actual publication witness acknowledges the containing control, and the independently enrolled admission witness resolves the capture. Rejection restores canonical history and the original protected preparation.

## Validation

The new CaptureControlOutcomeTests covers ordinary reuse and refresh, with rejected containing writes, successful writes and lost post-publication replies. It checks that a preview leaves canonical state and uncertain admission unchanged, accepted Remove remains absent live/on disk, protected requests resolve to the expected accepted/review receipt, partial bytes remain intact, and a double rejection changes no catalog bytes.

**5,775 assertions pass**: 5,727 across 25 native suites and 48 actual native-host checks. This includes the original reuse (62) and refresh (130) suites, the new six-case outcome suite (40), registry (62), reservations (189), all twenty preceding passing suites unchanged, and 43 process-loss/reopen cases. The old failing suites' unchanged test sources and complete passing prefixes are verified against their frozen 11.75 actors. Both failing second-worker diagnostics are preserved alongside the successful current results.

All five programs build at **11.77.0.0**. Verification covers 437 production pins, all Core/product/test inputs and binaries, both manifest versions, version-only manifest reconstruction against the previous build, previous artifacts and 91 unchanged installed files. [Sanitized evidence](validation/capture-control-outcomes-11.77/results.json) contains the full focused reports and the earlier failures; it does not claim a full backend rerun or live desktop/IDM parity.

The first reservation-suite attempt stopped after 130 checks because the new build folder lacked local media helpers. Its unchanged executable then passed all 189 checks after directory links were added to the installed tools/assets. The failed setup report is retained; no FFmpeg copies or installed-file changes were made.

Thirty reviewed older generated outputs were compressed with SHA-256, file identity and modification time preserved, recovering 230,117,966 physical bytes (about 219.5 MiB). Current/11.76/11.75/11.74 outputs, source, fixtures and installed tools were excluded. No files were manually deleted.

No installer was created and nothing was installed or reloaded. Full GUI/IDM parity and performance equality remain unverified.

## Remaining work

1. Keep the original 11.76 failure evidence and the now-passing 11.77 check sequences side by side. Do not rewrite the older failed qualification as successful.
2. Audit other direct canonical capture-retirement callers that may intersect a pending append, refresh, reuse, review or legacy barrier. Bind the actual final projected receipt together with their complete selected job/control outcome; never infer acceptance from a preparation, preview or newer catalog sequence.
3. Profile large histories and capture journals before changing the preview cost. If it is material, avoid rebuilding a complete job snapshot when no relevant reservation is pending, while preserving the same resolving/publication fence and exact expected outputs.
4. Continue the enclosing restart plan separately: persistent creator-source references, immutable acceptance/retirement ancestry, root-origin binding and retention floors remain unfinished. This receipt fix supplies none of that disk authority; formats one through four remain supported and format five remains refused.
5. Installed browser/desktop and paired IDM checks remain a separate acceptance gate. A passing backend run cannot establish the dialog timing, focus, complete downloaded file, final background-work time, or visual parity in the user's browser.
