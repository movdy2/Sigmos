# Remaining work

Ordered by what breaks first. Every item names the file it lives in and the check that proves it
is done, so nothing here depends on memory. References: Walpole, Myers, Myers & Ye,
*Probability & Statistics for Engineers & Scientists*, 9th ed. (Pearson, 2012) — `Walpole 9e`;
Montgomery & Runger, *Applied Statistics and Probability for Engineers*, 6th ed. (Wiley, 2013) —
`M&R 6e`.

## P0 — correctness, and the request still open

- [x] **The design export is converted, not copied.** The export arrived with 108 files that were
      duplicates of repository files; those were deleted, the seven screens were converted into the
      Qt Designer forms in `src/ui/design/`, and the export itself is gone — its pictures now live in
      `assets/design`, its fonts in `assets/fonts`, bundled by `assets/design.qrc`. The forms build
      through AUTOUIC, show up in Help → Design preview…, and `ctest -R gui_design_forms` builds all
      seven offscreen. See `docs/DESIGN.md`.
- [x] **SQLite for the data and the course content.** `src/data/Database` keeps the session and the
      catalogue in one file; the hub renders the stored catalogue and the window persists the
      session on every change. Covered by `tests/test_database`.
- [ ] **Reconcile the chapter text with the lecture notes.** The catalogue in
      `src/core/StudyContent.cpp` is written from the two textbooks because the notes never
      arrived. When they do, replace the summary, objectives and section statements chapter by
      chapter; keep one statement per line. Done when `test_study_content` still passes and a
      section can be traced to a slide or a page.
- [x] **`SOLVE →` on every chapter formula.** `StudyFormula::formulaId` is carried by the content
      but `StudyHubPage::showChapter` ignores it, so a formula block is dead text. Add the button,
      a `selectFormula(id)` helper on the page and a jump to the solver tab. Done when a chapter
      formula reaches its solver in one click and `test_study_content` fails if a block carries an
      id that the page cannot select. Implemented: the row carries the button and
      `selectFormula()` opens the solver on that entry.
- [x] **Plain-text About dialog.** `MainWindow::showAbout` passes `<b>`/`<br>` rich text to
      `QMessageBox::about`, which the no-HTML rule forbids. Build the panel with plain labels
      (`Qt::PlainText`), and add the two references and the `kVersion` / `kBuildCommit` line.
      Done when `grep -n "<" src/ui/MainWindow.cpp` finds no markup in the dialog and the
      references are on screen. Implemented: plain text, both books cited.
- [x] **Formula sheet completeness.** `src/core/FormulaSheet.cpp` held 12 formulas for 11
      chapters; some chapter formulas had no solver form at all. It now holds 25: the mean, the
      addition rule, conditional probability, total probability, Bayes, the CDF interval, the
      variance identity, the variance of the mean, the least-squares line and the correlation
      coefficient were added with every symbol they can be solved for. The blocks that cannot be
      solved carry `StudyFormula::displayOnly` with the reason (a definition, a density, a
      factorial or a normal CDF the calculator has no function for), the chapter row prints that
      reason with a REFERENCE chip instead of a dead SOLVE button, and `test_study_content` fails
      unless every block is exactly one of the two.
- [x] **Bibliography in `docs/FORMULAS.md`.** The sheet cites no source today. Add the two
      references and the chapter each formula comes from (`Walpole 9e, §9.5`), the same way
      `docs/ARCHITECTURE.md` already does for the content.

## P1 — the course topics not computed yet

- [x] **Two-sample inference** (`Walpole 9e` ch. 10): pooled and Welch variances, paired samples,
      the t statistic, CI and decision — `src/core/Inference`, `--two-sample` / `--welch` /
      `--paired` on the CLI, `tests/test_inference`.
- [x] **Two-sample, chi-square and regression in the interface.** `src/ui/AnalysisPage` runs all
      three from one form with a mode selector, a shared readout and a Markdown export; the page is
      nav index 2, and the sidebar, the View menu and Ctrl+1…Ctrl+6 follow the new order.
- [x] **Goodness-of-fit and independence** (ch. 10): chi-square with expected counts, residuals,
      degrees of freedom, p-value and rejection — `chiSquareGoodnessOfFit`,
      `chiSquareIndependence`, `--gof` on the CLI.
