# MATH 105 Stats

A C++20 + Qt 6 desktop workbench for the Math 105 (Probability & Statistics) project.
It implements a **one-sample Z-test / t-test** with CSV ingestion, a live sampling-distribution
chart, an LCD-style calculation readout, and Markdown/CSV export — on a dark scientific
workbench theme (`#282828` canvas, `#3c3836` panels, `#458588` accents, `#28333b` LCD).

The architecture follows the PHY104 Optical Assistant project: a **Qt-free calculation core**
(`src/core/`) with fast dependency-free tests, and a thin **Qt 6 widget layer** (`src/ui/`) that
only renders what the engine returns.

```
src/core/     pure C++20: statistics, CSV parsing, chart geometry, reports   (no Qt)
src/ui/       Qt 6 Widgets: workbench window, custom-painted chart, theme     (no math)
tools/        math105_cli — same engine, Qt-free, for demos and CI
tests/        ctest suites: statistics, CSV, chart geometry, layering guard
assets/       QSS theme + Qt resource file
data/         lab04_scores.csv (36 exam scores, n · x̄ · s workflow)
docs/         architecture + formulas for the methodology/results slides
preview/      browser mirror of the workbench (UI preview only, not the app)
```

## Build

Prerequisites: CMake ≥ 3.21, Ninja, a C++20 compiler. Qt 6 Widgets is needed only for the GUI.

```bash
# Debian / Ubuntu
sudo apt install cmake ninja-build qt6-base-dev g++

# Configure + build
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel

# Run the tests
ctest --test-dir build --output-on-failure

# Launch the workbench
./build/src/ui/MATH105Stats
```

Fast core-only loop (no Qt required — this is what the numeric tests run against):

```bash
cmake -S . -B build-core -G Ninja -DCMAKE_BUILD_TYPE=Release -DMATH105_BUILD_GUI=OFF
cmake --build build-core --parallel && ctest --test-dir build-core --output-on-failure
```

CMake presets are provided: `cmake --preset release`, `cmake --preset core-only`.

If Qt 6 is missing and `MATH105_BUILD_GUI` is left on, configuration prints a warning and builds
the core, CLI and tests only instead of failing.

## Run

Start the app, keep the defaults (`n = 36`, `x̄ = 82.42`, `s = 9.65`, `μ0 = 78`, 95 %, α = 0.05,
t-test, two-tailed) and it opens on a calculated result. Or:

1. Click **CSV** → **LOAD lab04_scores.csv** (or **IMPORT CSV…**, also `Ctrl+O` / the sidebar).
2. Pick the score column; the engine derives `n`, `x̄` and `s` and runs the t-test.
3. Switch **Z-test** when σ is genuinely known, or change the tail to `LEFT` / `RIGHT`.
4. **EXPORT .MD** produces a report ready for the methodology/results slides; **EXPORT .CSV**
   produces a one-row results table.

The CLI mirrors the same flow:

```bash
./build/tools/math105_cli --csv data/lab04_scores.csv --mu0 78 --alpha 0.05
./build/tools/math105_cli --csv data/lab04_scores.csv --tail right --markdown
./build/tools/math105_cli --kind z --n 36 --mean 82.417 --sd 9.65 --mu0 78
```

## Input rules

| Field | Rule |
|---|---|
| `n` | whole number ≥ 1; a t-test additionally needs `n ≥ 2` (df = n − 1) |
| `x̄`, `μ0` | finite numbers |
| `σ` / `s` | finite and **> 0** |
| confidence | strictly between 0 % and 100 % |
| α | strictly between 0 and 1 |

Violations are highlighted on the field, reported in the error banner, and set the toolbar badge
to **INPUT ERROR**; no stale result is shown.

## Window shortcuts

`Ctrl+O` import CSV · `Ctrl+L` load `lab04_scores.csv` · `F5` recalculate · `Ctrl+R` reset ·
`Ctrl+E` export Markdown · `Ctrl+Shift+E` export results CSV.

The chrome mirrors the Figma workbench: 34 px title bar, 26 px menu row, 218 px navigation
sidebar, 78 px analysis toolbar, then the 244 / 454 / 308 px panel row and a 26 px status bar.

## Data format

`data/lab04_scores.csv`:

```csv
student_id,section,score
2401,A,74
...
```

The parser accepts `,`, `;` and tab delimiters, quoted fields, a UTF-8 BOM, `#` comments, and
missing/non-numeric cells (skipped). The score column is chosen by name (`score`, case-insensitive)
or defaults to the most populated numeric column.

## Testing

`ctest` runs four dependency-free suites:

- **test_statistics** — normal/Student-t CDF, p-values, critical values, confidence intervals,
  validation, formatting, report content.
- **test_csv** — header detection, delimiters, decimal commas, quoting, skipped cells, sample `s`,
  the shipped `lab04_scores.csv`.
- **test_curve** — shading probabilities sum to the p-value, rejection mass equals α, tap geometry.
- **test_layering** — the core never includes Qt or UI headers, and no PHY104 optics remain.

## Notes

- The UI in this repository is built against **Qt 6 Widgets only** (no Qt Charts): the chart is a
  custom `QWidget` painter fed by Qt-free geometry in `src/core/CurvePlot.*`.
- `preview/index.html` is a browser mirror of the same layout and math, useful for reviewing the
  design where Qt cannot be installed. It is not part of the shipped application.

See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) and [docs/FORMULAS.md](docs/FORMULAS.md).
