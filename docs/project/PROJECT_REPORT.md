# Is the Game Fair? A Monte Carlo Study of a One-Die Wager

**Course:** Math 105 — Statistics & Probability
**Project type:** Probability game design and Monte Carlo simulation
**Presentation plan:** 15 minutes plus a separate 5-minute discussion
**Team:** Use the confirmed group roster and assigned roles in the submitted deck.

> This report documents a reproducible classroom simulation. The outcomes are synthetic, generated from the stated rules; they are not observations from a casino or a physical die.

## Abstract

This project designs a simple one-die wager and uses exact probability and a seeded Monte Carlo simulation to investigate the player's expected net return. A player stakes one unit, receives a net profit of four units if a fair six-sided die shows six, and otherwise loses the one-unit stake. Exact enumeration gives an expected return of \(-1/6=-0.166667\) units per round. A Python simulation of 100,000 rounds (seed 20261230) produces a mean of \(-0.171150\) units. A pre-specified left-tailed one-sample t-test against a zero expected return gives \(t=-29.1078\), \(df=99{,}999\), and \(p=8.564\times10^{-186}\). The 95% two-sided confidence interval for the mean is \([-0.182674,-0.159626]\). The simulated sampling distributions of block means become less skewed as block size increases, consistent with the Central Limit Theorem. The result demonstrates how a modest house edge can become statistically detectable with a very large number of trials; it does not establish that a real-world die or game is fair.

## 1. Research question

**Primary question:** Under the stated one-die game rules, is the player's expected net profit per round less than zero?

Let \(X\) be the player's net profit for one round. The hypotheses are:

\[
H_0: \mu=0 \qquad\text{versus}\qquad H_1: \mu<0,
\]

where \(\mu=E[X]\). We use significance level \(\alpha=0.05\). This is a **left-tailed** test, selected before examining the simulation results because the question is specifically whether the game has a negative expected return for the player.

A secondary question is whether the distribution of averages becomes more nearly normal as the number of rounds averaged together increases.

## 2. Game rules and exact probability model

Each round costs one unit to play. The outcomes below are defined as **net profit**, after accounting for the stake:

| Die result | Probability | Player net profit \(X\) |
|---|---:|---:|
| Six | \(1/6\) | \(+4\) units |
| One through five | \(5/6\) | \(-1\) unit |

The probability of a win is \(1/6\); the probability of a loss is \(5/6\). The game is deliberately designed with a house edge. A fair payout under these net-profit conventions would be \(+5\) units on a six and \(-1\) otherwise, because \((1/6)(5)+(5/6)(-1)=0\). If “win four” is interpreted as a gross payout that includes the stake, the net-profit rule must be changed before using this analysis; all calculations in this project use **+4 net profit** on a six.

### Exact expectation

\[
E[X]=\sum_x xP(X=x)=4\left(\frac16\right)+(-1)\left(\frac56\right)
=\frac{4-5}{6}=-\frac16=-0.166667.
\]

Thus the theoretical average loss is \(1/6\) unit per round, or about **166.67 units per 1,000 rounds**. This is a long-run expected value, not a promise about the result of any short run.

### Exact variance and standard deviation

\[
E[X^2]=16\left(\frac16\right)+1\left(\frac56\right)=3.5,
\]
\[
\operatorname{Var}(X)=E[X^2]-E[X]^2=3.5-\left(-\frac16\right)^2
=\frac{125}{36}=3.472222,
\]
\[
\sigma=\sqrt{\operatorname{Var}(X)}=1.863390.
\]

The standard deviation is much larger than the average loss in a single round. That variability explains why short sequences can have a positive total even when the expected return is negative.

## 3. Methodology and reproducibility

### Simulation design

