#include "StudyContent.h"

#include <algorithm>
#include <cctype>

namespace sigmos {
namespace {

/// A reference block: no unknowns to solve for, and `reason` says why the row has no SOLVE button.
StudyFormula formulaOnly(const std::string& display, const std::string& condition,
                         const std::string& reason) {
    StudyFormula entry;
    entry.display = display;
    entry.condition = condition;
    entry.displayOnly = reason;
    return entry;
}

StudyFormula formula(const std::string& display, const std::string& condition,
                     const std::string& formulaId = std::string()) {
    StudyFormula entry;
    entry.display = display;
    entry.condition = condition;
    entry.formulaId = formulaId;
    return entry;
}

StudySection section(const std::string& title, std::vector<std::string> points,
                     std::vector<StudyFormula> formulas) {
    StudySection entry;
    entry.title = title;
    entry.points = std::move(points);
    entry.formulas = std::move(formulas);
    return entry;
}

std::string lowered(const std::string& text) {
    std::string out = text;
    std::transform(out.begin(), out.end(), out.begin(),
                   [](unsigned char character) { return static_cast<char>(std::tolower(character)); });
    return out;
}

bool contains(const std::string& haystack, const std::string& needle) {
    return lowered(haystack).find(needle) != std::string::npos;
}

} // namespace

std::vector<StudyChapter> studyChapters() {
    std::vector<StudyChapter> chapters;

    {
        StudyChapter chapter;
        chapter.number = 1;
        chapter.title = "Introduction to Statistics and Data Analysis";
        chapter.reference = "Walpole 9e, ch. 1";
        chapter.summary = "How data are collected, summarised and displayed before any probability "
                          "model is fitted. Population, sample, parameter and statistic are fixed here.";
        chapter.objectives = {"summarise a sample by location and spread",
                              "choose resistant statistics for skewed data",
                              "separate descriptive from inferential statements"};
        chapter.sections = {
            section("1.1 Populations, samples and the role of statistics",
                    {"The population is the whole set we want to describe; the sample is the part "
                     "actually measured.",
                     "A parameter is a population constant (μ, σ); a statistic is a sample quantity "
                     "(x̄, s) used to estimate it.",
                     "Descriptive statistics summarise the sample; inferential statistics extend to "
                     "the population with a stated uncertainty.",
                     "A biased selection rule is not repaired by a larger sample."},
                    {}),
            section("1.2 Measures of location",
                    {"The mean is the balance point of the data and is pulled by extreme values.",
                     "The median is the 50th percentile and resists outliers.",
                     "The mode is the most frequent value; a sample may have none or several.",
                     "Quartiles Q1, Q2, Q3 split the ordered sample; IQR = Q3 − Q1."},
                    {formula("x̄ = (1/n) Σ x_i", "Sample mean of n observations.", "sample-mean")}),
            section("1.3 Measures of variability",
                    {"Range = max − min; it depends on two observations only.",
                     "The sample variance divides the sum of squares by n − 1 so that E(s²) = σ².",
                     "The standard deviation is in the original units; the variance is in squared units.",
                     "CV = 100 s / x̄ compares spread across different units or magnitudes.",
                     "Box-plot rule: a value outside Q1 − 1.5 IQR or Q3 + 1.5 IQR is drawn as an outlier."},
                    {formulaOnly("s² = Σ (x_i − x̄)² / (n − 1)", "Unbiased sample variance.",
                        "needs the raw observations; the Hypothesis page computes it from a CSV."),
                     formulaOnly("s = √(Σ (x_i − x̄)² / (n − 1))", "Sample standard deviation.", "needs the raw observations; use the Hypothesis page, which computes s from a CSV."),
                     formula("CV = 100 s / x̄", "Coefficient of variation, in percent.",
                             "coefficient-of-variation")}),
            section("1.4 Displays and association",
                    {"The histogram shows shape, centre, spread and outliers; a stem-and-leaf keeps "
                     "the original values.",
                     "For skewed data report median and IQR instead of mean and SD.",
                     "A scatter plot shows association; the correlation coefficient measures only "
                     "the linear part of it (chapter 11)."},
                    {}),
        };
        chapters.push_back(chapter);
    }

    {
        StudyChapter chapter;
        chapter.number = 2;
        chapter.title = "Probability";
        chapter.reference = "Walpole 9e, ch. 2";
        chapter.summary = "The rules that turn an experiment into numbers. Random variables and "
                          "every distribution later in the course rest on these axioms.";
        chapter.objectives = {"apply the addition and multiplication rules",
                              "decide whether two events are independent",
                              "reverse a conditional probability with Bayes' theorem"};
        chapter.sections = {
            section("2.1 Sample space, events and counting",
                    {"The sample space S is the set of all outcomes; an event is a subset of S.",
                     "Addition rule: P(A ∪ B) = P(A) + P(B) − P(A ∩ B).",
                     "Mutually exclusive events have P(A ∩ B) = 0, so the subtraction vanishes.",
                     "Permutations P(n,r) = n!/(n−r)! when order matters; combinations C(n,r) = "
                     "n!/(r!(n−r)!) when it does not."},
                    {formula("P(A ∪ B) = P(A) + P(B) − P(A ∩ B)", "Any two events.", "addition-rule"),
                     formulaOnly("C(n, r) = n! / (r! (n − r)!)", "Unordered selections.", "the calculator has no factorial, so C(n, r) is shown, not solved.")}),
            section("2.2 Conditional probability and independence",
                    {"P(A | B) = P(A ∩ B) / P(B) for P(B) > 0.",
                     "Multiplication rule: P(A ∩ B) = P(A) P(B | A) = P(B) P(A | B).",
                     "A and B are independent when P(A ∩ B) = P(A)P(B), equivalently P(A | B) = P(A).",
                     "Mutually exclusive events with non-zero probability are dependent, never "
                     "independent."},
                    {formula("P(A | B) = P(A ∩ B) / P(B)", "Conditional probability.", "conditional-probability")}),
            section("2.3 Total probability and Bayes' theorem",
                    {"For a partition B₁…B_k: P(A) = Σ P(A | B_i) P(B_i).",
                     "Bayes: P(B_j | A) = P(A | B_j) P(B_j) / P(A); the denominator is the total "
                     "probability of A.",
                     "The posterior is proportional to prior × likelihood, which is how the formula "
                     "is used in practice.",
                     "P(A) must be computed over every branch, not only the branch of interest."},
                    {formula("P(A) = Σ P(A | B_i) P(B_i)", "Law of total probability.", "total-probability"),
                     formula("P(B_j | A) = P(A | B_j) P(B_j) / P(A)", "Bayes' theorem.", "bayes-rule")}),
        };
        chapters.push_back(chapter);
    }

    {
        StudyChapter chapter;
        chapter.number = 3;
        chapter.title = "Random Variables and Probability Distributions";
        chapter.reference = "Walpole 9e, ch. 3";
        chapter.summary = "A random variable maps outcomes to numbers so probability can be written "
                          "as a function. Discrete variables use a mass function, continuous ones a density.";
        chapter.objectives = {"move between pmf/pdf and CDF",
                              "compute interval probabilities",
                              "decide independence from a joint distribution"};
        chapter.sections = {
            section("3.1 Discrete random variables",
                    {"The probability mass function satisfies f(x) = P(X = x) ≥ 0 and Σ f(x) = 1.",
                     "The CDF is F(x) = P(X ≤ x) = Σ_{t ≤ x} f(t); it is non-decreasing and jumps at "
                     "each atom.",
                     "P(a < X ≤ b) = F(b) − F(a)."},
                    {formulaOnly("F(x) = Σ_{t ≤ x} f(t)", "Cumulative distribution of a discrete variable.", "a definition; the Probability Lab accumulates it numerically.")}),
            section("3.2 Continuous random variables",
                    {"The density satisfies f(x) ≥ 0 and ∫ f(x) dx = 1 over the support.",
                     "For a continuous variable P(X = x) = 0 for every x, so P(a < X < b) = P(a ≤ X ≤ b).",
                     "P(a < X < b) = ∫_a^b f(x) dx = F(b) − F(a), and F′(x) = f(x) where f is continuous.",
                     "A density may exceed 1; only areas under it are probabilities."},
                    {formula("P(a < X < b) = F(b) − F(a)", "Interval probability.", "cdf-interval")}),
            section("3.3 Joint, marginal and conditional distributions",
                    {"The joint distribution describes (X, Y) together; marginals are obtained by "
                     "summing or integrating out the other variable.",
                     "X and Y are independent exactly when f(x, y) = f_X(x) f_Y(y) everywhere.",
                     "The conditional density f(y | x) = f(x, y) / f_X(x) is the route to conditional "
                     "means and variances."},
                    {}),
        };
        chapters.push_back(chapter);
    }

    {
        StudyChapter chapter;
        chapter.number = 4;
        chapter.title = "Mathematical Expectation";
        chapter.reference = "Walpole 9e, ch. 4";
        chapter.summary = "Expectation is the probability-weighted average; it produces the mean, "
                          "the variance and the covariance that later chapters estimate from data.";
        chapter.objectives = {"compute E(X), Var(X) and Cov(X, Y)",
                              "apply the algebra of expectation to linear combinations",
                              "use Chebyshev's inequality"};
        chapter.sections = {
            section("4.1 Expectation and its algebra",
                    {"E(X) = Σ x f(x) for discrete variables, ∫ x f(x) dx for continuous ones.",
                     "E(g(X)) = Σ g(x) f(x) or ∫ g(x) f(x) dx — no need for the distribution of g(X).",
                     "Linearity: E(aX + b) = a E(X) + b, whether or not variables in a sum are independent.",
                     "E(XY) = E(X) E(Y) when X and Y are independent; the converse is false."},
                    {}),
            section("4.2 Variance, covariance and correlation",
                    {"Var(X) = E[(X − μ)²] = E(X²) − μ².",
                     "Var(aX + b) = a² Var(X); the standard deviation scales by |a|.",
                     "Cov(X, Y) = E(XY) − E(X) E(Y) and Var(X ± Y) = Var X + Var Y ± 2 Cov(X, Y).",
                     "ρ = Cov(X, Y) / (σ_X σ_Y) lies in [−1, 1]; ρ = 0 rules out linear association only."},
                    {formula("Var(X) = E(X²) − μ²", "Computational form of the variance.", "variance-shift")}),
            section("4.3 Chebyshev and linear combinations",
                    {"Chebyshev: P(|X − μ| ≥ kσ) ≤ 1/k² for k > 1, for any distribution.",
                     "For independent X_i with weights a_i: Var(Σ a_i X_i) = Σ a_i² Var(X_i).",
                     "Consequently E(x̄) = μ and Var(x̄) = σ²/n — the origin of the standard error."},
                    {formula("Var(x̄) = σ² / n", "Variance of a sample mean of independent observations.", "mean-variance")}),
        };
        chapters.push_back(chapter);
    }

    {
        StudyChapter chapter;
        chapter.number = 5;
        chapter.title = "Some Discrete Probability Distributions";
        chapter.reference = "Walpole 9e, ch. 5";
        chapter.summary = "Binomial, hypergeometric, geometric and Poisson models with the conditions "
                          "that justify each, and the mean and variance that follow.";
        chapter.objectives = {"recognise which model fits a described experiment",
                              "compute probabilities for counts",
                              "use mean and variance of each model"};
        chapter.sections = {
            section("5.1 Binomial distribution",
                    {"n independent trials, two outcomes, constant success probability p; X counts successes.",
                     "f(x) = C(n, x) p^x (1 − p)^(n−x) for x = 0…n.",
                     "μ = np and σ² = np(1 − p).",
                     "Independence and a constant p are the conditions that are most often violated."},
                    {formulaOnly("f(x) = C(n, x) p^x (1 − p)^(n−x)", "Binomial pmf.", "needs the binomial coefficient; the Probability Lab computes the mass."),
                     formula("μ = np, σ² = np(1 − p)", "Binomial mean and variance.", "binomial-mean"),
                     formula("σ = √(n p (1 − p))", "Binomial standard deviation.", "binomial-sd")}),
            section("5.2 Hypergeometric, geometric and negative binomial",
                    {"Hypergeometric: sampling without replacement from a finite lot, so trials are dependent.",
                     "Geometric: number of trials until the first success, P(X = x) = (1 − p)^(x−1) p, mean 1/p.",
                     "Negative binomial: number of trials until the r-th success; the geometric case is r = 1.",
                     "The binomial approximates the hypergeometric when the lot is large relative to the sample."},
                    {formulaOnly("f(x) = (1 − p)^(x−1) p", "Geometric pmf, x = 1, 2, …", "a density; the Probability Lab evaluates it at a query point.")}),
            section("5.3 Poisson distribution",
                    {"Models counts of rare events in a fixed interval of time, length or area.",
                     "f(x) = e^(−λ) λ^x / x! for x = 0, 1, 2, …",
                     "μ = σ² = λ; the mean fixes the spread.",
                     "It is the limit of the binomial as n → ∞, p → 0 with np → λ, so it suits large n and small p."},
                    {formulaOnly("f(x) = e^(−λ) λ^x / x!", "Poisson pmf.", "needs x!; the Probability Lab computes the Poisson mass."),
                     formula("μ = σ² = λ", "Poisson mean equals variance.", "poisson-variance")}),
        };
        chapters.push_back(chapter);
    }

    {
        StudyChapter chapter;
        chapter.number = 6;
        chapter.title = "Some Continuous Probability Distributions";
        chapter.reference = "Walpole 9e, ch. 6";
        chapter.summary = "Uniform and normal models, the standard normal table and the normal "
                          "approximation to counts; gamma and exponential cover waiting times.";
        chapter.objectives = {"standardise and read the normal table",
                              "apply the continuity correction",
                              "use the exponential for waiting times"};
        chapter.sections = {
            section("6.1 Uniform distribution",
                    {"f(x) = 1/(b − a) on [a, b]; probabilities are interval lengths divided by (b − a).",
                     "μ = (a + b)/2 and σ² = (b − a)²/12."},
                    {formulaOnly("f(x) = 1/(b − a), a ≤ x ≤ b", "Continuous uniform density.", "a density with no unknown to solve for; the Probability Lab draws it.")}),
            section("6.2 Normal distribution",
                    {"N(μ, σ²) is symmetric about μ; the inflection points sit at μ ± σ.",
                     "Standardise with z = (x − μ)/σ, then use the standard normal CDF Φ(z).",
                     "P(a < X < b) = Φ(z_b) − Φ(z_a); the upper tail is 1 − Φ(z).",
                     "Empirical rule: 68.27 % within 1σ, 95.45 % within 2σ, 99.73 % within 3σ."},
                    {formula("z = (x − μ) / σ", "Standardising an observation.", "standardise"),
                     formulaOnly("P(a < X < b) = Φ(z_b) − Φ(z_a)", "Normal interval probability.", "Φ needs the normal CDF; the Probability Lab computes it.")}),
            section("6.3 Normal approximation to the binomial",
                    {"Use it when np ≥ 5 and n(1 − p) ≥ 5.",
                     "Continuity correction: P(X ≤ k) ≈ Φ((k + 0.5 − np) / √(np(1 − p))).",
                     "Very small or very large p needs a larger n before the approximation is acceptable."},
                    {}),
            section("6.4 Gamma and exponential distributions",
                    {"Exponential: waiting time between Poisson events, f(x) = λ e^(−λ x), mean = SD = 1/λ.",
                     "Memoryless: P(X > s + t | X > s) = P(X > t).",
                     "The gamma distribution generalises the exponential to the r-th event."},
                    {formulaOnly("f(x) = λ e^(−λ x), x ≥ 0", "Exponential density.", "a density with no unknown to solve for; the Probability Lab draws it.")}),
        };
        chapters.push_back(chapter);
    }

    {
        StudyChapter chapter;
        chapter.number = 7;
        chapter.title = "Functions of Random Variables";
        chapter.reference = "Walpole 9e, ch. 7";
        chapter.summary = "How a distribution transforms when the variable is transformed, and the "
                          "moment-generating tools used to prove the central limit theorem.";
        chapter.objectives = {"derive the density of a transformed variable",
                              "use moment-generating functions",
                              "add independent variables"};
        chapter.sections = {
            section("7.1 Transformation technique",
                    {"If y = g(x) is monotone, f_Y(y) = f_X(g⁻¹(y)) · |d/dy g⁻¹(y)|.",
                     "For a non-monotone g, split the range into monotone pieces and add the contributions.",
                     "A linear transform keeps the shape: Y = aX + b gives μ_Y = a μ_X + b and σ_Y² = a² σ_X²."},
                    {formulaOnly("f_Y(y) = f_X(x) |dx/dy|", "Change of variable, monotone case.", "a transformation rule; the derivative is symbolic, so the row is a reference.")}),
            section("7.2 Moment-generating functions",
                    {"M_X(t) = E(e^{tX}); the r-th moment is the r-th derivative at t = 0.",
                     "If the mgf exists near 0 it determines the distribution uniquely.",
                     "Independent sums multiply: M_{X+Y}(t) = M_X(t) M_Y(t); this is the standard proof "
                     "of the central limit theorem."},
                    {}),
        };
        chapters.push_back(chapter);
    }

    {
        StudyChapter chapter;
        chapter.number = 8;
        chapter.title = "Fundamental Sampling Distributions and Data Descriptions";
        chapter.reference = "Walpole 9e, ch. 8";
        chapter.summary = "The distributions of x̄ and s², and the t, χ² and F distributions built "
                          "from them. Every interval and test in chapters 9 and 10 refers to these.";
        chapter.objectives = {"state and use the central limit theorem",
                              "distinguish z, t, χ² and F",
                              "compute the standard error of a mean"};
        chapter.sections = {
            section("8.1 Random samples and statistics",
                    {"A random sample of size n consists of independent, identically distributed observations.",
                     "A statistic is a function of the sample that contains no unknown parameter.",
                     "Its sampling distribution is the distribution over repeated samples, not over the "
                     "population."},
                    {}),
            section("8.2 Sampling distribution of the mean and the CLT",
                    {"E(x̄) = μ and Var(x̄) = σ²/n, so SE(x̄) = σ/√n.",
                     "If the population is normal, x̄ is exactly normal for every n.",
                     "Central limit theorem: for large n, x̄ is approximately N(μ, σ²/n) whatever the "
                     "population shape.",
                     "n ≥ 30 is the usual working rule; heavy tails need more."},
                    {formula("SE(x̄) = σ / √n", "Standard error of the mean.", "standard-error")}),
            section("8.3 The t, χ² and F distributions",
                    {"t = (x̄ − μ)/(s/√n) follows a t distribution with n − 1 degrees of freedom; it is "
                     "heavier-tailed than z and converges to z as n grows.",
                     "(n − 1)s²/σ² ~ χ²(n − 1); this is the basis of variance intervals and tests.",
                     "The ratio of two independent χ²/df terms follows an F distribution, used to compare "
                     "two variances.",
                     "Use t whenever σ is replaced by s and the population is at least approximately normal."},
                    {}),
        };
        chapters.push_back(chapter);
    }

    {
        StudyChapter chapter;
        chapter.number = 9;
        chapter.title = "One- and Two-Sample Estimation Problems";
        chapter.reference = "Walpole 9e, ch. 9";
        chapter.summary = "Point and interval estimation for means, proportions and variances, plus "
                          "the sample-size formulas that make an interval as narrow as required.";
        chapter.objectives = {"build confidence intervals for a mean, a proportion and a variance",
                              "choose z or t correctly",
                              "size a sample for a target margin"};
        chapter.sections = {
            section("9.1 Point estimation",
                    {"An estimator is unbiased when E(θ̂) = θ; its MSE is variance plus squared bias.",
                     "x̄ is unbiased for μ, s² for σ², and p̂ = x/n for p.",
                     "Among unbiased estimators the one with the smaller variance is preferred (efficiency)."},
                    {}),
            section("9.2 Confidence interval for a mean",
                    {"σ known: x̄ ± z_{α/2} · σ/√n.",
                     "σ unknown and the population approximately normal: x̄ ± t_{α/2, n−1} · s/√n.",
                     "The interval is centred on x̄ and its width shrinks like 1/√n.",
                     "Correct reading: 95 % of intervals built this way contain μ. It is not a 95 % "
                     "probability statement about this one interval."},
                    {formula("x̄ ± z_{α/2} σ/√n", "Interval with known σ.", "confidence-interval"),
                     formula("E = z_{α/2} σ/√n", "Margin of error.", "margin-of-error")}),
            section("9.3 Proportions, variances and sample size",
                    {"Large-sample proportion: p̂ ± z_{α/2} √(p̂(1 − p̂)/n).",
                     "Variance: the χ² quantiles enter inverted, so the upper tail gives the lower bound.",
                     "Sample size for a mean: n = (z σ / E)², always rounded up.",
                     "For a proportion without a prior estimate use p = 0.5, the worst case."},
                    {formula("n = (z_{α/2} σ / E)²", "Sample size for a target margin.", "sample-size")}),
            section("9.4 Two samples and paired data",
                    {"Difference of means with known σ: (x̄₁ − x̄₂) ± z √(σ₁²/n₁ + σ₂²/n₂).",
                     "Pooled t when σ₁ = σ₂ is plausible: s_p² = ((n₁−1)s₁² + (n₂−1)s₂²)/(n₁+n₂−2).",
                     "Welch's t is the default when the variances differ.",
                     "Paired data: analyse the differences d = x₁ − x₂ with a one-sample t, never the two "
                     "columns separately."},
                    {}),
        };
        chapters.push_back(chapter);
    }

    {
        StudyChapter chapter;
        chapter.number = 10;
        chapter.title = "One- and Two-Sample Tests of Hypotheses";
        chapter.reference = "Walpole 9e, ch. 10";
        chapter.summary = "Formal decisions about a parameter: the five steps, the two error types, "
                          "and the z and t tests that mirror the intervals of chapter 9.";
        chapter.objectives = {"set up H0, H1 and the correct tail",
                              "explain type I and type II errors and power",
                              "run one-sample and two-sample z/t tests"};
        chapter.sections = {
            section("10.1 Setting up a test",
                    {"Five steps: state H0 and H1, choose α, pick the test statistic, define the critical "
                     "region, decide and interpret.",
                     "The direction of H1 fixes the tail: ≠ two-tailed, < left-tailed, > right-tailed.",
                     "Type I error: rejecting a true H0, probability α. Type II error: failing to reject a "
                     "false H0, probability β.",
                     "Power = 1 − β; it increases with the effect size, n and α, and decreases with σ.",
                     "α is chosen before the data are seen; the p-value is not a substitute for it."},
                    {}),
            section("10.2 One-sample tests",
                    {"z test with known σ: z = (x̄ − μ₀)/(σ/√n).",
                     "t test with unknown σ: t = (x̄ − μ₀)/(s/√n), df = n − 1.",
                     "The p-value is the probability, under H0, of a statistic at least as extreme as the "
                     "one observed.",
                     "p ≤ α ⇔ the statistic lies in the rejection region ⇔ μ₀ lies outside the "
                     "100(1 − α) % interval."},
                    {formula("z = (x̄ − μ₀) / (σ/√n)", "One-sample Z statistic.", "z-statistic"),
                     formula("t = (x̄ − μ₀) / (s/√n)", "One-sample t statistic.", "t-statistic")}),
            section("10.3 Two samples, proportions and effect size",
                    {"Two-sample t compares two means; pooled when variances match, Welch otherwise.",
                     "Paired t runs on the differences with n − 1 df.",
                     "Proportions under H0 pool: z = (p̂₁ − p̂₂)/√(p̂(1 − p̂)(1/n₁ + 1/n₂)).",
                     "Report the estimate, its interval and the p-value together; statistical significance "
                     "is not effect size (Cohen's d)."},
                    {formula("d = (x̄ − μ₀) / s", "Cohen's d for a one-sample test.", "cohens-d")}),
        };
        chapters.push_back(chapter);
    }

    {
        StudyChapter chapter;
        chapter.number = 11;
        chapter.title = "Simple Linear Regression and Correlation";
        chapter.reference = "Walpole 9e, ch. 11";
        chapter.summary = "Fitting a straight line by least squares and measuring how much of the "
                          "variation it explains.";
        chapter.objectives = {"fit and interpret a least-squares line",
                              "read r and r² correctly",
                              "test the slope"};
        chapter.sections = {
            section("11.1 Least squares",
                    {"Model: y = β₀ + β₁x + ε with independent errors of mean 0 and constant variance.",
                     "Estimates: b₁ = S_xy/S_xx and b₀ = ȳ − b₁x̄; the line passes through (x̄, ȳ).",
                     "Residuals are e = y − ŷ; the fitted value is ŷ = b₀ + b₁x.",
                     "Least squares minimises the sum of squared residuals; a curved pattern in the "
                     "residuals means the model is wrong."},
                    {formula("b₁ = S_xy / S_xx,  b₀ = ȳ − b₁ x̄", "Least-squares estimates.", "least-squares")}),
            section("11.2 Correlation and fit",
                    {"r = S_xy/√(S_xx S_yy) lies in [−1, 1]; r² is the fraction of the variation in y "
                     "explained by the line.",
                     "Correlation measures linear association and says nothing about causation.",
                     "Test H0: ρ = 0 with t = r√(n − 2)/√(1 − r²), df = n − 2.",
                     "Predicting outside the observed x range is extrapolation and should be labelled as such."},
                    {formula("r = S_xy / √(S_xx S_yy)", "Sample correlation coefficient.", "correlation-coefficient")}),
        };
        chapters.push_back(chapter);
    }

    return chapters;
}

std::vector<const StudyChapter*> searchChapters(const std::vector<StudyChapter>& chapters,
                                                const std::string& query) {
    std::vector<const StudyChapter*> matches;
    const std::string needle = lowered(query);
    for (const StudyChapter& chapter : chapters) {
        if (needle.empty()) {
            matches.push_back(&chapter);
            continue;
        }
        bool hit = contains(chapter.title, needle) || contains(chapter.summary, needle) ||
                   contains(chapter.reference, needle);
        for (const std::string& objective : chapter.objectives) {
            hit = hit || contains(objective, needle);
        }
        for (const StudySection& section : chapter.sections) {
            hit = hit || contains(section.title, needle);
            for (const std::string& point : section.points) {
                hit = hit || contains(point, needle);
            }
            for (const StudyFormula& formula : section.formulas) {
                hit = hit || contains(formula.display, needle) || contains(formula.condition, needle);
            }
        }
        if (hit) {
            matches.push_back(&chapter);
        }
    }
    return matches;
}

const StudyChapter* findChapter(const std::vector<StudyChapter>& chapters, int number) {
    const auto found = std::find_if(chapters.begin(), chapters.end(),
                                    [number](const StudyChapter& chapter) {
                                        return chapter.number == number;
                                    });
    return found == chapters.end() ? nullptr : &*found;
}

std::vector<StudyFormula> chapterFormulas(const StudyChapter& chapter) {
    std::vector<StudyFormula> formulas;
    for (const StudySection& section : chapter.sections) {
        for (const StudyFormula& formula : section.formulas) {
            formulas.push_back(formula);
        }
    }
    return formulas;
}

std::string chapterHeading(const StudyChapter& chapter) {
    return "Chapter " + std::to_string(chapter.number) + " - " + chapter.title;
}

} // namespace sigmos
