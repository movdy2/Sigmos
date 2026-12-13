#pragma once
// Course content for the Study Hub: the MATH 105 chapters in textbook order.
// Source of truth for the wording: Walpole, Myers, Myers & Ye, "Probability & Statistics for
// Engineers & Scientists", 9th ed. (Pearson, 2012); chapter and section numbers follow it.
// Qt-free and dependency-free, so the catalogue is unit tested and the UI only renders it.
#include <string>
#include <vector>

namespace sigmos {

/// One formula line: how it is displayed, when it applies, and the FormulaSheet entry that can
/// solve for any of its variables ("" when the sheet has no solver for it).
struct StudyFormula {
    std::string display;      // "s^2 = sum((x - xbar)^2) / (n - 1)"
    std::string condition;    // "Sample variance; divide by n - 1 for an unbiased estimate."
    std::string formulaId;    // "standard-error", "t-statistic", ... or ""
    // Set only when the block cannot be solved, with the reason the interface prints instead of a
    // SOLVE button: a definition, a density with no unknown, or a rule the calculator cannot
    // evaluate (a factorial, a normal CDF, a symbolic derivative). Exactly one of `formulaId` and
    // `displayOnly` is set, which `test_study_content` enforces.
    std::string displayOnly;
};

/// One teaching block inside a chapter.
struct StudySection {
    std::string title;
    std::vector<std::string> points;      // one precise statement per line
    std::vector<StudyFormula> formulas;
};

/// One chapter of the course.
struct StudyChapter {
    int number = 0;
    std::string title;
    std::string reference;                 // "Walpole 9e, ch. 5"
    std::string summary;                   // two sentences, no filler
    std::vector<std::string> objectives;   // what the student must be able to do
    std::vector<StudySection> sections;
    /// Where the lecture notes cover this chapter ("Slides 4-7"), when they have been seen. Empty
    /// until the notes arrive: the sheet then shows the textbook reference alone.
    std::string notesRef;
};

/// The course as taught for MATH 105, chapters 1-11 of the textbook.
std::vector<StudyChapter> studyChapters();

/// Chapters whose title, summary, points or formulas contain `query` (case-insensitive,
/// empty query returns every chapter).
std::vector<const StudyChapter*> searchChapters(const std::vector<StudyChapter>& chapters,
                                               const std::string& query);

/// Null when there is no such chapter.
const StudyChapter* findChapter(const std::vector<StudyChapter>& chapters, int number);

/// Every formula of a chapter, flattened.
std::vector<StudyFormula> chapterFormulas(const StudyChapter& chapter);

/// "Chapter 9 - One- and Two-Sample Estimation Problems".
std::string chapterHeading(const StudyChapter& chapter);

} // namespace sigmos
