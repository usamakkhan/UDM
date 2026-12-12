# Previously committed restart inventory binding — 11.62

Native UDM **11.62**, Chromium/Firefox source manifests **0.75.26**. Require a same-object exclusive journal claim before inventory cleanup for receipts already committed when opened. Missing, replaced or busy receipts defer before inventory deletion; successful cleanup retires the claimed receipt through its handle. **3597 assertions in eleven focused native suites** pass, with **17 process-loss/reopen cases**. A frozen 11.61 reference reproduces four inventory-loss cases with eight failures in 36 separate assertions. All five programs build at 11.62.0.0; previous artifacts and 91 installed files remain unchanged. No installer or installation; browser runtime code and permissions are unchanged.

## Confirmed inventory authority gap

11.61 retained parsed receipt snapshots but used same-object claims only for rejected-receipt retirement. For an already committed receipt, the inventory branch still acted on its parsed list and removed the receipt pathname later. If the receipt was renamed away, replaced with a different file, or held by a reader refusing deletion sharing, cleanup could delete inventoried old files without first acquiring current receipt authority. An identical-content replacement was still a different file object.

A frozen native executable linked unchanged 11.61 Core objects/resource and created six isolated tiny-file cases. Four cases lost inventoried bytes prematurely: foreign-content replacement, identical-content replacement, missing receipt and held-reader refusal. The 36-check reference contains eight failures. Ordinary retirement and current live-input protection are passing controls. The source snapshot, executable hash and dependency pins are bound in the evidence record; no user downloads were used.

## Runtime change

Each canonical entry records whether its Committed marker was newly written in this pass. For an entry already committed when opened, recovery must claim its retained inspected snapshot before entering parts ownership and inventory cleanup. The claim verifies original volume/file identity and raw length, then excludes normal concurrent byte writers and namespace replacement through its sharing mode. If opening or identity validation fails, no inventory file is retired for that entry.

The claim stays alive through current input protections, identity/size/time inventory checks, file disposition, optional empty-folder removal and receipt retirement. Once all declared rights are settled, the receipt retires through the same handle, rather than fs::remove on its pathname. Retained/busy inventory leaves the receipt available; all claims/snapshots close before canonical recovery returns. No user callback was introduced between current input capture and this accepted claim, so the existing locked input-view lifetime remains unchanged.

The preexisting ancestry mask, all-markers-before-retirement ordering, saved provenance and live-file protections remain in place. No new durable schema or catalog-format change is introduced.

## Verification

RestartCommittedReceiptTests passes **36 assertions** across foreign rename, identical-content replacement, missing receipt, held reader, ordinary cleanup and a current live MediaFolder reference. The four unclaimable/replaced cases preserve every inventoried byte before retry. Receipt disposition, handle release and exact disk/live catalog equality are checked. After restoring the actual original receipt or ending the live reference, a fresh pass converges while preserving foreign records and unrecorded neighboring files.

All ten focused suites from 11.61 rerun with their exact previous assertion sequences: rejected receipts, ancestry, repeated chains, restart ownership, live-input protection, input images, maintenance discovery, guard inspection, shared recovery journals and shared discovery. Current total: **3597 assertions**, eleven native suites, **17 process-loss/reopen cases**. Frozen-reference failures are separate. [Sanitized validation record](validation/restart-committed-11.62/results.json).

Five production programs have version 11.62.0.0. All 429 production source pins, 42 Core objects, five product objects and the resource verify. Prior 11.61 artifacts and 91 installed files retain their hashes. Tools/assets are shared by junction, without copying FFmpeg. No setup, installation, browser reload or manual deletion was performed.

## Mandatory next boundary: freshly written markers

The current claim cannot bind a freshly written marker: atomicText replaces the old receipt file object, so its pre-write snapshot is no longer the published object. The markedThisPass branch therefore remains explicitly on the existing locked legacy path. This increment does not claim that fresh markers, their inventory cleanup or their final pathname removal have complete namespace authority.

Next implement a real writer-to-reader binding for the exact published marker object. Do not rebase authority merely because a reread has the same JSON or length, and do not silently add a maintenance delay as a substitute for that binding. Account separately for a foreign replacement before marker publication and after it, partial marker prefixes, writer interruption and process reopen. Any new durable staging/disposition protocol must have root/older-writer compatibility and process-loss recovery before being enabled.

The [detachment plan](restart-recovery-detachment-plan-11.55.md) still requires complete immutable receipt/ancestry bindings, containing acceptance/restoration lifetime, native input-adoption fences, filesystem ancestry and cross-process/root gates. A same-object file claim is not proof of every ancestor link or of the creation history of an external hard-link name. Other nested callers and destructive IO remain locked.

The entire backend, prior 32-suite/hidden MainWindow set, installed browser/UI, cross-volume and paired IDM finishing tests were not rerun. No measured finishing-time or full-parity claim follows from this safety fix.
