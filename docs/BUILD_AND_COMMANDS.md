# Build & Commands

The commands on this page are the common developer tasks. Run them from the repository root. For design details, see [Architecture](ARCHITECTURE.md); for the Math 105 course deliverables, see [docs/project](project/README.md).

## Requirements

- CMake 3.21 or newer and Ninja.
- A C++20 compiler (GCC or Clang; MSVC is supported in CI).
- Qt 6 Widgets and PrintSupport for the desktop app. Qt is not needed for the core-only build.

On Ubuntu/Debian, install the GUI build tools with:

```bash
sudo apt update
sudo apt install cmake ninja-build g++ qt6-base-dev libgl1-mesa-dev
```

## Build, test, and run the app

The `release` preset builds the GUI, CLI, and tests:

```bash
cmake --preset release
cmake --build --preset release --parallel
ctest --preset release
./build/src/ui/Sigmos
```

To install the app to a prefix after building:

```bash
sudo cmake --install build --prefix /usr/local
```

## Core-only build (no Qt)

Use this for a faster numerical/test loop when Qt is not installed:

```bash
cmake --preset core-only
cmake --build --preset core-only --parallel
ctest --preset core-only
```

## Useful CLI examples

After a release build, the CLI is at `build/tools/sigmos_cli`.

```bash
# One-sample t-test from a CSV column
./build/tools/sigmos_cli --csv data/lab04_scores.csv --mu0 78 --alpha 0.05

# Probability for a normal distribution and a CLT simulation
./build/tools/sigmos_cli --dist normal --mu 100 --sigma 15 --x 115 --clt 30

# Two-sample Welch t-test from summary statistics
./build/tools/sigmos_cli --welch --n1 12 --mean1 85 --sd1 4 --n2 10 --mean2 81 --sd2 5
```

See `./build/tools/sigmos_cli --help` for the supported options.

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

## Build a Debian package

After configuring and building with the `release` preset:

```bash
cd build
cpack -G DEB
```

The package and SHA-256 checksum are written to the build directory. For end-user downloads, prefer the tested assets on the [GitHub Releases page](https://github.com/movdy2/Sigmos/releases/latest).
