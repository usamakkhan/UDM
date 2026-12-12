# Conditional media refresh proposals — UDM 10.90

Native **10.90**, extension source manifests **0.74.54**. All five native programs build; **779 focused native assertions pass** across eleven final-core actors. Eight browser receipt outcome cases pass in two families, with retained-review restart/replay checks. This is an uninstalled native-build candidate. [Sanitized qualification](validation/media-refresh-proposal-10.90/results.json) separates current native assertions, browser receipt tests and remaining installed acceptance.

## Behavior and scope

A matching captured HLS/DASH adaptive session, direct YouTube video/audio pair, SABR video or SABR audio session can save its replacement proposal without holding the download model through catalog IO. Original stream addresses, child identities, bytes and progress remain unchanged until the user accepts session recovery. This is proposal admission; it performs no stream transfer or speculative validation request.

The detached branch requires canonical media refresh validation, one original target, unchanged request/child state except its proposed field, unchanged routing state and an exact receipt cohort. Direct M4A ordinary-add admission, original-response/replacement targets, legacy callers holding an outer model lock and other non-pure cases retain their existing paths. Live recordings remain ineligible for session refresh. This does not yet add early typed media preview controls.

A current containing writer may accept the proposal while preserving newer progress. Changed original requests, quality identities, child sessions, removal, completion or a different proposal instead retain the complete captured request as an encrypted protocol-three review. No original is resurrected, no new job is appended and no stale streams are copied over newer controls. Originating failure cannot undo a containing durable acceptance/review proof.

## Ownership and durability

`RefreshProposal` now accepts exact protocol-three preparations as well as protocol two. It owns the original target key and only its `ProtectedRefreshOffer` field, protected receipt and exact known superseded presentation rows. Media quality/output fields join the target key; mutable byte counts, runtime status and speed remain excluded. Parent/child request keys use the same representation for live and serialized snapshots.

The preparation is staged in memory with a protected full media request, original ID/page/name and fingerprint. It creates no accepted presentation. A detached catalog overlay publishes either a bound proposal/accepted receipt or the retained protected review. The live installer mutates only the proposed field after revalidating the current original. Failed, uncontained publication removes only its exact transient row and leaves the original untouched. Final catalog/file durability barriers are unchanged.

Accepted media-refresh cancellation is token-only, including a paused original: it never deletes a job, pauses it, resets streams or ends its prefetch. New accepted proposals retire only exact previously captured refresh presentation values; older cancellation cannot acknowledge the latest token. Explicit acceptance of a retained media review uses the same exact-known supersession rule. A [reproduced stale-prior-prompt regression](validation/media-refresh-proposal-10.90/superseded-review-supersession.json) is retained separately; the final suite verifies the correction.

## Recovery workflow

Native captured-link review now reads protocol-three retained sessions. Later preserves them. Review replacement rechecks the actually displayed receipt and current original, then invokes canonical media selection validation; it saves a proposal for the session dialog rather than applying streams. Download new file explicitly creates a confirmation-only media job, refusing silent reuse of an existing selection. Discard closes the native request and lets the browser clear its notice. All branches roll back together on save/validation failure.

Media review rows survive normal journal expiry cleanup. The browser receipt checker understands `review`, keeps its identity across extension restart and refuses automatic resubmission or premature notice clearing. Its recovery page explains that the original changed and directs the user to the retained native decision. Explicit Open UDM requests captured-link review before showing the desktop. Browser storage continues to retain only opaque identity, hashes and display labels; full requests/credentials remain protected in the native catalog.

## Controlled evidence

The proposal fixture holds real prepublication IO, verifies model responsiveness and original state, and exercises containing progress/properties/quality/removal/newer proposals, rollback/retry, sequential capture, token-only cancel and native New/Refresh/Discard decisions. It inspects final primary catalog bytes before shutdown and verifies ordinary restart.

A separate kinds fixture covers direct video, SABR video and SABR audio with retained child files, current child progress and a canonical child-session writer. Adaptive HLS is exercised by the main fixture. Generic existing-target, reservation/registry, ordinary refresh, accepted route, media receipt and append/crash regressions are separate actors. Existing process-death fixtures keep their original boundaries; the new media-proposal publication path has not gained full abrupt-termination coverage here.

Browser receipt tests cover accepted/released/uncertain/review replies in both families, retained-review restart without replay and refusal of premature clearing. Background scripts pass syntax checks. These are controlled module tests, not activated browser downloads.

The final qualification verifies production input/core/product hashes, version resources, test include closures and relinked actor objects, plus nine unchanged installed-file hashes. After the supersession correction, unchanged actor objects were reused only after their source/include pins and object timestamps/digests were checked; all actors were relinked to the final core and rerun. Tools/assets junctions avoid another FFmpeg copy. Test payloads are tiny local partials.

## Next gates

1. Extend immutable early refresh metadata, pending/rejected/review states, worker retry/cancel and native controls to protocol-three media, with exact current quality/output identity and no unaccepted Apply.
2. Qualify the new media proposal branch at abrupt publication/containing-write boundaries and across mixed old/new request cohorts.
3. Move remaining captured-link review reads/decisions onto owned workers; qualify modal/Exit behavior independently.
4. Install only at a requested milestone, activate the extension, and measure browser selection-to-dialog, foreground behavior, exact size, full stream integrity and IDM timing. Source/build tests do not close those gates.
5. Rebind the physical IO observer to current inputs before any fresh authorized recording; sequential/split total/background-writeback acceptance remains unresolved.

Reproduction: explicitly select `MediaRefreshProposalTests` and `MediaRefreshKindsTests` with `native/build.ps1 -BackendTestsOnly -BackendTestNames <names> -OmitDebugSymbols -OutputRoot <fresh-output>`, then pass each console fixture a separate fresh result directory. No installer, installation, Git publication or external browser/desktop control was performed.
