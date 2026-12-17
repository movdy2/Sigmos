# Sigmos — Math 105 Probability & Statistics Workbench

**Sigmos** is an offline-first desktop app for learning and practicing Probability & Statistics.
It is built with C++20 and Qt 6. The Sigmos application code is licensed under the GNU General Public
License v3.0 only; bundled libraries, fonts, icons and datasets keep their separate licenses and
attributions. See [`LICENSE`](LICENSE) and [`NOTICE`](NOTICE).

## What the app does / ماذا يفعل التطبيق؟

**English.** Sigmos helps Math 105 students explore probability distributions, summarize data, run
statistical tests and confidence intervals, and work through the formula catalogue. It can import
CSV/TSV and modern Excel `.xlsx` files, display equations with a native LaTeX renderer, save study
notes and analysis sessions, and export reports. Bundled Iris and Palmer Penguins datasets let you
try data import without downloading anything while the app is running.

<div dir="rtl" lang="ar">
<strong>بالعربية.</strong> يساعد تطبيق Sigmos طلاب MATH 105 على استكشاف التوزيعات الاحتمالية، وتلخيص
البيانات، وإجراء الاختبارات الإحصائية وفترات الثقة، والتدرّب على كتالوج الصيغ. يدعم استيراد ملفات
CSV/TSV وملفات Excel الحديثة بصيغة <code>.xlsx</code>، ويعرض المعادلات بمحرّك LaTeX مدمج، ويحفظ
الملاحظات وجلسات التحليل ويصدّر التقارير. ويتضمن عينتي Iris وPalmer Penguins لتجربة استيراد البيانات
دون الحاجة إلى اتصال بالإنترنت أثناء تشغيل التطبيق.
</div>

> **Course-content note / تنبيه حول المحتوى الدراسي:** The chapter guide is based on the cited
> textbooks until the actual lecture notes are provided. It is not a substitute for the instructor's
> notes. / يستند دليل الفصول إلى الكتب المشار إليها إلى حين توفير ملاحظات المحاضرات الفعلية، ولا
> يحلّ محلها.

## Contents

