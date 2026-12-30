// Study Hub chapters: shape of the catalogue, the book order, the search and the links to the
// formula sheet. The checks also enforce the house style of the content (short, single statements).
#include "FormulaSheet.h"
#include "Latex.h"
#include "Report.h"
#include "StudyContent.h"

#include <algorithm>
#include <iostream>
#include <set>
#include <string>

namespace {

int failures = 0;

#define CHECK(condition)                                                                           \
    do {                                                                                           \
        if (!(condition)) {                                                                        \
            ++failures;                                                                            \
            std::cerr << "FAIL line " << __LINE__ << ": " #condition "\n";                         \
        }                                                                                          \
    } while (0)

void testShape() {
    const auto chapters = sigmos::studyChapters();
    CHECK(chapters.size() == 11);

    std::set<int> numbers;
    for (const sigmos::StudyChapter& chapter : chapters) {
        numbers.insert(chapter.number);
        CHECK(!chapter.title.empty());
        CHECK(!chapter.summary.empty());
        CHECK(!chapter.reference.empty());
        // A chapter may carry where the lecture notes cover it. Nothing fills them yet — the notes
        // never arrived — so the check is that a reference, when written, names slides or a page.
        if (!chapter.notesRef.empty()) {
            const bool named = chapter.notesRef.rfind("Slide", 0) == 0 ||
                               chapter.notesRef.rfind("Page", 0) == 0;
            CHECK(named);
        }
        CHECK(!chapter.objectives.empty());
        CHECK(!chapter.sections.empty());
        CHECK(chapter.summary.size() < 260);

        for (const std::string& objective : chapter.objectives) {
            CHECK(!objective.empty());
            CHECK(objective.size() < 120);
        }

        for (const sigmos::StudySection& section : chapter.sections) {
            CHECK(!section.title.empty());
            CHECK(!section.points.empty());
            for (const std::string& point : section.points) {
                CHECK(!point.empty());
                CHECK(point.size() < 240);   // one statement per line, no padding
                CHECK(point.find("  ") == std::string::npos);
            }
            for (const sigmos::StudyFormula& formula : section.formulas) {
                CHECK(!formula.display.empty());
                CHECK(formula.display.size() < 120);
            }
        }
    }
    CHECK(numbers.size() == 11);
    CHECK(*numbers.begin() == 1);
    CHECK(*numbers.rbegin() == 11);
}

void testBookOrder() {
    const auto chapters = sigmos::studyChapters();
    CHECK(chapters.front().number == 1);
    CHECK(chapters.front().title.find("Introduction") != std::string::npos);
    CHECK(chapters.back().number == 11);
    CHECK(chapters.back().title.find("Regression") != std::string::npos);

    const sigmos::StudyChapter* estimation = sigmos::findChapter(chapters, 9);
    CHECK(estimation != nullptr);
    if (estimation != nullptr) {
        CHECK(estimation->title.find("Estimation") != std::string::npos);
        CHECK(estimation->reference.find("ch. 9") != std::string::npos);
    }

    const sigmos::StudyChapter* tests = sigmos::findChapter(chapters, 10);
    CHECK(tests != nullptr);
    if (tests != nullptr) {
        CHECK(!sigmos::chapterFormulas(*tests).empty());
        CHECK(sigmos::chapterHeading(*tests).rfind("Chapter 10", 0) == 0);
    }

    CHECK(sigmos::findChapter(chapters, 42) == nullptr);
}

// "Does the hub cover the course?" answered as a guard rather than as a promise. A chapter that
// loses its second section, its third objective or its last formula is a topic the student can no
// longer revise from, and the count alone would still say eleven.
void testChapterDepth() {
    const auto chapters = sigmos::studyChapters();
    int solved = 0;
    int displayed = 0;
    for (const sigmos::StudyChapter& chapter : chapters) {
        const std::string where = "chapter " + std::to_string(chapter.number);
        CHECK(chapter.sections.size() >= 2);      // one section is a heading, not a topic
        CHECK(chapter.objectives.size() >= 3);    // what the student must be able to do
        int points = 0;
        int formulas = 0;
        for (const sigmos::StudySection& section : chapter.sections) {
            points += static_cast<int>(section.points.size());
            for (const sigmos::StudyFormula& formula : section.formulas) {
                ++formulas;
                if (!formula.formulaId.empty()) {
                    ++solved;
                }
                if (!formula.displayOnly.empty()) {
                    ++displayed;
                }
            }
        }
        CHECK(points >= 6);       // six statements, at least, before a chapter is a chapter
        CHECK(formulas >= 1);     // every chapter names at least one equation
        if (points < 6 || formulas < 1) {
            std::cerr << "  thin: " << where << " (" << points << " points, " << formulas
                      << " formulas)\n";
        }
    }
    // Both kinds of block are in use: a catalogue of only SOLVE buttons and a catalogue of only
    // display blocks would each pass the loop above and teach half the course.
    CHECK(solved > 0 && displayed > 0);
}

void testSearch() {
    const auto chapters = sigmos::studyChapters();
    CHECK(sigmos::searchChapters(chapters, "").size() == chapters.size());

    const auto bayes = sigmos::searchChapters(chapters, "bayes");
    CHECK(bayes.size() == 1);
    if (!bayes.empty()) {
        CHECK(bayes.front()->number == 2);
    }

    const auto poisson = sigmos::searchChapters(chapters, "Poisson");
    CHECK(!poisson.empty());
    const bool hasChapterFive = std::any_of(poisson.begin(), poisson.end(),
                                            [](const sigmos::StudyChapter* chapter) {
                                                return chapter->number == 5;
                                            });
    CHECK(hasChapterFive);

    const auto nothing = sigmos::searchChapters(chapters, "zzz-not-a-topic");
    CHECK(nothing.empty());

    // Search is case-insensitive in both directions.
    CHECK(!sigmos::searchChapters(chapters, "SAMPLING").empty());
}

void testFormulaLinks() {
    const auto chapters = sigmos::studyChapters();
    const auto sheet = sigmos::formulaSheet();

    int linked = 0;
    int reference = 0;
    for (const sigmos::StudyChapter& chapter : chapters) {
        for (const sigmos::StudyFormula& formula : sigmos::chapterFormulas(chapter)) {
            // Every displayed study expression must survive the same LaTeX conversion and command
            // validation used by the native formula preview.
            const std::string latex = sigmos::Latex::fromPlainMath(formula.display);
            std::string latexError;
            if (!sigmos::Latex::validate(latex, &latexError)) {
                std::cerr << "invalid chapter formula LaTeX: " << formula.display << " -> " << latex
                          << " (" << latexError << ")\n";
                ++failures;
            }
            // Every block is either solvable or says why it is not: no dead text either way.
            CHECK(formula.formulaId.empty() != formula.displayOnly.empty());
            if (formula.formulaId.empty()) {
                ++reference;
                continue;
            }
            ++linked;
            CHECK(sigmos::findFormula(sheet, formula.formulaId) != nullptr);
        }
    }
    CHECK(linked >= 20);
    CHECK(reference >= 8);

    // Revision entries must not silently be linked from a book chapter.
    for (const auto& formula : sigmos::referenceFormulas()) {
        for (const auto& chapter : chapters) {
            for (const auto& link : sigmos::chapterFormulas(chapter)) {
                CHECK(link.formulaId != formula.id);
            }
        }
    }

    // Every textbook formula must remain reachable from at least one chapter.
    for (const sigmos::Formula& formula : sheet) {
        bool reachable = false;
        for (const sigmos::StudyChapter& chapter : chapters) {
            for (const sigmos::StudyFormula& link : sigmos::chapterFormulas(chapter)) {
                if (link.formulaId == formula.id) {
                    reachable = true;
                }
            }
        }
        if (!reachable) {
            std::cerr << "formula not linked from any chapter: " << formula.id << "\n";
            ++failures;
        }
    }
}

} // namespace

