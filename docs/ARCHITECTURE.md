# Sigmos architecture

Sigmos is the Math 105 probability & statistics workbench. It reuses the *shape* of the PHY104
Optical Assistant (layers, warning policy, dependency-free tests, build identity, Lua tooling) and
none of its optics. The [documentation index](README.md) maps every other document; the
[User guide](USER_GUIDE.md) describes the screens from a student's point of view, and
[Build & Commands](BUILD_AND_COMMANDS.md) covers the presets and guards from a contributor's.

## Where to start reading

| Question | Document | Code to read next |
| --- | --- | --- |
| What does the app do? | [User guide](USER_GUIDE.md) | `src/ui/MainWindow.cpp` (navigation and wiring) |
| What does the hub contain, and how is it checked? | [STUDY_HUB.md](STUDY_HUB.md) | `src/core/StudyContent.cpp`, `src/core/FormulaSheet.cpp` |
| How is a statistic computed? | [FORMULAS.md](FORMULAS.md), [CHEAT_SHEET.md](CHEAT_SHEET.md) | `src/core/Stats.cpp`, `src/core/Distributions.cpp`, `src/core/Inference.cpp` |
| Where is a session kept? | [ARCHITECTURE.md](#session-file-format-sigmos), [ARCHITECTURE.md](#persistence-sqlite) | `src/core/Session.cpp`, `src/data/SessionStore.cpp`, `src/data/Database.cpp` |
| Why does the interface look like this? | [DESIGN.md](DESIGN.md) | `src/ui/design/`, `assets/design.qrc` |
| How do I build, test or package it? | [BUILD_AND_COMMANDS.md](BUILD_AND_COMMANDS.md) | `CMakeLists.txt`, `CMakePresets.json`, `tests/CMakeLists.txt` |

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
| `core/Distributions.*` | nine families (normal, binomial, Poisson, exponential, uniform, gamma, t, χ², F): densities, CDFs, quantiles, stats, plot geometry, CLT sampler |
| `core/Sampling.*` | chapter 8 table: t beside z, chi-square and F critical values for df = 1..n |
| `core/Estimation.*` | chapter 9 extras: mean and proportion intervals, one-sided bounds, sample sizes |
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
* Gamma, χ² and F densities in log space (`lgamma`); their CDFs go through the regularised
  incomplete gamma (`chiSquareCdf`), and quantiles by 200-step bisection on that CDF.
* Binomial/Poisson masses in log space (`lgamma`) so `C(n,k)` never overflows.
* CLT sampler: xorshift64* plus Box–Muller (normal), Bernoulli sums (binomial), Knuth (Poisson)
  and inverse transform on `distributionQuantile` for the continuous kinds; a fixed seed makes the
  UI and the tests reproducible.

## Database schema

`sigmos::data::Database` keeps one SQLite file with two halves: the session tables (`runs`,
`equations`, notes and the session meta) and the catalogue (`formulas`, `formula_forms`,
`formula_vars`, `chapters`, `objectives`, `sections`, `points`, `section_formulas`). A content
signature in `meta` decides whether the compiled catalogue still matches the stored one; when it
does not, the catalogue is replaced and the signature rewritten. Schema version 2 adds
`section_formulas.display_only`, and a version 1 file is migrated in place on open.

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

0. **Study hub** — the page the window opens on. Counter tiles, then four tabs: *Chapters*
   (course content by book chapter), *Formula solver* (substitute-and-evaluate), *Overview*
   (the four workbench areas plus the activity log) and *Tables* (the chapter 8 critical values
   for t beside z, chi-square and F, computed from the engine).
1. **Hypothesis test** — analysis toolbar (78 px), *Data and parameters* (244 px), *Visualization
   and assumptions* (≥ 454 px), *Results and summary* (308 px, LCD register).
2. **Analysis** — *Model* combo (two samples / chi-square / regression / estimation) over a stacked
   input panel, and a readout: LCD statistic, decision badge, p-value, critical value, df, interval, effect and
   one paragraph of interpretation. ANOVA runs on the same page in the chi-square/ANOVA family.
3. **Probability Lab** — distribution selector, parameters, query point, chart, readout, CLT card.
4. **Notes** — LaTeX editor, preview, calculator keypad and history.
5. **Session** — saved runs, session files, report preview and print/export buttons.

`MainWindow` owns the single `sigmos::Session` instance and hands it to the six pages; pages never
talk to each other, they only emit `statusChanged` / `noticeRequested` / `runRecorded` for the
window to refresh the status strip and the sidebar counters.

Theme tokens, taken from the design's style guide (`assets/design/shapes` renders it, and the
`StyleGuide` form is the page): canvas `#282828`, surface `#3c3836`, border `#504945`, primary text
`#ebdbb2`, secondary `#bdae93`, muted `#928374`, blue accent `#458588`, LCD ink `#83a598`, LCD surface
`#20333b`; amber `#d79921` and red `#fb4934` mark warnings and errors. `assets/styles/sigmos.qss`
holds them and the shades derived from them; the guide names the seven above, and those seven are not
allowed to drift.

