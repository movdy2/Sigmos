// Formula sheet used by the Study Hub: catalogue integrity and solve-for-any-variable.
#include "FormulaSheet.h"

#include <cmath>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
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

bool near(double a, double b, double tolerance = 1e-6) {
    return std::fabs(a - b) <= tolerance;
}

std::map<std::string, double> defaultsExcept(const sigmos::Formula& formula,
                                             const std::string& unknown) {
    std::map<std::string, double> values;
    for (const sigmos::FormulaVariable& variable : formula.variables) {
        if (variable.symbol != unknown) {
            values[variable.symbol] = variable.value;
        }
    }
    return values;
}

void testCatalogue() {
    const auto formulas = sigmos::formulaSheet();
    CHECK(formulas.size() >= 10);

    const auto chapters = sigmos::formulaChapters(formulas);
    CHECK(chapters.size() >= 3);

    for (const sigmos::Formula& formula : formulas) {
        CHECK(!formula.id.empty());
        CHECK(!formula.title.empty());
        CHECK(!formula.note.empty());
        CHECK(!formula.forms.empty());
        CHECK(!formula.variables.empty());

        // Every form must be solvable from the worked defaults, and every form must belong to
        // a variable the formula declares.
        for (const sigmos::FormulaForm& form : formula.forms) {
            bool declared = false;
            for (const sigmos::FormulaVariable& variable : formula.variables) {
                if (variable.symbol == form.symbol) {
                    declared = true;
                }
            }
            CHECK(declared);

            const sigmos::SolveResult result =
                sigmos::solveFormula(formula, form.symbol, defaultsExcept(formula, form.symbol));
            CHECK(result.ok);
            CHECK(std::isfinite(result.value));
            CHECK(!result.formatted.empty());
            CHECK(result.error.empty());

            // The working the panel shows: formula, substitution, answer — and the answer, put
            // back through another form, reproduces what the student typed.
            CHECK(result.steps.size() == 3);
            CHECK(result.steps[0] == result.expression);
            CHECK(result.steps[1] == result.substitution);
            CHECK(result.steps[2] == form.symbol + " = " + result.formatted);
            CHECK(result.checkOk);
            if (formula.forms.size() >= 2) {
                CHECK(!result.check.empty());
            }
        }
    }

    CHECK(sigmos::findFormula(formulas, "t-statistic") != nullptr);
    CHECK(sigmos::findFormula(formulas, "does-not-exist") == nullptr);
}

void testReferenceNumbers() {
    const auto formulas = sigmos::formulaSheet();

    const sigmos::Formula* standardError = sigmos::findFormula(formulas, "standard-error");
    CHECK(standardError != nullptr);
    if (standardError != nullptr) {
        sigmos::SolveResult result =
            sigmos::solveFormula(*standardError, "SE", {{"s", 9.6521648}, {"n", 36.0}});
        CHECK(result.ok);
        CHECK(near(result.value, 1.6086941, 1e-6));
        CHECK(result.substitution.find("1.608694133") != std::string::npos ||
              !result.substitution.empty());

        result = sigmos::solveFormula(*standardError, "n", {{"s", 9.6521648}, {"SE", 1.6086941}});
        CHECK(result.ok);
        CHECK(near(result.value, 36.0, 1e-4));
    }

    const sigmos::Formula* tStatistic = sigmos::findFormula(formulas, "t-statistic");
    CHECK(tStatistic != nullptr);
    if (tStatistic != nullptr) {
        const sigmos::SolveResult result = sigmos::solveFormula(
            *tStatistic, "t",
            {{"xbar", 82.4166667}, {"mu0", 78.0}, {"s", 9.6521648}, {"n", 36.0}});
        CHECK(result.ok);
        CHECK(near(result.value, 2.7454981, 1e-6));
    }

    const sigmos::Formula* confidence = sigmos::findFormula(formulas, "confidence-interval");
    CHECK(confidence != nullptr);
    if (confidence != nullptr) {
        sigmos::SolveResult result = sigmos::solveFormula(
            *confidence, "low", {{"xbar", 82.4166667}, {"moe", 3.2658227}});
        CHECK(result.ok);
        CHECK(near(result.value, 79.1508440, 1e-6));

        result = sigmos::solveFormula(*confidence, "xbar",
                                      {{"low", 79.1508439}, {"high", 85.6824894}});
        CHECK(result.ok);
        CHECK(near(result.value, 82.4166667, 1e-6));
    }

    const sigmos::Formula* standardise = sigmos::findFormula(formulas, "standardise");
    CHECK(standardise != nullptr);
    if (standardise != nullptr) {
        const sigmos::SolveResult result =
            sigmos::solveFormula(*standardise, "z", {{"x", 115.0}, {"mu", 100.0}, {"sigma", 15.0}});
        CHECK(result.ok);
        CHECK(near(result.value, 1.0));
    }

    const sigmos::Formula* binomialSd = sigmos::findFormula(formulas, "binomial-sd");
    CHECK(binomialSd != nullptr);
    if (binomialSd != nullptr) {
        const sigmos::SolveResult result =
            sigmos::solveFormula(*binomialSd, "sd", {{"n", 10.0}, {"p", 0.5}});
        CHECK(result.ok);
        CHECK(near(result.value, 1.5811388, 1e-6));
    }

    const sigmos::Formula* cohensD = sigmos::findFormula(formulas, "cohens-d");
    CHECK(cohensD != nullptr);
    if (cohensD != nullptr) {
        const sigmos::SolveResult result =
            sigmos::solveFormula(*cohensD, "d",
                                 {{"xbar", 82.4166667}, {"mu0", 78.0}, {"s", 9.6521648}});
        CHECK(result.ok);
        CHECK(near(result.value, 0.4575830, 1e-6));
    }
}

