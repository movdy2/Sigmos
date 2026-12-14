# Remaining work

This list contains unfinished work only. Completed tasks have been removed.
Implementation history, validation results and outstanding pre-merge/release checks are recorded
in [HANDOFF.md](HANDOFF.md); release changes are tracked in [CHANGELOG.md](../CHANGELOG.md).

## P0 — course content (waiting for lecture notes)

- [ ] **Reconcile the chapter text with the lecture notes.** The catalogue in
  `src/core/StudyContent.cpp` is written from the two textbooks because the lecture notes have
  not been supplied. Once available, update the summary, objectives and section statements
  chapter by chapter; keep one statement per line. Fill `StudyChapter::notesRef` with the
  corresponding slide or page reference.
  **Done when:** `test_study_content` passes and each reconciled section can be traced to a
  lecture slide or page.
  **Needs human input:** the actual lecture PDFs, slides or notes.

## References

- Walpole, Myers, Myers & Ye, *Probability & Statistics for Engineers & Scientists*,
  9th ed. (Pearson, 2012).
- Montgomery & Runger, *Applied Statistics and Probability for Engineers*,
  6th ed. (Wiley, 2013).

## Deliberately out of scope

- HTML, JavaScript or a web engine in the GUI — charts, LaTeX previews and reports are painted.
- A server or web view. Storage is local SQLite; course text stays compiled-in C++ so edits
  remain reviewable code changes.
- Reusing the PHY104 `ReportDocument.cpp`, which emits HTML.