Each screen is a Qt Designer form (`src/ui/MainWindow.ui`, `StudyHubPage.ui`, `HypothesisPage.ui`,
`AnalysisPage.ui`, `ProbabilityLabPage.ui`, `NotesPage.ui`, `SessionPage.ui`) compiled by AUTOUIC;
the matching C++
class only binds the widgets to `sigmos_core`, so no geometry is written by hand and no
`ui_*.h` is ever edited. Custom widgets promoted from the forms are qualified with their
namespace in the `.ui` file (`sigmos::ui::DistributionChart`, `sigmos::ui::ProbabilityChart`,
`sigmos::ui::LatexPreview`) so uic emits the namespaced type.

A calculation runs only when the student asks for it: `RUN TEST` / `CALCULATE` fill the LCD
register, the chart and the decision badge, and `Reset inputs` reloads the worked-example
defaults (lab_04: n = 36, x̄ = 82.4167, s = 9.6522, μ₀ = 78, 95 %, α = 0.05). Invalid input flips
the badge to `INPUT ERROR`, marks the offending fields (`fieldError`) and leaves the previous
chart untouched. Every valid run is appended to the session, which is what the Session page,
the sidebar counters and the exported report read.

## Resources

Nothing the application draws is read from disk at run time: both bundles are compiled into the
executable by AUTORCC, so an installed copy cannot lose a picture, and a build tree behaves like the
package.

| Bundle | Prefix | Holds |
|---|---|---|
| `assets/assets.qrc` | `/styles` | `sigmos.qss`, the one stylesheet the window loads |
| `assets/assets.qrc` | `/icons` | `sigmos.svg`, the window and desktop icon |
| `assets/assets.qrc` | `/icons/nav` | the six sidebar glyphs, from Lucide 1.91.0 (ISC), recoloured to `#ebdbb2`; the licence sits beside them in `assets/icons/nav/LICENSE` |
| `assets/design.qrc` | `/design` | the design's 47 pictures, 182 diagrams (`shapes/`) and four fonts (`fonts/`) |

`assets/design` and `assets/fonts` came from the Figma export; the screens that paint them are the
forms in `src/ui/design`, described in `docs/DESIGN.md`. The two bundles are carried by the executable
target rather than by `sigmos_ui`: a static library's generated resource object is dropped by the
linker unless something references it.

## Study Hub content

`src/core/StudyContent.{h,cpp}` is the course text the Study hub renders: eleven chapters in the
order of the course textbook — Walpole, Myers, Myers & Ye, *Probability & Statistics for Engineers
& Scientists*, 9th ed. (Pearson, 2012) — each with a two-sentence summary, the objectives, and
sections that carry one statement per line plus the formulas they introduce. Chapter and section
numbers follow the book (`Walpole 9e, ch. 5`), so a lecture note can be placed without guesswork.
`Applied Statistics and Probability for Engineers` (Montgomery & Runger, 6th ed., Wiley, 2013) is
the second reference for the same ordering.

