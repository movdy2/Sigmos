# Sigmos

**Probability and statistics, made easier to explore.** Sigmos is an offline-first desktop workbench for **MATH 105 Probability & Statistics**, built with C++20 and Qt 6. Study the course chapter by chapter, run real analyses, and inspect the mathematics behind every result — in English or Arabic, with no account, no server and no network connection.

[![Build](https://github.com/movdy2/Sigmos/actions/workflows/build.yml/badge.svg?branch=main)](https://github.com/movdy2/Sigmos/actions/workflows/build.yml)
[![Latest release](https://img.shields.io/github/v/release/movdy2/Sigmos?display_name=tag)](https://github.com/movdy2/Sigmos/releases/latest)
[![License: GPL-3.0](https://img.shields.io/badge/license-GPL--3.0--only-blue)](LICENSE)
[![C++20 · Qt 6](https://img.shields.io/badge/C%2B%2B20%20%C2%B7%20Qt%206-458588)](docs/ARCHITECTURE.md)
[![Offline first](https://img.shields.io/badge/offline-first-83a598)](docs/USER_GUIDE.md)

**[Download](#get-sigmos) · [Take the tour](#explore-the-workbench) · [User guide](docs/USER_GUIDE.md) · [Documentation index](docs/README.md) · [Build from source](#build-from-source) · [Contributing](#contributing)**

![Sigmos Probability Lab showing a normal distribution and calculated probability results](docs/images/probability-lab.png)

*Probability Lab · desktop preview — a normal curve with μ = 100 and σ = 15, the density at x = 115, both tail probabilities, and a central limit theorem sampling card.*

## At a glance

| | |
| --- | --- |
| **What it is** | A native Qt Widgets application for the MATH 105 probability & statistics course — part study aid, part analysis lab. |
| **Works offline** | Yes. Course content is compiled in; charts, previews and reports are painted natively, not served from a web view. |
| **Platforms** | Windows (portable ZIP), Linux (AppImage), Debian/Ubuntu (`.deb`); build from source elsewhere. |
| **Languages** | English and Arabic, switchable at runtime, with a right-to-left Arabic interface. |
| **Course basis** | 11 chapters in the order of Walpole, Myers, Myers & Ye (9th ed.), with Montgomery & Runger (6th ed.) as the second reference. |
| **Engine** | One Qt-free C++20 core shared by the GUI and the `sigmos_cli` command-line tool; 28 formulas, 9 distributions. |
| **Current source version** | v0.4.1 — the [release badge](#sigmos) and [Releases](https://github.com/movdy2/Sigmos/releases/latest) are authoritative for packaged builds. |
| **Your data** | Sessions stay on your device (local SQLite and `.sigmos` files) unless you export or share them. |
| **License** | GPL-3.0-only; see [`LICENSE`](LICENSE) and [`NOTICE`](NOTICE) for third-party terms. |

## Get Sigmos

Download the latest packaged version from **[GitHub Releases](https://github.com/movdy2/Sigmos/releases/latest)**. Each release lists the Windows portable ZIP, the Linux AppImage, and the Debian package, alongside a `.sha256` checksum for the artifact.

| Platform | Artifact | Getting started |
| --- | --- | --- |
| Windows x64 | `sigmos-*-windows-x64.zip` | Extract, then run `Sigmos.exe` from the extracted folder. Keep the Qt DLLs and `data/` beside it. |
| Linux (any distro) | `*.AppImage` | `chmod +x Sigmos*.AppImage && ./Sigmos*.AppImage` |
| Debian / Ubuntu | `sigmos_*.deb` | `sudo apt install ./sigmos_*.deb`, then launch **Sigmos** from the app menu or run `Sigmos`. |

Verify the download before running it:

```bash
sha256sum -c <checksum-file>      # Linux
```

```powershell
Get-FileHash .\<artifact>.zip -Algorithm SHA256   # Windows PowerShell; compare with the .sha256 file
```

> Sigmos is a native desktop application — not a hosted website. It works offline after installation, and your study sessions stay on your device unless you export or share them. If your platform is not packaged, the [build guide](docs/BUILD_AND_COMMANDS.md) covers the two CMake presets.

### First five minutes

1. Launch the app. It opens on the **Study Hub** (`Ctrl+1`): 11 chapters in book order, a searchable topic list, and a formula you can solve.
2. Press `Ctrl+2` for the **Hypothesis test** page. It starts with the worked lab_04 values; press **RUN TEST** and read the statistic, p-value, confidence interval and decision badge.
3. Press `Ctrl+4` for **Probability Lab**, change the query point or distribution, and press **COMPUTE PROBABILITY** to see the shaded chart and register update.
4. Press `Ctrl+5` to keep notes and equations, then `Ctrl+6` to save a session or export a Markdown report, CSV, `.xlsx` workbook, or print/PDF.
5. Use **Help → Formula sheet** for the generated revision sheet, and **Help → العربية** to switch the interface language.

The [user guide](docs/USER_GUIDE.md) walks through each page, the shortcuts, the data files and the export formats in detail.

## Explore the workbench

Six pages, reachable from the sidebar or `Ctrl+1` … `Ctrl+6`:

| Page | What you can do |
| --- | --- |
| **Study Hub** (`Ctrl+1`) | Browse 11 chapters with objectives and section notes, search topics, solve any of 28 formulas for an unknown, read the generated chapter sheet, print it to PDF, inspect t/z/χ²/F sampling tables, and answer short practice checks. |
| **Hypothesis test** (`Ctrl+2`) | One-sample Z/t tests with a shaded sampling distribution, critical bounds, p-value, confidence interval, effect size and a written interpretation. Import CSV/TSV or `.xlsx` data, or load the bundled offline samples. |
| **Analysis** (`Ctrl+3`) | Two-sample pooled and Welch tests, paired data, chi-square goodness-of-fit and independence, one-way ANOVA, simple linear regression, and estimation (intervals, one-sided bounds, sample size). |
| **Probability Lab** (`Ctrl+4`) | Normal, binomial, Poisson, exponential, uniform, gamma, Student t, chi-square and F distributions; density/CDF/quantile queries, charts and CLT simulation of sample means. |
| **Notes & calculator** (`Ctrl+5`) | LaTeX editor with a native preview, a scientific calculator with `Ans` and history, and worked equations carried into the session. |
| **Session & export** (`Ctrl+6`) | Saved runs, `.sigmos` session files, report preview, Markdown/CSV/`.xlsx` export, and print-to-PDF. |

Cross-cutting: **English and Arabic** with right-to-left layout support; **local persistence** in SQLite and portable `.sigmos` files; **no HTML or web engine** anywhere in the UI. The numerical engine is shared by the desktop workbench and `sigmos_cli`, so the same statistical methods are available without opening the GUI.

### Where the numbers come from

Chapter numbering, formulas and methods follow the two course textbooks; every chapter in the app carries a book-and-chapter reference, and the guard `tools/check_citations.lua` refuses a reference the bibliography does not list. [`docs/FORMULAS.md`](docs/FORMULAS.md) explains notation, assumptions, p-values, critical values and the worked lab_04 dataset; [`docs/CHEAT_SHEET.md`](docs/CHEAT_SHEET.md) is the generated solver/revision sheet the app shows in **Help → Formula sheet**. Example: n = 36, x̄ = 82.4167, s = 9.6522, μ₀ = 78 gives t = 2.7455, p = 0.0095, and the 95 % interval [79.1509, 85.6825].

## Build from source

For the short developer setup, build presets, tests, CLI examples, quality guards and packaging steps, see **[Build & Commands](docs/BUILD_AND_COMMANDS.md)**.

Quick Qt desktop build:

```bash
cmake --preset release
cmake --build --preset release --parallel
ctest --preset release
./build/src/ui/Sigmos
```

A core-only build is also available for contributors who do not have Qt installed; see the build guide for the exact commands and prerequisites.

## Documentation

The full index with a path for every audience is in [`docs/README.md`](docs/README.md).

**Using the app**
- [User guide: pages, workflows, shortcuts, data and exports](docs/USER_GUIDE.md)
- [Build, test, CLI, and packaging guide](docs/BUILD_AND_COMMANDS.md)
- [What the Study Hub covers, and how it is checked](docs/STUDY_HUB.md)
- [Arabic terminology glossary](docs/ARABIC_GLOSSARY.md)
- [Sample datasets and how to load them](data/README.md)

**Methods and references**
- [Formulas, assumptions, and statistical methods](docs/FORMULAS.md)
- [Generated formula sheet](docs/CHEAT_SHEET.md)
- [Data sources and attribution](sources/README.md)
- [MATH 105 project report and presentation](docs/project/README.md)
- [Project submission checklist](docs/project/SUBMISSION_CHECKLIST.md)

**Internals**
- [Architecture and project structure](docs/ARCHITECTURE.md)
- [Design screens and the Figma export](docs/DESIGN.md)
- [Remaining work](docs/ROADMAP.md) · [Changelog](CHANGELOG.md) · [Third-party notices](NOTICE)

## Contributing

- Start with `cmake --preset core-only && ctest --preset core-only` for a fast numerical loop; `ctest --preset release` adds the GUI smoke, exercise, screenshots, packaging and Lua guard checks.
- `tools/` holds Lua-only helper scripts; `ctest` runs them as guards for layering, translations, citations, versions, design assets and release notes. `tests/test_formulas.cpp` compares [`docs/CHEAT_SHEET.md`](docs/CHEAT_SHEET.md) byte-for-byte with the generator, so regenerate it with `sigmos_cli --formula-sheet` instead of editing it by hand.
- Course text lives in `src/core/StudyContent.cpp`, interface strings in `src/core/Localization.cpp`, and recurring Arabic terms in [`docs/ARABIC_GLOSSARY.md`](docs/ARABIC_GLOSSARY.md). Screenshot baselines live in `tests/screenshots/`; change visible copy only when you can refresh the renders.
- Read the [architecture notes](docs/ARCHITECTURE.md) before adding a dependency: `src/core` and `src/data` must stay Qt-free and buildable without the GUI.

## License

Sigmos application code is licensed under **GPL-3.0-only**. Bundled libraries, fonts, icons, and datasets may have separate licenses or attribution requirements; see [`LICENSE`](LICENSE) and [`NOTICE`](NOTICE).