- [x] **One-way ANOVA and the F distribution** (ch. 10): between/within sums of squares, mean
      squares, F, p and critical value, with `fCdf`/`fQuantile` behind them and reference values in
      `tests/test_inference`. The page runs it from the chi-square family of the model selector.
- [x] **Regression and correlation** (ch. 11): least-squares line, `r`, `r²`, slope standard
      error, slope test and interval, prediction — `src/core/Inference`, `--regression` on the CLI
      and the regression mode of the Analysis page.
- [x] **A residuals table** for the regression mode: the fitted values and the deviations, so the
      assumptions can be checked on screen rather than in a spreadsheet. `RegressionResult` carries
      `ResidualRow{x, y, fitted, residual}` for every point; the Analysis page prints them in a
      monospaced panel under the readout and in the Markdown export, and `test_inference` checks the
      rows against SciPy plus the two properties (sum zero, `s` = root mean square).
- [x] **Continuous distributions beyond the normal** (ch. 6): exponential, uniform, gamma,
      chi-square, t and F with pdf, cdf and quantile. `src/core/Distributions` carries nine kinds
      behind `isDiscrete`, `distributionQuantile` and per-kind `distributionStats`; the Probability
      Lab selector has nine entries and six new parameter pages, and `sigmos_cli` takes
      `--df/--df2/--shape/--a/--b`. Reference values from SciPy in `tests/test_distributions`
      (`testContinuousKinds`, `testContinuousValidation`).
- [x] **Sampling distributions** (ch. 8): chi-square and F tables, and t against normal at small
      `n`, so the CLT card has a companion for the cases where the CLT does not apply.
      `src/core/Sampling` builds the table from the engine's own quantiles (t at 1 - a/2 beside z,
      chi-square and F at 1 - a), the Study Hub gained a *Tables* tab that renders it at any alpha
      for df = 1..60, and `sigmos_cli --tables` prints the same table as Markdown.
      `tests/test_sampling` checks it against the printed tables of the book.
- [x] **Estimation extras** (ch. 9): one-sided intervals, a proportion interval and the sample size
      for a proportion — the sheet only sized a mean. `src/core/Estimation` holds
      `meanInterval` (z or t), `proportionInterval` with `IntervalSide`, `sampleSizeForMean`,
      `sampleSizeForProportion` and the conservative p = 1/2 case; the CLI takes
      `--proportion/--trials`, `--interval mean`, `--size mean|proportion`, `--one-sided` and
      `--margin`; the Analysis page runs the same four from its Estimation mode.
      `tests/test_estimation` checks SciPy reference values.

## P2 — product

