# Math 105 project deliverables

This folder contains the group's presentation materials and a reproducible probability experiment. The app repository and the course presentation are related but distinct: Sigmos is supporting evidence; the required group deliverable is the final PowerPoint uploaded by the group leader.

## Project at a glance

**Question:** Is the player's expected net return below zero in a one-die wager?
**Topic/category:** Monte Carlo simulation and probability-game design.
**Game:** Stake one unit; net profit is +4 units for a six and −1 unit otherwise.
**Analysis:** Exact expected value and variance, a fixed-seed 100,000-round simulation, a pre-specified left-tailed one-sample t-test, a two-sided 95% confidence interval, and an empirical CLT illustration.

## Files

- [`PROJECT_REPORT.md`](PROJECT_REPORT.md) — full report: research question, theory, methodology, results, interpretation, limitations, and references.
- [`Math105_Monte_Carlo_Project.pptx`](Math105_Monte_Carlo_Project.pptx) — editable 9-slide presentation, planned for 15 minutes plus separate Q&A.
- [`SLIDES.md`](SLIDES.md) — slide-by-slide content, speaker notes, timings, and Q&A rehearsal prompts.
- [`simulate.py`](simulate.py) — reproducible Python 3 simulation and calculations.
- [`data/synthetic_one_die_game_1000.csv`](data/synthetic_one_die_game_1000.csv) — small synthetic dataset for testing CSV import in Sigmos.
- [`build_deck.py`](build_deck.py) — source that builds the PowerPoint file.
- [`SUBMISSION_CHECKLIST.md`](SUBMISSION_CHECKLIST.md) — final hand-in checks.

## Reproduce the analysis

From the repository root, run the default 100,000-round analysis:

```bash
python3 docs/project/simulate.py
```

Generate a CSV from the same 100,000-round run:

```bash
python3 docs/project/simulate.py --csv-output /tmp/one-die-game-100000.csv
```

For a smaller reproducible run (at least 1,000 rounds):

```bash
python3 docs/project/simulate.py --rounds 1000 --csv-output /tmp/one-die-game-1000.csv
```

The committed 1,000-row CSV is generated from the first 1,000 draws of the same seed as the full run. It contains only synthetic model output, not student or real-world data. Import it on Sigmos's Hypothesis page and select the `net_profit` column to see the sample summary.

## Rebuild the presentation

The deck is editable in PowerPoint/LibreOffice. To regenerate it from its source, install the one build dependency and run:

```bash
python3 -m venv .venv
.venv/bin/pip install python-pptx
.venv/bin/python docs/project/build_deck.py
```

The generated deck currently uses role/name prompts because the actual roster names were not provided in this repository. Replace those prompts with the group's confirmed names and verify that the delegation slide matches the actual responsibilities before submitting to Moodle.

## Important interpretation

The die probabilities and payoffs are assumptions in a designed model. Exact enumeration already shows the model's expected return is negative. The Monte Carlo run illustrates how sampled averages behave around that expectation and how a t-test detects the difference from zero with a large sample. It does **not** test whether a real die is balanced or establish the fairness of a real gambling game.

The course brief requires a 15-minute presentation and five minutes of Q&A. The team leader should upload one final `.pptx` to Moodle by the deadline stated in the current course brief. Confirm the group's section, roster, names, and assigned speaking/analysis roles before submission.
