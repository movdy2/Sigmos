# Formulas and methodology — Sigmos (Math 105 lab 04)

**The generated solver/revision sheet is `docs/CHEAT_SHEET.md`.** It is produced by
`sigmos_cli --formula-sheet` from the same catalogue as the GUI. It does not claim completeness
against lecture notes that have not yet been supplied. This note explains the underlying methods.

This note collects the equations the workbench applies, the assumptions behind them, and the
worked values for the shipped dataset. It is written to drop into the methodology and results
slides.

## How to use this note

| If you need… | Go to |
| --- | --- |
| The app's layout, buttons and shortcuts | [User guide](USER_GUIDE.md) |
| A printable list of formulas with their variable names | [Generated sheet](CHEAT_SHEET.md) — the same document **Help → Formula sheet** shows |
| Which chapter introduces a formula | [What the Study Hub covers](STUDY_HUB.md) and `sigmos_cli --chapter <n>` |
| The numerical methods and their accuracy | [Numerical accuracy](#numerical-accuracy) and [Architecture](ARCHITECTURE.md#numerics) |
| What to state in a report | [Assumptions to state in the report](#assumptions-to-state-in-the-report) |
| The books behind the chapter numbering | [Bibliography](#bibliography) — also the authority for `tools/check_citations.lua` |
| The rest of the project's documentation | [Documentation index](README.md) |

Chapter references in the app resolve to the first book below. Formula IDs in the catalogue are
stable; section headings here are written so a lecture note can be placed beside a chapter without
guesswork.

## Notation

| Symbol | Meaning |
|---|---|
| `n` | sample size (number of observations) |
| `x̄` | sample mean |
| `μ0` | null hypothesis mean |
| `σ` | known population standard deviation (Z-test) |
| `s` | sample standard deviation (t-test), denominator `n − 1` |
| `SE` | standard error of the mean |
| `α` | significance level |
| `df` | degrees of freedom, `n − 1` |
| `z_p`, `t_p,df` | standard normal / Student-t quantile at cumulative probability `p` |

## Hypotheses and test statistic

Two-tailed:

```
H0 : μ = μ0        H1 : μ ≠ μ0
```

Left-/right-tailed: `H1 : μ < μ0` / `H1 : μ > μ0`.

```
SE = σ / √n          (Z-test, σ known)
SE = s / √n          (t-test, s estimated from the sample)

z = (x̄ − μ0) / SE    ~ N(0, 1)
t = (x̄ − μ0) / SE    ~ t(df),  df = n − 1
```

The t-test is the default when `s` comes from the data (the CSV path); the Z-test is used when σ
is genuinely known before sampling.

## p-value

For an observed statistic `T`:

```
two-tailed   p = 2 · min(F(T), 1 − F(T))
right-tailed p = 1 − F(T)
left-tailed  p = F(T)
```

`F` is the CDF of the reference distribution (normal, or Student t with `n − 1` df).

## Critical values and decision

With the tail split `α* = α/2` (two-tailed) or `α* = α` (one-tailed):

```
c = z_{1−α*}   or   c = t_{1−α*, df}
```

Reject `H0` when `p < α` — equivalently when `|T| > c` (two-tailed), `T > c` (right) or
`T < −c` (left). The match between the two rules is asserted in the tests through the region
masses.

## Confidence interval

Two-sided interval at the chosen confidence level:

```
CI = x̄ ± q(1 − (1 − confidence)/2) · SE
MOE = q(1 − (1 − confidence)/2) · SE
```

For a Z-test `q` is the normal quantile; for a t-test it is the Student-t quantile with `n − 1` df.
The interval is reported independently of the tail choice, so the readout always gives a
two-sided estimate alongside a one- or two-tailed p-value.

## Effect size

Cohen's d for a one-sample test:

```
d = (x̄ − μ0) / s
```

Reported with the conventional labels: `|d| < 0.2` negligible, `< 0.5` small, `< 0.8` medium,
otherwise large. The label describes magnitude only — it is not a substitute for the decision.

## Input validation

| Field | Accepted |
|---|---|
| `n` | finite, whole, `≥ 1`; `≥ 2` for a t-test |
| `x̄`, `μ0` | finite |
| `σ`, `s` | finite, `> 0` (SE would be 0 or undefined otherwise) |
| confidence | `0 < confidence < 1` |
| α | `0 < α < 1` |

The same checks run in the core, so the CLI and the GUI reject exactly the same inputs.

## Worked example — `data/lab04_scores.csv`

36 exam scores, `score` column, tested against `μ0 = 78`, `α = 0.05`, 95 % confidence,
two-tailed t-test.

```
n  = 36
x̄  = 82.4167
s  = 9.6522
SE = 9.6522 / √36 = 1.6087
df = 35

t  = (82.4167 − 78) / 1.6087 = 2.7455
t_{0.975, 35} = 2.0301

p  = 0.0095   (< 0.05  → reject H0)
CI = 82.4167 ± 2.0301 · 1.6087 = [79.1508, 85.6825]
MOE = 3.2658
d  = 4.4167 / 9.6522 = 0.46   (small-to-medium magnitude)
```

Right-tailed version: `p = 0.0047`, critical `+1.6896`, same CI. The Z-test variant with
`σ = 9.65` yields `z = 2.7463`, `p = 0.0060`.

## Probability Lab

| Distribution | Density / mass | Mean | Variance |
|---|---|---|---|
| Normal `N(μ, σ²)` | `f(x) = 1/(σ√(2π)) · exp(−(x−μ)²/(2σ²))` | `μ` | `σ²` |
| Binomial `B(n, p)` | `P(X = k) = C(n,k) pᵏ (1−p)ⁿ⁻ᵏ` | `np` | `np(1−p)` |
| Poisson `P(λ)` | `P(X = k) = e^(−λ) λᵏ / k!` | `λ` | `λ` |
| Exponential `Exp(λ)` | `f(x) = λ e^(−λx)`, `x ≥ 0` | `1/λ` | `1/λ²` |
| Uniform `U(a, b)` | `f(x) = 1/(b − a)`, `a ≤ x ≤ b` | `(a + b)/2` | `(b − a)²/12` |
| Gamma `Γ(α, β)` | `f(x) = βᵅ xᵅ⁻¹ e^(−βx) / Γ(α)`, `x > 0` | `α/β` | `α/β²` |
| Student t `t(ν)` | `f(t) = Γ((ν+1)/2) / (√(νπ) Γ(ν/2)) · (1 + t²/ν)^(−(ν+1)/2)` | `0`, `ν > 1` | `ν/(ν − 2)`, `ν > 2` |
| Chi-square `χ²(ν)` | `f(x) = x^(ν/2 − 1) e^(−x/2) / (2^(ν/2) Γ(ν/2))`, `x > 0` | `ν` | `2ν` |
| F `F(ν₁, ν₂)` | `f(x) = Γ((ν₁+ν₂)/2)/ (Γ(ν₁/2)Γ(ν₂/2)) · (ν₁/ν₂)^(ν₁/2) x^(ν₁/2 − 1) (1 + ν₁x/ν₂)^(−(ν₁+ν₂)/2)` | `ν₂/(ν₂ − 2)`, `ν₂ > 2` | `2ν₂²(ν₁ + ν₂ − 2) / (ν₁(ν₂ − 2)²(ν₂ − 4))`, `ν₂ > 4` |

Accumulated probabilities: `P(X ≤ x)` from the CDF; `P(X > x) = 1 − P(X ≤ x)`;
`P(X < k) = P(X ≤ k) − P(X = k)` for the discrete kinds (for a continuous kind `<` and `≤` agree).

**Central Limit Theorem panel.** Draw `m` samples of size `n` from the chosen distribution; the
sample means have `E[x̄] = μ` and `SD[x̄] = σ/√n`. Sigmos uses a deterministic xorshift64* RNG with
Box–Muller normals, Bernoulli sums for the binomial, Knuth's method for the Poisson and inverse
transform (bisection on the CDF) for the continuous kinds, so the panel and
`tests/test_distributions.cpp` see the same draws for the same seed.

## Sampling distributions (chapter 8)

| Row of the table | Formula | Reads |
|---|---|---|
| t | `t_{α/2, ν}` from the t distribution | a mean with an estimated σ at small `n` |
| z | `z_{α/2} = 1.95996...` at 95 % | the limit the t row approaches |
| chi-square | `χ²_{α, ν}` from the χ² distribution, `ν = n − 1` | a variance or a goodness of fit |
| F | `F_{α}(ν₁, ν₂)` from the F distribution | a ratio of two variances |

`sigmos_cli --tables --rows 4` prints `t(0.975) = 12.7062, 4.3027, 3.1824, 2.7764` beside
`z = 1.9600` and `χ²(0.95) = 3.8415, 5.9915, 7.8147, 9.4877` with `F(0.95, ν, 6)`.

## Estimation (chapter 9)

| Quantity | Formula | Notes |
|---|---|---|
| Mean interval | `x̄ ± t_{α/2, n−1} · s/√n` (or `z` when σ is known) | one-sided: `x̄ + t_α s/√n` for a lower bound |
| Proportion interval | `p̂ ± z_{α/2} √(p̂(1 − p̂)/n)` | large sample; `p̂ = k/n` |
| Size for a mean | `n = (z σ / e)²` rounded up | `e` is the target margin |
| Size for a proportion | `n = z² p(1 − p) / e²` rounded up | `p = 1/2` is the conservative choice |

Worked values (`--proportion 45 --trials 120`): `p̂ = 0.3750`, `SE = 0.0442`, `z = 1.9600`,
`MOE = 0.0866`, interval `[0.2884, 0.4616]`; the one-sided lower bound at 95 % is `0.3023`.
`--size proportion --prop 0.3 --margin 0.04` gives `504.19` before rounding, so `n = 505`.

**LaTeX writer.** `Latex::fromPlainMath` maps `σ`, `μ`, `α`, `√`, `≤`, `±`, `·`, `²`, subscripts and
combining macrons (`x̄` → `\bar{x}`) to LaTeX; `Latex::toPlainText` maps the report back to readable
text so the printed session never depends on a TeX installation.

## The solver sheet

`sigmos::formulaSheet()` carries 22 textbook-linked entries and `referenceFormulas()` carries six
revision-only entries; `allFormulas()` combines all 28 for the solver and generated document.
Each entry names the symbols it holds, the forms it can solve for, and a one-line note.
`test_formulas` exercises every form in both sets and checks numerical examples; it also rejects
drift between the generated document and `docs/CHEAT_SHEET.md`.

A revision-only entry is still solvable. It is distinct from a chapter's display-only REFERENCE
row, which explicitly records why it cannot be evaluated by the solver.

| Chapter | Entries |
|---|---|
| Descriptive | sample mean, sample variance (reference), coefficient of variation, Cohen's d |
| Probability | addition rule, conditional probability, total probability, Bayes' rule, CDF interval, variance from the second moment, the mass and density functions (reference) |
| Inference | standard error, Z and t statistics, margin of error, confidence interval, sample size, variance of the mean |
| Regression | least-squares line, correlation coefficient |

A *reference* row has no unknown to solve for — a definition, a density, or a rule the calculator
cannot evaluate (a factorial, a normal CDF, a symbolic derivative). The chapter row prints the
reason beside a REFERENCE chip, and `StudyFormula::displayOnly` carries it into the database.

## Numerical accuracy

| Quantity | Method | Checked against |
|---|---|---|
| `Φ(z)` | `std::erfc` | Φ(1.96) = 0.9750021048517795 |
| `z_p` | bisection on Φ | z₀.₉₇₅ = 1.959963984540054 |
| `F_t(t, df)` | regularised incomplete beta | t₀.₉₇₅,₁₀ = 2.228138852, t₀.₉₇₅,₉ = 2.262157163 |
| p-values | CDF + symmetry | t = 2.7455, df = 35 → p = 0.009473, independent Simpson integration |

Tolerances are `1e-9`–`1e-12` in `tests/test_statistics.cpp`; the chart test asserts that the
shaded p-value regions sum to the reported p and the rejection regions to α to `1e-9`.

## Assumptions to state in the report

- Observations are independent and the score sample is representative.
- The t-test assumes approximate normality of the sampling mean; `n = 36` makes the CLT a
  reasonable justification, and the t distribution also covers the extra uncertainty in `s`.
- The Z-test is only valid when σ is known from the population, not estimated from the same
  sample.
- Scores are treated as a continuous measurement on the exam scale.

## Bibliography

The sheet follows the course textbooks; chapter numbers in `src/core/StudyContent` and the notes
below use the first of them.

* Walpole, R. E., Myers, R. H., Myers, S. L. & Ye, K. *Probability & Statistics for Engineers &
  Scientists*, 9th ed., Pearson/Prentice Hall, 2012. Chapter 9 (estimation) and chapter 10
  (hypothesis tests) carry the standard error, the statistic, the interval and the sample size
  formulas.
* Montgomery, D. C. & Runger, G. C. *Applied Statistics and Probability for Engineers*, 6th ed.,
  Wiley, 2013, ISBN-13 978-1118539712. Used for the same ordering and for the effect-size and
  coefficient-of-variation conventions.

Symbols follow the books: `x̄` sample mean, `s` sample standard deviation, `σ` population standard
deviation, `μ₀` null mean, `α` significance level, `n` sample size, `d` Cohen's effect size.
