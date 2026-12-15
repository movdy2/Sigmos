# Overnight work handoff — 14 December 2026

## Result

All twelve items in the December improvement list are implemented. `docs/ROADMAP.md` now lists
only unfinished work; completed implementation and verification details are retained here. The
remaining content task needs the actual lecture notes; nothing was invented to fill that gap.
Implementation commit `85613cdbad38102901794bdbf3f20abd06e16a63` was pushed to
the current working branch for normal GitHub CI. No release, tag or merge was performed.
Earlier sections below describe local validation before that push; the GitHub follow-up supersedes
their pending-CI status.

### Main changes

- Explicit textbook (22) and revision-only (6) formula sets, with all 28 still available to the
  solver/database. The already-linked correlation coefficient remains in the textbook set.
- One generated cheat sheet, CLI regeneration, drift prevention and numerical regression cases.
- Extracted formula-sheet dialog, atomic UTF-8 saving, English/Arabic headless checks and LTR
  document direction in an RTL interface.
- Smaller shell source: dialogs and smoke/screenshot checks now have separate translation units.
- Distinct checked navigation icons with rendered-glyph and contrast checks.
- Reversible Arabic category headings with stable filtering IDs; GUI smoke exercises every
  category in both languages.
- Changelog-derived release notes with exact-version validation and tests.
- Core/data/UI coverage, including the real About dialog and screenshot paths.
- Download verification instructions, portable AppImage checksum sidecars, generated-version
  parsing, installed notices/font licenses, runtime design-asset checks and exact CSV assertions.
- Documentation separating the standalone course presentation from the application.

## Verification completed

| Check | Result |
| --- | --- |
| Release-mode native GUI build | Passed with locally built Qt 6.4.3 + Qt SVG |
| Core-only C++/Lua and packaging suite | 31 tests passed |
| GUI-enabled C++/Lua/functional/packaging suite, excluding the two stored-golden comparisons | 34 tests passed in Release and coverage builds |
| AddressSanitizer + UndefinedBehaviorSanitizer core-only build | All 31 tests passed, with leak detection enabled |
| Formula-sheet check | English/Arabic document, direction, UTF-8 save/read, invalid destination passed |
| Navigation, Arabic category filtering, About dialog, replay and accessibility smoke | Passed |
| Design forms and decoding their painted resources | Passed |
| Fresh screenshots compared against themselves | All 12 page views and 7 design screens passed |
| Current UI compared against the original base commit rendered with the same local Qt/fonts | All 12 page views and 7 design screens passed at the existing tolerance |
| Production coverage (`src/core`, `src/data`, `src/ui`) | 74.4% lines (6,646 / 8,937), 80.8% functions, 39.9% branches |
| Debian package layout, including notices | Passed `packaging/check-deb.sh` |
| Debian download-style sidecar verification | Passed `sha256sum -c` from the package directory |
| Repeatable AppImage assembly regression (`packaging_appimage`) | Generated VERSION, installed notices, portable checksum, paths with spaces, caller-independent assets, argument forwarding, output preservation, zero/multiple outputs and failing deployment passed; CMake installation and linuxdeploy are mocked |
| Workflow YAML/Bash syntax and `git diff --check` | Passed |

### Important qualification: stored screenshot goldens

The complete local GUI ctest run reports **34/36 passing**: `gui_screenshots` and
`gui_design_screenshots` differ from the committed distribution-Qt baselines under this custom
Qt/font build. The original, unmodified base commit also fails the stored page goldens in this
same environment. The source-before/source-after comparisons using the same renderer pass, as do
the fresh-set comparisons. The committed PNGs, comparison thresholds and CI golden tests were
**not changed or weakened**. Run the normal distribution-Qt CI before merging; review any genuine
visual differences there rather than replacing its baselines with this sandbox's output.

Qt was not preinstalled in this sandbox, so a minimal Qt/Qt SVG was built in ignored local build
folders for validation. The local Debian package is a layout/checksum test artifact, not a
portable release candidate. Windows deployment and real linuxdeploy/AppImage execution still
need their normal CI runners. The workflow changes have been syntax-checked locally, not run on
GitHub. No downloads have been published.

## Continuation — packaging and release hardening

A follow-up review fixed additional release-path issues without publishing or pushing anything:

- `packaging/test-appimage.sh` is now a Linux ctest check, so the assembly contract is no longer
  tested only by disposable fixtures. It does not require Qt or a linuxdeploy download.
- AppImage assembly supplies uppercase `VERSION`, resolves source assets independently of the
  caller's directory, deploys into a private temporary output directory, and requires exactly one
  newly produced image. Failed/empty/ambiguous deployment cannot reuse a stale image. Unrelated
  AppImages/checksums and the last successful artifact are preserved; the diagnostic AppDir stays.
- Release preflight checks configured-version syntax, exact tag/version equality and matching
  changelog notes before any package builds start. The actual workflow step was exercised locally:
  matching tag and manual branch accepted; mismatched and prerelease tags rejected as intended.
