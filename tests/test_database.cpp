// SQLite store: the formula sheet and the Study Hub chapters survive the trip through the
// database unchanged, the seed is idempotent, and the session round-trips without losing a run.
#include "Database.h"
#include "FormulaSheet.h"
#include "Session.h"
#include "StudyContent.h"

#include <cstdio>
#include <iostream>
#include <string>

namespace {

int failures = 0;

void check(bool condition, const std::string& what) {
    if (!condition) {
        std::cerr << "FAIL: " << what << '\n';
        ++failures;
    }
}

void checkText(const std::string& actual, const std::string& expected, const std::string& what) {
    if (actual != expected) {
        std::cerr << "FAIL: " << what << "\n  expected: " << expected << "\n  actual:   "
                  << actual << '\n';
        ++failures;
    }
}

bool sameFormula(const sigmos::Formula& a, const sigmos::Formula& b) {
    if (a.id != b.id || a.title != b.title || a.chapter != b.chapter || a.note != b.note) {
        return false;
    }
    if (a.forms.size() != b.forms.size() || a.variables.size() != b.variables.size()) {
        return false;
    }
    for (std::size_t i = 0; i < a.forms.size(); ++i) {
        if (a.forms[i].symbol != b.forms[i].symbol ||
            a.forms[i].expression != b.forms[i].expression) {
            return false;
        }
    }
    for (std::size_t i = 0; i < a.variables.size(); ++i) {
        if (a.variables[i].symbol != b.variables[i].symbol ||
            a.variables[i].name != b.variables[i].name ||
            a.variables[i].unit != b.variables[i].unit ||
            a.variables[i].value != b.variables[i].value) {
            return false;
        }
    }
    return true;
}

bool sameChapter(const sigmos::StudyChapter& a, const sigmos::StudyChapter& b) {
    if (a.number != b.number || a.title != b.title || a.reference != b.reference ||
        a.summary != b.summary || a.objectives != b.objectives) {
        return false;
    }
    if (a.sections.size() != b.sections.size()) {
        return false;
    }
    for (std::size_t s = 0; s < a.sections.size(); ++s) {
        const sigmos::StudySection& left = a.sections[s];
        const sigmos::StudySection& right = b.sections[s];
        if (left.title != right.title || left.points != right.points ||
            left.formulas.size() != right.formulas.size()) {
            return false;
        }
        for (std::size_t f = 0; f < left.formulas.size(); ++f) {
            if (left.formulas[f].display != right.formulas[f].display ||
                left.formulas[f].condition != right.formulas[f].condition ||
                left.formulas[f].formulaId != right.formulas[f].formulaId ||
                left.formulas[f].displayOnly != right.formulas[f].displayOnly) {
                return false;
            }
        }
    }
    return true;
}

std::size_t countRows(sigmos::data::Database& db, const char* table);

void testCatalogueRoundTrip() {
    const auto formulas = sigmos::formulaSheet();
    const auto chapters = sigmos::studyChapters();

    sigmos::data::Database db;
    std::string error;
    check(db.open(":memory:", &error), "open :memory: " + error);
    check(db.schemaVersion() == sigmos::data::kSchemaVersion, "schema version is written");
    check(db.prepare(formulas, chapters, &error), "seed the catalogue " + error);

    const auto storedFormulas = db.formulas(&error);
    check(storedFormulas.size() == formulas.size(), "every formula is stored");
    for (std::size_t i = 0; i < storedFormulas.size() && i < formulas.size(); ++i) {
        check(sameFormula(storedFormulas[i], formulas[i]), "formula preserved: " + formulas[i].id);
    }

    const auto storedChapters = db.chapters(&error);
    check(storedChapters.size() == chapters.size(), "every chapter is stored");
    for (std::size_t i = 0; i < storedChapters.size() && i < chapters.size(); ++i) {
        check(sameChapter(storedChapters[i], chapters[i]),
              "chapter preserved: " + std::to_string(chapters[i].number));
    }

    const std::size_t sections = countRows(db, "sections");
    check(sections > 30, "the sections table holds the course sections");

    // Seeding twice must not duplicate anything.
    check(db.prepare(formulas, chapters, &error), "second seed " + error);
    check(countRows(db, "sections") == sections, "second seed does not duplicate sections");
    check(db.formulas().size() == formulas.size(), "second seed keeps the formula count");

    // The seed must also refresh content that changed, without dropping user data.
    auto edited = chapters;
    edited.front().summary = "Edited summary.";
    check(db.prepare(formulas, edited, &error), "reseed after an edit " + error);
    check(db.chapters().front().summary == "Edited summary.", "the edit reaches the database");

    db.close();
    check(!db.isOpen(), "database closes");
}

void testSessionRoundTrip() {
    sigmos::data::Database db;
    std::string error;
    check(db.open(":memory:", &error), "open for the session " + error);

    sigmos::Session session;
    session.setTitle("lab_04 session");
    session.addRun("Hypothesis test", "n = 36 · t-test · two-tailed", "p = 0.0095 · REJECT H0", true,
                   "kind=t;n=36;mean=82.4167");
    session.addRun("Formula solver", "One-sample t statistic · solve for t", "t = 2.7455", false);
    session.addEquation(sigmos::EquationNote{"Standard error", "SE = s/\\sqrt{n}"});
    session.setNotes("lab 4 notes");
    session.setLastExport("/tmp/report.txt");

    check(db.saveSession(session, &error), "save the session " + error);

    sigmos::Session loaded;
    check(db.loadSession(loaded, &error), "load the session " + error);
    check(loaded.runCount() == 2, "both runs come back");
    check(loaded.runs()[0].area == "Hypothesis test", "run order is preserved");
    check(loaded.runs()[1].valid == false, "the invalid flag is preserved");
    check(loaded.runs()[0].payload == "kind=t;n=36;mean=82.4167",
          "the run payload survives the database");
    check(loaded.equations().size() == 1, "the equation comes back");
    checkText(loaded.equations()[0].latex, "SE = s/\\sqrt{n}", "the LaTeX survives");
    checkText(loaded.notes(), "lab 4 notes", "notes survive");
    checkText(loaded.title(), "lab_04 session", "the title survives");
    checkText(loaded.lastExport(), "/tmp/report.txt", "the last export survives");

    // Saving again replaces, it does not append.
    session.clearRuns();
    check(db.saveSession(session, &error), "save the emptied session " + error);
    sigmos::Session empty;
    check(db.loadSession(empty, &error), "load the emptied session " + error);
    check(empty.runCount() == 0, "clearing the session clears the rows");
}

void testFileDatabase() {
    const std::string path = "/tmp/sigmos_test_database.db";
    std::remove(path.c_str());
    std::remove((path + "-wal").c_str());
    std::remove((path + "-shm").c_str());

    {
        sigmos::data::Database db;
        std::string error;
        check(db.open(path, &error), "open a file database " + error);
        check(db.path() == path, "the path is kept");
        check(db.prepare(sigmos::formulaSheet(), sigmos::studyChapters(), &error),
              "seed the file database " + error);
    }
    {
        sigmos::data::Database db;
        std::string error;
        check(db.open(path, &error), "reopen the file database " + error);
        check(db.schemaVersion() == sigmos::data::kSchemaVersion, "the version survives a reopen");
        check(db.formulas().size() == sigmos::formulaSheet().size(),
              "the catalogue survives a reopen");
        check(db.chapters().size() == sigmos::studyChapters().size(),
              "the chapters survive a reopen");
    }
    std::remove(path.c_str());
    std::remove((path + "-wal").c_str());
    std::remove((path + "-shm").c_str());
}

void testErrors() {
    sigmos::data::Database closed;
    std::string error;
    check(!closed.open("/proc/sigmos-nope/sigmos.db", &error), "an impossible path fails");
    check(!error.empty(), "the failure explains itself");
    check(!closed.isOpen(), "a failed open leaves nothing behind");

    sigmos::data::Database memory;
    check(memory.open(":memory:"), "open :memory: again");
    check(!memory.prepare({}, {}, nullptr), "prepare with an empty catalogue is refused");
}

std::size_t countRows(sigmos::data::Database& db, const char* table) {
    // A tiny read-back helper: the store exposes the catalogue, not raw counts, so the test
    // counts rows through the public read paths where it can and re-seeds to compare elsewhere.
    if (std::string(table) == "sections") {
        std::size_t total = 0;
        for (const auto& chapter : db.chapters()) {
            total += chapter.sections.size();
        }
        return total;
    }
    return 0;
}

} // namespace

int main() {
    testCatalogueRoundTrip();
    testSessionRoundTrip();
    testFileDatabase();
    testErrors();

    if (failures == 0) {
        std::cout << "test_database: all checks passed\n";
        return 0;
    }
    std::cerr << "test_database: " << failures << " failure(s)\n";
    return 1;
}
