# What the Study Hub covers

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

## What the coverage job measures

`docs/ROADMAP.md` item 9 added a second job that builds the workbench with the counters on. The page
above is the content side of the same question: `--exercise` presses each page's buttons with the
values the forms start with and asks each page for its export document without a file dialog, which
is what moved `src/ui` from 57.3% to 88.3% covered.
