# Remaining work

Ordered by what breaks first. Every item names the file it lives in and the check that proves it
is done, so nothing here depends on memory. References: Walpole, Myers, Myers & Ye,
*Probability & Statistics for Engineers & Scientists*, 9th ed. (Pearson, 2012) — `Walpole 9e`;
Montgomery & Runger, *Applied Statistics and Probability for Engineers*, 6th ed. (Wiley, 2013) —
`M&R 6e`.

## P0 — correctness, and the request still open

- [ ] **Reconcile the chapter text with the lecture notes.** The catalogue in
      `src/core/StudyContent.cpp` is written from the two textbooks because the notes never
      arrived. When they do, replace the summary, objectives and section statements chapter by
      chapter; keep one statement per line. Done when `test_study_content` still passes and a
      section can be traced to a slide or a page.
- [ ] **`SOLVE →` on every chapter formula.** `StudyFormula::formulaId` is carried by the content
      but `StudyHubPage::showChapter` ignores it, so a formula block is dead text. Add the button,
      a `selectFormula(id)` helper on the page and a jump to the solver tab. Done when a chapter
      formula reaches its solver in one click and `test_study_content` fails if a block carries an
      id that the page cannot select.
- [ ] **Plain-text About dialog.** `MainWindow::showAbout` passes `<b>`/`<br>` rich text to
      `QMessageBox::about`, which the no-HTML rule forbids. Build the panel with plain labels
      (`Qt::PlainText`), and add the two references and the `kVersion` / `kBuildCommit` line.
      Done when `grep -n "<" src/ui/MainWindow.cpp` finds no markup in the dialog and the
      references are on screen.
- [ ] **Formula sheet completeness.** `src/core/FormulaSheet.cpp` holds 12 formulas for 11
      chapters; some chapter formulas have no solver form at all. Either give each one its forms,
      or give `StudyFormula` an explicit `displayOnly` flag so the UI can say why it cannot be
      solved. Done when every formula block is either solvable or marked display-only, and the
      test rejects an id without forms.
- [ ] **Bibliography in `docs/FORMULAS.md`.** The sheet cites no source today. Add the two
      references and the chapter each formula comes from (`Walpole 9e, §9.5`), the same way
      `docs/ARCHITECTURE.md` already does for the content.

## P1 — the course topics not computed yet

- [ ] **Two-sample inference** (`Walpole 9e` ch. 10, `M&R 6e` ch. 9–10): independent samples with
      pooled and unpooled variance, paired samples, the t statistic, CI and decision.
      Lives in `src/core/Stats.cpp`, surfaced as a mode in `HypothesisPage`.
- [ ] **Goodness-of-fit, independence and one-way ANOVA** (ch. 10): chi-square and F statistics,
      expected counts, degrees of freedom, p-value, rejection. Same page, new tabs.
- [ ] **Regression and correlation** (ch. 11): least-squares line, `r`, `r²`, fitted values,
      residual table and prediction interval. New page next to the hub; the chapter already
      describes it.
- [ ] **Continuous distributions beyond the normal** (ch. 6): exponential, uniform, gamma,
      chi-square, t and F with pdf, cdf and quantile. `src/core/Distributions.cpp` plus the
      Probability Lab selector.
- [ ] **Sampling distributions** (ch. 8): chi-square and F tables, and t against normal at small
      `n`, so the CLT card has a companion for the cases where the CLT does not apply.
- [ ] **Estimation extras** (ch. 9): one-sided intervals, a proportion interval and the sample size
      for a proportion — the sheet only sizes a mean.

## P2 — product

- [ ] **Arabic interface and RTL.** No translation exists today: `QTranslator` is never
      constructed and no widget sets a layout direction. Add `translations/sigmos_ar.ts`, load it
      from `src/main.cpp`, a language action in the menu persisted through `QSettings`, and mirror
      the chrome (`Qt::RightToLeft` on the window and the sidebar) while every value, formula and
      chart label stays `Qt::LeftToRight`.
- [ ] **Print or export a chapter.** Plain-text and Markdown through `Report::` and a PDF through
      `QPrinter`/`QPdfWriter`, never HTML — a study sheet per chapter with its formulas.
- [ ] **Keyboard and accessibility pass.** Hub tab and search shortcuts, accessible names on
      `ProbabilityChart`, `DistributionChart` and `LatexPreview` (custom-painted widgets expose
      nothing to screen readers today), and a focus order per form.
- [ ] **Session polish.** Export the activity log to CSV/Markdown and make a log entry reload its
      run into the page that produced it.

## P3 — engineering

- [ ] **Headless GUI smoke test.** `Sigmos --smoke` that constructs the window with
      `QT_QPA_PLATFORM=offscreen`, visits all five pages and exits 0; run it in CI so a broken
      form fails the build instead of shipping.
- [ ] **CI matrix.** GCC and Clang on Qt 6.5 LTS and 6.10, plus an ASan/UBSan job on the core-only
      build.
- [ ] **Packaging.** Install rules, `.desktop` entry, icon and an AppImage or `.deb` preset.
- [ ] **Coverage.** A gcov/llvm-cov job over `src/core` with the report posted per pull request.

## Deliberately out of scope

- Any HTML, JavaScript or web engine in the GUI — the charts, the LaTeX preview and the report are
  painted.
- A database. Sessions stay `.sigmos` files and the course text stays compiled-in C++.
- Reusing the PHY104 `ReportDocument.cpp`; it emits HTML.
