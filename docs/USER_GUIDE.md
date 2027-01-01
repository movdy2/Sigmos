# Sigmos user guide

A practical tour of the desktop workbench: what each screen does, what to press, where your work is kept, and how to reproduce the same numbers from the command line.

**Contents:** [Install and launch](#install-and-launch) · [The window](#the-window) · [Shortcuts](#shortcuts) · [The six pages](#the-six-pages) · [A first analysis](#a-first-analysis) · [Working with data](#working-with-data) · [Exporting and printing](#exporting-and-printing) · [Language support](#language-support) · [Where your work is stored](#where-your-work-is-stored) · [The CLI](#the-cli) · [Troubleshooting](#troubleshooting) · [Where to go next](#where-to-go-next)

Sigmos is a native Qt Widgets application. It has no web view, no server and no telemetry: course content is compiled into the executable, charts and math previews are painted by Qt, and results are computed by the same C++20 engine that `sigmos_cli` uses. Everything runs offline.

## Install and launch

Downloads are on the [GitHub Releases page](https://github.com/movdy2/Sigmos/releases/latest); see [Get Sigmos](../README.md#get-sigmos) in the project README for the artifact for each platform and checksum verification. To build it yourself, follow [Build & Commands](BUILD_AND_COMMANDS.md).

| Platform | Launch |
| --- | --- |
| Windows portable ZIP | Extract the folder, then run `Sigmos.exe` in `bin/` (or the extracted root). Keep the Qt DLLs and `data/` beside the executable. |
| Linux AppImage | `chmod +x Sigmos*.AppImage && ./Sigmos*.AppImage` |
| Debian package | Launch **Sigmos** from the application menu, or `Sigmos` in a terminal. |
| From source | `./build/src/ui/Sigmos` after the `release` preset build. |

The app opens on the **Study Hub**. No sign-in, project creation or network access is needed to start.

## The window

The layout follows the design screens described in [DESIGN.md](DESIGN.md):

- **Title and menu bar** — File, Edit, View, Help. The Help menu holds *Design preview…*, *Formula sheet*, *About Sigmos* and the language switch.
- **Navigation sidebar** — six buttons, one per page, plus the build identity (`v<version> · <commit>`) and the running counters.
- **Central page** — a stacked widget; only one page is visible at a time.
- **Status strip and sidebar footer** — the active session name, the number of runs/equations, the engine caption and the current calculation context.

A calculation runs only when you ask for it. `RUN TEST`, `RUN` or `COMPUTE PROBABILITY` fills the readout, the chart and the decision badge; `RESET` reloads the worked-example defaults. Invalid input marks the offending fields, shows `INPUT ERROR` and leaves the previous chart untouched. Every valid run is appended to the session that the Session page, the sidebar counters and the exported report read.

## Shortcuts

| Shortcut | Action |
| --- | --- |
| `Ctrl+1` … `Ctrl+6` | Study Hub, Hypothesis test, Analysis, Probability Lab, Notes & calculator, Session & export |
| `Ctrl+F` | Jump to the Study Hub search field from any page |
| `Ctrl+Shift+E` | Export the active page |
| `Ctrl+O` | Import data (CSV / TSV / `.xlsx`) |
| `Ctrl+L` | Load the bundled `lab04_scores.csv` sample |
| `Ctrl+S` / `Ctrl+Shift+O` | Save / open a `.sigmos` session |
| `Ctrl+E` / `Ctrl+P` | Export a Markdown report / print or print-to-PDF |
| `F5` | Recalculate the active page |
| `Ctrl+R` | Reset the active page's inputs |
| `Ctrl+Shift+F` | Open the generated formula sheet |
| `Ctrl+Shift+D` | Open the design preview |
| `Ctrl+Q` | Quit |

## The six pages

### 1. Study Hub (`Ctrl+1`)

The landing page and the course reader. Four counter tiles (saved runs, written equations, solvable formulas, book chapters) sit above five tabs:

| Tab | What it does |
| --- | --- |
| **CHAPTERS** | Eleven chapters in textbook order, a search box, objectives, section notes and formula blocks. **SHEET .MD** writes a Markdown study sheet for the selected chapter; **PRINT / PDF** prints the same material as plain text. |
| **OVERVIEW** | The four workbench areas with **OPEN →** shortcuts, plus the activity log (newest first, **CLEAR ALL**, **SESSION PAGE →**). |
| **FORMULA SOLVER** | Pick a formula and the unknown, fill the other variables, then **SOLVE**. The substitution and the steps are shown, and a chapter's **SOLVE →** button jumps here with that formula selected. |
| **TABLES** | Critical values for t beside z, χ² and F for df = 1..n, with **ALPHA**, **F df2** and **ROWS** controls. Values come from the engine, so they agree with the tests. |
| **QUICK PRACTICE** | Short multiple-choice concept checks with an equation preview, feedback, a running score, **NEXT QUESTION →** and **RESET PRACTICE**. |

Chapter and section numbers follow the book (`Walpole 9e, ch. 5`), so a lecture note can be placed without guesswork. [STUDY_HUB.md](STUDY_HUB.md) lists the exact chapter/section/equation counts and the guards that keep them honest. Course text is cited material and stays in the language of the book in both interfaces.

### 2. Hypothesis test (`Ctrl+2`)

One-sample Z and t tests with a shaded sampling distribution.

- **Data and parameters** — switch between **MANUAL** (enter n, x̄, s or σ, μ₀, confidence %, α) and **CSV** (import a file and choose a numeric column). **TEST MODEL** picks `t-test · sample s` or `Z-test · known σ`; **ALTERNATIVE HYPOTHESIS** picks two-/left-/right-tailed.
- **Import shortcuts** — **IMPORT DATA…**, **LOAD LAB 04**, **LOAD IRIS DATA**, **LOAD PENGUINS**. Numeric cells are summarised with s (n − 1); missing or text cells are skipped.
- **Sampling distribution** — the reference curve with the p-value area, rejection region, critical bounds and the observed statistic. The legend names each colour.
- **Calculation readout and model interpretation** — p-value, statistic, df, standard error, critical value, confidence-interval bounds, margin, difference, effect size d, the decision badge, the typeset formula and one paragraph of interpretation. **SAMPLE SUMMARY** repeats n, mean, s, μ₀, standard error and the interval. **EXPORT .MD** / **EXPORT .CSV** write the report or the result row; **EXPORT REPORT .MD** is also available from Probability Lab.

Every edit recalculates the test immediately on this page, so changing a field gives instant feedback on the chart and the decision.

### 3. Analysis (`Ctrl+3`)

The **MODEL** combo switches the stacked input panel:

| Model | Inputs | What comes back |
| --- | --- | --- |
| Two-sample t-test | n₁, mean 1, SD 1, n₂, mean 2, SD 2, tail, **Pooled variance** checkbox | Pooled or Welch statistic, df, p-value and interval; clear the checkbox for unequal spreads. |
| Chi-square test | **Goodness of fit**, **Independence**, **One-way ANOVA**; observed and expected counts (semicolons separate rows for a contingency table or ANOVA) | χ² or F statistic, df, p-value, critical value and decision. |
| Linear regression | comma-separated **X VALUES** and **Y VALUES** of equal length | Slope, intercept, r, r², slope test and interval. |
| Estimation | Interval for a mean / proportion, sample size for a mean / proportion; n, mean, spread or guess p, target margin, confidence %, **INTERVAL** direction, **sigma known (z)** | Confidence interval (two-sided or one bound), sample size for a target margin. |

A single readout below the panel shows the statistic, decision badge, p-value, critical value, df, interval, effect and interpretation. `WALPOLE 9–11` in the header marks the chapters these methods come from.

### 4. Probability Lab (`Ctrl+4`)

Select one of nine families — normal, binomial, Poisson, exponential, uniform, gamma, Student t, chi-square and F — and fill its parameters (mean/σ, trials/p, rate λ, uniform bounds a/b, shape/rate, df/df1/df2). Enter the **QUERY POINT x** and press **COMPUTE PROBABILITY**.

The **DISTRIBUTION SHAPE** card shows the density or mass curve, the query marker and the shaded probability; the **PROBABILITY REGISTER** shows `P(X = x) / f(x)`, `P(X ≤ x)`, `P(X < x)`, `P(X > x)`, mean, variance, standard deviation and the query value. The **CLT SIMULATION** card takes a sample size and a number of trials; **SIMULATE SAMPLE MEANS** compares the observed mean and spread of the simulated means with the theoretical σ/√n.

![Probability Lab with a normal distribution](images/probability-lab.png)

### 5. Notes & calculator (`Ctrl+5`)

Write lab notes in the **SESSION NOTES** editor using `$…$` for inline maths and `$$…$$` for a display formula. The **FORMULA PREVIEW** is painted natively (no web view); **ADD**, **REMOVE SELECTED** and **INSERT IN NOTES** manage the equation list. The **SCIENTIFIC CALCULATOR** has `Ans`, history, implicit multiplication and the usual functions (`sin`, `cos`, `sqrt`, `ln`, …); its result can be inserted into the notes. Equations you keep are counted as written equations and saved with the session.

### 6. Session & export (`Ctrl+6`)

**SAVED RUNS** lists each recorded run (area, input, result, number) with **REMOVE** and **CLEAR ALL**. **SESSION FILES** lists `.sigmos` files with **REFRESH**, **OPEN** and **DELETE**; **SAVE SESSION** writes the current one. The right-hand column exports the report (**.MD**), the activity log (**LOG .CSV**, **LOG .XLSX**) or prints to PDF, and the **REPORT PREVIEW** shows the printable plain text.

## A first analysis

The Hypothesis page starts with the worked lab_04 values: n = 36, x̄ = 82.4167, s = 9.6522, μ₀ = 78, 95 % confidence, α = 0.05, two-tailed t-test.

1. Press `Ctrl+2`, leave the defaults, and click **RUN TEST**.
2. Read the register: t = 2.7455 with df = 35, SE = 1.6087, p = 0.0095, critical ±2.0301, 95 % CI [79.1509, 85.6825], effect d = 0.4576.
3. The decision badge reads **REJECT H0** and the interpretation says the result supports the alternative hypothesis. The chart shades the p-value area and the rejection region around ±2.03.
4. Change **NULL μ₀** to 80 and watch the statistic and interval move; change **2-TAIL** to **RIGHT** to see a one-sided p-value; press `Ctrl+R` to restore the defaults.
5. Press `Ctrl+6` to see the run in the activity log, then export it as Markdown, CSV or an `.xlsx` workbook.

The same test from the CLI:

```bash
./build/tools/sigmos_cli --csv data/lab04_scores.csv --mu0 78 --alpha 0.05
```

[FORMULAS.md](FORMULAS.md) derives each of these numbers and lists the assumptions worth stating in a report; the [generated sheet](CHEAT_SHEET.md) holds the formulas themselves.

## Working with data

| Where | What it accepts |
| --- | --- |
| **IMPORT DATA…** / `Ctrl+O` | Delimited text (CSV/TSV, quoted multiline fields, comments and blank lines outside quotes) and Excel `.xlsx` workbooks. A delimiter is chosen from punctuation outside quotes in the first logical record; malformed quote structure rejects the import rather than returning a partial sample. |
| **LOAD LAB 04** / `Ctrl+L` | `data/lab04_scores.csv`, the course sample. |
| **LOAD IRIS DATA** | `sources/iris.csv` — Fisher's Iris measurements, UCI dataset 53. |
| **LOAD PENGUINS** | `sources/penguins.csv` — 344 Palmer Penguins records with missing cells; `body_mass_g` is selected by default. |

Non-numeric cells are skipped, and the selected column's observations, mean, sample s, minimum and maximum appear in the **SCORE COLUMN** and **SAMPLE SUMMARY** panels. Provenance, licences, DOIs and citation text for the public datasets are in [sources/README.md](../sources/README.md); the `.sql` copies and the importer's limits are described in [data/README.md](../data/README.md).

## Exporting and printing

| Button / shortcut | Result |
| --- | --- |
| **EXPORT .MD** / `Ctrl+E` | A Markdown report for the current analysis or session. |
| **EXPORT .CSV**, **LOG .CSV** | The result row or the whole activity log as delimited text. |
| **LOG .XLSX** | The activity log and the report in one Excel workbook. |
| **PRINT / PDF** / `Ctrl+P` | The printable plain-text report through `QPrinter`; choose a PDF printer to save a file. |
| **SHEET .MD** (Study Hub) | A Markdown study sheet for the selected chapter. |
| `Ctrl+Shift+E` / `Ctrl+E` | Exports the active page's Markdown report — on the Study Hub that means the chapter sheet, on Session the whole session, and on Notes the app tells you the log and report are on Session. |
| **SHEET .MD** (Help → Formula sheet) | The generated formula/revision sheet, saved atomically as UTF-8. |

Reports are plain text and Markdown, painted or written by Qt/C++; no HTML is produced. The formula sheet dialog keeps its document left-to-right even when the interface is Arabic.

## Language support

**Help → العربية** (or **Help → English** when Arabic is active) switches the whole interface at runtime: labels, buttons, group boxes, tab titles, menus, actions, placeholders, the window title and dynamic content such as practice questions and empty states. The layout mirrors for Arabic; inputs, read-outs and the painted canvases stay left-to-right. The choice is remembered in `QSettings` under `ui/language` and applied on the next launch.

Textbook content — chapter titles, sections and formulas — is cited material and stays in the language of the book, which is also what the exams use. Recurring interface terms are fixed by the [Arabic glossary](ARABIC_GLOSSARY.md) and enforced by `tools/check_translations.lua`.

## Where your work is stored

- **Database:** `$XDG_DATA_HOME/sigmos/sigmos.db`, or `~/.local/share/sigmos/sigmos.db` when `XDG_DATA_HOME` is unset. It holds the saved runs, notes, equations, session meta and a seeded copy of the formula/chapter catalogue.
- **Session files:** `<data directory>/sessions/*.sigmos`, written atomically (temporary file plus rename). The format is one `key<TAB>value…` line per entry with `\n`, `\t` and `\\` escapes, so a session is readable and portable as text.
- **Language preference:** `QSettings` under `ui/language`.

A failure to open the database is not fatal: the compiled catalogue stays on screen and the `.sigmos` path keeps working. No data leaves the device unless you export or share a file yourself. [ARCHITECTURE.md](ARCHITECTURE.md) documents the schema, the content signature that decides when to reseed the catalogue, and the session format.

## The CLI

The Qt-free `sigmos_cli` exposes the same engine — useful for checking a result, writing notes in a terminal, or reproducing an analysis in a script:

```bash
./build/tools/sigmos_cli --help

# One-sample t-test from a CSV column
./build/tools/sigmos_cli --csv data/lab04_scores.csv --mu0 78 --alpha 0.05

# Probability for a normal distribution, with a CLT simulation of 30-sample means
./build/tools/sigmos_cli --dist normal --mu 100 --sigma 15 --x 115 --clt 30

# Two-sample Welch t-test from summary statistics
./build/tools/sigmos_cli --welch --n1 12 --mean1 85 --sd1 4 --n2 10 --mean2 81 --sd2 5

# Sampling tables and the generated sheet / chapter notes
./build/tools/sigmos_cli --tables --alpha 0.05 --rows 15
./build/tools/sigmos_cli --formula-sheet
./build/tools/sigmos_cli --chapter 9
```

More recipes, including chi-square goodness of fit, paired tests, regression, estimation and sample sizing, are in [BUILD_AND_COMMANDS.md](BUILD_AND_COMMANDS.md) and `sigmos_cli --help`.

## Troubleshooting

| Symptom | Check |
| --- | --- |
| `INPUT ERROR` badge | One or more fields are invalid; the offending fields are marked. Non-finite or empty samples, inexact counts and malformed escapes are refused rather than guessed. |
| Import returns nothing | Only numeric cells in the selected column are summarised. Check the delimiter, the column selector and whether quoted fields are balanced; the importer reports the one-based starting line of a malformed record. |
| No saved runs | A run is recorded only after a valid calculation. `RUN TEST`, `RUN` or `COMPUTE PROBABILITY` must succeed first. |
| Arabic text reads left-to-right in a formula | Intentional: equations, symbols and course codes stay LTR in both interfaces. |
| A formula block has no **SOLVE →** | It is a display/reference block (a definition, a density with no unknown, or a rule the calculator cannot evaluate). The reason is printed in its place. |
| AppImage will not start | Make it executable (`chmod +x`) and check that FUSE is available; `APPIMAGE_EXTRACT_AND_RUN=1` runs it without FUSE. |
| Qt not found when building | Use `cmake --preset core-only` for the engine and tests, or install `qt6-base-dev`; see the [build guide](BUILD_AND_COMMANDS.md). |

For the checks that protect these behaviours — layering, translations, citations, versions, the generated sheet, screenshot baselines and packaging — see the [enforcement summary](ARCHITECTURE.md#enforcement-summary) and [BUILD_AND_COMMANDS.md](BUILD_AND_COMMANDS.md).

## Where to go next

- [Documentation index](README.md) — every document by audience.
- [What the Study Hub covers](STUDY_HUB.md) — chapter table and coverage guards.
- [Formulas and methodology](FORMULAS.md) — derivations, assumptions, bibliography.
- [Architecture](ARCHITECTURE.md) — layers, schema, numerics, UI composition.
- [Build & Commands](BUILD_AND_COMMANDS.md) — presets, tests, packaging, CLI.
- [Remaining work](ROADMAP.md) and [Changelog](../CHANGELOG.md).
