# Architecture

## Goals

1. **Fast iteration** — the statistical engine and CSV logic build and test in a few seconds,
   without Qt, a display server, or a test framework.
2. **One source of truth** — the Qt widget layer contains no statistics: it reads `TestResult`
   and `CurvePlot` values and paints them.
3. **Visible boundaries** — a layering test fails the build when the core reaches for Qt or the
   UI, or when an optics leftover from PHY104 reappears.

## Layers

```
┌──────────────────────────────────────────────────────────────┐
│ src/ui (Qt 6 Widgets)                                        │
│   MainWindow · WorkbenchPage · DistributionChart · Theme      │
│   - forms, chart painting, file dialogs, QSS                   │
└───────────────▲──────────────────────────────────────────────┘
                │ TestResult · CurvePlot · CsvParseResult · std::string
┌───────────────┴──────────────────────────────────────────────┐
│ src/core (C++20, Qt-free)                                     │
│   Stats · CsvData · CurvePlot · Report · Format               │
└───────────────▲──────────────────────────────────────────────┘
                │ same headers
┌───────────────┴──────────────────────────────────────────────┐
│ tools/math105_cli · tests                                     │
└──────────────────────────────────────────────────────────────┘
```

- `src/core` may include only the C++ standard library and its own headers.
- `src/ui` may include `src/core` headers and Qt; the reverse is forbidden.
- The CLI and tests link `math105_core`; the GUI links `math105_ui`, which links the core.

## Core modules

| File | Responsibility |
|---|---|
| `Format.*` | deterministic number/p-value/percent formatting (LCD, CLI, reports) |
| `Stats.*` | distribution functions, validation, `runTest`, verdict/effect labels |
| `CsvData.*` | delimited-text parser, column selection, sample summary (`n`, `x̄`, `s`, median, quartiles) |
| `CurvePlot.*` | normalised density samples, p-value and rejection polygons, exact region masses |
| `Report.*` | Markdown report and one-row CSV export |

`Stats::TestSettings` is the only input structure; `Stats::TestResult` is the only output.
`CurvePlot` is derived from a valid `TestResult`, so geometry can never describe a different test.

## Numerical methods

- **Normal CDF**: `Φ(z) = ½·erfc(−z/√2)` using `std::erfc` (full double precision).
- **Normal quantile**: bisection on the CDF over [−40, 40]; terminates at double precision. No
  magic coefficient tables to mistype; a handful of calls per keystroke is negligible.
- **Student t CDF**: regularised incomplete beta via Lentz's continued fraction, wrapped in the
  standard symmetry transform.
- **Student t quantile**: bracketing + bisection on the CDF.
- **p-values**: two-tailed `2·min(F(t), 1−F(t))`; one-tailed `F(t)` or `1−F(t)`.
- **Intervals**: `x̄ ± q(1 − (1−confidence)/2) · SE`, with `q` from the matching distribution.

Bisection is chosen deliberately: it cannot overshoot, needs no derivative, and is exact to
double precision for the quantiles this app displays.

## UI composition

`MainWindow` reproduces the Figma window chrome: a 34 px title bar (Σ mark, document name,
window controls), a 26 px menu row (`File`, `Edit`, `Data`, `Help`), the 218 px navigation sidebar
(brand mark, nav items, build identity) and a 26 px status bar (engine caption, dataset, build).

`WorkbenchPage` fills the workspace to the right of the sidebar:

1. **Analysis toolbar** (78 px): test title, live model subtitle, dataset chip, `READY` /
   `CALCULATED` / `INPUT ERROR` badge, `RUN TEST` and `RESET`.
2. **Data and parameters** (fixed 244 px, `#3c3836`, radius 6, 14 px padding): MANUAL/CSV
   segmented switch, a two-column field grid, test model, tail toggle, error banner, formula.
3. **Visualization and assumptions** (stretch, ≥ 454 px): custom-painted sampling distribution,
   legend, sample-summary and model-interpretation cards.
4. **Results and summary** (fixed 308 px, LCD `#28333b`): p-value hero, tabular monospace metrics,
   decision badge and export buttons.

State changes are synchronous: every edit re-parses, validates, recalculates and repaints. A
`syncing_` guard prevents CSV population from firing intermediate calculations.

## Theming

`assets/styles/math105.qss` carries the visual language; `Theme` applies the Fusion style, a dark
`QPalette` (so native dialogs match), and the QSS resource `:/styles/math105.qss`.

Tokens: canvas `#282828`, panel `#3c3836`, inset `#32302f`, border `#504945`, accent `#458588`,
accent-soft `#83a598`, amber `#d79921`, red `#fb4934`, green `#b8bb26`, text `#ebdbb2`,
dim `#a89984`, LCD `#28333b`.

Dynamic properties (`state`, `decision`, `fieldError`) style the status badges, decision banners
and invalid fields; widgets are repolished after a property changes.

## Build identity

CMake reads the version from the top-level `project(...)` and captures the short git commit, then
generates `build/src/core/version.h`. The sidebar shows `v0.1.0` and the commit; the status bar
shows the build date. `math105_cli` prints the commit in its banner.

## Enforcement

`tests/test_layering.cpp` scans every tracked source and fails on:

- `#include <Q…>` or Qt types in `src/core`;
- `phy104`, `Snell`, `wavelength`, `Optical` anywhere in `src`;
- UI includes or class names in `src/core`;
- `main()` inside the core library;
- a missing `src/ui/CMakeLists.txt`.

The UI is compiled only when Qt 6 is present; the core and its tests always build.