- Both Qt 6.5 jobs compare fresh page **and design** screenshots with their own renderer, not
  distribution-Qt design goldens. The normal distribution-Qt job still checks both stored golden
  sets; no PNG or tolerance changed.
- The release workflow checks Debian/AppImage sidecars and runs the formula-sheet check on
  packaged executables. It also runs Windows ctest, checks qsvg inside the deployed folder (not
  just anywhere in the checkout), and smoke-tests the extracted Windows ZIP and Debian package.
- Windows packaging reads the generated version header too. Release workflow contents access is
  read-only except for the publishing job. Pipeline failures cannot be hidden by `tee` in the
  Debian-layout or AppImage-assembly steps. The baseline-capture workflow installs the SVG runtime.

Workflow YAML, dependency references and Linux Bash blocks passed syntax checks. Windows and real
AppImage execution still need CI; these workflow changes have not been run on GitHub.

## Another five tasks — completed without human input

1. **CSV quoting and logical records** — `CsvData.cpp` now detects delimiters outside quoted
   punctuation, supports multiline/CRLF records and doubled quotes, and treats comments/blank
   lines inside a quoted field as data. Broken quoting rejects the whole import with the starting
   physical line, also shown by the CLI. `test_csv` covers tab/semicolon ambiguity caused by quoted
   punctuation, multiline headers/values, padding and malformed records.
2. **Safer sample statistics** — scaled Neumaier-compensated means and a guarded clustered-data
   correction avoid common overflow/cancellation errors. `hypot` deviations handle cases where a
   direct difference or square overflows but the final deviation is representable; `lerp` handles
   quartiles. NaN/Infinity inputs and unrepresentable deviations fail cleanly. Tests cover 1e308,
   max-double extremes, cancellation residuals, large offsets and subnormals; lab04 references
   remain unchanged. These remain floating-point calculations, not arbitrary precision.
3. **Atomic replay-payload validation** — malformed fields/escapes, raw extra equals signs and
   empty/duplicate decoded keys fail before publishing the decoded map. Correctly encoded records
   retain their format; lowercase escapes, empty values and one legacy trailing semicolon work.
   `test_session` checks unchanged output on failure and punctuation/Arabic round trips. GUI smoke
   rejects partially valid malformed payloads on all five replay-capable pages without logging.
4. **Exact Debian archive checks** — validation no longer uses regex/substring matching. Required
   entries must be exact, unique, non-empty regular files; the application must be executable.
   Archives are listed, not extracted by the checker. `packaging_deb` builds real tiny packages
   containing missing paths disguised by backups, regex lookalikes, links, directories, empty
   datasets or a non-executable binary. A rebuilt real Sigmos package passed the stronger checker,
   SHA-256 verification, extracted-binary smoke and formula-sheet checks.
5. **Changelog boundaries/examples and CLI errors** — release-note extraction respects level 1/2
   ATX boundaries and ignores headings in backtick/tilde fences or indented code. It supports
   BOM/CRLF and rejects unclosed release-note fences, bad argument counts and read failures.
   Self-tests cover the parser; `packaging_release_notes` exercises real CLI stdout/stderr and
   exit statuses, with no partial notes emitted for invalid/missing/duplicate/empty sections.

Latest validation: 31/31 core checks, 31/31 sanitizer-build checks, 34/34 functional GUI checks
excluding stored goldens, and 34/36 in the full GUI run with only the two known golden mismatches.
Fresh comparisons passed all 12 page views and 7 design screens; the current pages also still
match the original base commit rendered with the same local Qt/fonts. Production coverage is
74.4%. No compiler warnings appeared in the final build logs. No release, push or merge occurred.
The five tasks introduce no new request for human input; the pre-existing handoff below still
applies.

## GitHub CI and screenshot-review follow-up