The catalogue is plain C++ with no database and no external files, which keeps it testable:
`tests/test_study_content.cpp` checks the book order, the search behaviour, the house style of the
entries (single statements, no padding) and that every `formulaId` used by a chapter exists in
`src/core/FormulaSheet`, and that every formula of the sheet is reachable from some chapter. To add
or correct content, edit `studyChapters()`; nothing else has to change.

`StudyHubPage` renders a chapter into `chapterContentLayout` as plain widgets (section titles,
bullet labels and the formula blocks) inside a `QScrollArea` — no rich-text or HTML engine is
involved. Search filters the chapter list through `searchChapters()`.

## Persistence: SQLite

`src/data/Database` owns one SQLite file. Tables: `formulas` / `formula_forms` / `formula_vars`,
`chapters` / `objectives` / `sections` / `points` / `section_formulas`, and `runs` / `equations` /
`notes` / `session_meta`. The catalogue tables are seeded from `allFormulas()` and
`studyChapters()`; `contentSignature()` hashes the compiled catalogue, and `prepare()` rewrites the
content only when that hash differs from the stored `meta.content_signature`, inside one
transaction. Session rows are replaced by `saveSession()` on every change and read back by
`loadSession()`.

`MainWindow` opens `Database::defaultPath()` before the pages exist, seeds it, hands the stored
catalogue to `StudyHubPage::setCatalogue()` and persists the session after each run. A failure to
open the database is not fatal: the compiled catalogue stays on screen and the `.sigmos` file path
still works. The `.sigmos` format is unchanged, so both stores read and write the same `Session`.

SQLite itself is vendored (`third_party/sqlite`, 3.38.2 amalgamation, public domain) with
`SQLITE_OMIT_LOAD_EXTENSION`, foreign keys on by default and warnings off for third-party code.

## Language

`src/core/Localization` holds the interface strings and their Arabic text and resolves them in both
directions, so the same table serves English → Arabic and Arabic → English. `src/ui/I18n` walks the
widget tree (labels, buttons, group boxes, tab titles, menus, actions, placeholders and the window
title), mirrors the layout for Arabic, and forces left-to-right on inputs, read-outs and the painted
canvases. The choice lives in `QSettings` under `ui/language`, is applied when the window is built
and is switched at runtime by the Help menu action.

Textbook content is not translated: chapter titles, sections and formulas are cited material and
stay in the language of the book, which is also what the exams use. `tools/check_translations.lua`
enforces the rest: every form label needs an entry, every entry needs a widget or literal that shows
it, and Arabic without Arabic letters is rejected.

## Statistics