- [x] **Three artefacts per release.** `release.yml` builds a Debian package, an AppImage
      (`packaging/build-appimage.sh`, linuxdeploy's Qt plugin collects the libraries) and a portable
      Windows folder (MSVC, `windeployqt`, zipped), starts each one with `--smoke`, and a final job
      publishes them once all three succeeded. `build.yml` checks the Windows build on every push.
      v0.2.0 is the first release to carry all three.
- [x] **The packaged build finds its own data.** `ui::dataDirectory()` prefers `data/` beside the
      executable over the compiler's source path, the desktop entry names the binary that is
      installed, and `--smoke` fails with the path it looked in when the folder is missing.

- [x] **Preferences, and a copy before every migration.** Schema v4 adds a `settings` table;
      `Database::setting`/`setSetting` read and write it, the window restores the page and the
      geometry it closed on (`MainWindow::restoreUiState`/`saveUiState`) and writes them back in
      `closeEvent`. Before an older file is upgraded, `open()` copies it to `<name>.v<old>.bak` and
      `migrationBackup()` says where it went. `test_database` covers the round-trip, a real v3→v4
      upgrade that keeps its runs, and the copy itself.

- [x] **Workbook export.** `src/core/XlsWriter` writes a real `.xlsx`: a stored ZIP with the five
      package parts, inline strings, numbers as numbers and one bold cell format, no third-party
      library. `Report::sessionWorkbook` lays out three sheets — the activity log (id as a number,
      `yes`/`no` for validity), a key/value summary and the report line by line — and the Session
      page exports it from **LOG .XLSX**. `test_xls` checks the container (central directory count,
      every part well-formed by name), the cell types, the XML escaping, the sheet-name rules and
      both refusals (no sheets, unwritable path).

- [x] **The solver shows its working.** `SolveResult` carries `steps` (the formula, the same
      formula with the numbers in, the answer) and a `check`: the answer is put back through
      another form of the same relation and has to reproduce the value the student typed, to the
      0.01% the round numbers on screen justify. The panel prints the four lines and ends with
      `✓ s = 9.65216` (or `✗` with both values, which would mean the catalogue's algebra disagrees
      with itself). `test_formulas` solves every form of all 22 formulas and fails on a `✗`, and
      `--smoke` asserts the panel really shows four lines with a tick.

- [x] **Arabic interface and RTL.** `src/core/Localization` (289 strings, bidirectional) plus
      `src/ui/I18n`, switched from Help ▸ العربية, persisted in `QSettings`, mirrored layout with
      inputs and canvases left-to-right. `tools/check_translations.lua` keeps the table honest.
      Textbook content stays in the language of the book by design.
- [x] **Print or export a chapter.** `Report::chapterMarkdown` writes the reference, the
      objectives, one statement per line and every formula with its condition (and the reason a
      reference row cannot be solved); `Report::chapterPlainText` is the same sheet without the
      Markdown markers, which `printPlainText` draws through `QPainter`/`QPrinter` — still no HTML.
      The Study Hub chapter panel gained **SHEET .MD** and **PRINT / PDF**, and `sigmos_cli
      --chapter <n>` prints the sheet. `test_study_content` checks the sheet against the chapter.
- [x] **Keyboard and accessibility pass.** The three painted canvases now carry an accessible name
      and a description that follows their data (`ProbabilityChart` reports the curve range, peak
      and marker, or the stem range and the highlighted mass; `DistributionChart` reports the
      statistic and the axis; `LatexPreview` reports the formula), Ctrl+F reaches the hub search
      from any page and Ctrl+Shift+E exports the active page, and `--smoke` asserts that every
      canvas has both strings so the check runs in CI. Tab order follows the Designer forms.
- [x] **Export the activity log.** `Report::runsCsv` writes one RFC 4180 row per saved run (id,
      area, input, result, valid), the Session page exports it from **LOG .CSV**, and
      `test_session` checks the header, both booleans and the quoting of a comma and a quote.
- [x] **Reload a run into its page.** Every page that records a run also records the inputs
      that produced it, as a `key=value;` payload on `RunRecord` (`runs.payload`, schema v3, with
      `%`, `;` and `=` escaped). The Study Hub activity list hands the payload to
      `MainWindow::runRecallRequested`, which reopens the page, refills the form and recalculates:
      the hypothesis page stores its one-sample inputs by name, the Probability Lab its
      distribution and query point, Analysis the whole form (`captureForm`/`restoreForm` in
      `UiSupport.h`, plus the model row), the calculator its expression and the formula solver its
      formula id, unknown and every value typed. A replay is not logged a second time. Done when
      `--smoke` replays one run per page, refuses a payload that belongs elsewhere, and the run
      count is unchanged afterwards.

## P3 — engineering

- [x] **Compiler warnings are annotated.** `tools/annotate_warnings.lua` reads the build log and
      turns every distinct warning into a GitHub annotation pointing at its file and line, because a
      warning nobody reads is a warning nobody fixes. It has a `--self-test` that `ctest` runs
      (`lua_annotation_tool`), and both Qt jobs run it after the build, pass or fail.
- [x] **Arabic glossary, enforced.** `docs/ARABIC_GLOSSARY.md` fixes the term for each recurring
      concept and the spellings that were retired; `check_translations.lua` now fails when a label
      that is exactly a glossary term carries a different Arabic, when a retired spelling appears
      anywhere in the catalogue, or when a term the file claims is used by no label at all. It
      found and fixed six real inconsistencies on the first run (`مربع كاي`, `العينة` twice,
      `عينتان`, and the χ² label).
- [x] **Golden screenshots.** `Sigmos --screenshots <dir>` writes one PNG per page in English and in
      Arabic at a fixed 1360×860, and `--check-screenshots <dir>` re-renders the same screens and
      compares them (per-channel tolerance 12, at most 0.05% of the pixels may move, and the failure
      names the rectangle and the first pixels that moved). The twelve baselines live in
      `tests/screenshots/baseline`; `tests/CMakeLists.txt` registers `gui_screenshots` on Linux, which
      is where they were rendered.
      **How they were rendered:** the Qt 6 workbench job renders them the first time the folder is
      missing, checks the renderer against itself and commits them (`build.yml`); a bot push starts no
      run, so a following human commit asks for the comparison. `screenshots.yml` does the same on
      demand.
      **What the first baselines caught:** the sidebar read "Notes calculator" and "Session export"
      (a lone `&` is a mnemonic marker in a button), and the chapter placeholder was painted behind an
      open chapter because it lived in the layout the chapter text is rebuilt in. Both are fixed and
      guarded by `--smoke`.
      **What a comparison needs to be stable:** the clock (`SIGMOS_TIMESTAMP`), the data store (the
      screenshot modes render from their own empty directory) and the build label
      (`SIGMOS_BUILD_COMMIT`, covered by `test_session`). The Qt 6.5 job renders and compares against
      itself instead: another rasteriser moves glyph edges, which is not a defect.
- [x] **Citations are checked.** `tools/check_citations.lua` (ctest `lua_citation_guard`) reads the
      eleven `chapter.reference` lines in `src/core/StudyContent.cpp` and fails unless every chapter
      has one, it names a book the bibliography in `docs/FORMULAS.md` introduces, and it carries a
      `ch. <n>` or `§<n>` locator — so a new chapter cannot arrive uncited.
- [x] **Headless GUI smoke test.** `Sigmos --smoke` sets `QT_QPA_PLATFORM=offscreen`, constructs
      the window, visits all six pages, runs each page's reset (so the forms actually compute) and
      switches the interface to Arabic and back, then exits 0. `ctest` registers it as `gui_smoke`
      whenever the GUI is part of the build, with `XDG_DATA_HOME` and `XDG_CONFIG_HOME` pointed at
      the build tree, so CI checks the interface itself and not just the compiler.
- [x] **CI matrix.** Three jobs: the Qt workbench on GCC, a `compilers` matrix that builds the
      core-only tree with GCC and Clang, and a `sanitizers` job that runs the same tests under
      AddressSanitizer and UndefinedBehaviorSanitizer (`-fno-sanitize-recover=all`, leak detection
      on). The core is clean under both locally as well.
- [x] **Qt version axis.** A `workbench (Qt 6.5 LTS)` job installs Qt 6.5.3 next to the
      distribution Qt and builds, tests and smoke-tests the same tree against it, so an API newer
      than the LTS line fails on the pull request instead of on a course machine.
- [x] **Packaging, first stage.** `GNUInstallDirs` install rules for the binary, the stylesheet,
      the `data/` folder, `packaging/sigmos.desktop` and `assets/icons/sigmos.svg` (also compiled into
      the resource bundle and used as the window icon); CI installs into `$PWD/stage` and asserts
      every file lands.
- [x] **Packaging, second stage.** `cpack -G DEB` builds `sigmos_<version>_<arch>.deb` from the
      install rules already in place (section `education`, `Depends:` on glibc, libstdc++ and the
      Qt 6 widgets, PrintSupport and SVG packages, a SHA256 file next to the package). `.github/workflows/release.yml` builds
      it on a `v*` tag, unpacks the package with `dpkg-deb --contents` and fails unless the binary,
      `bin/data`, the desktop entry, the icon and the stylesheet are all inside, then attaches the
      `.deb` and its checksum to the GitHub release; a manual run keeps it as an artifact.
- [x] **Coverage.** The `core (coverage)` job rebuilds the core-only tree with `--coverage`,
      runs the same `ctest` suite through `gcovr` filtered to `src/core`, writes the line summary
      to `$GITHUB_STEP_SUMMARY` (it sits on the run page, so a pull request shows what its tests
      reached) and keeps `coverage.txt` / `coverage.xml` as artifacts.

## P4 — the design, after the conversion

- [x] **The palette follows the style guide.** The guide names seven colours and the window used six
      of them: its LCD surface was `#28333b` where the design says `#20333b`. `assets/styles/sigmos.qss`
      now says `#20333b` everywhere, the twelve page baselines were re-rendered once to match, and
      `docs/ARCHITECTURE.md` lists the seven as tokens that are not allowed to drift, with the shades
      derived from them.
- [x] **The design screens have pixel baselines.** `Sigmos --screenshots` writes `design_<root>.png`
      for the seven forms and `--check-design-screenshots` compares them with
      `tests/screenshots/design` at the pages' tolerance (12 per channel, ≤ 0.05 % moved); ctest
      `gui_design_screenshots` runs it when the folder exists, and the Linux job bootstraps the
      folder once. The comparison itself lives in `src/ui/UiSupport.h`, so pages and screens are
      measured with the same eye.
- [x] **`docs/ARCHITECTURE.md` describes the resources.** The file jumped from the pages to the course
      content and never said where a picture, a font or the stylesheet comes from; it now has a
      Resources section naming both bundles, their prefixes and why they ride on the executable.
- [x] **The icon lives with the assets.** `packaging/sigmos.svg` is the only asset outside `assets/`;
      move it to `assets/icons/sigmos.svg` and update `assets/assets.qrc`, the `install(FILES …)` rule
      in `src/ui/CMakeLists.txt` and the two `install -m` lines of `packaging/build-appimage.sh`.
      Done when the install tree still has `share/icons/hicolor/scalable/apps/sigmos.svg` and
      `packaging/check-deb.sh` still passes — the AppImage path is only exercised on a tag, so it is
      checked by reading, not by CI.
- [x] **A chapter says where it came from.** `StudyChapter::notesRef` carries the lecture-note
      reference for a chapter; `StudyHubPage` shows it after the textbook reference when it is set, and
      `tests/test_study_content` checks that a written reference names slides or a page. Nothing fills
      them yet — that is the open P0 item, and it is now data entry rather than a redesign.
- [x] **Letter spacing in the converted forms.** The export set `letterSpacing` on 32 labels and a
      stylesheet cannot express it: the fix is a dynamic property on the form (`stdset="0"`, which uic
      turns into `setProperty`) read by `src/ui/design/DesignPreview.cpp` and applied with
      `QFont::setLetterSpacing`. The values are in the export, which is deleted — they are recoverable
      from `git show 21ba20e:figma/` before they are lost.

- [x] **A form cannot paint a picture that is not there.** `tools/check_design_assets.lua` compares
      every `:/design/...` URL in `src/ui/design/*.ui` with the aliases of `assets/design.qrc`, and
      ctest `lua_design_assets` runs it. Unused aliases — the export's `@2x` variants and the four
      fonts the dialog loads rather than paints — are reported, not failed.

## Deliberately out of scope

- Any HTML, JavaScript or web engine in the GUI — the charts, the LaTeX preview and the report are
  painted.
- A server or a web view. Storage is a local SQLite file (`src/data/Database`); the course text
  stays compiled-in C++ so a chapter edit is a code review.
- Reusing the PHY104 `ReportDocument.cpp`; it emits HTML.

- [x] **A cheat sheet for the seven lectures.** `docs/CHEAT_SHEET.md` gathers every formula the
  course asks for, lecture by lecture, in the notation the workbench uses — the sheet a student
  prints before the exam rather than reading `FORMULAS.md` to find the same equations.

## Review, December 2026 — the next concrete improvements

Ordered by value. File paths are the work, not a suggestion.

1. **A reference sheet beside the book catalogue.** `tests/test_study_content.cpp` requires every
   formula in `src/core/FormulaSheet.cpp` to be reachable from a chapter, which is right for the
   textbook and blocks a revision sheet. Split the catalogue in two — `formulaSheet()` (linked) and a
   reference set (not linked) — before adding anything else to it.
2. **The formula-sheet dialog has no headless test.** `src/ui/MainWindow.cpp` builds it, and `--smoke`
   never opens it. A `--check-formula-sheet` mode that builds, saves and re-reads the document would
   cover the only new interface added since the design forms.
3. **Text direction inside the sheet.** `src/ui/MainWindow.cpp`: an Arabic interface flips the layout
   of a Latin Markdown document; the reading pane should state `Qt::LeftToRight` explicitly.
4. **`docs/CHEAT_SHEET.md` duplicates the generated sheet.** The dialog renders
   `formulaSheetMarkdown()`; the Markdown file beside it is hand-written. Generate one from the other
   or delete the copy.
5. **`src/ui/MainWindow.cpp` is the largest file in the project** (~700 lines: dialogs, navigation,
   screenshots, exports). Split it the way the layering guard splits everything else.
6. **Selected navigation icons may lose contrast.** `assets/icons/nav/*.svg` carries one colour
   (`#ebdbb2`); the checked button paints `#458588` behind it. Add a selected pixmap or a second
   colour, and check it.
7. **Release notes are static.** `.github/workflows/release.yml` carries one body for every version;
   the 0.3.0 notes were written by hand after publishing. A `CHANGELOG.md` section read by the job
   removes the hand step.
8. **No verification line for the downloads.** `README.md` publishes three files with `sha256` and
   never shows `sha256sum -c`. One line, and the artefacts become checkable.
9. **Coverage stops at the core.** `.github/workflows/build.yml` measures `src/core` only; the two
   dialogs and the screenshot runner are outside every measurement.
10. **`docs/project/` lives inside the application repository.** Either its own repository or a
    README that states the relationship; it is a course deliverable, not a source directory.
11. **Catalogue chapters are English-only.** `src/core/FormulaSheet.cpp`: the new `Probability` and
    `Distributions` headings have no Arabic, unlike the interface around them.
12. **Small ones**: `packaging/build-appimage.sh` re-parses the version with `sed` instead of reading
    `version.h`; there is no `NOTICE` gathering Walpole, Montgomery, Lucide and SQLite;
    `--check-design-forms` does not assert that every entry has its icon; the CSV export has no test
    of its headers or separator.

### Correction to an earlier note

The solver was said to lack the probability half of the course. It does not: `addition-rule`,
`conditional-probability`, `binomial-mean`, `total-probability`, `bayes-rule` and `sample-size` were
already in the catalogue, and a first attempt at adding them again produced duplicate ids — caught
before merging, reverted. What is genuinely missing from the cheat sheet is seven entries:
`complement-rule`, `bayes-theorem` (two cases), `binomial-variance`, `uniform-mean`,
`exponential-cdf`, `correlation` and the interval half-width — each of which needs a chapter link in
`src/core/StudyContent.cpp` as well as a catalogue entry.


## Where the twelve stand

| # | What happened | Where |
| --- | --- | --- |
| 1 | done — `fromBook` on every entry; the revision sheet is a catalogue of its own | `src/core/FormulaSheet.cpp` |
| 2 | done — `--check-formula-sheet`, run by `gui_formula_sheet` in ctest | `src/ui/MainWindow.cpp`, `tests/CMakeLists.txt` |
| 3 | done — the reading pane states `Qt::LeftToRight` | `src/ui/MainWindow.cpp` |
| 4 | done — the file is written by `formulaSheetMarkdown()`, and `test_formulas` fails when it drifts | `docs/CHEAT_SHEET.md`, `tests/test_formulas.cpp` |
| 5 | done — the dialogs are `src/ui/MainWindowDialogs.cpp`; the window file is about the window | `src/ui/` |
| 6 | done — the checked button draws its glyph in the canvas colour | `src/ui/MainWindow.cpp` |
| 7 | done — `CHANGELOG.md`, read by the release job for the tag | `CHANGELOG.md`, `.github/workflows/release.yml` |
| 8 | done — `sha256sum -c` in the download table | `README.md` |
| 9 | done — a second job builds the workbench with the counters on, and `--exercise` presses the pages' buttons, asks each page for its export document and reopens every run the pages log; the last honest reading is **58.5% of `src/ui`** (2570 of 4394 lines) on `0236c32`, 59.0% on the branch that added the replays. An earlier 88.3% was a partial report — gcovr had left a file out of both halves of the fraction — and the job that would have caught it is the next task | `.github/workflows/build.yml`, `src/ui/MainWindow.cpp` |
| 10 | done — `docs/project/README.md` states the relationship | `docs/project/README.md` |
| 11 | **closed by decision** — the catalogue is cited material and stays in the book's language: `src/core/Localization.h` says so, and a translated chapter heading would claim an Arabic edition of Walpole that does not exist beside it | `src/core/Localization.h` |
| 12 | mostly done — `NOTICE` exists and the CSV export has `testCsvExport`. The icon assertion was already there, in `--smoke` rather than in `--check-design-forms`: it asks each sidebar glyph for a pixmap and fails without the qsvg plugin. The AppImage still reads the version from `CMakeLists.txt`, which is the true source — `version.h` is generated from it — so that half needs no change either | `NOTICE`, `tests/test_statistics.cpp`, `src/ui/MainWindow.cpp` |

## Open after the coverage work

- [ ] **Make the coverage report prove it is complete.** A run published 88.3% of `src/ui` while gcovr
      had left a file out of the fraction, and nothing compared the report against the tree. The first
      attempt (`gcovr --csv` plus a per-file check) made gcovr write nothing at all and had to be
      reverted; the next one should build the file list from `build/**/*.gcda` and compare that with
      what the report names, and should be tested by hand before it gates a build.
