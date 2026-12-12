# Raw journal fingerprints and acceptance descriptions — 11.72

Native **11.72**, Chromium/Firefox source manifests **0.75.36**. All five programs build at 11.72.0.0. **4,715 assertions pass**: 4,622 across twenty-six focused native suites, 48 native-host checks and 45 fresh-root controls. Existing process-loss/reopen coverage remains 69; this increment adds no crash cut. [Sanitized validation record](validation/restart-descriptors-11.72/results.json).

## Runtime journal change

RecoveryJournal now captures and compares the full FileIdInfo volume/file identity: a 64-bit volume value and all 128 file-ID bits. Same-object claims retain the original open snapshot and raw length; a pathname successor cannot inherit that ownership merely through identical bytes. Construction obtains size from the existing file-information result, and claim comparison uses the captured identities.

The new optional fingerprint records exactly Schema, Volume, FileId, Bytes and Sha256. It describes captured data, not creation or cleanup authority. SHA-256 is calculated only when requested, from the already-read string and any original UTF-8 BOM prefix. No current legacy cleanup path requests these hashes automatically.

A requested fingerprint can survive text discard and transfer to a same-object claim. Without a prior fingerprint, discarded text cannot be silently reread or invented. An available empty body remains distinct from discarded text. Cancellation leaves the pinned original available for retry; a cached call still checks cancellation. Cache copying occurs before the source body is consumed, preserving retryability if that small allocation fails.

Fingerprint data remains historical description of held captured bytes. Ordinary handle write exclusion is the supported snapshot assumption; it is not a general filesystem/security boundary, creator proof or namespace-history proof.

## Prototype data contract

RestartAcceptanceDescriptor.hpp is compiled and exercised through its test actor. It is **not an enabled application filesystem protocol**. Catalog formats remain 1–4, normal roots remain classic format one, and the existing opt-in creator still produces format four. The actual Manager refuses the format-five fixture before forensic/catalog changes.

The preparation description contains exactly Schema, Kind, RootOrigin, Job, Attempt, Source, Chain, Decision, Acceptance, Stage and Final. The immutable payload contains the shared proof fields and its own Kind, but excludes its own Acceptance fingerprint and stage/final location. The preparation description records the separately observed acceptance object fingerprint. This avoids a recursive self-hash.

The raw description/payload bound is 64 KiB with bounded nesting and strict duplicate decoded-key rejection. IDs/nonces/digests use canonical lowercase hexadecimal strings. Stage and final values are constrained basenames, not arbitrary paths. Fingerprints accept nonnegative integer sizes up to 32 MiB; source/catalog records must be nonempty, and acceptance bytes must fit 64 KiB. Full unsigned volume values remain supported.

Closed ancestry descriptions support 1–128 distinct attempts/source objects, newest first, with exact predecessor links and an empty terminal predecessor. Cycles, aliases, gaps and open/missing/retired tails refuse. A larger or retired-prefix representation is still a protocol gate; this bound does not limit current legacy recovery, which retains its existing chain behavior.

Decision contains a captured catalog fingerprint plus generation/routing digests. The types validate their shape and internal consistency. **They do not prove that those digests correspond to accepted rows or browser routing.** That requires the containing publication owner and the independent lifetime floor.

## Source summaries and captured-input matching

RestartDraftFingerprint prepares a small in-memory summary from a held, canonical, uncommitted schema-one draft. It retains job/attempt/predecessor and the raw fingerprint, without copying request or inventory bodies. A supplied live journal must still match that summary's fingerprint. The matcher can use these summaries after the raw source strings are released.

matchCapturedInputs compares the owner-provided expected origin, supplied captured catalog, acceptance object, payload common fields and complete supplied source chain. It distinguishes unavailable inputs, foreign objects, invalid/conflicting payloads and incomplete ancestry. Equal bytes in another object and mismatches in the high file-ID/volume bits refuse. A hard-link alias can describe the same object; it grants no authority over that alias name.

This is a **preparation-time observational tuple match**, not the eventual trusted anchored-reopen classifier. It requires the captured catalog object; that historical object may no longer be named after an anchor save replaces the catalog. Reopen must instead validate the durable anchor through a qualified owner/protocol. A matching context string does not independently establish physical root ownership.

## Evidence and initial correction

The new 77-assertion suite checks BOM/raw hashes against the existing file-hash implementation, cached/body-discarded/claimed fingerprints, real equal-byte replacements, hard links, cancellation/retry, full-width identity comparisons, strict descriptors/payloads, 128/129-node bounds, excessive nesting, source-summary privacy and actual future-format refusal. Matching and parsing preserve fixture bytes/timestamps.

The initial unqualified run failed at assertion 67: UINT64_MAX passed a mixed signed/unsigned JSON size comparison. Explicit integer-domain conversion before the bound check corrected that validator. The initial source, executable and failed report remain separate and are excluded from passing totals. No historical released-version counterexample is claimed for this new API.

All twenty-five prior native assertion sequences remain unchanged. Qualification verifies 435 production source pins, 42 Core objects, five product objects/input closures/resources/executables, current actor closures and the separately pinned prototype header. Previous 11.71 artifacts and 91 installed files retain their hashes.

[Fingerprint data type](../native/RecoveryFingerprint.hpp), [journal implementation](../native/RecoveryJournal.hpp), [prototype descriptions](../native/RestartAcceptanceDescriptor.hpp), [tests](../native/RestartAcceptanceDescriptorTests.cpp), and [acceptance execution plan](restart-acceptance-catalog-binding-plan-11.70.md).

## Space maintenance

LZX compression recovered approximately 141 MiB of volume space on each drive across 342 generated repository evidence files and 243 reviewed older top-level build-metadata files. Every hash, logical size and modification time was checked before/after. Binaries, source code, application data, fixtures and the active build directory were excluded from the older-metadata pass. No file was deleted.

The initial regular-compression command pass preserved data but saved no space. A verbose probe reported unsupported native compression; a separate LZX sample succeeded before the final batches. The receipt retains both outcomes rather than labeling the initial pass successful. File allocation-API savings and actual volume-free changes are reported separately.

## Next required layers

1. Bind **native-created original drafts** through their actual writer capabilities and accepted job/containing disposition. A reader fingerprint, canonical body and matching attempt are not proof that the native producer created the object. Store the original created fingerprint in the accepted row/intent rather than selecting whichever file later occupies the name.
2. Define the final immutable source envelope/root binding and larger/retired ancestry representation. The current source-summary prototype handles schema-one originals only; no schema-two source producer is enabled.
3. Create/flush a new immutable acceptance payload through the original writer, prepare the exact root/catalog outcome using the 11.71 witness, then publish without replacement and retain the created object across reader transition.
4. Add durable retention/resolved dispositions and an anchored-reopen classifier that does not need the replaced historical catalog object. Qualify lost replies, partial prefixes and ordered source/acceptance retirement before new-format activation.
5. Migrate the sixteen caller-family adoption/publication fences before moving destructive IO off the model lock, then install and compare actual UI/finishing/background work with IDM.

No installer, installation, browser reload, full backend suite, physical UI result or paired IDM performance improvement is claimed. Extension runtime code/permissions are unchanged. No commit or push occurred.