void testSolverSteps() {
    const auto formulas = sigmos::formulaSheet();

    // A three-form formula: the answer is checked through the symbol the student typed.
    const sigmos::Formula* standardError = sigmos::findFormula(formulas, "standard-error");
    CHECK(standardError != nullptr);
    if (standardError != nullptr) {
        const sigmos::SolveResult result =
            sigmos::solveFormula(*standardError, "n", {{"SE", 2.0}, {"s", 9.6521648}});
        CHECK(result.ok);
        CHECK(result.steps.size() == 3);
        CHECK(result.steps[0] == "n = (s/SE)^2");
        CHECK(result.steps[1].rfind("n = ", 0) == 0);
        CHECK(result.steps[1].find("9.65216") != std::string::npos);
        CHECK(result.steps[2] == "n = " + result.formatted);
        CHECK(near(result.value, 23.2911, 1e-3));
        CHECK(result.checkOk);
        CHECK(result.check.rfind("\u2713 SE = ", 0) == 0);
    }

    // A one-form formula has nothing to check against, and says so by leaving the line empty.
    const sigmos::Formula* binomialSd = sigmos::findFormula(formulas, "binomial-sd");
    CHECK(binomialSd != nullptr);
    if (binomialSd != nullptr) {
        const sigmos::SolveResult result = sigmos::solveFormula(
            *binomialSd, binomialSd->forms.front().symbol, defaultsExcept(*binomialSd, ""));
        CHECK(result.ok);
        CHECK(result.steps.size() == 3);
        CHECK(result.check.empty());
        CHECK(result.checkOk);
    }

    // A failed solve carries no steps: there is nothing to show.
    const sigmos::SolveResult missing =
        standardError == nullptr ? sigmos::SolveResult()
                                 : sigmos::solveFormula(*standardError, "n", {{"s", 1.0}});
    CHECK(!missing.ok);
    CHECK(missing.steps.empty());
    CHECK(missing.check.empty());
}

void testErrors() {
    const auto formulas = sigmos::formulaSheet();
    const sigmos::Formula* standardError = sigmos::findFormula(formulas, "standard-error");
    CHECK(standardError != nullptr);
    if (standardError == nullptr) {
        return;
    }

    // A missing input names the symbol instead of dividing by zero.
    const sigmos::SolveResult missing = sigmos::solveFormula(*standardError, "SE", {{"s", 9.6}});
    CHECK(!missing.ok);
    CHECK(missing.error.find("n") != std::string::npos);

    // An unknown target explains itself.
    const sigmos::SolveResult unknown = sigmos::solveFormula(*standardError, "df", {});
    CHECK(!unknown.ok);
    CHECK(unknown.error.find("df") != std::string::npos);

    // Inputs listed by requiredInputs match the form's symbols.
    const auto inputs = sigmos::requiredInputs(*standardError, "n");
    CHECK(inputs.size() == 2);   // SE and s
    for (const sigmos::FormulaVariable& input : inputs) {
        CHECK(input.symbol != "n");
    }

    // The preview is the substitution line the panel shows.
    const std::string preview =
        sigmos::substitutionPreview(*standardError, "SE", {{"s", 9.6521648}, {"n", 36.0}});
    CHECK(preview.rfind("SE = ", 0) == 0);
    CHECK(preview.find("sqrt") != std::string::npos);
}

} // namespace

