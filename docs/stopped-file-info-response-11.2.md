# Stopped File Info response preparation — 11.2

December 9, 2026. Native **11.2**, Chromium and Firefox source manifests **0.74.66**. All five native programs build with resource tuple 11.2.0.0 and display version 11.2. This is a development candidate; no installer, installation, extension activation or release is included.

## Problem and implementation

The [11.1 selected-Resume work](original-response-resume-11.1.md) left stopped File Info Start synchronous under the catalog lock. This matters for interrupted browser-captured responses: a command worker alone does not make the catalog available while it hashes, copies, verifies and flushes the retained prefix.

FileInfoDecisionTask now opts its owned worker into the existing preparation context. finishStoppedFileInfo consumes that context before recovery. Direct and nested callers retain their canonical synchronous path; no recursive mutex depth is guessed or released. The task owns its phase observer, rather than retaining a borrowed UI callback after the command ends.

For an interrupted response, Start prevalidates its configuration, folder-memory choice and optional login using private job/settings copies. It snapshots the whole stopped record and session limit. PublicationOwnership reserves the job, original destination, proposed destination and canonical continuation part. An active cancellation token connects the existing durable Pause operation to preparation and retains manager shutdown lifetime.

The command then releases the catalog for the shared durable-seed helper's body hash, copy, verification and flush operations. These have cancellation checkpoints; an in-progress Windows flush itself is not forcibly interrupted. It neither applies the draft nor swaps queue/settings state while unlocked.

On return, it reacquires the catalog and releases its runtime owners before allocating comparisons. Pause/shutdown prevents a late Start; an accepted Pause is acknowledged as Paused. Changes to the stopped job, session limit, membership or catalog root reject the old draft. Failure retains the original body/receipt and any verified reusable seed.

The final transaction recomputes configuration and settings from current state. It rechecks queues, categories and destination conflicts; applies folder history and login to current settings; and overlays only the verified seed fields. Existing queue adoption and rollback preserve the full draft/settings transaction. A competing settings writer is not undone by restoring a pre-preparation settings snapshot. An explicit shutdown check also rejects a close racing between recovery and the final model acquisition.

Download Later and complete Ready/Publishing responses retain their existing paths. The global File Info decision guard remains held until the UI acknowledges the result. This change frees the catalog during bulk prefix work; it does not remove receipt reconciliation, configuration filesystem checks or final durable catalog IO from the model lease.

## Qualification and reproduction

**776 focused native assertions pass:** 80 new stopped-response File Info checks, 82 selected-Resume recovery checks, 13 ordinary File Info decisions, 43 prefetch decisions and 558 catalog-recovery checks. Eight browser receipt cases and build-script parsing pass. All 396 production input pins, 42 core objects, five focused actors and five product hashes/resources were verified; five previous products and all 91 installed-file pins remain unchanged. The two browser source manifests differ from 0.74.65 only in version.

[Sanitized qualification](validation/stopped-file-info-response-11.2/results.json) records focused preparation and actual command-worker tests, existing selected-Resume recovery, ordinary File Info decisions, prefetch decisions and publication/catalog recovery. Fixtures use owned catalogs and an isolated HTTP origin; no user catalog or installed download is operated.

New checks cover independent model access at an actual held copy checkpoint, private drafts/settings, all reserved paths, conflicting downloads, newer settings/history, every preparation failure phase, retry, newer notes/session limits, Pause, real catalog sharing failure, a destination appearing during preparation, protected remembered login, complete local response saving, queue removal, shutdown joining, Download Later, nested callers and actual task acknowledgement. The real File Info task resumes an authenticated captured prefix, publishes the complete payload, checks its SHA-256 and requires one accepted overlap continuation with no authentication challenge or extra probe.

Build with native/build.ps1, an absolute OutputRoot, -BackendTestsOnly -OmitDebugSymbols and BackendTestNames StoppedFileInfoResponseTests. The registered case takes a fresh private directory. The development build links shared assets/tools; it does not copy FFmpeg.

## Remaining parity work

Actual native File Info paint/Close/foreground behavior and installed browser integration remain separate gates. So do abrupt process/storage loss during this specific edit/seed transaction, remaining direct/manual/nested original-response callers, automatic replacement and protocol-one handoff. No paired IDM timing or complete background-writeback acceptance is implied. Preserve the [ordered parity plan](parity-current-10.69.md), including full total/finishing/background IO and exact-size quality/container checks.
