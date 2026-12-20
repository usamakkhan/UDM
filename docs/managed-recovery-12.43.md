# Prepared media output migration in UDM 12.43

Recovery Center and the automation command can copy an eligible paused browser media job that has a prepared MP4 or M4A output. UDM verifies the saved stream selection, recorded size and SHA-256, then puts an independent copy in the new profile's `prepared` folder. A changed digest stops migration before the destination is published.

The new receipt points to the private copy. Publishing it to the final destination leaves the original prepared file intact. Both histories still point at the same final download location, so use one profile to finish a job. Live recordings and permanent profile switching remain outside this workflow.

## Qualification

The [clean build](https://github.com/usamakkhan/UDM/actions/runs/50461434983) at commit `3560ae13` passed 2,654 checks in 29 suites. [Verification](validation/managed-recovery-12.43/results.json) covered five executables and 1,383 source inputs. The [backend run](https://github.com/usamakkhan/UDM/actions/runs/50461434512) passed all [315 registered cases](validation/managed-recovery-12.43/backend.json), and all [88 browser tests](validation/managed-recovery-12.43/javascript.json) passed.

FreshCatalogRootTests passed 142 focused assertions, including publication of the copied prepared output and preservation of the original. Clean desktop binaries passed [startup](validation/managed-recovery-12.43/first-launch.json), [ordinary migration](validation/managed-recovery-12.43/migration.json), [mixed partial storage](validation/managed-recovery-12.43/mixed.json), [both part layouts](validation/managed-recovery-12.43/partial.json) and [interrupted recovery](validation/managed-recovery-12.43/desktop.json). These checks used disposable profiles. A real browser media download and the visual Recovery Center dialog remain unverified. Installed files were unchanged.
