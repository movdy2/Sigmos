# Changelog

Release publishing reads the section matching the tag (for example `v0.4.0` reads `[0.4.0]`).
Before tagging a new version, move the relevant Unreleased entries into its own version section.

## [Unreleased]

### Improved
- Add a one-click Palmer Penguins sample to hypothesis testing with body mass selected by default,
  and organize the sample actions in a compact grid.
- Keep the summary confidence interval on a dedicated full-width row to prevent its bounds being clipped.
- Let the main window shrink on smaller displays while keeping page content accessible through scrollbars.
- Render chapter formulas, selected solver equations and live one-sample test statistics with the
  native LaTeX preview; show solved values as equations and keep long formulas fitted to their cards.
- Improve the native math renderer's Greek and operator glyphs so supported commands display symbols
  instead of leaking command names.

### Fixed
- Replace the placeholder hypothesis-chart subtitle with the active null model and use concise,
  statistically accurate decision wording instead of implying an acceptance region; improve chart-grid
  contrast for easier reading.
- Correctly display common comparison, summation, integral and Greek-symbol commands in the plain-text
  bridge used by math previews and reports.

## [0.4.0]

### Follow-up update (release tag remains v0.4.0)
- Publish refreshed binaries with the existing `v0.4.0` tag unchanged.
- Include the GNU GPL v3.0 license text in the repository and installed packages; retain separate
  third-party license notices.
- Bundle the attributed Iris sample under `sources/`, add it to the Hypothesis-page sample selector,
  and cover its numeric summary in CSV tests.
- Improve CSV column selection, document bilingual app behavior, and smooth chart axis/grid labels.

### Improved
- Separate textbook-linked formulas from revision-only formulas while keeping both in the solver.
- Generate the checked-in cheat sheet from the same catalogue as the formula-sheet dialog.
- Check formula-sheet viewing and UTF-8 saving headlessly in English and Arabic.
- Preserve left-to-right formula text in the Arabic interface and translate catalogue categories.
- Keep dialogs in `MainWindowDialogs.cpp` while the exercise covers About/formula-sheet behavior
  without waiting on a modal window.
- Give selected navigation icons a checked-state colour and verify their contrast.
- Include UI and persistence code in coverage reports; exercise the About dialog in GUI smoke tests.
- Read release notes from this changelog and document download verification.
- Consolidate third-party notices and explain the separate course-project deliverables.
- Isolate AppImage deployment output, preserve unrelated downloads, pass the configured VERSION
  and cover assembly/failure cases with a repeatable Linux packaging test.
- Reject release tag/version mismatches before package builds; test extracted Debian/Windows
  packages and verify both Qt 6.5 screenshot families with their matching renderer.
- Measure every compiled `src/ui/*.cpp` file; the coverage job fails if a source is absent from its
  per-file report and annotates the five lowest percentages.
- Replay every recorded page result in the UI exercise, including detailed area names, and run all
  four analysis models and all nine probability distributions.
- Render the probability and LaTeX canvases in their calculated, invalid and empty states; preserve
  screen-reader descriptions when a chart or formula is cleared.
- Exercise session file save/reopen, Markdown, CSV and workbook exports through the same writers the
  buttons use, with temporary outputs removed after the check.

### Input and validation hardening
- Import multiline CSV records and ignore quoted punctuation during delimiter detection;
  reject malformed quotes with the record's starting line.
- Avoid common summary overflow/cancellation errors and reject non-finite observations or
  unrepresentable sample deviations.
- Decode saved-run payloads atomically and reject malformed fields, escapes and duplicate keys.
- Validate exact Debian archive paths/file types, with real-package failure fixtures.
- Extract changelog notes across proper section boundaries without treating fenced examples as
  releases; test CLI exit codes and prevent partial output on failure.

## [0.3.0]

### Distribution
- Desktop probability and statistics workbench with chapter study content and a formula solver.
- A formula-sheet dialog for the solver catalogue.
- Debian/Ubuntu package, Linux AppImage and portable Windows ZIP, each smoke-tested before publication.
- SHA-256 sidecars accompany downloads. Download the matching sidecar into the same directory;
  on Linux run `sha256sum -c <downloaded-file>.sha256` before installing or executing it.

The application is native Qt with local storage; no server is required.
