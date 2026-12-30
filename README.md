# Sigmos

**Probability and statistics, made easier to explore.** Sigmos is an offline-first desktop workbench for **MATH 105 Probability & Statistics**, built with C++20 and Qt 6. Study course topics, run analyses, and inspect the mathematics behind the results—in English or Arabic.

[![Build](https://github.com/movdy2/Sigmos/actions/workflows/build.yml/badge.svg?branch=main)](https://github.com/movdy2/Sigmos/actions/workflows/build.yml)
[![Latest release](https://img.shields.io/github/v/release/movdy2/Sigmos?display_name=tag)](https://github.com/movdy2/Sigmos/releases/latest)

## Get Sigmos

Download the latest packaged version from **[GitHub Releases](https://github.com/movdy2/Sigmos/releases/latest)**. Choose the Windows, Linux AppImage, or Debian package listed for that release, then verify it with the accompanying `.sha256` checksum when provided.

> Sigmos is a native desktop application—not a hosted website. It works offline after installation, and your study sessions stay on your device unless you export or share them.

## See it in action

![Probability Lab showing a normal distribution and calculated probability results](docs/images/probability-lab.png)

*Probability Lab · desktop view*

## Explore the workbench

- **Study Hub** — browse course chapters, review formulas, solve for an unknown, inspect sampling tables, and practice with short concept checks.
- **Probability Lab** — explore normal, binomial, Poisson, exponential, uniform, gamma, Student t, chi-square, and F distributions; calculate probabilities and simulate sampling means.
- **Inference and analysis** — work with one- and two-sample tests, paired data, confidence intervals, chi-square tests, ANOVA, regression, and sample-size estimates.
- **Data and reports** — import CSV/TSV and Excel `.xlsx` data, review results, and export reports for your coursework.
- **Notes and calculator** — keep session notes, evaluate scientific expressions, and write equations with LaTeX previews.
- **English and Arabic** — switch languages, with right-to-left support for the Arabic interface.

The numerical engine is shared by the desktop workbench and CLI, so the same statistical methods are available without opening the GUI.

## Build from source

For the short developer setup, build presets, tests, CLI examples, and packaging steps, see **[Build & Commands](docs/BUILD_AND_COMMANDS.md)**.

Quick Qt desktop build:

```bash
cmake --preset release
cmake --build --preset release --parallel
ctest --preset release
./build/src/ui/Sigmos
```

A core-only build is also available for contributors who do not have Qt installed; see the build guide for the exact commands and prerequisites.

## Learn more

- [Build, test, CLI, and packaging guide](docs/BUILD_AND_COMMANDS.md)
- [Architecture and project structure](docs/ARCHITECTURE.md)
- [Formulas, assumptions, and statistical methods](docs/FORMULAS.md)
- [Generated formula sheet](docs/CHEAT_SHEET.md)
- [Arabic terminology glossary](docs/ARABIC_GLOSSARY.md)
- [Data sources and attribution](sources/README.md)
- [MATH 105 project report and presentation](docs/project/README.md)
- [Project submission checklist](docs/project/SUBMISSION_CHECKLIST.md)

## License

Sigmos application code is licensed under **GPL-3.0-only**. Bundled libraries, fonts, icons, and datasets may have separate licenses or attribution requirements; see [`LICENSE`](LICENSE) and [`NOTICE`](NOTICE).
