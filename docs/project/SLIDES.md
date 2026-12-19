# Presentation outline and speaker notes

**Title:** *Is this one-die game fair? A Monte Carlo investigation of a one-die wager*
**Target:** 15 minutes speaking + a separate 5-minute Q&A.
**Core question:** Under the stated rules, is the player's expected net profit per round below zero?
**Hypotheses:** \(H_0:\mu=0\), \(H_1:\mu<0\), \(\alpha=0.05\). The test is left-tailed.
**Reproducible output:** `python3 docs/project/simulate.py` (seed 20261230; 100,000 rounds).

The editable PowerPoint is [`Math105_Monte_Carlo_Project.pptx`](Math105_Monte_Carlo_Project.pptx). Its generator is [`build_deck.py`](build_deck.py). The role labels in the editable deck must be mapped to the team's confirmed names; no student names were supplied in this repository.

| Slide | Required section | Main content | Speaker / time |
|---:|---|---|---|
| 1 | Title | Project title and confirmed team roster | Leader · 0:30 |
| 2 | Delegation | Every member's core analysis/research task and speaking slides | Leader · 0:45 |
| 3 | Research question | Testable question, hypotheses, alpha, direction of test | Member A · 1:00 |
| 4 | Background information | Game model, expected value, variance and standard deviation | Member B · 1:45 |
| 5 | Methodology | Seeded simulation, tools, equations and reproducibility | Member C · 2:00 |
| 6 | Results | Mean, t statistic, one-sided p-value, interval, effect size | Members C + D · 3:30 |
| 7 | Results | CLT block-mean evidence in a chart and table | Member E · 2:00 |
| 8 | Discussion | Answer, practical vs statistical importance, limitations | Member F · 2:00 |
| 9 | References | Textbooks, software, synthetic-data provenance; transition to Q&A | Leader · 1:30 |
|  |  | **Total presentation time (Q&A not included)** | **15:00** |

## Speaker notes and suggested wording

### Slide 1 — Title (0:30)

“Hello. Our project asks whether a simple one-die wager is fair to the player on average. We use exact probability first, then a reproducible Monte Carlo simulation to see how the theoretical result appears in many rounds.” State the team members' names and course section.

### Slide 2 — Delegation (0:45)

Briefly identify each person's assigned analytical/research work and the part they will present. Every student must speak and must have a core contribution beyond slide design or report writing. Replace the role labels with the confirmed names and actual assignments before presenting.

### Slide 3 — Research question (1:00)

“Our question is whether the expected net profit per round is below zero. We define the left-tailed alternative before looking at the result: \(H_1:\mu<0\), with \(\alpha=0.05\). The null benchmark is a fair expected return of zero.” Explain that the outcome is measured from the player's perspective and after the stake.

### Slide 4 — Background (1:45)

“The player receives a net +4 units with probability one sixth, and loses 1 unit with probability five sixths (Walpole et al., 2012, ch. 4). So expected profit is \(4/6-5/6=-1/6\), or about a 16.67% unit loss per round on average. The standard deviation is about 1.863 units, much larger than the mean loss in one round, so individual short runs vary.” Clarify that a break-even **net** win would be +5 units on a six.

### Slide 5 — Methodology (2:00)

“We enumerate the theoretical model, then use Python's seeded pseudorandom generator (Python Software Foundation, n.d.) for 100,000 trials. A six maps to +4, all other faces to −1. We calculate the sample mean, sample standard deviation, standard error, and t statistic. Because the research alternative is left-tailed, the p-value is \(P(T_{df}\le t_{obs})\), not twice that value.” Show the command and mention the optional sample CSV is synthetic test data.

### Slide 6 — Results (3:30)

“The exact mean is −0.166667; the simulated mean is −0.171150. The sample standard deviation is 1.859380, the standard error is 0.005880, and \(t=-29.1078\) with 99,999 degrees of freedom. The left-tailed p-value is \(8.564\times10^{-186}\). Our two-sided 95% confidence interval is [−0.182674, −0.159626], which does not include zero. We reject the null for this simulated sample.” Explain that a very small p-value does not measure the size or practical importance of the effect.

### Slide 7 — CLT check (2:00)

“We grouped simulated rounds into non-overlapping blocks and compared the block means. As block size increases from 10 to 100, the observed skewness decreases from 0.688 to 0.159. The observed standard deviation of the block means is close to the theoretical \(\sigma/\sqrt{k}\). This is an empirical illustration of the Central Limit Theorem, not a proof.”

### Slide 8 — Discussion (2:00)

“The model is unfavorable to the player by construction. The exact expectation is primary; simulation approximates it. A tiny p-value is compatible with a small standardized effect (Cohen's \(d=-0.092\)) because the sample is very large. The expected loss is about 166.67 units per 1,000 rounds, but that is a long-run average. We assumed a fair die and one fixed payout schedule, so we cannot claim anything about a physical die or every game.”

### Slide 9 — References (1:30)

Name the two probability/statistics textbooks and the software used. Explain that there is no external dataset: observations are generated by the cited project script using seed 20261230. End the 15-minute presentation here; the separate five-minute Q&A follows.

## Q&A rehearsal prompts

1. **Why use a t-test if the round outcome has only two values?** The test concerns the sample mean of 100,000 independent modeled rounds. The CLT supports an approximately normal sampling distribution of that mean; the exact expected value is also known here.
2. **Does the tiny p-value mean the game is dramatically unfair?** No. It is evidence against a zero mean under the model; practical magnitude is described by the expected loss and effect size.
3. **Does this prove a real die is fair or biased?** No. The simulation assumes the die has equal face probabilities; testing a physical die would require collected face counts and a separate design.
4. **Why publish a seed?** It makes the pseudo-random example repeatable. Repeating the same seed reproduces the same pseudo-random sequence; it is not a new independent real-world experiment.
5. **What payout would make this model break even?** A net profit of +5 units on a six: \((1/6)(5)+(5/6)(-1)=0\).

## Final alignment check

The research question, alternative, and p-value must agree: this presentation uses the **left-tailed** alternative \(\mu<0\) and reports the **one-sided** p-value. The 95% confidence interval shown is a conventional two-sided interval. The group's confirmed roster and assignments must replace the editable role labels.
