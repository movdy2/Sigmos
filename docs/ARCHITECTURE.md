# Sigmos architecture

Sigmos is the Math 105 probability & statistics workbench. It reuses the *shape* of the PHY104
Optical Assistant (layers, warning policy, dependency-free tests, build identity, Lua tooling) and
none of its optics.

```
                    ┌──────────────────────────────────────────────┐
  Qt 6 Widgets ────►│ src/ui      .ui forms (AUTOUIC) + QPainter    │
                    │             charts, LaTeX preview, printing   │
                    └───────────────┬──────────────────────────────┘
                                    │ includes only public headers
                    ┌───────────────▼──────────────┐   ┌────────────────────────────┐
                    │ src/data  SessionStore       │──►│ src/core                   │
                    │           .sigmos files      │   │ distributions · inference  │
                    └──────────────────────────────┘   │ CSV · calculator · LaTeX   │
                                                       │ session model · reports    │
                                                       └────────────────────────────┘
```

Rules enforced by `tests/test_layering.cpp` and `tools/check_layering.lua`:

* `src/core` and `src/data` include only the C++ standard library: they build with
  `-DSIGMOS_BUILD_GUI=OFF` and carry every numeric test.
* `src/core` never includes UI headers; `src/data` never names Qt types.
* No HTML, no web engine, no `preview/` browser mirror: the UI is Designer forms, the reports are
  plain text/Markdown painted by Qt.
* `tools/` is Lua only (no Python, no shell helpers) and `src/ui` enables `AUTOUIC`.

## Modules

| File | Responsibility |
|---|---|
| `core/Stats.*` | one-sample Z/t-test: SE, statistic, p-value, critical value, CI, Cohen's d, verdicts |
| `core/Distributions.*` | normal/binomial/Poisson densities, CDFs, stats, plot geometry, CLT sampler |
| `core/CsvData.*` | delimited-text parser, column selection, sample summary (`n`, `x̄`, `s`, …) |
| `core/CurvePlot.*` | chart geometry (axis range, ticks, shaded regions) shared by widget and CLI |
| `core/Calculator.*` | recursive-descent calculator with `Ans`, history, implicit multiplication |
| `core/Latex.*` | plain/unicode maths → LaTeX, validation, plain-text mirror, number formatting |
| `core/Session.*` | saved runs, notes, equations, last export; the `.sigmos` text format |
| `core/Report.*` | Markdown reports (test, distribution, session) and the printable plain-text report |
| `data/SessionStore.*` | `$XDG_DATA_HOME/sigmos/sessions/*.sigmos`, atomic save, listing, deletion |

## Numerics

* Normal CDF from `erfc`; quantiles by bisection on that CDF (exact to double precision).
* Student t through the regularised incomplete beta; quantiles by bisection.
* Binomial/Poisson masses in log space (`lgamma`) so `C(n,k)` never overflows.
* CLT sampler: xorshift64* plus Box–Muller (normal), Bernoulli sums (binomial), Knuth (Poisson);
  a fixed seed makes the UI and the tests reproducible.

## Session file format (`.sigmos`)

```
sigmos-session 1
title<TAB>lab_04 demo session
notes<TAB>Mean score 82.4167 against mu0 = 78.\nSE = 1.6087 ...
export<TAB>/tmp/sigmos-report.md
equation<TAB>Standard error<TAB>SE = s/\sqrt{n}
run<TAB>1<TAB>Hypothesis test<TAB>n = 36 · t-test<TAB>p = 0.0095 · REJECT H0<TAB>1
```

One `key<TAB>value…` line per entry, `\n`/`\t`/`\\` escaped. `Session::toText()` and
`Session::fromText()` own the format; `SessionStore` only moves bytes (temporary file + rename).

## UI composition (Figma `lab_04.math105`)

`MainWindow` reproduces the Figma window chrome: 34 px title bar (Σ mark, document name, window
controls), 26 px menu row, 218 px navigation sidebar and a 26 px status bar. Pages live in a
stacked widget:

1. **Hypothesis test** — analysis toolbar (78 px), *Data and parameters* (244 px), *Visualization
   and assumptions* (≥ 454 px), *Results and summary* (308 px, LCD register).
2. **Probability Lab** — distribution selector, parameters, query point, chart, readout, CLT card.
3. **Notes** — LaTeX editor, preview, calculator keypad and history.
4. **Session** — saved runs, session files, report preview and print/export buttons.

Theme tokens: canvas `#282828`, panel `#3c3836`, border `#504945`, accent `#458588`,
accent-soft `#83a598`, LCD `#28333b`, text `#ebdbb2`, dim `#a89984`, amber `#d79921`, red `#fb4934`.

State changes are synchronous: every edit re-parses, validates, recalculates and repaints; a
`syncing_` guard stops programmatic field fills from firing intermediate calculations.

## Build identity

CMake reads the version from `project(Sigmos …)`, captures the short git commit and the UTC build
date, and generates `build/src/core/version.h`. The sidebar shows `v0.2.0 · <commit>`; the status
bar shows the full build identity; `sigmos_cli` prints it in every banner.

## Enforcement summary

| Guard | Where |
|---|---|
| Qt-free core/data, no optics, no HTML, Lua-only tools, AUTOUIC | `tests/test_layering.cpp`, `tools/check_layering.lua` |
| Reference numbers recomputed independently | `tools/reference_values.lua` |
| Session writer round-trip | `tools/session_fixture.lua`, `tests/test_session.cpp` |
