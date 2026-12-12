# Pending replacement address review, 10.97

## Change

The explicit Refresh choice for a retained captured link can now save a proposal for a pending file replacement without holding the main model lock during catalog publication. The same conditional reservation and containing-publication proof used for ordinary review remains responsible for acceptance. This does not publish the replacement file or begin its transfer.

Existing-target identity now includes `ReplacementHash` and `PreviousPath` alongside `ReplacementOf`. A change to the original-file proof, backup destination, parent request, destination or replacement dependency invalidates an in-flight proposal. Review control status and individual-start intent remain bound. Applying an accepted address still uses the canonical ordinary or media refresh path and retains the replacement publication guards.

Only the explicit native Review reservation admits a pending replacement. Automatic normal refresh proposals retain their previous exclusions. OriginalResponse remains excluded from detached proposal installation because its durable body/receipt and writer lifecycle require a different ownership plan. Its existing synchronous recovery path is unchanged.

## Qualification

All five native programs build from 390 pinned production inputs and 42 verified core objects; six affected units are recompiled. **25,926 targeted native assertions pass** across twelve current test programs. The new replacement matrix passes 1,113 assertions across 84 cases, using canonical duplicate replacement setup and ordinary, HLS, DASH, direct video and SABR video/audio recovery. It covers actual flushed-file model availability, unpublished failure/retry, containing acceptance, newer progress, request/control changes, removal, changed replacement proof/dependency/backup path, stale displayed choices and canonical address application without touching the completed original or retained partial bytes.

Regressions include 100 actual native review cases, 432 concurrent mixed decision groups, 216 mixed actual abrupt exits, 38 existing Refresh abrupt-exit cases, normal refresh exclusions and 395 replacement publication checks. These shared crash cases are not replacement-review-specific crash qualification. Eight browser receipt checks pass with unchanged JavaScript. All current source/actor/core/product hashes and five 10.97 resource versions are verified; nine installed files and retained installed browser input pins remain unchanged. [Sanitized qualification](validation/replacement-review-refresh-10.97/results.json).

## Remaining work

Replacement-specific abrupt-exit and power-loss coverage, larger-catalog/DPI behavior, installed browser input-to-paint and paired IDM timing remain open. No installer or installation is part of this increment. Native source version is 10.97; both extension source manifests are 0.74.61. Browser JavaScript behavior is unchanged by this feature.
