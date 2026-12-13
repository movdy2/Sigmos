// The chapter 8 sampling table against the printed tables of Walpole 9e and SciPy 1.17: t beside z
// at the same level, chi-square and F critical values for the same degrees of freedom.
#include "Sampling.h"

#include <cmath>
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

void near(double actual, double expected, double tolerance, const std::string& what) {
    if (!(std::abs(actual - expected) <= tolerance)) {
        std::cerr << "FAIL: " << what << "\n  expected " << expected << "\n  actual   " << actual
                  << '\n';
        ++failures;
    }
}

void testTable() {
    const sigmos::SamplingTable table = sigmos::samplingTable(0.05, 6.0, 10);
    check(table.ok, "the table runs");
    check(table.rows.size() == 10, "one row per degree of freedom");

    // t (0.975) for df = 1, 2, 3, 10 — the first rows of the t table.
    near(table.rows[0].tCritical, 12.7062047, 1e-6, "t at df 1");
    near(table.rows[1].tCritical, 4.3026527, 1e-6, "t at df 2");
    near(table.rows[2].tCritical, 3.1824463, 1e-6, "t at df 3");
    near(table.rows[9].tCritical, 2.2281389, 1e-6, "t at df 10");

    // The normal value the t approaches: 1.9599640 in every row.
    for (const sigmos::SamplingRow& row : table.rows) {
        near(row.zCritical, 1.9599640, 1e-6, "z at 0.975");
        check(row.tCritical > row.zCritical, "the t value is always further out than z");
    }

    // chi-square (0.95) for df = 1, 2, 3, 10.
    near(table.rows[0].chiCritical, 3.8414588, 1e-6, "chi2 at df 1");
    near(table.rows[1].chiCritical, 5.9914645, 1e-6, "chi2 at df 2");
    near(table.rows[2].chiCritical, 7.8147279, 1e-6, "chi2 at df 3");
    near(table.rows[9].chiCritical, 18.3070381, 1e-6, "chi2 at df 10");

    // F (0.95) with denominator 6.
    near(table.rows[0].fCritical, 5.9873776, 1e-6, "F(1, 6)");
    near(table.rows[1].fCritical, 5.1432528, 1e-6, "F(2, 6)");
    near(table.rows[2].fCritical, 4.7570627, 1e-6, "F(3, 6)");
    near(table.rows[9].fCritical, 4.0599628, 1e-6, "F(10, 6)");

    // The table shrinks as alpha grows, which is the direction every printed table moves.
    const sigmos::SamplingTable wide = sigmos::samplingTable(0.10, 6.0, 3);
    check(wide.ok, "the 10 % table runs");
    check(wide.rows[2].tCritical < table.rows[2].tCritical, "a 10 % t is smaller than a 5 % t");
    check(wide.rows[2].chiCritical < table.rows[2].chiCritical, "a 10 % chi2 is smaller");

    const std::string markdown = sigmos::samplingTableMarkdown(table);
    check(markdown.find("| 10 |") != std::string::npos, "the markdown lists the last row");
    check(markdown.find("chi2") != std::string::npos, "the markdown names the columns");

    check(!sigmos::samplingTable(0.0, 6.0, 10).ok, "alpha = 0 is refused");
    check(!sigmos::samplingTable(0.05, 0.0, 10).ok, "a zero denominator df is refused");
    check(!sigmos::samplingTable(0.05, 6.0, 0).ok, "an empty table is refused");
    check(sigmos::samplingTableMarkdown(sigmos::SamplingTable{}).find("refused") !=
              std::string::npos,
          "a refused table says so in Markdown");
}

} // namespace

int main() {
    testTable();

    if (failures != 0) {
        std::cerr << failures << " check(s) failed\n";
        return 1;
    }
    std::cout << "sampling: all checks passed\n";
    return 0;
}
