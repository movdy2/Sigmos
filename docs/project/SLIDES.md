# MATH 105 project — slide script (English, 15 minutes)

Topic: **Monte Carlo Simulation** — *Is the game fair?* The numbers below come from
`docs/project/simulate.py` (seed 20261230, 100,000 rounds); every one of them can be reproduced with
`python3 docs/project/simulate.py` and cross-checked in Sigmos by pasting `n`, `x̄`, `s` into the
one-sample t page.

**The game.** Stake 1, roll a fair die, win 4 if it shows six, otherwise lose the stake.

| Slide | Contents (numbers to say out loud) | Time | Speaker |
| --- | --- | --- | --- |
| 1 · Title | *Is the game fair? A Monte Carlo test of a one-die wager.* Team names. | 0:30 | Leader |
| 2 · Delegation | Table of 7: each row = analytical task + slides that member presents. | 0:45 | Leader |
| 3 · Research question | H₀: μ = 0 (expected net profit per round); H₁: μ < 0; α = 0.05. One sentence: *can 100,000 simulated rounds prove the house edge, and how small an edge can they detect?* | 1:00 | A |
| 4 · Background | Expectation and variance of a discrete random variable; the CLT; what a one-sample t test assumes. Cited: Walpole 9e ch. 4 and 8. | 2:00 | B |
| 5 · Methodology | Exact enumeration of the six die faces → E[X] = **−0.166667**, SD = **1.863390**. Then 100,000 rounds with the documented seed. Reproduce with `python3 docs/project/simulate.py`; optionally export the per-round data with `python3 docs/project/simulate.py --csv-output rounds.csv`. Engine: Sigmos 0.4.0; enter the CSV in its Hypothesis page to verify the sample summary. | 2:00 | C |
| 6 · Results | x̄ = **−0.171150**, s = **1.859380**, SE = **0.005880**, t = **−29.11**, df = 99,999, p = **1.7×10⁻¹⁸⁵**, 95 % CI **[−0.1827, −0.1596]**, Cohen's d = **−0.092**. Win rate **0.165770**, CI **[0.1635, 0.1681]** — the die's 1/6 = 0.166667 sits inside it. | 3:30 | C, D |
| 7 · CLT check | Skewness of one round = **1.80**. Skewness of the mean: n = 10 → **0.69**, n = 30 → **0.32**, n = 100 → **0.16**; SD of the mean 0.6067 / 0.3422 / 0.1892 against theory 0.5893 / 0.3402 / 0.1863. The t test was legitimate at n = 100,000. | 2:00 | E |
| 8 · Discussion | Statistical ≠ practical: p is astronomically small while d = 0.09 is a *small* effect — with 100,000 rounds you can detect an edge too small to matter. The house keeps **166.67 per 1,000 rounds**. Detecting a 0.05 margin would need n = **5,336**. Limitations: one die, one payout table, no player skill. | 2:00 | F |
| 9 · References | Walpole, Myers, Myers & Ye (2012), *Probability & Statistics for Engineers & Scientists*, 9th ed. · Montgomery & Runger (2013), 6th ed. · Sigmos 0.4.0, github.com/movdy2/Sigmos (software) · simulation script, seed 20261230. | 1:15 | Leader |

Total presentation time: 15:00. Keep the five-minute Q&A separate; replace Leader/A–F with the actual group members' names before presenting.

## Slide 2 — delegation table (the rule the instructor grades)

| Member | Analytical work | Presents |
| --- | --- | --- |
| Leader (1) | Research question, cross-check of every number by hand, references | 1, 2, 9 |
| A (2) | Hypothesis design: H₀/H₁, α, one- versus two-tailed | 3 |
| B (3) | Theory: expectation, variance, CLT conditions from the textbook | 4 |
| C (4) | Simulation: game design, seed, CSV export, reproducibility | 5, 6 (first half) |
| D (5) | Test and interval: t, SE, p-value, Cohen's d, win-rate interval | 6 (second half) |
| E (6) | CLT experiment: sampling distributions at n = 10/30/100 | 7 |
| F (7) | Limitations, sample-size calculation, practical significance | 8 |

## Anticipated questions (5-minute discussion)

1. *Why 100,000 and not 1,000?* — The standard error falls as 1/√n: at n = 1,000 it is 0.059, wide
   enough to hide a 0.05 edge; slide 8 gives the exact size for a 0.05 margin.
2. *Is a t test valid for a game with two outcomes?* — The statistic is a mean of many rounds; slide 7
   shows the sampling distribution becoming normal.
3. *Doesn't a computer simulation just reproduce your own assumption?* — The seed and the code are
   published; the test compares the simulation against μ = 0, not against its own expectation.
4. *What would make the game fair?* — A win of 5 instead of 4: (5)(1/6) − (5/6) = 0.
5. *Why publish the code?* — Reproducibility: anyone reruns the seed and gets these digits.