void testChapterSheet() {
    const auto chapters = sigmos::studyChapters();
    const sigmos::StudyChapter& chapter = chapters.front();

    const std::string markdown = sigmos::chapterMarkdown(chapter);
    CHECK(markdown.rfind("# Chapter 1", 0) == 0);
    CHECK(markdown.find(chapter.reference) != std::string::npos);
    CHECK(markdown.find("## Objectives") != std::string::npos);
    for (const std::string& objective : chapter.objectives) {
        CHECK(markdown.find(objective) != std::string::npos);
    }
    for (const sigmos::StudyFormula& formula : sigmos::chapterFormulas(chapter)) {
        CHECK(markdown.find(formula.display) != std::string::npos);
        if (!formula.condition.empty()) {
            CHECK(markdown.find(formula.condition) != std::string::npos);
        }
    }
    // A reference row carries its reason into the sheet.
    CHECK(markdown.find("_Reference: ") != std::string::npos);

    // The print mirror keeps the text but drops the Markdown markers.
    const std::string plain = sigmos::chapterPlainText(chapter);
    CHECK(plain.find('#') == std::string::npos && plain.find('*') == std::string::npos);
    CHECK(plain.find(chapter.reference) != std::string::npos);
}

int main() {
    testShape();
    testChapterDepth();
    testBookOrder();
    testSearch();
    testFormulaLinks();
    testChapterSheet();

    if (failures == 0) {
        std::cout << "test_study_content: all checks passed\n";
        return 0;
    }
    std::cerr << "test_study_content: " << failures << " failure(s)\n";
    return 1;
}