- [Download](#download)
- [Features](#features)
- [Project layout](#project-layout)
- [Build and install](#build)
- [Command-line examples](#command-line)
- [Data formats and sources](#data-format)
- [Tests](#tests)
- [Course presentation material](docs/project/README.md)

## Download

Every tag builds three artefacts and publishes them on the [releases page](https://github.com/movdy2/Sigmos/releases/latest):

| Platform | File | How |
| --- | --- | --- |
| Debian / Ubuntu | `sigmos_<version>_amd64.deb` | `sudo apt install ./sigmos_0.4.0_amd64.deb` |
| Any x86-64 Linux | `Sigmos-x86_64.AppImage` | `chmod +x Sigmos-x86_64.AppImage && ./Sigmos-x86_64.AppImage` |
| Windows 10/11 | `sigmos-<version>-windows-x64.zip` | unpack, run `Sigmos.exe` (the Qt libraries are inside) |

Each release asset has a matching `.sha256` sidecar. Download both files and verify the checksum
before installing or running the app (replace `0.4.0` with your downloaded version). Each packaged
build is also started headlessly with `--smoke` by the release workflow before publishing.

For a Debian package, verify the downloaded file and sidecar in the same folder:

```sh
sha256sum -c sigmos_0.4.0_amd64.deb.sha256
```

The result must say `OK`. On Windows, run `Get-FileHash .\sigmos-0.4.0-windows-x64.zip -Algorithm SHA256`
in PowerShell and compare the complete hash with `Get-Content .\sigmos-0.4.0-windows-x64.zip.sha256`.
A checksum detects corruption; only trust sidecars downloaded from the official release.

## Project layout

```
src/core/     pure C++20: distributions, inference, CSV, calculator, LaTeX writer, session model,
              report text — builds and tests with no GUI toolkit at all
src/data/     persistence: the SQLite database (session + course content) and `.sigmos` files
src/ui/       Qt 6 Widgets: Designer `.ui` forms (AUTOUIC) + custom-painted chart / LaTeX preview
tools/        sigmos_cli (Qt-free runner) and Lua helper/verification scripts
tests/        ctest suites: statistics, CSV, chart geometry, distributions, calculator, LaTeX,
              session model, session store, layering guard
assets/       QSS theme + Qt resource file
sources/      attributed Iris and Palmer Penguins public sample data and source/license notes
data/         Lab 04 CSV + SQL sample, Palmer Penguins SQLite import script, usage notes
docs/         architecture, the cheat sheet and formulas, remaining work, report/session formats
```

## Features

### Study hub

The opening screen contains the eleven course chapters in textbook order (Walpole 9e), with
objectives, concise sections, formulas and a searchable chapter list. The formula solver substitutes
known values and evaluates expressions. The *Tables* tab provides chapter 8 critical values (t beside
z, chi-square, F). Each chapter can be exported as Markdown (**SHEET .MD**) or printed as plain text
(**PRINT / PDF**).

### Probability Lab

Explore nine families: Normal, Binomial, Poisson, Exponential, Uniform, Gamma, Student t,
Chi-square and F:

* density / mass at a query point, `P(X ≤ x)`, `P(X < x)`, `P(X > x)`;
* closed-form mean, variance and standard deviation (undefined ones say so);
* shaded pdf curve or PMF stems drawn by a custom `QPainter` widget, chosen by
  `sigmos::isDiscrete`;
* CLT simulation: draws `trials` samples of size `n` with a deterministic xorshift RNG and reports
  the mean / standard deviation of the sample means against `σ/√n`.

### Hypothesis testing and data import

Use the built-in Lab 04, Iris and Palmer Penguins samples, or import your own files. Run a
one-sample Z-test (known `σ`) or t-test (sample `s`) from CSV/TSV, modern Excel `.xlsx`, or a manual
summary (`n`, `x̄`, `σ`/`s`, `μ0`, confidence, `α`, one- or two-tailed): `SE`, the test statistic,
`p`-value, critical value, confidence interval, margin of error, Cohen's `d` and the decision. The
bundled Palmer Penguins CSV is documented in `sources/README.md`.

### Analysis page

Go beyond one sample with two-sample t-tests (pooled and Welch), chi-square goodness-of-fit and
independence tests, one-way ANOVA, simple linear regression with residuals, and estimation tools for
mean/proportion intervals and sample-size planning.

### Design preview

**Help → Design preview…** (`Ctrl+Shift+D`) builds and displays the seven Figma design screens from
the Qt Designer forms in `src/ui/design`. It registers the design fonts and keeps those screens in
English as exported. Screenshots and UI tests guard the forms and their bundled assets.

### Math typesetting and calculator

Chapter formulas, selected solver equations and answers, and live one-sample test statistics use the
same native LaTeX renderer, with fractions, roots, accents, scripts and Greek symbols. Notes accept
`$…$` maths, and `Sigmos::Latex::fromPlainMath` converts plain math such as `σ / √n` into LaTeX.
Previews are painted with `QPainter` (no web view); the scientific calculator keeps its history and
`Ans`.

Detailed analysis outputs include:

* two-sample t-test, pooled or Welch, with the difference, SE, df, CI, Cohen's d and the decision;
* chi-square goodness-of-fit and independence, with expected counts, standardised residuals and
  the critical value from the chi-square CDF;
* simple linear regression: slope, intercept, `r`, `r²`, slope SE, slope test and interval, plus
  the fitted line for a prediction;
* one-way ANOVA over two or more samples (between/within sums of squares, F, p, decision), with the
  F distribution behind the p-value;
* every run lands in the session, and the page exports its own Markdown report.

### Arabic interface / الواجهة العربية

Use **Help → العربية** to switch the workbench to Arabic and mirror its layout right-to-left. Numbers,
formulas and charts remain left-to-right. The language choice is saved between launches; textbook
content remains in the language of its source.

### Reports and sessions

Export Markdown results, CSV data, or the activity log as RFC 4180 CSV or an Excel `.xlsx` workbook
(`src/core/XlsWriter`). Print a plain-text session report through `QPrinter`/`QPdfWriter`, or save and
reopen `.sigmos` session files containing runs, equations and notes.

### Local database

`src/data/Database` keeps the session (runs,
equations, notes, title, last export) and the course content (the formula sheet with its forms and
variables, the chapters with their objectives, sections, points and formula links) in a single
SQLite file, `$XDG_DATA_HOME/sigmos/sigmos.db`. The compiled catalogue seeds it; the signature of
the catalogue decides when the stored copy is rewritten, so a corrected chapter reaches the
database without touching the student's runs. A `settings` table holds what the interface should
remember (the page the last session ended on and the window size), and an older file is copied to
`<name>.v<old>.bak` before a schema migration touches it. SQLite 3.38.2 is vendored in
`third_party/`, so the build needs no system package.

## Build

Prerequisites: CMake ≥ 3.21, Ninja, a C++20 compiler. Qt 6 (Widgets + PrintSupport) is only needed
for the GUI; Lua 5.4 is only needed for the helper tools.

```bash
sudo apt install cmake ninja-build g++ qt6-base-dev libgl1-mesa-dev lua5.4

cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/src/ui/Sigmos
```

Fast core-only loop (no Qt, this is what the numeric tests run against):

```bash
cmake -S . -B build-core -G Ninja -DCMAKE_BUILD_TYPE=Release -DSIGMOS_BUILD_GUI=OFF
cmake --build build-core --parallel && ctest --test-dir build-core --output-on-failure
```

Install into a prefix (the desktop entry and the scalable icon go with it, so Sigmos appears in the
application menu):

```bash
cmake --install build --prefix /usr/local    # or DESTDIR=... for a package
```

A Debian package, built from those same install rules (the `.github/workflows/release.yml` job
does this on a `v*` tag and attaches the result to the release):

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
cd build && cpack -G DEB          # sigmos_<version>_<arch>.deb + .sha256
```

Presets: `cmake --preset release`, `cmake --preset core-only`.
If Qt 6 is missing and `SIGMOS_BUILD_GUI` is on, configuration prints a warning and builds the
core, the store, the CLI and the tests instead of failing.

## Command line

```bash
# Hypothesis test from the lab dataset
./build/tools/sigmos_cli --csv data/lab04_scores.csv --mu0 78 --alpha 0.05

# Analyse the bundled Palmer Penguins sample (the GUI lets you choose it from LOAD SAMPLE)
./build/tools/sigmos_cli --csv sources/penguins.csv --column body_mass_g --mu0 4200

# Manual summary, Z-test, right tail
./build/tools/sigmos_cli --kind z --n 36 --mean 82.417 --sd 9.65 --mu0 78 --tail right

# Two samples, chi-square and regression
./build/tools/sigmos_cli --two-sample --n1 12 --mean1 85 --sd1 4 --n2 10 --mean2 81 --sd2 5
./build/tools/sigmos_cli --welch --n1 12 --mean1 85 --sd1 4 --n2 10 --mean2 81 --sd2 5
./build/tools/sigmos_cli --gof 4,6,17,16,8,9 10,10,10,10,10,10
./build/tools/sigmos_cli --regression 1,2,3,4,5,6 2.1,3.9,6.2,8.1,9.8,12.3

# Probability Lab
./build/tools/sigmos_cli --dist normal --mu 100 --sigma 15 --x 115 --clt 30
./build/tools/sigmos_cli --dist binomial --trials 10 --p 0.5 --x 5
./build/tools/sigmos_cli --dist poisson --lambda 3 --x 2 --markdown
```

## Lua helper tools (`tools/*.lua`, standard library only)

| Tool | Purpose |
|---|---|
| `reference_values.lua` | recomputes lab_04 from the CSV with an independent implementation (Lanczos gamma + regularised incomplete beta) and compares 16 values; `--check` for ctest |
| `check_layering.lua` | architecture guard: Qt-free core/data, no optics leftovers, no HTML/JS, Lua-only tools, AUTOUIC enabled |
| `session_fixture.lua` | writes / round-trips a demo `.sigmos` session for UI testing |
| `check_design_assets.lua` | every `:/design/...` a form paints exists in `assets/design.qrc`; unused aliases are reported, not failed |
| `check_versions.lua` | README, `packaging/check-deb.sh` and `docs/ARCHITECTURE.md` name the same release as `CMakeLists.txt` |

They run as ctest checks when a Lua interpreter is found (`cmake` reports `Lua: …` at configure
time); otherwise the C++ tests remain the source of truth.

## Design screens

The interface was drawn in Figma and exported as QML with its pictures and fonts; the export was
converted once into the Qt Designer forms in `src/ui/design/` and then deleted, so the forms and the
pictures under `assets/design` are what the build uses. Those forms are compiled in (AUTOUIC +
AUTORCC from `assets/design.qrc`) and shown by **Help → Design preview…**; `ctest -R gui_design_forms`
builds all seven offscreen, and `Sigmos --screenshots <dir>` writes them beside the page renders, so
the `screenshots` artifact shows both. The fonts are in `assets/fonts`. See `docs/DESIGN.md`.

## Input rules

| Field | Rule |
|---|---|
| `n` | whole number ≥ 1; a t-test additionally needs `n ≥ 2` (df = n − 1) |
| `x̄`, `μ0` | finite numbers |
| `σ` / `s` | finite and **> 0** |
| confidence | strictly between 0 % and 100 % |
| `α` | strictly between 0 and 1 |
| normal `σ` | finite and > 0 |
| binomial `n`, `p` | `n` whole ≥ 1, `0 < p < 1` |
| Poisson `λ`, exponential `λ` | > 0 |
| uniform `a`, `b` | finite, `a < b` |
| gamma `α`, `β` | > 0 |
| t / χ² `df`, F `df1`, `df2` | > 0 (an integer is typical, not required) |
| discrete query `k` | whole, ≥ 0, ≤ `n` for binomial |

Violations highlight the field, fill the error banner and set the toolbar badge to **INPUT ERROR**.

## Data format

`data/lab04_scores.csv`:

```csv
student_id,section,score
2401,A,74
...
```

The Hypothesis page includes one-click Lab 04, Iris and Palmer Penguins samples, and imports CSV/TSV
and `.xlsx` workbooks (the first worksheet); legacy `.xls` is not supported. CSV accepts `,`, `;` and
tab delimiters, quoted or multiline fields, a UTF-8 BOM, `#` comments, and missing/non-numeric cells
(skipped). Numeric columns appear in the selector; bundled samples choose a useful starting column
(`score`, `sepal_length` or `body_mass_g`), otherwise the most
populated numeric column is selected.

Malformed CSV quoting rejects the import and reports the record's starting physical line; comment
markers and blank lines inside quoted fields remain data. Summary statistics reject non-finite values
and unrepresentable sample deviations. Use **LOAD LAB 04**, **LOAD IRIS DATA** or **LOAD PENGUINS**
in the Hypothesis CSV panel. Palmer Penguins starts with `body_mass_g`; choose another measurement in
the numeric-column selector if useful. The SQL scripts in `data/` can be loaded into SQLite
directly; the GUI does not execute SQL files. See `data/README.md` and `sources/README.md` for import
steps and dataset attribution, DOI and license.

## Tests

`ctest` runs the core/persistence binaries plus native GUI checks when Qt is available.
Lua guards and Linux packaging fixtures run when their interpreters/tools are installed:

* **test_statistics** — normal/t quantiles, p-values, CI, verdicts, Cohen's d.
* **test_csv** — header detection, quote-aware delimiter selection, decimal commas, multiline fields,
  malformed-quote line numbers, skipped cells, stable summaries and bundled Iris/Penguins datasets.
* **test_curve** — chart geometry shared by the widget and the CLI.
* **test_distributions** — all nine PDF-PMF-CDF-quantile tables, validation, CLT sampler.
* **test_calculator** — precedence, implicit multiplication, functions, errors, `Ans`/history.
* **test_latex** — plain maths → LaTeX, validation, plain-text mirror, number formatting.
* **test_session** — run bookkeeping, `.sigmos` round-trip, rejected files, report text.
* **test_session_store** — atomic save, listing, reload, deletion, error paths.
* **test_formulas** — the MATH 105 formula sheet: every formula has solver forms, substitution
  evaluates to the documented value, missing inputs and non-positive scales are refused.
* **test_study_content** — the course catalogue: book order, search, house style of the entries,
  and the two-way link between chapters and the formula sheet.
* **test_database** — the SQLite store: both catalogues round-trip, the seed is idempotent and
  refreshes edited content, the session save/load cycle keeps every row, and the failure paths.
* **test_localization** — the Arabic table: unique keys, Arabic text in every entry, reversible in
  both directions, and the language tags.
* **test_estimation** — one-sided and two-sided intervals, a proportion interval, sample sizes.
* **test_sampling** — the chapter 8 table: t beside z, chi-square and F critical values.
* **gui_smoke** — `Sigmos --smoke` under the offscreen platform: every page builds, each page's
  reset computes, the interface survives a switch to Arabic and back, the widgets added by name are
  present, and the three painted canvases carry accessible names.
* **test_inference** — two-sample pooled and Welch, paired, chi-square goodness-of-fit and
  independence, the chi-square and F CDF/quantile tables, one-way ANOVA and the regression line,
  all against reference values computed independently.
* **test_layering** — core/data stay Qt-free, no HTML, no optics, AUTOUIC enabled.

With Lua installed, `lua_reference_values`, `lua_session_fixture`, `lua_layering_guard` and
`lua_translation_guard` join them — the last one fails when a form label has no Arabic entry or an
entry is never shown.

## Status

All six workbench pages use Qt Designer forms: Study hub, Hypothesis test, Analysis, Probability Lab,
Notes and Session. They sit on a Qt-free statistics engine, a SQLite store, a bilingual interface and
a command-line runner. The remaining course-content task is tracked in `docs/ROADMAP.md`: reconcile
the chapter guide against the actual lecture notes and add verified slide/page references. That work
is waiting for the course notes.

### Updating the formula sheet

`docs/CHEAT_SHEET.md` is generated, not maintained independently. After editing the formula
catalogue, run `./build-core/tools/sigmos_cli --formula-sheet > docs/CHEAT_SHEET.md`.
`test_formulas` rejects drift. The GUI's **Formula sheet** dialog uses the same generator;
`Sigmos --check-formula-sheet` tests it offscreen in English and Arabic, including saving.
See `NOTICE` for references and third-party attributions, and `docs/project/README.md` for the
separate course-presentation material.