- **Model:** one independent, equally likely six-sided die result per round.
- **Trial count:** 100,000 rounds for the main analysis.
- **Random seed:** 20261230, fixed so that the results can be reproduced exactly with the same Python implementation.
- **Outcome coding:** `net_profit = 4` for a six; `net_profit = -1` for any other face. The CSV also records the round number and a `win` indicator.
- **Analysis:** exact expected value and standard deviation; simulated mean and sample standard deviation; a left-tailed one-sample t-test; a two-sided 95% confidence interval; win-rate interval; and block-mean comparisons for the CLT illustration.
- **Software:** Python 3 standard library (`random`, `statistics`, `math`, `csv`) and the Sigmos workbench for optional import/verification of the sample CSV.

### Re-run the analysis

From the repository root:

```bash
python3 docs/project/simulate.py
```

The default command simulates 100,000 rounds and prints the exact and simulated results. To write the same 100,000 trial records to a chosen CSV file:

```bash
python3 docs/project/simulate.py --csv-output /tmp/one-die-game-100000.csv
```

The command-line `--rounds N` option supports a reproducible smaller run (minimum 1,000 rounds):

```bash
python3 docs/project/simulate.py --rounds 1000 --csv-output /tmp/one-die-game-1000.csv
```

A 1,000-row synthetic example for testing the application's CSV import is committed at [`data/synthetic_one_die_game_1000.csv`](data/synthetic_one_die_game_1000.csv). It uses the same seed and outcome rules as the first 1,000 trials of the main run. In Sigmos, import the file on the Hypothesis page and select `net_profit` if needed. The columns `round` and `win` are also numeric; `net_profit` is deliberately first so it is the default numeric column in the current importer.

### Statistical calculations

For the simulated observations \(X_1,\ldots,X_n\), the sample mean, sample standard deviation, and standard error are:

\[
\bar{x}=\frac{1}{n}\sum_{i=1}^n X_i,\qquad
s=\sqrt{\frac{\sum_{i=1}^n(X_i-\bar{x})^2}{n-1}},\qquad
SE=\frac{s}{\sqrt{n}}.
\]

The test statistic under \(H_0:\mu=0\) is:

\[
t=\frac{\bar{x}-0}{s/\sqrt n},\qquad df=n-1.
\]

For the pre-specified left-tailed alternative, the p-value is \(P(T_{df}\le t_{obs})\). We reject \(H_0\) at \(\alpha=0.05\) when this p-value is below 0.05. The confidence interval reported alongside this test is the conventional **two-sided** 95% interval \(\bar{x}\pm t_{0.975,df}SE\); its two-sided form is not a change to the one-sided research hypothesis.

## 4. Results

### Exact model versus simulation

| Quantity | Exact model | 100,000-round simulation |
|---|---:|---:|
| Mean net profit per round | -0.166667 | -0.171150 |
| Standard deviation | 1.863390 | 1.859380 (sample \(s\)) |
| Win probability / observed win rate | 0.166667 | 0.165770 |

The sample mean is about 0.00448 units below the exact mean. A difference of this size is plausible sampling variation; the simulation is an estimate, while exact enumeration gives the model's true expectation.

### Test and interval

| Statistic | Result |
|---|---:|
| \(n\) | 100,000 |
| \(\bar{x}\) | -0.171150 |
| \(s\) | 1.859380 |
| \(SE\) | 0.005880 |
| \(t\) | -29.1078 |
| Degrees of freedom | 99,999 |
| Left-tailed p-value | \(8.564\times10^{-186}\) |
| Two-sided 95% CI for \(\mu\) | [-0.182674, -0.159626] |
| Cohen's \(d=(\bar{x}-0)/s\) | -0.0920 |

Since \(p<0.05\), reject \(H_0\) for this simulated sample. The evidence is consistent with a negative expected player return under these game rules. The p-value is not the probability that the null hypothesis is true.

The 95% normal-approximation interval for the simulated win probability is [0.163465, 0.168075], which contains the theoretical probability \(1/6=0.166667\). This gives a second check that the simulated win frequency is consistent with the model.

### Central Limit Theorem illustration