`src/core/Stats` is the one-sample engine (Z and t, CIs, Cohen's d, the t distribution).
`src/core/Inference` adds the rest of the syllabus: two-sample tests (pooled and Welch), the paired
test, chi-square goodness-of-fit and independence with the regularised incomplete gamma behind the
chi-square CDF and quantile, one-way ANOVA with the regularised incomplete beta behind the F CDF and
quantile, and simple linear regression (slope, intercept, r, r², slope test and interval). Every function returns a result struct with its own validation issues, and each is
covered by `tests/test_inference` against reference values computed independently. The CLI exposes
them as `--two-sample`, `--welch`, `--paired`, `--gof` and `--regression`.

## Build identity

CMake reads the version from `project(Sigmos …)`, captures the short git commit and the UTC build
date, and generates `build/src/core/version.h`. The sidebar shows `v0.4.1 · <commit>`; the status
bar shows the full build identity; `sigmos_cli` prints it in every banner.

## Enforcement summary

| Guard | Where |
|---|---|
| Qt-free core/data, no optics, no HTML, Lua-only tools, AUTOUIC | `tests/test_layering.cpp`, `tools/check_layering.lua` |
| Reference numbers recomputed independently | `tools/reference_values.lua` |
| Session writer round-trip | `tools/session_fixture.lua`, `tests/test_session.cpp` |
| Every form label translated, no dead entries, rejected spellings refused | `tools/check_translations.lua`, `docs/ARABIC_GLOSSARY.md` |
| Every chapter cites a book in the bibliography with a locator | `tools/check_citations.lua`, `docs/FORMULAS.md` |
| Release number identical in CMake, README, this document and the package check | `tools/check_versions.lua` |
| Design forms only paint pictures that exist in the bundle | `tools/check_design_assets.lua` |
| Generated sheet matches the catalogue, IDs unique, textbook formulas reachable | `tests/test_formulas.cpp`, `tests/test_study_content.cpp` |
| Dialogs, forms, buttons and exports exercised offscreen | `Sigmos --smoke`, `--exercise`, `--check-formula-sheet`, `--check-design-forms` |
| Reviewed screenshot baselines and page shapes | `Sigmos --check-screenshots`, `--check-design-screenshots` |
| Debian/AppImage layout and release-note extraction | `packaging/*`, `tools/release_notes.lua` |

The full list with what each guard refuses is in
[BUILD_AND_COMMANDS.md](BUILD_AND_COMMANDS.md#quality-guards); the same page lists which checked-in
files are generated or reviewed rather than handwritten.

## Formula catalogue and sheet

`formulaSheet()` is the textbook-linked set: every entry must be reachable from a chapter.
`referenceFormulas()` is the revision-only set: no chapter may link one accidentally.
`allFormulas()` combines the two in stable order for the solver, SQLite seed and sheet dialog.
IDs must be globally unique; all forms in both sets go through the same solver tests.
The correlation coefficient belongs to the textbook set because chapter 11 already links it.

`formulaSheetMarkdown(allFormulas())` is the document generator. `docs/CHEAT_SHEET.md` is its
checked-in output, checked byte-for-byte (with platform text newline handling) by `test_formulas`.
Regenerate it using `sigmos_cli --formula-sheet`; do not transcribe a second copy.

`ui/MainWindow.cpp` owns navigation, page wiring and persistence; `MainWindowDialogs.cpp` owns
modal launchers and About; `MainWindowChecks.cpp` owns GUI smoke and screenshot checks.
`FormulaSheetDialog` owns the native reader and atomic UTF-8 save. Its headless check uses a
private temporary directory and covers both interface languages, document direction and I/O
failure. The Markdown document remains Latin/LTR while the surrounding dialog can mirror.

CI coverage includes core, persistence and UI code. The coverage job explicitly renders and
compares a fresh screenshot set as well as running ctest, so screenshot code is measured even
when reviewed baselines are absent. Stored baselines still run in the distribution-Qt job.

## Input robustness contracts

`CsvData` chooses a delimiter only from punctuation outside quotes in the first logical record.
It assembles multiline quoted records before splitting fields and reports a malformed record's
one-based starting physical line. CRLF is normalized; comments/blank lines are ignored only
outside a quoted record. Non-numeric cells are still skipped as before, but malformed quote
structure rejects the entire import rather than returning a partial numeric sample.

`summarize()` uses a scaled, Neumaier-compensated mean, with a residual correction limited to
closely clustered observations; mixed-sign cancellation must not receive that correction.
Deviations are accumulated with `hypot` instead of squaring potentially huge values, and quartiles
use `std::lerp`. Empty/non-finite samples and deviations beyond double range return `ok=false`.
This is still floating-point arithmetic, not arbitrary-precision statistics.

Run payloads keep the same stored encoding: `%25`, `%3B` and `%3D` escape punctuation. The decoder
accepts either hex letter case, empty values and one legacy trailing semicolon. Every field must
have one unescaped equals sign, keys must be non-empty and unique after decoding, and unknown or
incomplete escapes fail. Decode into a temporary map and publish it only on success; a failed
parse leaves the caller's map unchanged. Existing correctly encoded database/session records need
no migration. Malformed records are retained in storage but refused for replay.

The Debian layout checker lists the archive without extracting it and checks exact names, regular
non-empty files, uniqueness and executable mode for the application. `packaging_deb` builds real
small Debian fixtures to reject missing files disguised by backups, regex lookalikes, symlinks,
directories or empty content. `packaging_release_notes` exercises the actual Lua CLI's output,
exit statuses and failure diagnostics. Changelog sections must use ATX headings; fenced examples
and four-space-indented code cannot introduce a release heading, and any real level 1/2 heading
ends a selected section. Incomplete fenced release notes fail rather than being published.