[Build run 49391294800](https://github.com/movdy2/Sigmos/actions/runs/49391294800)
passed for implementation commit `85613cdbad38102901794bdbf3f20abd06e16a63`.
All seven jobs succeeded:

- Core: GCC, Clang, and AddressSanitizer + UndefinedBehaviorSanitizer.
- Workbench: distribution Qt/GCC, Qt 6.5 LTS, Windows/MSVC, and coverage.

The distribution-Qt job passed its tests, both stored screenshot comparisons, install-tree and
Debian-package checks, and CLI smokes. Qt 6.5 passed its fresh-render comparisons. Windows build
and tests passed; this is not verification of the deployed release ZIP. GitHub production line
coverage was **74.0% (6,521 / 8,809)**; the earlier 74.4% figure is the separate local environment.
No screenshot baseline or comparison tolerance was changed.

Visual inspection covered contact sheets of all **12 checked-in English/Arabic page references**
and **7 design references**, plus full-size page references `00_en`, `01_ar`, `04_ar` and the
StyleGuide design reference. The layouts were consistent at overview scale, with LTR math and
charts retained inside mirrored Arabic navigation. A pre-existing issue is visible in `01_ar`:
the sample-summary confidence interval is clipped at its beginning. Some reference text is small
or low contrast; passing regression comparisons does not constitute an accessibility audit.
These observations are not newly introduced regressions, and baselines were not regenerated.

**Review limit:** downloading the current run's screenshot artifacts and raw job logs failed with
EOF responses from GitHub's backing storage hosts. Thus the visual review above is of committed
references, not fresh CI images. Successful current-versus-reference automated comparisons are
confirmed by GitHub job/step metadata, not by manual inspection of downloaded artifacts.
A future visual polish pass should address the Arabic summary clipping and inspect fresh captures.

The normal build workflow has now run successfully. The separate release workflow, real
linuxdeploy/AppImage execution and deployed Windows ZIP smoke remain unrun; no release was
published. GitHub also reported a non-blocking Node 20 action-runtime deprecation warning.

## Human input / review for later

1. **Supply the actual lecture PDFs/slides or notes.** For each chapter, confirm summary,
   objectives and section statements, and provide slide/page locators for `StudyChapter::notesRef`.
   Run `test_study_content` after reconciliation. This is the only remaining open content task in
   the roadmap.
2. **Review fresh visuals before shipping.** Normal CI and real release packaging have now
   passed, including linuxdeploy/AppImage and the extracted Windows ZIP (see latest results
   below). Manual fresh-artifact review remains limited by artifact-host access; the known
   reference clipping is recorded above.
3. **Before publishing a new release**, review the Unreleased changelog entries, move them into
   the intended version section, bump the version through the repository's normal process, and
   review redistribution obligations for the exact Qt binaries/design assets shipped. The new
   `NOTICE` is attribution, not a grant of textbook rights or a substitute for legal review.
4. **For the course submission**, review team names/delegation/timing in `docs/project/SLIDES.md`.
   Those are course deliverables, not runtime application requirements.

No answer or continuation was needed while this work ran.

## Useful routine commands

On a normal machine with CMake, Ninja, Lua, Qt 6 Widgets/PrintSupport and the SVG plugin installed:

```sh
cmake --preset release
cmake --build --preset release
ctest --preset release

# Regenerate the sheet after changing either formula set:
./build/tools/sigmos_cli --formula-sheet > docs/CHEAT_SHEET.md

# Run the new document check directly (no display required):
./build/src/ui/Sigmos --check-formula-sheet

# Inspect notes without publishing anything:
lua tools/release_notes.lua v0.3.0 CHANGELOG.md
```

Local dependency downloads, build products, coverage reports, package fixtures and generated
comparison images are ignored; none are part of the source patch.

## Author-credit and packaging follow-up

Project author credit is **Omar Ali** in `AUTHORS`, README, About dialog, package metadata and
course-project material. Third-party licenses and academic references retain their original
credits. The About smoke check now requires the author line. Installation rules include
`AUTHORS` alongside `NOTICE`; the Debian archive checker requires the exact non-empty regular
file, and its real-package fixtures exercise missing-file rejection. The mocked AppImage
assembly fixture verifies the installed author file survives staging with its content intact.

Fresh validation after these changes:

- Core-only Release build: **31/31 tests passed**, including Lua guards and packaging checks.
- Core-only Debug with AddressSanitizer + UndefinedBehaviorSanitizer and leak detection:
  **31/31 tests passed**.
- Reproducible Python course simulation and `git diff --check`: passed.

Qt is not installed in the current sandbox, so the changed About dialog and actual GUI install
were not rebuilt in this follow-up. The AppImage check remains a mocked deployment contract,
not real linuxdeploy execution. The earlier CI results predate these author-credit changes.


## Real release-package validation — completed

The latest code/workflow commit `e677fe0676c5e876ed478efe08354369a3db021d` passed both:

- [Normal build CI 49534255735](https://github.com/movdy2/Sigmos/actions/runs/49534255735).
- [Build-only release validation 49534254805](https://github.com/movdy2/Sigmos/actions/runs/49534254805).

The release workflow was manually dispatched on the working branch. Version/changelog preflight,
Debian build/tests/archive checks/checksum/extracted-executable smoke, real linuxdeploy AppImage
assembly/checksum/runtime smoke, and Windows portable deployment/tests/extracted-ZIP smoke all
passed. Packaged formula-sheet checks passed. The installed Debian and staged AppImage author
files, and the author file extracted from the Windows ZIP, were checked for **Omar Ali**.
GitHub retained `sigmos-deb`, `sigmos-appimage` and `sigmos-windows` workflow artifacts.
These are validation artifacts, not a published release.

The first two release attempts exposed a Windows workflow issue: checking `$LASTEXITCODE` after
invoking the extracted GUI-subsystem executable produced an unset exit code. The extracted ZIP
check now uses `Start-Process -Wait -PassThru`, inspects the process's actual exit code and captures
stdout/stderr. Failure details are emitted as GitHub annotations so an inaccessible raw-log host
cannot hide the diagnostic. The corrected run passed both extracted executable modes.

This supersedes earlier statements that real release packaging and the changed About dialog had
not been built. Manual inspection of fresh screenshot artifacts remains limited as noted above;
no new visual-perfectness or accessibility claim is made. No release, tag or merge was created.
