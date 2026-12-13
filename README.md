# Sigmos — Math 105 Probability & Statistics workbench

**Sigmos** is a native C++20 + Qt 6 desktop workbench for the Math 105 (Probability & Statistics)
project. It follows the layered architecture of the PHY104 *Physics Optical Assistant* and keeps
none of its optics: the physics engine is replaced by a probability / inference engine, the
optics canvases by distribution charts, and the PHY104 study-notes and calculator ideas by a
LaTeX notes editor + scientific calculator.

```
src/core/     pure C++20: distributions, inference, CSV, calculator, LaTeX writer, session model,
              report text — builds and tests with no GUI toolkit at all
src/data/     persistence: `.sigmos` session files on disk (Qt-free, so it is unit tested)
src/ui/       Qt 6 Widgets: Designer `.ui` forms (AUTOUIC) + custom-painted chart / LaTeX preview
tools/        sigmos_cli (Qt-free runner) and Lua helper/verification scripts
tests/        ctest suites: statistics, CSV, chart geometry, distributions, calculator, LaTeX,
              session model, session store, layering guard
assets/       QSS theme + Qt resource file
data/         lab04_scores.csv (36 exam scores: the lab_04 dataset)
docs/         architecture, formulas, remaining work, report/session formats
```

## Features

* **Study hub** — the opening screen: the eleven course chapters in textbook order (Walpole 9e)
  with objectives, one-statement sections and formulas, a searchable chapter list, and a formula
  solver that substitutes known values and evaluates the expression.

**Probability Lab** — Normal, Binomial and Poisson distributions:

* density / mass at a query point, `P(X ≤ x)`, `P(X < x)`, `P(X > x)`;
* closed-form mean, variance and standard deviation;
* shaded curve (normal) or PMF stems (binomial / Poisson) drawn by a custom `QPainter` widget;
* CLT simulation: draws `trials` samples of size `n` with a deterministic xorshift RNG and reports
  the mean / standard deviation of the sample means against `σ/√n`.

**Hypothesis testing & CSV analysis** — one-sample Z-test (known `σ`) or t-test (sample `s`) from
a CSV or from a manual summary (`n`, `x̄`, `σ`/`s`, `μ0`, confidence, `α`, one/two-tailed):
`SE`, statistic, `p`-value, critical value, CI, margin of error, difference, Cohen's `d`, decision.

**Notes, LaTeX writer and calculator** — notes with `$…$` maths, the LaTeX writer
(`Sigmos::Latex::fromPlainMath` turns `σ / √n` into `\sigma / \sqrt{n}`), a `QPainter`-based
LaTeX preview (no web engine), and a scientific calculator with history and `Ans`.

**Reports and sessions** — Markdown results, CSV export, a printable plain-text session report
painted through `QPrinter`/`QPdfWriter` (never HTML), and `.sigmos` session files
(`run` / `equation` / `notes` entries) written atomically by `src/data`.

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

Presets: `cmake --preset release`, `cmake --preset core-only`.
If Qt 6 is missing and `SIGMOS_BUILD_GUI` is on, configuration prints a warning and builds the
core, the store, the CLI and the tests instead of failing.

## Command line

```bash
# Hypothesis test from the sample dataset
./build/tools/sigmos_cli --csv data/lab04_scores.csv --mu0 78 --alpha 0.05

# Manual summary, Z-test, right tail
./build/tools/sigmos_cli --kind z --n 36 --mean 82.417 --sd 9.65 --mu0 78 --tail right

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

They run as ctest checks when a Lua interpreter is found (`cmake` reports `Lua: …` at configure
time); otherwise the C++ tests remain the source of truth.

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
| Poisson `λ` | > 0 |
| discrete query `k` | whole, ≥ 0, ≤ `n` for binomial |

Violations highlight the field, fill the error banner and set the toolbar badge to **INPUT ERROR**.

## Data format

`data/lab04_scores.csv`:

```csv
student_id,section,score
2401,A,74
...
```

The parser accepts `,`, `;` and tab delimiters, quoted fields, a UTF-8 BOM, `#` comments and
missing/non-numeric cells (skipped). The score column is chosen by name (`score`, case-insensitive)
or defaults to the most populated numeric column.

## Tests

`ctest` runs eleven dependency-free binaries:

* **test_statistics** — normal/t quantiles, p-values, CI, verdicts, Cohen's d.
* **test_csv** — header detection, delimiters, decimal commas, quoting, skipped cells.
* **test_curve** — chart geometry shared by the widget and the CLI.
* **test_distributions** — normal/binomial/Poisson PDF-PMF-CDF tables, validation, CLT sampler.
* **test_calculator** — precedence, implicit multiplication, functions, errors, `Ans`/history.
* **test_latex** — plain maths → LaTeX, validation, plain-text mirror, number formatting.
* **test_session** — run bookkeeping, `.sigmos` round-trip, rejected files, report text.
* **test_session_store** — atomic save, listing, reload, deletion, error paths.
* **test_formulas** — the MATH 105 formula sheet: every formula has solver forms, substitution
  evaluates to the documented value, missing inputs and non-positive scales are refused.
* **test_study_content** — the course catalogue: book order, search, house style of the entries,
  and the two-way link between chapters and the formula sheet.
* **test_layering** — core/data stay Qt-free, no HTML, no optics, AUTOUIC enabled.

With Lua installed, `lua_reference_values`, `lua_session_fixture` and `lua_layering_guard` join them.

## Status

All five screens of the workbench are in place on Designer `.ui` forms — Study hub (chapters,
formula solver, overview), Hypothesis test, Probability Lab, Notes and Session — on top of a
Qt-free engine, store, CLI and Lua guards. What is still open is tracked in `docs/ROADMAP.md`:

* the Arabic interface and RTL layout (the app is English-only today);
* the lecture notes themselves, which the hub's chapter text still has to be reconciled with;
* the course topics the engine does not compute yet — two-sample tests, goodness-of-fit and
  ANOVA, regression — and the distributions beyond normal/binomial/Poisson.
