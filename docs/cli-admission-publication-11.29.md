# UDM 11.29: retain accepted command-line handoffs

Native **11.29**, Chromium and Firefox source manifests **0.74.93**. The canonical non-overwrite `cli-add` path now reconciles actual publication before accepting or undoing the offered download and its current-process presentation.

## Failure and fix

A command-line New or Ask duplicate offer can be present in the published catalog even when the save call throws afterward. Previously, the outer handler restored its old live job list and later overwrote the accepted job. An Existing command could also discard its newly added pending and Existing presentation references after the save reply failed.

The staged branch now binds the returned job's complete new record, or membership of the unchanged existing row, to a runtime catalog-publication witness. It retains accepted live membership and presentation when publication is proved, clears only its failed-reply storage error and returns the accepted job. An unpublished write follows the existing rollback. Silent, paused, ordinary confirmation and Ask duplicate statuses remain intact. Hangup is armed only after this branch returns accepted admission.

## Ownership boundaries

The canonical call continues to hold its existing model lock through mutation and saving. The new witness does not detach work or promise a faster dialog. An unchanged Existing row supplies membership proof without claiming unrelated worker progress. The runtime presentation references remain current-process state: this change does not make a new durable presentation protocol across application restarts.

Nested `cli-add` still stages under its containing catalog transaction. Automatic Replace retains its separate restart/replacement-journal path. Neither is silently migrated by wrapping the non-overwrite save. Completing those outer owners and verifying their cleanup authority remain follow-up work. The patch adds no persisted schema or browser permissions.

## Attributed reference comparison

One maintained New/Existing comparison actor links independently to qualified 11.28 and current 11.29 cores. Its actual production header dependencies are pinned and unchanged; it imports no publication-proof definitions. The CLI operation shares a real containing catalog write with an independent native duplicate-removal operation, then loses that operation's post-publication reply.

Twelve old-reference assertions reproduce lost New membership and later overwrite, plus discarded Existing presentation. Twelve current assertions retain the accepted job or presentation and return the actual saved identity. Independent removal resolution establishes that the containing snapshot really published. Both actors preserve the original metadata and saved bytes. These comparisons establish this failure mode, not installed UI or IDM timing parity.

## Validation

The new CLI suite passes **137 assertions**: sixteen pre/post publication cases across New, paused, silent, Ask duplicate and Existing statuses; live presentation references; hangup ordering; nested staging; eight process-exit/reopen cases; and a complete 32 KiB local HTTP transfer with exact final bytes and SHA-256. Admission itself makes no speculative request in that local case. The transfer is then started explicitly through the native worker path; this is not a claim about the installed command-line launch or auto-start timing.

The restart check compares the pre-publication disk catalog exactly, then permits only the established startup confirmation normalization in the fresh native load. That normalization sets `ConfirmationPending` false and restores unconfirmed rows as Paused. It is separate from accepting or losing catalog membership.

Six focused suites pass **736 assertions**, including captured review, response reservation, original-response resume, scheduled admission and batch admission. Twelve current containing-save assertions bring the current total to **748**. The twelve old-reference assertions are separate. There are **28 process-exit/reopen cases** in the current focused suites. The previous 11.28 qualification remains preserved separately; its 4,041 assertions and rendered integration are not presented as current reruns.

The first new test compile attempted private native operations directly; the fixture now uses the existing friend test-access boundary. The first restart comparison did not account for the established confirmation normalization. A captured-media regression initially lacked the media-tool junction in the new build folder; the installed helper files were then linked without copying them. The first containing-save comparison also counted the independent removal as if its live installation had already occurred; the fixture now installs that accepted native removal before comparing membership. Passing reruns use distinct fixture folders, and failed attempts are not counted as passing results.

## Build, evidence and next steps

Five native programs build at **11.29.0.0**. Transfer, DashManifest and Bridge core translation units are rebuilt; all reused objects are hash-checked. All 411 production inputs, 42 core objects, program objects, resources and six current actors are pinned. Qualified 11.28 artifacts and 91 installed files remain unchanged. Both extension manifests advance to **0.74.93**, with browser JavaScript and permissions unchanged from 0.74.92. The previous 79 form-module assertions belong to 11.11 and are not rerun here.

[Sanitized evidence](validation/cli-admission-publication-11.29/results.json). Build products and small focused fixtures are on C:. Assets and installed media tools are shared through junctions. Lossless compression of three older generated objects recovered 70.17 MiB on C:, with exact hashes and modification times preserved. This is separate from the earlier 11.28 space recovery. No installer, installation, release or manual generated-file deletion occurred.

Next migrate full batch admission with exact job/queue/settings/capture ownership and restart-journal acceptance, then synchronization and automatic-overwrite paths. Keep abandoned response-file retirement, detached Existing/Cancel final saving, installed exact-size/quality/focus behavior and paired IDM completion/background-I/O comparison as separate gates. Process termination checks do not establish physical power-loss durability.


## 11.30 batch publication follow-up

[Complete batch publication](batch-publication-11.30.md) now retains proven selection, related originals, queue and changed preferences/receipts after lost replies. The separate repeated-Replace probe exposes incomplete restart-chain retirement; this and synchronization/automatic-overwrite ownership remain open.


## 11.32 duplicate and CLI ownership follow-up

[Canonical duplicate publication](duplicate-save-publication-11.32.md) now reconciles unfinished/completed Replace, Numbered, removed-candidate absence, capture presentation and remembered policy. CLI Replace-policy offers use batch admission and preserve accepted backend work across separate final-confirmation failure. Legacy raw browser/bare-offer outer saves, synchronization and detached Existing/Cancel remain open.
