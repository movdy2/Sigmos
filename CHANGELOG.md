# Changelog

Every released version, newest first, and what a reader of the release page should know. The release
workflow reads the section for the tag it is publishing, so the notes are written here once.

## Unreleased

### The sheet
- The formula-sheet dialog renders the reference sheet the catalogue generates, in either language,
  with the direction of the pane pinned to left-to-right so the formulas keep their reading order.
- `docs/CHEAT_SHEET.md` is written by the engine rather than by hand, and `test_formulas` fails when
  the committed file and the catalogue disagree.
- `--check-formula-sheet` builds the document and its pane offscreen; `gui_formula_sheet` runs it in
  ctest beside `gui_smoke` and the design forms.

### The catalogue
- The split between the book's material and the revision sheet is explicit: `fromBook` on each entry,
  and the chapters that belong to the course's second half carry seven more formulas.
- A pairwise sweep over the catalogue fails the build on a duplicated id
  (`testUniqueIds`), which is how the duplicate `correlation-coefficient` was found.

### The window
- The three dialogs move to `src/ui/MainWindowDialogs.cpp`; `MainWindow.cpp` is the window, the
  navigation and the exports.
- The checked entry in the sidebar draws its glyph in the canvas colour: `#ebdbb2` on the `#458588`
  accent plate was the thinnest pair in the guide.

### The build
- The job that renders the golden screenshot baselines runs even when the pixel check failed without
  them, and asks for the baselines page by page: a folder missing two of its twelve now heals itself.

## 0.3.0

Three ways to run the workbench, built from the tag: a Debian package, an AppImage and a Windows zip,
each started headlessly with `--smoke` before it was published, each with a `.sha256` beside it.

https://github.com/movdy2/Sigmos/releases/tag/v0.3.0