The program partitions the seeded outcomes into non-overlapping blocks and calculates one mean per block. The observed skewness and standard deviation of those means are:

| Rounds per block \(k\) | Skewness of block means | Observed SD of block means | Theoretical \(\sigma/\sqrt{k}\) |
|---:|---:|---:|---:|
| 10 | 0.6880 | 0.6067 | 0.5893 |
| 30 | 0.3211 | 0.3422 | 0.3402 |
| 100 | 0.1588 | 0.1892 | 0.1863 |

The skewness gets closer to zero and the observed standard deviation of the means is close to \(\sigma/\sqrt{k}\) as \(k\) increases. This is a numerical illustration, not a proof of the Central Limit Theorem.

## 5. Discussion and conclusion

The game is **not fair to the player under the stated rules**: its exact expected net profit is negative. The Monte Carlo estimate is close to the exact value, and the left-tailed test rejects a zero mean for the simulated outcomes. With 100,000 rounds, even a modest average loss is statistically easy to detect. The standardized effect size is small (\(|d|\approx0.092\)), so statistical significance should not be confused with a large per-round effect.

With 95% confidence, the simulation-based interval places the mean net profit between about -0.183 and -0.160 units per round. The expected loss of 166.67 units over 1,000 rounds is an average across repeated play; actual short-run results vary substantially.

An approximate planning calculation for a 95% confidence-interval half-width of 0.05 units is:

\[
n\approx\left(\frac{1.96\sigma}{0.05}\right)^2
=\left(\frac{1.96(1.863390)}{0.05}\right)^2\approx5{,}336.
\]

This is a precision calculation under a normal approximation, not a formal power analysis. It means roughly 5,336 rounds are needed to target that margin of error for the mean, using the theoretical standard deviation.

### Limitations

1. The outcomes are generated from the assumed fair-die model. They do not test whether a physical die is balanced, whether a casino follows the rules, or whether a player has a real-world advantage.
2. A fixed pseudorandom seed makes the run reproducible but does not represent a new independent experiment each time the same seed is used.
3. The game has only two net-profit outcomes and one payout schedule. Conclusions should not be generalized to other games.
4. The 95% win-rate interval uses a normal approximation. Exact or Wilson intervals can be used if a more accurate binomial interval is required.
5. The t-test and CLT display are educational demonstrations. Exact enumeration already establishes the expected value for this simple game.

## 6. Project roles and presentation plan

The group has confirmed its members and task delegation. In the final deck, ensure each member's name is attached to both (a) a core analytical/research contribution and (b) slides they actively present. The editable deck uses role labels where personal names have not been supplied to this repository; replace those labels with the group's confirmed names before Moodle submission.

The nine-slide presentation outline and timings are in [`SLIDES.md`](SLIDES.md); the editable PowerPoint is [`Math105_Monte_Carlo_Project.pptx`](Math105_Monte_Carlo_Project.pptx). Planned speaking time totals 15 minutes. Reserve the separate five minutes for Q&A.

## References

- Montgomery, D. C., & Runger, G. C. (2013). *Applied statistics and probability for engineers* (6th ed.). John Wiley & Sons. (Probability models, sampling distributions, inference, and simulation.)
- Walpole, R. E., Myers, R. H., Myers, S. L., & Ye, K. (2012). *Probability & statistics for engineers & scientists* (9th ed.). Pearson. (Expected value, variance, the Central Limit Theorem, estimation, and hypothesis tests.)
- Python Software Foundation. (n.d.). *random — Generate pseudo-random numbers*. Python 3 documentation. https://docs.python.org/3/library/random.html
- Sigmos. (2026). *Sigmos: Math 105 probability & statistics workbench* (Version 0.4.0) [Computer software]. https://github.com/movdy2/Sigmos

**Data note:** No external dataset is used. All round-level observations are synthetic data generated by `docs/project/simulate.py`, with the stated rules and seed. Cite the script and seed when reproducing its results.
