#!/usr/bin/env python3
"""MATH 105 project: is the game fair? Exact values, then a simulation, then the test.

The game: stake 1, roll one fair die, win 4 if it shows 6, lose the stake otherwise.
Run:  python3 docs/project/simulate.py
"""
import argparse
import csv
import math
import random
import statistics as st
from pathlib import Path

SEED = 20261230          # documented so anyone can reproduce every number below
ROUNDS = 100_000
MIN_ROUNDS = 1_000       # also leaves enough independent-sized batches for the CLT summary

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument(
    "--rounds", metavar="N", type=int, default=ROUNDS,
    help=f"number of simulated rounds (minimum {MIN_ROUNDS}; default {ROUNDS})",
)
parser.add_argument(
    "--csv-output", metavar="PATH", type=Path,
    help="optionally save every simulated round as CSV (round, net_profit, win)",
)
args = parser.parse_args()
if args.rounds < MIN_ROUNDS:
    parser.error(f"--rounds must be at least {MIN_ROUNDS}")

# ---- exact theory -----------------------------------------------------------
outcomes = [(4.0, 1 / 6), (-1.0, 5 / 6)]                 # (net profit, probability)
mu = sum(x * p for x, p in outcomes)
ex2 = sum(x * x * p for x, p in outcomes)
var = ex2 - mu * mu
sd = math.sqrt(var)
print(f"EXACT  E[X]={mu:.6f}  Var={var:.6f}  SD={sd:.6f}  win prob={1/6:.6f}")

# ---- simulation -------------------------------------------------------------
rng = random.Random(SEED)
sample = [4.0 if rng.randrange(6) == 5 else -1.0 for _ in range(args.rounds)]
n = len(sample)
xbar = st.fmean(sample)
s = st.stdev(sample)
wins = sum(1 for v in sample if v > 0)
print(f"SIM    n={n}  mean={xbar:.6f}  s={s:.6f}  win rate={wins/n:.6f}")
if args.csv_output:
    args.csv_output.parent.mkdir(parents=True, exist_ok=True)
    with args.csv_output.open("w", newline="", encoding="utf-8") as output:
        writer = csv.writer(output)
        writer.writerow(("round", "net_profit", "win"))
        writer.writerows((i, f"{value:.1f}", int(value > 0))
                         for i, value in enumerate(sample, start=1))
    print(f"CSV    wrote {n} rounds to {args.csv_output}")

# ---- one-sample t test, H0: mu = 0 -----------------------------------------
def t_cdf(t, df):
    """Student t CDF by numerical integration of the density (no scipy here)."""
    c = math.exp(math.lgamma((df + 1) / 2) - math.lgamma(df / 2)) / math.sqrt(df * math.pi)
    lo, hi, steps = -60.0, t, 4000
    h = (hi - lo) / steps
    total = 0.0
    for i in range(steps + 1):
        x = lo + i * h
        w = 1 if i in (0, steps) else (4 if i % 2 else 2)
        total += w * c * (1 + x * x / df) ** (-(df + 1) / 2)
    return total * h / 3

df = n - 1
se = s / math.sqrt(n)
t_stat = (xbar - 0) / se
p_left = t_cdf(t_stat, df)  # H1 is pre-specified as mu < 0 (left-tailed)
d = (xbar - 0) / s

def t_quantile(probability, df):
    """Invert the t CDF by bisection; the tail integration is accurate at this scale."""
    low, high = 0.0, 10.0
    for _ in range(48):
        middle = (low + high) / 2
        if t_cdf(middle, df) < probability:
            low = middle
        else:
            high = middle
    return (low + high) / 2

t_crit = t_quantile(0.975, df)
ci_lo, ci_hi = xbar - t_crit * se, xbar + t_crit * se
print(f"TEST   H1: mu < 0  t={t_stat:.4f}  df={df}  p(one-sided)={p_left:.3e}  SE={se:.6f}")
print(f"CI95   [{ci_lo:.6f}, {ci_hi:.6f}]   Cohen's d={d:.4f}")
print(f"WINRATE 95% CI [{wins/n - 1.96*math.sqrt((wins/n)*(1-wins/n)/n):.6f}, "
      f"{wins/n + 1.96*math.sqrt((wins/n)*(1-wins/n)/n):.6f}]")
print(f"EXPECTED LOSS over 1000 rounds = {-mu*1000:.2f}")
print(f"SAMPLE SIZE for margin 0.05 = {math.ceil((1.96*sd/0.05)**2)}")

# ---- CLT: how fast does the mean become normal? ----------------------------
def skew(v):
    m = st.fmean(v); s_ = st.pstdev(v)
    return sum(((x - m) / s_) ** 3 for x in v) / len(v)

print("CLT    skewness of the round distribution =", round(skew(sample), 4))
for k in (10, 30, 100):
    groups = min(2000, len(sample) // k)
    means = [st.fmean(sample[i * k:(i + 1) * k]) for i in range(groups)]
    print(f"CLT    n={k:3d}  skew(mean)={skew(means):+.4f}  sd(mean)={st.pstdev(means):.4f}"
          f"  theory={sd/math.sqrt(k):.4f}")
