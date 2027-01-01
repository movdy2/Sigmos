# Build & Commands

The commands on this page are the common developer tasks. Run them from the repository root. For how to use the app itself, see the [User guide](USER_GUIDE.md); for design details, see [Architecture](ARCHITECTURE.md); for the Math 105 course deliverables, see [docs/project](project/README.md). The [documentation index](README.md) lists every other document.

**Contents:** [Requirements](#requirements) · [Presets](#presets) · [Build, test, run](#build-test-and-run-the-app) · [Core-only build](#core-only-build-no-qt) · [CLI examples](#useful-cli-examples) · [Quality guards](#quality-guards) · [Generated and reviewed files](#generated-and-reviewed-files) · [Math 105 project commands](#math-105-project-commands) · [Packaging](#build-a-debian-package) · [Troubleshooting](#troubleshooting)

## Requirements

- CMake 3.21 or newer and Ninja.
- A C++20 compiler (GCC or Clang; MSVC is supported in CI).
- Qt 6 Widgets and PrintSupport for the desktop app. Qt is not needed for the core-only build.
- Optional: Lua 5.3+ (or LuaJIT) for the helper scripts, which `ctest` runs as guards. Without Lua, those checks are skipped.
- Optional: `dpkg-deb`, `tar` and `bash` for the Linux packaging checks, and Python 3 with `python-pptx` for the project deck.

On Ubuntu/Debian, install the GUI build tools with:

```bash
sudo apt update
sudo apt install cmake ninja-build g++ qt6-base-dev libgl1-mesa-dev lua5.4
```

Windows CI uses Qt 6.5 LTS, `windeployqt` and MSVC; the AppImage job uses the same Qt 6.5 LTS so the shipped artifact matches the tested one.

## Presets

[`CMakePresets.json`](../CMakePresets.json) defines two configurations; both use Ninja and `CMAKE_BUILD_TYPE=Release`.

| Preset | Build directory | GUI | CLI | Tests | Use for |
| --- | --- | --- | --- | --- | --- |
| `release` | `build/` | ON (if Qt 6 Widgets/PrintSupport is found) | ON | ON | The workbench, CLI and the full `ctest` suite. |
| `core-only` | `build-core/` | OFF | ON | ON | Fast numerical/test loop on a machine without Qt. |

`SIGMOS_BUILD_GUI`, `SIGMOS_BUILD_CLI` and `SIGMOS_BUILD_TESTS` can also be set directly with `-D`. CMake captures the short git commit and the UTC build date into `build/src/core/version.h`; the CLI banner, the sidebar and the status strip all read that identity, which is why a release built from a different commit shows a different build string.

## Build, test, and run the app

The `release` preset builds the GUI, CLI, and tests:

```bash
cmake --preset release
cmake --build --preset release --parallel
ctest --preset release
./build/src/ui/Sigmos
```

`ctest --preset release --output-on-failure` prints details for a failing check. Run a subset with `ctest --preset release -R 'test_formulas|gui_smoke'` or list them with `ctest --preset release -N`.

To install the app to a prefix after building:

```bash
sudo cmake --install build --prefix /usr/local
```

The install carries the executable, the `data/` samples, the desktop entry, the icon, the licence text and the notices; the `.deb` layout is checked before packaging (see below).

## Core-only build (no Qt)

Use this for a faster numerical/test loop when Qt is not installed:

```bash
cmake --preset core-only
cmake --build --preset core-only --parallel
ctest --preset core-only
```

`src/core` and `src/data` include only the C++ standard library (plus the vendored SQLite amalgamation), so the numerical tests, session store, database and CLI all build here. `src/ui`, its Designer forms and the Qt resources are compiled by AUTOUIC/AUTORCC into the executable target in the `release` preset.

## Useful CLI examples

After a release build, the CLI is at `build/tools/sigmos_cli`; in a core-only build it is at `build-core/tools/sigmos_cli`.

```bash
# One-sample t-test from a CSV column
./build/tools/sigmos_cli --csv data/lab04_scores.csv --mu0 78 --alpha 0.05

# Probability for a normal distribution and a CLT simulation
./build/tools/sigmos_cli --dist normal --mu 100 --sigma 15 --x 115 --clt 30

# Two-sample Welch t-test from summary statistics
./build/tools/sigmos_cli --welch --n1 12 --mean1 85 --sd1 4 --n2 10 --mean2 81 --sd2 5
```

More of the engine's surface:

```bash
# Paired, chi-square goodness-of-fit and regression
./build/tools/sigmos_cli --paired 12,15,14,10 11,14,13,9
./build/tools/sigmos_cli --gof 4,6,17,16,8,9 10,10,10,10,10,10
./build/tools/sigmos_cli --regression 1,2,3,4,5,6 2.1,3.9,6.2,8.1,9.8,12.3

# Estimation: proportion interval and sample size for a mean
./build/tools/sigmos_cli --proportion 42 --trials 100 --confidence 95
./build/tools/sigmos_cli --size mean --sd 9.6522 --margin 2 --confidence 95

# Chapter 8 sampling tables, the generated sheet and a chapter study sheet
./build/tools/sigmos_cli --tables --alpha 0.05 --rows 15
./build/tools/sigmos_cli --formula-sheet > /tmp/sigmos-formulas.md
./build/tools/sigmos_cli --chapter 9
```

See `./build/tools/sigmos_cli --help` for every option. The [User guide](USER_GUIDE.md#the-cli) explains which GUI controls the options correspond to.

## Quality guards

`ctest` runs more than unit tests. The scripts in `tools/` are Lua only (standard library, no modules), so they run anywhere Lua is available; the C++ tests that scan the source tree are dependency-free as well.

| Guard | What it refuses |
| --- | --- |
| `test_layering`, `lua_layering_guard` | Qt in `src/core`/`src/data`, UI dependencies in the engine, optics leftovers, HTML/web views, non-Lua tools, hand-edited `ui_*.h`. |
| `lua_translation_guard` | A form label with no Arabic entry, a dead translation, Arabic without Arabic letters, a term the interface never uses, or a rejected spelling from [ARABIC_GLOSSARY.md](ARABIC_GLOSSARY.md). |
| `lua_citation_guard` | A chapter reference that names a book the [bibliography](FORMULAS.md#bibliography) does not list, or that carries no chapter/section locator. |
| `lua_versions_guard` | A release number in `README.md`, `docs/ARCHITECTURE.md` or `packaging/check-deb.sh` that differs from `project(Sigmos VERSION …)` in `CMakeLists.txt`. |
| `lua_design_assets` | A picture a design form paints that is missing from the resource bundle. |
| `test_formulas` | A `docs/CHEAT_SHEET.md` that no longer matches `formulaSheetMarkdown(allFormulas())` byte-for-byte, duplicate IDs, or a textbook formula no chapter reaches. |
| `test_study_content` | A thin or out-of-order chapter catalogue, a bad `formulaId`, or an unreachable chapter (see [STUDY_HUB.md](STUDY_HUB.md)). |
| `gui_smoke`, `gui_exercise`, `gui_formula_sheet`, `gui_design_forms` | A broken Designer form, a lost About dialog or formula sheet, a handler that fails when its buttons are pressed offscreen. |
| `gui_screenshots`, `gui_design_screenshots` | A changed pixel or page shape against the reviewed PNG baselines (Linux Qt only). |
| `packaging_*`, `lua_release_notes` | A malformed Debian/AppImage layout or release notes that cannot be extracted exactly for a tag. |

A few headless entry points are useful outside `ctest`:

```bash
QT_QPA_PLATFORM=offscreen ./build/src/ui/Sigmos --smoke
QT_QPA_PLATFORM=offscreen ./build/src/ui/Sigmos --exercise
QT_QPA_PLATFORM=offscreen ./build/src/ui/Sigmos --check-formula-sheet
lua tools/check_versions.lua --root .
lua tools/check_citations.lua --root .
```

## Generated and reviewed files

Some checked-in files are produced or consumed by the build; edit their source, not the copy.

| File | Regenerate / review with |
| --- | --- |
| `docs/CHEAT_SHEET.md` | `./build/tools/sigmos_cli --formula-sheet > docs/CHEAT_SHEET.md` (compared byte-for-byte by `test_formulas`; platform newline handling is in the test). |
| `build/src/core/version.h` | `cmake --preset …` (generated from `src/core/version.h.in`). |
| `tests/screenshots/baseline/*.png`, `pages.txt` | `QT_QPA_PLATFORM=offscreen ./build/src/ui/Sigmos --screenshots <dir>`, review, then `--check-screenshots <dir>`. |
| `tests/screenshots/design/*.png` | `Sigmos --screenshots <dir>` also writes `design_<root>.png`; compare with `--check-design-screenshots`. |
| `CHANGELOG.md` | Add entries under `[Unreleased]`, then move them into a `## [x.y.z]` section before tagging; `tools/release_notes.lua` extracts exactly one section. |

Another platform's text stack moves glyph edges, so screenshot comparisons are enabled on Linux and rendered with the same Qt as the reviewed baselines. A change to visible copy or layout needs fresh, reviewed renders.

## Math 105 project commands

Reproduce the 100,000-round Monte Carlo analysis and generate a CSV when needed:

```bash
python3 docs/project/simulate.py
python3 docs/project/simulate.py --csv-output /tmp/one-die-game.csv
```

The small synthetic CSV for testing the app is already included at `docs/project/data/synthetic_one_die_game_1000.csv`.

To rebuild the editable PowerPoint, install the Python dependency in an isolated environment:

```bash
python3 -m venv .venv
.venv/bin/pip install python-pptx
.venv/bin/python docs/project/build_deck.py
```

See [docs/project/README.md](project/README.md) for the report, slides and submission checklist.

## Build a Debian package

After configuring and building with the `release` preset:

```bash
cd build
cpack -G DEB
```

The package and SHA-256 checksum are written to the build directory (`sigmos_<version>_<arch>.deb` plus its `.sha256`). `packaging/check-deb.sh` lists the archive without extracting it and verifies exact names, regular non-empty files, uniqueness and executable mode. For end-user downloads, prefer the tested assets on the [GitHub Releases page](https://github.com/movdy2/Sigmos/releases/latest); the release workflow builds and smoke-tests the `.deb`, the AppImage and the portable Windows ZIP before publishing them.

## Troubleshooting

| Symptom | What to do |
| --- | --- |
| `Qt6 Widgets was not found` at configure time | Install `qt6-base-dev` (or Qt 6 via the online installer), or use `cmake --preset core-only` / `-DSIGMOS_BUILD_GUI=OFF`. The engine, CLI and tests still build. |
| `gui_screenshots` fails after a copy or layout change | Regenerate the renders with `Sigmos --screenshots`, review them, and replace the baselines together with `pages.txt`. |
| `test_formulas` reports a stale sheet | Regenerate it with `sigmos_cli --formula-sheet` instead of editing the Markdown by hand. |
| `lua_*` checks are missing | Install `lua5.4` (or `lua5.3`/`luajit`) and re-run CMake configure so `SIGMOS_LUA_EXECUTABLE` is found. |
| `lua_versions_guard` fails | `CMakeLists.txt` is the truth; update the release number in `README.md`, `docs/ARCHITECTURE.md` and `packaging/check-deb.sh` to match. |
| `lua_citation_guard` fails | Add the book to the [bibliography](FORMULAS.md#bibliography) and give the chapter reference a `ch. n` or `§n` locator. |
| Headless GUI checks fail on a headless machine | Set `QT_QPA_PLATFORM=offscreen` as `ctest` does for the GUI tests. |
