#include "FormulaSheet.h"

#include "Calculator.h"

#include <algorithm>
#include <exception>
#include <cctype>
#include <cmath>
#include <set>

namespace sigmos {
namespace {

bool isIdentifierStart(char character) {
    return std::isalpha(static_cast<unsigned char>(character)) != 0 || character == '_';
}

bool isIdentifierChar(char character) {
    return std::isalnum(static_cast<unsigned char>(character)) != 0 || character == '_';
}

/// Functions and constants that survive substitution: the evaluator understands them.
const std::set<std::string>& reservedWords() {
    static const std::set<std::string> words = {"sqrt", "abs", "exp", "ln",  "log", "log2", "sin",
                                                "cos",  "tan", "asin", "acos", "atan", "pi",  "e",
                                                "ans"};
    return words;
}

std::string number(double value) {
    std::string text = Calculator::formatResult(value);
    return "(" + text + ")";
}

/// Replaces every known symbol with its number; returns false when one is missing and
/// writes the symbol into `missing`.
bool substitute(const std::string& expression, const std::map<std::string, double>& known,
                std::string& filled, std::string& missing) {
    filled.clear();
    std::size_t index = 0;
    while (index < expression.size()) {
        const char current = expression[index];
        if (isIdentifierStart(current)) {
            std::size_t end = index;
            while (end < expression.size() && isIdentifierChar(expression[end])) {
                ++end;
            }
            const std::string token = expression.substr(index, end - index);
            index = end;
            if (reservedWords().count(token) > 0) {
                filled += token;
                continue;
            }
            const auto found = known.find(token);
            if (found == known.end()) {
                if (missing.empty()) {
                    missing = token;
                }
                return false;
            }
            filled += number(found->second);
            continue;
        }
        filled += current;
        ++index;
    }
    return true;
}

const FormulaForm* findForm(const Formula& formula, const std::string& unknown) {
    for (const FormulaForm& form : formula.forms) {
        if (form.symbol == unknown) {
            return &form;
        }
    }
    return nullptr;
}

FormulaVariable variable(const std::string& symbol, const std::string& name,
                         const std::string& unit, double value) {
    FormulaVariable entry;
    entry.symbol = symbol;
    entry.name = name;
    entry.unit = unit;
    entry.value = value;
    return entry;
}

} // namespace

std::vector<Formula> formulaSheet() {
    std::vector<Formula> formulas;

    {
        Formula formula;
        formula.id = "standard-error";
        formula.chapter = "Descriptive";
        formula.title = "Standard error of the mean";
        formula.note = "How far a sample mean is expected to sit from the population mean.";
        formula.variables = {variable("SE", "standard error", "score", 1.6087),
                             variable("s", "sample standard deviation", "score", 9.6522),
                             variable("n", "sample size", "count", 36.0)};
        formula.forms = {{"SE", "s/sqrt(n)"}, {"s", "SE*sqrt(n)"}, {"n", "(s/SE)^2"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "z-statistic";
        formula.chapter = "Inference";
        formula.title = "One-sample Z statistic";
        formula.note = "Used when the population standard deviation sigma is known.";
        formula.variables = {variable("z", "Z statistic", "", 2.7454981),
                             variable("xbar", "sample mean", "score", 82.4166667),
                             variable("mu0", "hypothesised mean", "score", 78.0),
                             variable("sigma", "population SD", "score", 9.6521648),
                             variable("n", "sample size", "count", 36.0)};
        formula.forms = {{"z", "(xbar - mu0)/(sigma/sqrt(n))"},
                         {"xbar", "mu0 + z*sigma/sqrt(n)"},
                         {"mu0", "xbar - z*sigma/sqrt(n)"},
                         {"sigma", "(xbar - mu0)*sqrt(n)/z"},
                         {"n", "((z*sigma)/(xbar - mu0))^2"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "t-statistic";
        formula.chapter = "Inference";
        formula.title = "One-sample t statistic";
        formula.note = "Used when sigma is unknown and s estimates it; df = n - 1.";
        formula.variables = {variable("t", "t statistic", "", 2.7454981),
                             variable("xbar", "sample mean", "score", 82.4166667),
                             variable("mu0", "hypothesised mean", "score", 78.0),
                             variable("s", "sample SD", "score", 9.6521648),
                             variable("n", "sample size", "count", 36.0)};
        formula.forms = {{"t", "(xbar - mu0)/(s/sqrt(n))"},
                         {"xbar", "mu0 + t*s/sqrt(n)"},
                         {"mu0", "xbar - t*s/sqrt(n)"},
                         {"s", "(xbar - mu0)*sqrt(n)/t"},
                         {"n", "((t*s)/(xbar - mu0))^2"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "margin-of-error";
        formula.chapter = "Inference";
        formula.title = "Margin of error of a mean";
        formula.note = "Half-width of the confidence interval: critical value times the standard error.";
        formula.variables = {variable("moe", "margin of error", "score", 3.2658227),
                             variable("crit", "critical value (z* or t*)", "", 2.0301079),
                             variable("s", "standard deviation", "score", 9.6521648),
                             variable("n", "sample size", "count", 36.0)};
        formula.forms = {{"moe", "crit*s/sqrt(n)"},
                         {"crit", "moe*sqrt(n)/s"},
                         {"s", "moe*sqrt(n)/crit"},
                         {"n", "(crit*s/moe)^2"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "confidence-interval";
        formula.chapter = "Inference";
        formula.title = "Confidence interval for a mean";
        formula.note = "The interval is the sample mean plus or minus the margin of error.";
        formula.variables = {variable("low", "lower bound", "score", 79.1508439),
                             variable("high", "upper bound", "score", 85.6824894),
                             variable("xbar", "sample mean", "score", 82.4166667),
                             variable("moe", "margin of error", "score", 3.2658227)};
        formula.forms = {{"low", "xbar - moe"},
                         {"high", "xbar + moe"},
                         {"xbar", "(low + high)/2"},
                         {"moe", "high - xbar"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "standardise";
        formula.chapter = "Distributions";
        formula.title = "Standardise a normal observation";
        formula.note = "Turns any normal variable into the standard normal Z.";
        formula.variables = {variable("z", "standard score", "", 1.0),
                             variable("x", "observation", "score", 115.0),
                             variable("mu", "mean", "score", 100.0),
                             variable("sigma", "standard deviation", "score", 15.0)};
        formula.forms = {{"z", "(x - mu)/sigma"},
                         {"x", "mu + z*sigma"},
                         {"mu", "x - z*sigma"},
                         {"sigma", "(x - mu)/z"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "binomial-mean";
        formula.chapter = "Distributions";
        formula.title = "Binomial mean";
        formula.note = "For X ~ B(n, p) the expected number of successes is n p.";
        formula.variables = {variable("mu", "expected successes", "count", 5.0),
                             variable("n", "number of trials", "count", 10.0),
                             variable("p", "success probability", "", 0.5)};
        formula.forms = {{"mu", "n*p"}, {"n", "mu/p"}, {"p", "mu/n"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "binomial-sd";
        formula.chapter = "Distributions";
        formula.title = "Binomial standard deviation";
        formula.note = "The variance of X ~ B(n, p) is n p (1 - p).";
        formula.variables = {variable("sd", "standard deviation", "count", 1.5811388),
                             variable("n", "number of trials", "count", 10.0),
                             variable("p", "success probability", "", 0.5)};
        formula.forms = {{"sd", "sqrt(n*p*(1 - p))"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "poisson-variance";
        formula.chapter = "Distributions";
        formula.title = "Poisson mean and variance";
        formula.note = "For X ~ Poisson(lambda) the mean and the variance both equal lambda.";
        formula.variables = {variable("lambda", "rate", "count", 3.0),
                             variable("mu", "mean", "count", 3.0)};
        formula.forms = {{"lambda", "mu"}, {"mu", "lambda"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "sample-size";
        formula.chapter = "Inference";
        formula.title = "Sample size for a target margin";
        formula.note = "Rounds up in practice: you cannot take a fraction of an observation.";
        formula.variables = {variable("n", "sample size", "count", 36.0),
                             variable("crit", "critical value", "", 1.96),
                             variable("sigma", "standard deviation", "score", 15.0),
                             variable("moe", "target margin", "score", 4.9)};
        formula.forms = {{"n", "(crit*sigma/moe)^2"},
                         {"moe", "crit*sigma/sqrt(n)"},
                         {"sigma", "moe*sqrt(n)/crit"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "cohens-d";
        formula.chapter = "Descriptive";
        formula.title = "Cohen's d (one sample)";
        formula.note = "Effect size in standard-deviation units; 0.2 small, 0.5 medium, 0.8 large.";
        formula.variables = {variable("d", "Cohen's d", "", 0.4575830),
                             variable("xbar", "sample mean", "score", 82.4166667),
                             variable("mu0", "reference mean", "score", 78.0),
                             variable("s", "sample SD", "score", 9.6521648)};
        formula.forms = {{"d", "(xbar - mu0)/s"},
                         {"xbar", "mu0 + d*s"},
                         {"mu0", "xbar - d*s"},
                         {"s", "(xbar - mu0)/d"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "sample-mean";
        formula.chapter = "Descriptive";
        formula.title = "Sample mean";
        formula.note = "The arithmetic centre: the total divided by the count.";
        formula.variables = {variable("xbar", "sample mean", "score", 82.4166667),
                             variable("sumx", "sum of the observations", "score", 2967.0),
                             variable("n", "sample size", "count", 36.0)};
        formula.forms = {{"xbar", "sumx/n"}, {"sumx", "xbar*n"}, {"n", "sumx/xbar"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "addition-rule";
        formula.chapter = "Probability";
        formula.title = "Addition rule";
        formula.note = "Subtract the overlap once; only for two events.";
        formula.variables = {variable("union", "P(A or B)", "", 0.7),
                             variable("pa", "P(A)", "", 0.5),
                             variable("pb", "P(B)", "", 0.4),
                             variable("both", "P(A and B)", "", 0.2)};
        formula.forms = {{"union", "pa + pb - both"},
                         {"pa", "union + both - pb"},
                         {"pb", "union + both - pa"},
                         {"both", "pa + pb - union"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "conditional-probability";
        formula.chapter = "Probability";
        formula.title = "Conditional probability";
        formula.note = "The sample space shrinks to B, so divide by P(B).";
        formula.variables = {variable("given", "P(A | B)", "", 0.4),
                             variable("both", "P(A and B)", "", 0.2),
                             variable("pb", "P(B)", "", 0.5)};
        formula.forms = {{"given", "both/pb"}, {"both", "given*pb"}, {"pb", "both/given"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "total-probability";
        formula.chapter = "Probability";
        formula.title = "Total probability (two groups)";
        formula.note = "Weight each conditional by the group's own probability.";
        formula.variables = {variable("pa", "P(A)", "", 0.38),
                             variable("a1", "P(A | B1)", "", 0.2),
                             variable("pb1", "P(B1)", "", 0.3),
                             variable("a2", "P(A | B2)", "", 0.4571428571),
                             variable("pb2", "P(B2)", "", 0.7)};
        formula.forms = {{"pa", "a1*pb1 + a2*pb2"},
                         {"a1", "(pa - a2*pb2)/pb1"},
                         {"a2", "(pa - a1*pb1)/pb2"},
                         {"pb1", "(pa - a2*pb2)/a1"},
                         {"pb2", "(pa - a1*pb1)/a2"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "bayes-rule";
        formula.chapter = "Probability";
        formula.title = "Bayes' rule";
        formula.note = "Posterior = likelihood x prior / evidence, with the evidence from the total-probability rule.";
        formula.variables = {variable("post", "P(B | A)", "", 0.5601503759),
                             variable("like", "P(A | B)", "", 0.2),
                             variable("prior", "P(B)", "", 0.3),
                             variable("evidence", "P(A)", "", 0.1071428571)};
        formula.forms = {{"post", "like*prior/evidence"},
                         {"like", "post*evidence/prior"},
                         {"prior", "post*evidence/like"},
                         {"evidence", "like*prior/post"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "cdf-interval";
        formula.chapter = "Probability";
        formula.title = "Probability over an interval";
        formula.note = "For a continuous variable the endpoints carry no probability, so < and <= agree.";
        formula.variables = {variable("p", "P(a < X < b)", "", 0.2417303371),
                             variable("fb", "F(b)", "", 0.8413447461),
                             variable("fa", "F(a)", "", 0.5996144090)};
        formula.forms = {{"p", "fb - fa"}, {"fb", "p + fa"}, {"fa", "fb - p"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "variance-shift";
        formula.chapter = "Probability";
        formula.title = "Variance from the second moment";
        formula.note = "E(X^2) is not the variance: subtract the square of the mean.";
        formula.variables = {variable("var", "variance", "", 4.0),
                             variable("ex2", "E(X^2)", "", 13.0),
                             variable("mu", "mean", "", 3.0)};
        formula.forms = {{"var", "ex2 - mu^2"}, {"ex2", "var + mu^2"},
                         {"mu", "sqrt(ex2 - var)"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "mean-variance";
        formula.chapter = "Inference";
        formula.title = "Variance of the sample mean";
        formula.note = "Averaging n observations divides the variance by n, not by sqrt(n).";
        formula.variables = {variable("varxbar", "variance of xbar", "", 2.5878730159),
                             variable("sigma", "population SD", "score", 9.6521648),
                             variable("n", "sample size", "count", 36.0)};
        formula.forms = {{"varxbar", "sigma^2/n"}, {"sigma", "sqrt(varxbar*n)"},
                         {"n", "sigma^2/varxbar"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "least-squares";
        formula.chapter = "Regression";
        formula.title = "Least-squares line";
        formula.note = "The line passes through the point of means.";
        formula.variables = {variable("b1", "slope", "", 2.0171428571),
                             variable("sxy", "S_xy", "score", 33.7),
                             variable("sxx", "S_xx", "score", 16.7069),
                             variable("b0", "intercept", "", 0.0066666667),
                             variable("ybar", "mean of y", "score", 7.0666666667),
                             variable("xbar", "mean of x", "score", 3.5)};
        formula.forms = {{"b0", "ybar - b1*xbar"}, {"b1", "sxy/sxx"},
                         {"sxy", "b1*sxx"}, {"sxx", "sxy/b1"},
                         {"ybar", "b0 + b1*xbar"}, {"xbar", "(ybar - b0)/b1"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "correlation-coefficient";
        formula.chapter = "Regression";
        formula.title = "Correlation coefficient";
        formula.note = "Between -1 and 1; r^2 is the share of the variation the line explains.";
        formula.variables = {variable("r", "correlation", "", 0.9988210605),
                             variable("sxy", "S_xy", "score", 33.7),
                             variable("sxx", "S_xx", "score", 16.7069),
                             variable("syy", "S_yy", "score", 68.2533)};
        formula.forms = {{"r", "sxy/sqrt(sxx*syy)"},
                         {"sxy", "r*sqrt(sxx*syy)"},
                         {"sxx", "(sxy/r)^2/syy"},
                         {"syy", "(sxy/r)^2/sxx"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "coefficient-of-variation";
        formula.chapter = "Descriptive";
        formula.title = "Coefficient of variation";
        formula.note = "Relative spread in percent, so samples with different units compare.";
        formula.variables = {variable("cv", "coefficient of variation", "%", 11.7110),
                             variable("s", "sample SD", "score", 9.6521648),
                             variable("xbar", "sample mean", "score", 82.4166667)};
        formula.forms = {{"cv", "s/xbar*100"}, {"s", "cv*xbar/100"}, {"xbar", "s*100/cv"}};
        formulas.push_back(formula);
    }

    // --- the probability and estimation half of the course, from the cheat sheet -----------------
    {
        Formula formula;
        formula.id = "complement-rule";
        formula.chapter = "Probability";
        formula.title = "Complement rule";
        formula.note = "The chance an event does not happen is one minus the chance it does.";
        formula.variables = {variable("pA", "P(A)", "", 0.35),
                             variable("pNotA", "P(not A)", "", 0.65)};
        formula.forms = {{"pA", "1 - pNotA"}, {"pNotA", "1 - pA"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "addition-rule";
        formula.chapter = "Probability";
        formula.title = "Addition rule";
        formula.note = "Union of two events; subtract the overlap once.";
        formula.variables = {variable("pUnion", "P(A or B)", "", 0.7),
                             variable("pA", "P(A)", "", 0.5),
                             variable("pB", "P(B)", "", 0.4),
                             variable("pBoth", "P(A and B)", "", 0.2)};
        formula.forms = {{"pUnion", "pA + pB - pBoth"},
                         {"pBoth", "pA + pB - pUnion"},
                         {"pA", "pUnion - pB + pBoth"},
                         {"pB", "pUnion - pA + pBoth"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "conditional-probability";
        formula.chapter = "Probability";
        formula.title = "Conditional probability";
        formula.note = "P(A | B) divides the joint chance by the chance of the condition.";
        formula.variables = {variable("pAgivenB", "P(A | B)", "", 0.5),
                             variable("pBoth", "P(A and B)", "", 0.2),
                             variable("pB", "P(B)", "", 0.4)};
        formula.forms = {{"pAgivenB", "pBoth/pB"},
                         {"pBoth", "pAgivenB*pB"},
                         {"pB", "pBoth/pAgivenB"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "bayes-theorem";
        formula.chapter = "Probability";
        formula.title = "Bayes' theorem (two cases)";
        formula.note = "Reverses a conditional probability through the law of total probability.";
        formula.variables = {variable("pBgivenA", "P(B | A)", "", 0.2686567),
                             variable("pAgivenB", "P(A | B)", "", 0.9),
                             variable("pB", "P(B)", "", 0.02),
                             variable("pAgivenNotB", "P(A | not B)", "", 0.05),
                             variable("pNotB", "P(not B)", "", 0.98)};
        formula.forms = {{"pBgivenA", "(pAgivenB*pB)/(pAgivenB*pB + pAgivenNotB*pNotB)"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "binomial-mean";
        formula.chapter = "Distributions";
        formula.title = "Binomial mean";
        formula.note = "Expected successes in n independent trials with probability p.";
        formula.variables = {variable("mu", "mean", "count", 18.0),
                             variable("n", "trials", "count", 36.0),
                             variable("p", "success probability", "", 0.5)};
        formula.forms = {{"mu", "n*p"}, {"n", "mu/p"}, {"p", "mu/n"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "binomial-variance";
        formula.chapter = "Distributions";
        formula.title = "Binomial variance";
        formula.note = "n p (1 - p); the spread grows with p until p = 0.5.";
        formula.variables = {variable("var", "variance", "", 9.0),
                             variable("n", "trials", "count", 36.0),
                             variable("p", "success probability", "", 0.5)};
        formula.forms = {{"var", "n*p*(1 - p)"}, {"n", "var/(p*(1 - p))"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "uniform-mean";
        formula.chapter = "Distributions";
        formula.title = "Uniform mean";
        formula.note = "The midpoint of the interval.";
        formula.variables = {variable("mu", "mean", "", 5.0),
                             variable("a", "lower bound", "", 0.0),
                             variable("b", "upper bound", "", 10.0)};
        formula.forms = {{"mu", "(a + b)/2"}, {"a", "2*mu - b"}, {"b", "2*mu - a"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "exponential-cdf";
        formula.chapter = "Distributions";
        formula.title = "Exponential CDF";
        formula.note = "P(X <= x) for the exponential with mean theta.";
        formula.variables = {variable("F", "P(X <= x)", "", 0.3934693),
                             variable("x", "query point", "", 1.0),
                             variable("theta", "mean theta", "", 2.0)};
        formula.forms = {{"F", "1 - exp(-x/theta)"},
                         {"x", "-theta*ln(1 - F)"},
                         {"theta", "-x/ln(1 - F)"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "correlation";
        formula.chapter = "Inference";
        formula.title = "Correlation coefficient";
        formula.note = "Covariance scaled by the two standard deviations; between -1 and 1.";
        formula.variables = {variable("rho", "correlation", "", 0.8),
                             variable("cov", "covariance", "", 4.8),
                             variable("sigmax", "SD of X", "", 2.0),
                             variable("sigmay", "SD of Y", "", 3.0)};
        formula.forms = {{"rho", "cov/(sigmax*sigmay)"},
                         {"cov", "rho*sigmax*sigmay"},
                         {"sigmax", "cov/(rho*sigmay)"}};
        formulas.push_back(formula);
    }
    {
        Formula formula;
        formula.id = "ci-half-width";
        formula.chapter = "Inference";
        formula.title = "Confidence interval half-width for a mean";
        formula.note = "The margin of error of xbar +/- z sigma / sqrt(n).";
        formula.variables = {variable("E", "margin of error", "score", 3.153055),
                             variable("z", "critical value", "", 1.96),
                             variable("sigma", "population SD", "score", 9.6521648),
                             variable("n", "sample size", "count", 36.0)};
        formula.forms = {{"E", "z*sigma/sqrt(n)"},
                         {"sigma", "E*sqrt(n)/z"},
                         {"n", "(z*sigma/E)^2"},
                         {"z", "E*sqrt(n)/sigma"}};
        formulas.push_back(formula);
    }

    return formulas;
}

std::vector<std::string> formulaChapters(const std::vector<Formula>& formulas) {
    std::vector<std::string> chapters;
    for (const Formula& formula : formulas) {
        if (std::find(chapters.begin(), chapters.end(), formula.chapter) == chapters.end()) {
            chapters.push_back(formula.chapter);
        }
    }
    return chapters;
}

const Formula* findFormula(const std::vector<Formula>& formulas, const std::string& id) {
    const auto found = std::find_if(formulas.begin(), formulas.end(),
                                    [&id](const Formula& formula) { return formula.id == id; });
    return found == formulas.end() ? nullptr : &*found;
}

std::vector<FormulaVariable> requiredInputs(const Formula& formula, const std::string& unknown) {
    std::vector<FormulaVariable> inputs;
    const FormulaForm* form = findForm(formula, unknown);
    if (form == nullptr) {
        return inputs;
    }
    for (const FormulaVariable& entry : formula.variables) {
        if (entry.symbol == unknown) {
            continue;
        }
        if (form->expression.find(entry.symbol) == std::string::npos) {
            continue;   // the form does not read this symbol
        }
        inputs.push_back(entry);
    }
    return inputs;
}

std::string formulaSheetMarkdown(const std::vector<Formula>& formulas) {
    std::string out = "# Formula sheet \u2014 Math 105\n\n";
    out += "Every formula the workbench can solve, in teaching order. Each entry names the symbols it "
           "needs, the value the worked example starts from, and the forms it can be solved for.\n";
    for (const std::string& chapter : formulaChapters(formulas)) {
        out += "\n## " + chapter + "\n";
        for (const Formula& formula : formulas) {
            if (formula.chapter != chapter) {
                continue;
            }
            out += "\n### " + formula.title + "\n";
            if (!formula.note.empty()) {
                out += formula.note + "\n";
            }
            for (const FormulaForm& form : formula.forms) {
                out += "\n    " + form.symbol + " = " + form.expression + "\n";
            }
            if (!formula.variables.empty()) {
                out += "\n";
                for (const FormulaVariable& variable : formula.variables) {
                    out += "- `" + variable.symbol + "` \u2014 " + variable.name;
                    if (!variable.unit.empty()) {
                        out += " (" + variable.unit + ")";
                    }
                    out += ", e.g. " + Calculator::formatResult(variable.value) + "\n";
                }
            }
        }
    }
    return out;
}

std::string substitutionPreview(const Formula& formula, const std::string& unknown,
                                const std::map<std::string, double>& known) {
    const FormulaForm* form = findForm(formula, unknown);
    if (form == nullptr) {
        return {};
    }
    std::string filled;
    std::string missing;
    if (!substitute(form->expression, known, filled, missing)) {
        return {};
    }
    return unknown + " = " + filled;
}

SolveResult solveFormula(const Formula& formula, const std::string& unknown,
                         const std::map<std::string, double>& known) {
    SolveResult result;
    result.unknown = unknown;

    const FormulaForm* form = findForm(formula, unknown);
    if (form == nullptr) {
        result.error = "This formula has no form solved for " + unknown + ".";
        return result;
    }
    result.expression = unknown + " = " + form->expression;

    std::string filled;
    std::string missing;
    if (!substitute(form->expression, known, filled, missing)) {
        result.error = "A value for " + missing + " is required.";
        return result;
    }
    result.substitution = unknown + " = " + filled;

    try {
        const double value = Calculator::evaluate(filled);
        if (!std::isfinite(value)) {
            result.error = "The substitution does not produce a finite number.";
            return result;
        }
        result.ok = true;
        result.value = value;
        result.formatted = Calculator::formatResult(value);
    } catch (const std::exception& error) {
        result.error = error.what();
        return result;
    }

    result.steps.push_back(result.expression);
    result.steps.push_back(result.substitution);
    result.steps.push_back(unknown + " = " + result.formatted);

    // Put the answer back through another form of the same relation: if the catalogue's algebra
    // agrees with itself, the value the student typed comes back. It is a real check on the forms,
    // not a restatement of the answer.
    for (const FormulaForm& other : formula.forms) {
        if (other.symbol == unknown) {
            continue;
        }
        const auto expected = known.find(other.symbol);
        if (expected == known.end()) {
            continue;
        }
        std::map<std::string, double> values = known;
        values[unknown] = result.value;
        std::string otherFilled;
        std::string otherMissing;
        if (!substitute(other.expression, values, otherFilled, otherMissing)) {
            continue;
        }
        double roundTrip = 0.0;
        try {
            roundTrip = Calculator::evaluate(otherFilled);
        } catch (const std::exception&) {
            continue;
        }
        if (!std::isfinite(roundTrip)) {
            continue;
        }
        // The values a student types are rounded to the digits on screen, and the default worked
        // example is rounded once already; a round trip through another form of the same relation
        // therefore agrees to about the precision typed in, not to the last bit.
        const double tolerance = 1e-4 * std::max(1.0, std::abs(expected->second));
        result.checkOk = std::abs(roundTrip - expected->second) <= tolerance;
        result.check = std::string(result.checkOk ? "\u2713 " : "\u2717 ") + other.symbol +
                       " = " + Calculator::formatResult(roundTrip);
        if (!result.checkOk) {
            result.check += " \u2260 " + Calculator::formatResult(expected->second);
        }
        break;
    }
    return result;
}

} // namespace sigmos