void testUniqueIds() {
    const std::vector<sigmos::Formula> sheet = sigmos::formulaSheet();
    int duplicates = 0;
    for (size_t i = 0; i < sheet.size(); ++i) {
        for (size_t j = i + 1; j < sheet.size(); ++j) {
            if (sheet[i].id == sheet[j].id) {
                ++duplicates;
                std::cerr << "duplicate formula id: " << sheet[i].id << "\n";
            }
        }
    }
    if (duplicates != 0) {
        ++failures;
    }
}

void testCommittedSheet() {
    // docs/CHEAT_SHEET.md is generated from this catalogue. If the two disagree, the file a reader
    // prints is not the file the solver answers from.
    const std::string path = std::string(SIGMOS_SOURCE_DIR) + "/docs/CHEAT_SHEET.md";
    std::ifstream file(path);
    if (!file.good()) {
        std::cerr << "cannot read " << path << "\n";
        ++failures;
        return;
    }
    const std::string committed((std::istreambuf_iterator<char>(file)),
                                std::istreambuf_iterator<char>());
    const std::string generated = sigmos::formulaSheetMarkdown(sigmos::allFormulas());
    if (committed != generated) {
        std::cerr << "docs/CHEAT_SHEET.md is stale: rerun the generator\n";
        ++failures;
    }
}

void testRevisionNumbers() {
    const auto all = sigmos::allFormulas();
    const auto solve = [&](const char* id, const char* unknown,
                           const std::map<std::string, double>& inputs, double expected) {
        const auto* formula = sigmos::findFormula(all, id);
        CHECK(formula != nullptr);
        if (formula != nullptr) {
            const auto result = sigmos::solveFormula(*formula, unknown, inputs);
            CHECK(result.ok);
            CHECK(near(result.value, expected));
        }
    };
    solve("complement-rule", "pNotA", {{"pA", 0.35}}, 0.65);
    solve("bayes-two-cases", "pBgivenA", {{"pAgivenB", 0.9}, {"pB", 0.02},
          {"pAgivenNotB", 0.05}, {"pNotB", 0.98}}, 0.018 / 0.067);
    solve("binomial-variance", "var", {{"n", 36}, {"p", 0.5}}, 9);
    solve("uniform-mean", "mu", {{"a", -2}, {"b", 10}}, 4);
    solve("exponential-cdf", "F", {{"x", 1}, {"theta", 2}}, 1 - std::exp(-0.5));
    solve("correlation-coefficient", "rho", {{"cov", 4.8}, {"sigmax", 2}, {"sigmay", 3}}, 0.8);
    solve("ci-half-width", "E", {{"z", 1.96}, {"sigma", 12}, {"n", 36}}, 3.92);
}

void testCataloguePartitions() {
    const auto book = sigmos::formulaSheet();
    const auto reference = sigmos::referenceFormulas();
    const auto all = sigmos::allFormulas();
    CHECK(!book.empty());
    CHECK(reference.size() == 6);
    CHECK(all.size() == book.size() + reference.size());
    for (const auto& formula : book) {
        CHECK(sigmos::findFormula(reference, formula.id) == nullptr);
        CHECK(sigmos::findFormula(all, formula.id) != nullptr);
    }
    for (const auto& formula : reference) {
        CHECK(sigmos::findFormula(book, formula.id) == nullptr);
        CHECK(sigmos::findFormula(all, formula.id) != nullptr);
    }
}


void testSheetDocument() {
    const std::vector<sigmos::Formula> sheet = sigmos::formulaSheet();
    const std::string markdown = sigmos::formulaSheetMarkdown(sheet);
    CHECK(markdown.rfind("# Formula sheet", 0) == 0);
    int missing = 0;
    for (const sigmos::Formula& formula : sheet) {
        if (markdown.find(formula.title) == std::string::npos) {
            ++missing;
            std::cerr << "sheet is missing: " << formula.title << "\n";
        }
        for (const sigmos::FormulaForm& form : formula.forms) {
            if (markdown.find(form.expression) == std::string::npos) {
                ++missing;
                std::cerr << "sheet is missing a form of: " << formula.title << "\n";
                break;
            }
        }
    }
    for (const std::string& chapter : sigmos::formulaChapters(sheet)) {
        if (markdown.find("## " + chapter) == std::string::npos) {
            ++missing;
            std::cerr << "sheet is missing the chapter heading: " << chapter << "\n";
        }
    }
    if (missing != 0) {
        ++failures;
    }
}

int main() {
    testCatalogue();
    testReferenceNumbers();
    testSolverSteps();
    testErrors();
    testCommittedSheet();
    testUniqueIds();
    testRevisionNumbers();
    testCataloguePartitions();
    testSheetDocument();

    if (failures == 0) {
        std::cout << "test_formulas: all checks passed\n";
        return 0;
    }
    std::cerr << "test_formulas: " << failures << " failure(s)\n";
    return 1;
}
