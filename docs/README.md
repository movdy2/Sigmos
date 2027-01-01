# Documentation index

Everything the project documents, in one place. Start with the row that describes what you are trying to do, then follow the links — each document says which files it describes and which checks keep it honest.

## Start here

| I want to… | Read |
| --- | --- |
| Install and use the app | [User guide](USER_GUIDE.md), then [What the Study Hub covers](STUDY_HUB.md) |
| Download a build | [Get Sigmos](../README.md#get-sigmos) |
| Check a formula, an assumption or a reference | [Formulas and methodology](FORMULAS.md) and the [generated sheet](CHEAT_SHEET.md) |
| Build, test or package the code | [Build & Commands](BUILD_AND_COMMANDS.md) |
| Understand the design of the engine | [Architecture](ARCHITECTURE.md) |
| Change the interface or its wording | [Arabic glossary](ARABIC_GLOSSARY.md) and [Design screens](DESIGN.md) |
| See the Figma screens behind the UI | [Design screens](DESIGN.md) |
| Find attribution for data, fonts, icons and libraries | [Data sources](../sources/README.md), [Sample datasets](../data/README.md), [NOTICE](../NOTICE) |
| See what is done and what is next | [Changelog](../CHANGELOG.md), [Remaining work](ROADMAP.md) |
| Read the course deliverables | [MATH 105 project](project/README.md) |

## The documents

### Using the workbench

| Document | What it answers |
| --- | --- |
| [USER_GUIDE.md](USER_GUIDE.md) | What each of the six pages does, the exact steps for a first analysis, keyboard shortcuts, data import/export, where sessions are stored, and troubleshooting. |
| [STUDY_HUB.md](STUDY_HUB.md) | Which chapters, sections, points and equations the hub contains; which formula blocks are solvable; which tests refuse a thin catalogue. |
| [ARABIC_GLOSSARY.md](ARABIC_GLOSSARY.md) | The authority for recurring English → Arabic terms and the rejected spellings. `tools/check_translations.lua` reads its two tables. |

### Methods and reference material

| Document | What it answers |
| --- | --- |
| [FORMULAS.md](FORMULAS.md) | Notation, hypothesis tests, p-values, critical values, confidence intervals, effect size, numerical accuracy, assumptions to state in a report, and the bibliography. `tools/check_citations.lua` reads the bibliography. |
| [CHEAT_SHEET.md](CHEAT_SHEET.md) | **Generated.** The solver/revision sheet, written by `sigmos_cli --formula-sheet` from the same catalogue as the GUI. `test_formulas` compares it byte-for-byte — do not edit by hand. |
| [../sources/README.md](../sources/README.md) | Provenance, licences, DOIs and citations for the bundled Iris and Palmer Penguins datasets. |
| [../data/README.md](../data/README.md) | The sample CSV/SQL files, how to load them in the app, and what the importer accepts. |

### Building and verifying

| Document | What it answers |
| --- | --- |
| [BUILD_AND_COMMANDS.md](BUILD_AND_COMMANDS.md) | Prerequisites, the two CMake presets, ctest, CLI recipes, packaging, Lua guards and troubleshooting. |
| [ARCHITECTURE.md](ARCHITECTURE.md) | Layers, module responsibilities, numerics, SQLite schema, the `.sigmos` format, UI composition, resources, language handling, build identity and the enforcement summary. |
| [DESIGN.md](DESIGN.md) | The seven Figma screens converted to Qt Designer forms, where the assets live, how the conversion worked, and the guards around the forms. |
| [ROADMAP.md](ROADMAP.md) | Unfinished work only, with done-criteria and what needs human input. |
| [../CHANGELOG.md](../CHANGELOG.md) | Release notes by version; `tools/release_notes.lua` extracts one section for a tag. |

### Course project

| Document | What it answers |
| --- | --- |
| [project/README.md](project/README.md) | Overview of the MATH 105 Monte Carlo project deliverables and how to reproduce them. |
| [project/PROJECT_REPORT.md](project/PROJECT_REPORT.md) | The written report. |
| [project/SLIDES.md](project/SLIDES.md) | Slide content of the accompanying presentation. |
| [project/SUBMISSION_CHECKLIST.md](project/SUBMISSION_CHECKLIST.md) | What the submission requires. |

## Handwritten, generated, or enforced

A document that is generated or read by a test is a contract, not prose to reshape casually:

| Path | Kind | Owner |
| --- | --- | --- |
| `docs/CHEAT_SHEET.md` | Generated | `sigmos_cli --formula-sheet`; checked by `test_formulas` |
| `docs/ARABIC_GLOSSARY.md` | Read by a guard | `tools/check_translations.lua` |
| `docs/FORMULAS.md` (Bibliography) | Read by a guard | `tools/check_citations.lua` |
| `docs/ARCHITECTURE.md`, `README.md` | Version-checked | `tools/check_versions.lua` |
| `CHANGELOG.md` | Read at release time | `tools/release_notes.lua` |
| `tests/screenshots/baseline`, `tests/screenshots/design` | Reviewed PNG baselines | `Sigmos --screenshots <dir>`, then `Sigmos --check-screenshots` |
| `docs/images/probability-lab.png` | Landing screenshot | A real capture of the Probability Lab page |

Version strings in `README.md`, `docs/ARCHITECTURE.md` and `packaging/check-deb.sh` must match `project(Sigmos VERSION …)` in `CMakeLists.txt`; every chapter reference in `src/core/StudyContent.cpp` must name a book in the bibliography with a chapter or section locator.
