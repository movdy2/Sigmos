# What the Study Hub covers

The Study Hub is the page Sigmos opens on (`Ctrl+1`) and the course reader behind the other five
pages. This note states exactly what it contains and which checks refuse a thinner catalogue. For
the hands-on tour — tabs, buttons, shortcuts and exports — see the
[User guide](USER_GUIDE.md#1-study-hub-ctrl1); for the methods themselves, see
[FORMULAS.md](FORMULAS.md) and the [generated sheet](CHEAT_SHEET.md).

Eleven chapters, in the book's order, each with a summary, three objectives, at least two sections of
statement-per-line teaching, and at least one equation. That is the whole of MATH 105 as the lecture
notes lay it out, and `tests/test_study_content.cpp` fails the build if a chapter loses its depth.

| Ch | Title | Sections | Points | Equations | Solvable |
| --- | --- | --- | --- | --- | --- |
| 1 | Introduction to Statistics and Data Analysis | 4 | 16 | 4 | 2 |
| 2 | Probability | 3 | 12 | 5 | 4 |
| 3 | Random Variables and Probability Distributions | 3 | 10 | 2 | 1 |
| 4 | Mathematical Expectation | 3 | 11 | 2 | 2 |
| 5 | Some Discrete Probability Distributions | 3 | 12 | 6 | 3 |
| 6 | Some Continuous Probability Distributions | 4 | 12 | 4 | 1 |
| 7 | Functions of Random Variables | 2 | 6 | 1 | 0 |
| 8 | Fundamental Sampling Distributions and Data Descriptions | 3 | 11 | 1 | 1 |
| 9 | One- and Two-Sample Estimation Problems | 4 | 15 | 3 | 3 |
| 10 | One- and Two-Sample Tests of Hypotheses | 3 | 13 | 3 | 3 |
| 11 | Simple Linear Regression and Correlation | 2 | 8 | 2 | 2 |

*Solvable* counts the blocks with a `formulaId`: the interface shows a SOLVE button for those and the
sheet can answer them. The rest are display blocks — a definition, a density with no unknown, or a
rule the calculator cannot evaluate (a factorial, a normal CDF) — and the interface says which reason
applies instead of offering a button that cannot work.

## Reading the hub

Four counter tiles report saved runs, written equations, solvable formulas and book chapters; the
chip beside them names the course and chapter count. Under them, five tabs:

| Tab | What the student gets |
| --- | --- |
| **CHAPTERS** | The book-order chapter list with a search field, per-chapter objectives, section titles, one statement per line, and formula blocks. **SHEET .MD** writes the chapter's Markdown study sheet; **PRINT / PDF** prints it as plain text. A **SOLVE →** button on a formula block opens the solver with that formula selected. |
| **OVERVIEW** | The four workbench areas (hypothesis test, Probability Lab, notes/calculator, session/export) with **OPEN →** buttons, plus the activity log: newest first, **CLEAR ALL** and **SESSION PAGE →**. |
| **FORMULA SOLVER** | Pick a formula, pick the unknown, fill the rest, press **SOLVE**. The substitution and the working appear beside the result, and **RESET** restores the example values. 28 formulas come from `allFormulas()` — 22 textbook-linked plus 6 revision-only. |
| **TABLES** | t beside z, χ² and F critical values for df = 1..n, with **ALPHA**, **F df2** and **ROWS**. The values are computed by the engine (`src/core/Sampling`), so the table and the tests cannot disagree. |
| **QUICK PRACTICE** | Six short multiple-choice concept checks with a LaTeX equation preview, feedback, a running score, **NEXT QUESTION →** and **RESET PRACTICE**. The practice page is built at runtime from `practiceQuestions()` in `StudyHubPage.cpp`, so its wording goes through the same translation table as the rest of the interface. |

`Ctrl+F` jumps to the chapter search from any page. Chapter text is rendered as plain Qt widgets
inside a `QScrollArea` — section titles, bullet labels and formula blocks — with no rich-text or
HTML engine involved. Search filters the chapter list through `searchChapters()`.

## How "all of it" is checked

| Guard | What it refuses |
| --- | --- |
| `testShape` | eleven chapters numbered 1–11, each with a summary, a reference, objectives and sections; no padded line |
| `testChapterDepth` | a chapter with fewer than two sections, three objectives, six points or one equation; a catalogue with no SOLVE block or with no display block |
| `testFormulaLinks` | an equation that names a `formulaId` the sheet does not have, or a block that claims both a solver and a display-only reason |
| `testBookOrder` | chapters out of the book's order, or a chapter that skips a number |
| `testChapterSheet` | a catalogue formula no chapter reaches, or a chapter unreachable from `/formula <chapter>` |

## Two things this page does not claim

- **Where the lecture notes treat a chapter.** `StudyChapter::notesRef` is empty for all eleven: the
  sheet then shows the book reference alone. A slide range is written only when the notes have been
  read, never guessed.
- **Arabic.** Chapter text is cited material and stays in the language of the book — see
  `src/core/Localization.h`. The interface around it is translated.

## Where the content lives

| Path | Role |
| --- | --- |
| `src/core/StudyContent.{h,cpp}` | `studyChapters()` — the eleven chapters, references, summaries, objectives, sections, points and formula links. Plain C++, no database or external file. |
| `src/core/FormulaSheet.{h,cpp}` | `formulaSheet()` (textbook-linked), `referenceFormulas()` (revision-only) and `allFormulas()` for the solver and the SQLite seed. |
| `src/ui/StudyHubPage.{h,cpp,ui}` | The Designer form, the five tabs, the formula renderer, the practice page and the table refresh. |
| `src/data/Database.cpp` | Seeds the catalogue tables from the two sources above and keeps them in sync with a content signature. |
| `docs/CHEAT_SHEET.md` | The generated revision sheet, written by `sigmos_cli --formula-sheet`. |

To add or correct course content, edit `studyChapters()`; nothing else has to change, but the guards
below will check the result. To print the notes for one chapter in a terminal, use
`sigmos_cli --chapter <n>`.

## What the coverage job measures

`docs/ROADMAP.md` item 9 added a second job that builds the workbench with the counters on. The page
above is the content side of the same question: `--exercise` presses each page's buttons with the
values the forms start with and asks each page for its export document without a file dialog, which
is what moved `src/ui` from 57.3% to 88.3% covered.

See the [documentation index](README.md) for the rest of the project's notes and
[BUILD_AND_COMMANDS.md](BUILD_AND_COMMANDS.md#quality-guards) for the full guard list.
