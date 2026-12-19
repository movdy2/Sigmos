#!/usr/bin/env python3
"""Build the editable Math 105 Monte Carlo presentation.

Requires python-pptx: python3 -m pip install python-pptx
Run from the repository root: python3 docs/project/build_deck.py
"""
from pathlib import Path
from pptx import Presentation
from pptx.dml.color import RGBColor
from pptx.enum.shapes import MSO_SHAPE, MSO_CONNECTOR
from pptx.enum.text import PP_ALIGN, MSO_ANCHOR
from pptx.util import Inches, Pt

ROOT = Path(__file__).resolve().parent
OUT = ROOT / "Math105_Monte_Carlo_Project.pptx"

# 16:9, high-contrast dark presentation palette.
W, H = 13.333, 7.5
BG = "101923"
PANEL = "192632"
PANEL2 = "213441"
WHITE = "F5F7FA"
MUTED = "AAB9C6"
TEAL = "42D6C5"
GOLD = "F4B942"
CORAL = "FF7968"
BLUE = "72A7FF"
GREEN = "93D977"
FONT = "Aptos"

prs = Presentation()
prs.slide_width = Inches(W)
prs.slide_height = Inches(H)
blank = prs.slide_layouts[6]


def color(hexstr):
    return RGBColor.from_string(hexstr)


def shape(slide, kind, x, y, w, h, fill, line=None, radius=False):
    obj = slide.shapes.add_shape(kind, Inches(x), Inches(y), Inches(w), Inches(h))
    if fill:
        obj.fill.solid()
        obj.fill.fore_color.rgb = color(fill)
    else:
        obj.fill.background()
    if line:
        obj.line.color.rgb = color(line)
        obj.line.width = Pt(1.1)
    else:
        obj.line.fill.background()
    return obj


def textbox(slide, text, x, y, w, h, size=18, fg=WHITE, bold=False,
            align=PP_ALIGN.LEFT, valign=MSO_ANCHOR.MIDDLE, margin=0.04,
            font=FONT, italic=False):
    box = slide.shapes.add_textbox(Inches(x), Inches(y), Inches(w), Inches(h))
    tf = box.text_frame
    tf.clear()
    tf.word_wrap = True
    tf.margin_left = Inches(margin)
    tf.margin_right = Inches(margin)
    tf.margin_top = Inches(margin)
    tf.margin_bottom = Inches(margin)
    tf.vertical_anchor = valign
    p = tf.paragraphs[0]
    p.alignment = align
    p.space_after = Pt(0)
    run = p.add_run()
    run.text = text
    run.font.name = font
    run.font.size = Pt(size)
    run.font.bold = bold
    run.font.italic = italic
    run.font.color.rgb = color(fg)
    return box


def richbox(slide, lines, x, y, w, h, size=17, fg=WHITE, bullet=False, gap=8):
    box = slide.shapes.add_textbox(Inches(x), Inches(y), Inches(w), Inches(h))
    tf = box.text_frame
    tf.clear()
    tf.word_wrap = True
    tf.margin_left = Inches(.12)
    tf.margin_right = Inches(.12)
    tf.margin_top = Inches(.08)
    tf.margin_bottom = Inches(.06)
    for i, line in enumerate(lines):
        p = tf.paragraphs[0] if i == 0 else tf.add_paragraph()
        p.text = ("•  " if bullet else "") + line
        p.space_after = Pt(gap)
        p.font.name = FONT
        p.font.size = Pt(size)
        p.font.color.rgb = color(fg)
    return box


def line(slide, x1, y1, x2, y2, fg=MUTED, width=1.5, dash=None):
    c = slide.shapes.add_connector(MSO_CONNECTOR.STRAIGHT, Inches(x1), Inches(y1), Inches(x2), Inches(y2))
    c.line.color.rgb = color(fg)
    c.line.width = Pt(width)
    if dash:
        c.line.dash_style = dash
    return c


def base(title, section, slide_no, speaker, timing):
    s = prs.slides.add_slide(blank)
    s.background.fill.solid()
    s.background.fill.fore_color.rgb = color(BG)
    shape(s, MSO_SHAPE.RECTANGLE, 0, 0, W, .08, TEAL)
    textbox(s, section.upper(), .62, .28, 4, .25, 10, TEAL, True)
    textbox(s, title, .62, .61, 12.0, .56, 27, WHITE, True)
    line(s, .65, 7.08, 12.68, 7.08, PANEL2, 1)
    textbox(s, f"MATH 105  ·  MONTE CARLO PROJECT", .66, 7.13, 5.1, .2, 8.5, MUTED, True)
    textbox(s, f"{speaker}  ·  {timing}", 7.0, 7.12, 4.9, .22, 9, MUTED, False, PP_ALIGN.RIGHT)
    textbox(s, f"{slide_no:02d} / 09", 11.78, 7.12, .9, .22, 9, TEAL, True, PP_ALIGN.RIGHT)
    return s


def card(slide, x, y, w, h, fill=PANEL, stroke=None):
    return shape(slide, MSO_SHAPE.ROUNDED_RECTANGLE, x, y, w, h, fill, stroke)


def label(slide, text, x, y, w, accent=TEAL):
    textbox(slide, text.upper(), x, y, w, .24, 10, accent, True)


def bullet_card(slide, x, y, w, h, heading, items, accent=TEAL, fs=16):
    card(slide, x, y, w, h)
    shape(slide, MSO_SHAPE.RECTANGLE, x, y, .07, h, accent)
    textbox(slide, heading, x+.24, y+.16, w-.45, .35, 16, accent, True)
    richbox(slide, items, x+.18, y+.62, w-.34, h-.72, fs, WHITE, True, 8)

# 1 — Title
s = prs.slides.add_slide(blank)
s.background.fill.solid(); s.background.fill.fore_color.rgb = color(BG)
shape(s, MSO_SHAPE.RECTANGLE, 0, 0, W, .1, TEAL)
textbox(s, "MATH 105  /  STATISTICS & PROBABILITY", .82, .8, 7.2, .32, 12, TEAL, True)
textbox(s, "Is this one-die game\nfair?", .78, 1.52, 7.3, 1.7, 38, WHITE, True, valign=MSO_ANCHOR.TOP)
textbox(s, "A Monte Carlo investigation of a one-die wager", .85, 3.43, 7.4, .65, 20, MUTED)
card(s, .83, 4.55, 7.2, 1.15, PANEL)
textbox(s, "THE QUESTION", 1.08, 4.72, 1.35, .25, 10, GOLD, True)
textbox(s, "Does the player lose money on average?", 1.08, 5.02, 6.5, .4, 20, WHITE, True)
# Stylized die, with six teal pips.
shape(s, MSO_SHAPE.ROUNDED_RECTANGLE, 9.05, 1.48, 2.55, 2.55, "F3F5F7")
for px, py in [(9.52,1.95),(10.2,1.95),(10.88,1.95),(9.52,2.75),(10.2,2.75),(10.88,2.75)]:
    shape(s, MSO_SHAPE.OVAL, px, py, .26, .26, BG)
textbox(s, "+4", 9.18, 4.42, 1.05, .56, 28, TEAL, True, PP_ALIGN.CENTER)
textbox(s, "on a six", 9.15, 4.98, 1.2, .28, 11, MUTED, False, PP_ALIGN.CENTER)
textbox(s, "−1", 10.48, 4.42, 1.05, .56, 28, CORAL, True, PP_ALIGN.CENTER)
textbox(s, "otherwise", 10.38, 4.98, 1.27, .28, 11, MUTED, False, PP_ALIGN.CENTER)
textbox(s, "TEAM: add the confirmed group names", .85, 6.34, 7.4, .32, 13, GOLD, True)
line(s, .82, 7.08, 12.68, 7.08, PANEL2, 1)
textbox(s, "MATH 105  ·  FALL 2026", .84, 7.13, 5.2, .2, 9, MUTED, True)
textbox(s, "PRESENTER: TEAM LEADER  ·  0:30", 7.0, 7.12, 4.9, .22, 9, MUTED, False, PP_ALIGN.RIGHT)
textbox(s, "01 / 09", 11.78, 7.12, .9, .22, 9, TEAL, True, PP_ALIGN.RIGHT)

# 2 — Team responsibilities
s = base("Who did the analysis—and who presents it?", "Team contribution", 2, "Team leader + all members", "0:45")
textbox(s, "Every row pairs a core research/analysis task with speaking responsibility. Replace role labels with the team's confirmed names.", .72, 1.28, 11.8, .48, 13, MUTED)
# Table background and headers.
card(s, .72, 1.93, 11.88, 4.72)
cols = [1.05, 4.0, 8.55]
textbox(s, "TEAM MEMBER", .95, 2.07, 2.8, .28, 10, TEAL, True)
textbox(s, "CORE ANALYTICAL / RESEARCH CONTRIBUTION", 4.0, 2.07, 4.5, .28, 10, TEAL, True)
textbox(s, "PRESENTS", 9.12, 2.07, 2.7, .28, 10, TEAL, True)
rows = [
    ("Leader", "Research question; independently cross-check calculations", "Slides 1–2, 9"),
    ("Member A", "Set H₀/H₁, α and the one-tailed decision rule", "Slide 3"),
    ("Member B", "Derive expected value, variance and standard deviation", "Slide 4"),
    ("Member C", "Build and document seeded simulation; verify the CSV", "Slide 5"),
    ("Member D", "Calculate t, p, confidence interval and effect size", "Slide 6"),
    ("Member E", "Analyze block means and the CLT pattern", "Slide 7"),
    ("Member F", "Evaluate limitations, fairness and practical meaning", "Slide 8"),
]
for i, (who, task, speaks) in enumerate(rows):
    yy = 2.48 + i*.55
    if i % 2 == 0:
        shape(s, MSO_SHAPE.RECTANGLE, .9, yy-.04, 11.5, .51, "1C2B37")
    textbox(s, who, 1.02, yy, 2.65, .34, 13, WHITE, True)
    textbox(s, task, 3.72, yy, 5.45, .34, 12, WHITE)
    textbox(s, speaks, 9.16, yy, 2.55, .34, 12, GOLD, True)
textbox(s, "Confirm that the final roster and actual assignments match this slide before presenting.", .84, 6.73, 11.3, .22, 10, MUTED, False, italic=True)

# 3 — Research question and hypotheses
s = base("Research question and decision rule", "Question", 3, "Member A", "1:00")
card(s, .78, 1.55, 7.25, 1.38, PANEL)
label(s, "Research question", 1.03, 1.78, 2.1, GOLD)
textbox(s, "Under these rules, is the player's expected net profit per round below zero?", 1.03, 2.12, 6.55, .55, 20, WHITE, True)
card(s, .78, 3.2, 4.27, 2.62, "1B2A36")
label(s, "Hypotheses", 1.05, 3.47, 1.8, TEAL)
textbox(s, "H₀: μ = 0", 1.07, 3.95, 3.25, .52, 26, WHITE, True)
textbox(s, "H₁: μ < 0", 1.07, 4.63, 3.25, .52, 26, GOLD, True)
textbox(s, "μ = true mean net profit per round", 1.07, 5.28, 3.55, .3, 12, MUTED)
card(s, 5.32, 3.2, 5.68, 2.62)
label(s, "Pre-specified test", 5.62, 3.47, 2.25, TEAL)
textbox(s, "Left-tailed one-sample t-test", 5.62, 3.88, 4.9, .42, 19, WHITE, True)
textbox(s, "Significance level  α = 0.05", 5.62, 4.44, 4.9, .35, 16, WHITE)
textbox(s, "Reject H₀ if p < 0.05", 5.62, 4.95, 4.9, .35, 16, GOLD, True)
textbox(s, "The direction is chosen from the question—not after seeing the results.", 5.62, 5.43, 4.9, .28, 11, MUTED)
textbox(s, "A negative expected return is evidence of a modeled house edge; it does not diagnose a physical die.", .9, 6.35, 11.4, .38, 13, MUTED, False, italic=True)

# 4 — Background / exact theory
s = base("The exact model gives us a benchmark", "Background theory", 4, "Member B", "1:45")
textbox(s, "Net profit is measured after the one-unit stake.", .78, 1.3, 8.6, .35, 14, MUTED)
# Two outcome cards.
card(s, .85, 1.88, 5.35, 1.42)
label(s, "Roll a six", 1.12, 2.1, 1.45, TEAL)
textbox(s, "Probability  1/6", 1.12, 2.5, 2.2, .36, 15, MUTED)
textbox(s, "+4 units", 3.55, 2.3, 2.05, .52, 25, TEAL, True, PP_ALIGN.RIGHT)
card(s, 6.52, 1.88, 5.35, 1.42)
label(s, "Roll 1–5", 6.8, 2.1, 1.45, CORAL)
textbox(s, "Probability  5/6", 6.8, 2.5, 2.2, .36, 15, MUTED)
textbox(s, "−1 unit", 9.22, 2.3, 2.05, .52, 25, CORAL, True, PP_ALIGN.RIGHT)
card(s, .85, 3.72, 7.28, 1.76, "1B2A36")
label(s, "Expected net profit", 1.12, 3.97, 2.55, GOLD)
textbox(s, "E[X] = 4(1/6) − 1(5/6) = −1/6 = −0.1667", 1.12, 4.46, 6.55, .54, 21, WHITE, True)
card(s, 8.48, 3.72, 3.39, 1.76)
label(s, "Variability", 8.75, 3.97, 1.6, TEAL)
textbox(s, "Var(X) = 3.4722", 8.75, 4.37, 2.85, .34, 15, WHITE, True)
textbox(s, "σ = 1.8634", 8.75, 4.83, 2.85, .34, 19, TEAL, True)
textbox(s, "Expected loss: 166.67 units per 1,000 rounds on average—not a guaranteed short-run result.", .9, 5.95, 11.6, .4, 13, MUTED)
textbox(s, "Theory citation: Walpole et al. (2012, ch. 4); Montgomery & Runger (2013).", .9, 6.48, 11.3, .2, 9, MUTED, False, italic=True)

# 5 — Methodology
s = base("How we generated and analyzed the data", "Methodology", 5, "Member C", "2:00")
steps = [
    ("01", "Define", "Fair die; +4 net on six, −1 otherwise"),
    ("02", "Simulate", "100,000 trials · seed 20261230"),
    ("03", "Summarize", "x̄, s, SE and win proportion"),
    ("04", "Infer", "Left-tailed t-test; 95% CI"),
]
for i, (num, head, desc) in enumerate(steps):
    xx = .78 + i*3.05
    card(s, xx, 1.58, 2.72, 1.62)
    textbox(s, num, xx+.16, 1.75, .55, .36, 14, GOLD, True)
    textbox(s, head, xx+.75, 1.72, 1.7, .4, 18, TEAL, True)
    textbox(s, desc, xx+.2, 2.25, 2.33, .68, 12, WHITE)
    if i < 3:
        textbox(s, "→", xx+2.72, 2.12, .32, .42, 20, MUTED, True, PP_ALIGN.CENTER)
card(s, .78, 3.65, 6.03, 2.28, "1B2A36")
label(s, "Analysis equations", 1.05, 3.9, 2.25, TEAL)
textbox(s, "SE = s / √n", 1.05, 4.38, 2.55, .4, 19, WHITE, True)
textbox(s, "t = (x̄ − 0) / SE", 3.7, 4.38, 2.7, .4, 19, WHITE, True)
textbox(s, "df = n − 1", 1.05, 5.03, 2.4, .38, 17, GOLD, True)
textbox(s, "left-tail p = P(T ≤ t)", 3.7, 5.03, 2.75, .38, 16, GOLD, True)
card(s, 7.15, 3.65, 4.72, 2.28)
label(s, "Reproduce", 7.43, 3.9, 1.65, TEAL)
textbox(s, "python3 docs/project/simulate.py", 7.43, 4.35, 4.12, .43, 14, WHITE, True)
textbox(s, "x = 4 if rng.randrange(6) == 5 else -1", 7.43, 4.86, 4.12, .45, 11, TEAL, True, font="Consolas")
textbox(s, "Seed: 20261230 · optional CSV export via --csv-output", 7.43, 5.43, 4.12, .38, 10, MUTED)
textbox(s, "Fixed seed makes this demonstration repeatable; the 1,000-row sample CSV is synthetic test data.", .9, 6.26, 11.5, .35, 12, MUTED, False, italic=True)

# 6 — Results with CI plot
s = base("The simulation detects the modeled house edge", "Results · primary outcome", 6, "Members C + D", "3:30")
textbox(s, "Mean net profit per round (units) · two-sided 95% CI for the simulated mean", .88, 1.3, 8.2, .32, 13, MUTED)
# Plot area: range -0.22 to +0.02.
left, right, y = 1.22, 8.55, 3.13
xmin, xmax = -.22, .02
xpos = lambda v: left + (v-xmin)/(xmax-xmin)*(right-left)
line(s, left, y, right, y, MUTED, 1.4)
for tick in [-.20, -.15, -.10, -.05, 0.0]:
    xx = xpos(tick)
    line(s, xx, y-.11, xx, y+.11, MUTED, 1)
    textbox(s, f"{tick:.2f}", xx-.35, y+.18, .7, .24, 10, MUTED, False, PP_ALIGN.CENTER)
# CI line / sample mean / theoretical mean / null.
ci_lo, ci_hi, xbar, truth, null = -.182674, -.159626, -.171150, -1/6, 0
line(s, xpos(ci_lo), y-.48, xpos(ci_hi), y-.48, TEAL, 5)
shape(s, MSO_SHAPE.OVAL, xpos(xbar)-.11, y-.59, .22, .22, GOLD)
shape(s, MSO_SHAPE.DIAMOND, xpos(truth)-.105, y-.105, .21, .21, GREEN)
line(s, xpos(null), y-.83, xpos(null), y+.2, CORAL, 1.8)
textbox(s, "95% CI", xpos(ci_lo)-.1, y-.98, 1.25, .25, 10, TEAL, True)
textbox(s, "sample x̄", xpos(xbar)-.55, y-.75, 1.2, .22, 9, GOLD, True)
textbox(s, "exact μ", xpos(truth)-.12, y+.5, 1.1, .22, 9, GREEN, True)
textbox(s, "H₀: 0", xpos(null)-.42, y+1.02, .84, .22, 9, CORAL, True, PP_ALIGN.CENTER)
# Numeric callouts.
card(s, 9.05, 1.52, 3.42, 1.18)
label(s, "Simulated mean", 9.3, 1.72, 1.9, TEAL)
textbox(s, "−0.171150", 9.3, 2.06, 2.75, .43, 24, WHITE, True)
card(s, 9.05, 2.98, 3.42, 1.18)
label(s, "Left-tailed p-value", 9.3, 3.18, 2.25, GOLD)
textbox(s, "8.564 × 10⁻¹⁸⁶", 9.3, 3.51, 2.85, .43, 20, WHITE, True)
card(s, 9.05, 4.43, 3.42, 1.18)
label(s, "Test statistic", 9.3, 4.63, 1.9, BLUE)
textbox(s, "t = −29.1078", 9.3, 4.97, 2.75, .43, 20, WHITE, True)
card(s, .92, 5.22, 7.48, .91, "1B2A36")
textbox(s, "95% CI  [−0.182674, −0.159626]   ·   df = 99,999   ·   s = 1.859380", 1.18, 5.43, 7.0, .48, 14, WHITE, True)
textbox(s, "Decision: reject H₀ at α = 0.05. The result is expected under a model whose exact mean is already −1/6.", .96, 6.35, 11.5, .38, 12, MUTED, False, italic=True)

# 7 — CLT
s = base("Averages become less skewed as block size grows", "Results · CLT check", 7, "Member E", "2:00")
textbox(s, "Non-overlapping blocks from the seeded run · block means approximate a normal sampling distribution.", .85, 1.27, 11.6, .38, 13, MUTED)
# Skewness chart.
card(s, .82, 1.9, 5.5, 4.36)
label(s, "Skewness of block means", 1.1, 2.17, 2.8, TEAL)
chart_bottom = 5.55
bar_xs = [1.55, 3.0, 4.45]
vals = [.6880, .3211, .1588]
for bx, val, k in zip(bar_xs, vals, [10,30,100]):
    height = val*2.8/.75
    shape(s, MSO_SHAPE.RECTANGLE, bx, chart_bottom-height, .66, height, TEAL if k==10 else (BLUE if k==30 else GOLD))
    textbox(s, f"{val:.3f}", bx-.18, chart_bottom-height-.35, 1.0, .24, 11, WHITE, True, PP_ALIGN.CENTER)
    textbox(s, f"k={k}", bx-.15, chart_bottom+.13, 1.0, .28, 11, MUTED, True, PP_ALIGN.CENTER)
line(s, 1.22, chart_bottom, 5.9, chart_bottom, MUTED, 1)
textbox(s, "Closer to zero", 1.13, 5.98, 2.0, .2, 9, MUTED, False, italic=True)
# Data table
card(s, 6.72, 1.9, 5.77, 4.36)
label(s, "Spread of the sample means", 7.0, 2.17, 3.3, GOLD)
headers = [("Block k",7.05,1.1),("Observed SD",8.33,1.35),("σ / √k",10.06,1.0)]
for text,x,w in headers:
    textbox(s, text, x, 2.72, w, .35, 11, TEAL, True, PP_ALIGN.CENTER)
for i,(k,obs,theory) in enumerate([(10,.6067,.5893),(30,.3422,.3402),(100,.1892,.1863)]):
    yy=3.23+i*.68
    if i%2==0: shape(s, MSO_SHAPE.RECTANGLE,6.96,yy-.06,5.28,.56,"1C2B37")
    textbox(s,str(k),7.05,yy,1.1,.34,13,WHITE,True,PP_ALIGN.CENTER)
    textbox(s,f"{obs:.4f}",8.33,yy,1.35,.34,13,WHITE,False,PP_ALIGN.CENTER)
    textbox(s,f"{theory:.4f}",10.06,yy,1.0,.34,13,GOLD,True,PP_ALIGN.CENTER)
textbox(s, "The empirical SDs are close to σ/√k; the skewness decreases as k increases.", 7.03, 5.65, 5.1, .45, 12, MUTED)

# 8 — Discussion
s = base("What the results mean—and what they do not", "Discussion", 8, "Member F", "2:00")
bullet_card(s, .82, 1.55, 3.75, 3.9, "Answer", [
    "Exact expected return is −1/6 unit per round.",
    "The 100,000-round estimate is close to the exact model.",
    "The test finds a negative mean; this is the designed house edge."
], TEAL, 14)
bullet_card(s, 4.8, 1.55, 3.75, 3.9, "Interpret carefully", [
    "Tiny p-value ≠ large practical effect.",
    "Cohen's d = −0.092: a small standardized effect.",
    "The model predicts average loss of 166.67 units per 1,000 rounds."
], GOLD, 14)
bullet_card(s, 8.78, 1.55, 3.75, 3.9, "Limitations", [
    "Synthetic trials assume a fair die and fixed payout.",
    "This does not test a real die or casino.",
    "One game and one seed; conclusions do not generalize to every game."
], CORAL, 14)
card(s, .92, 5.82, 11.45, .75, "1B2A36")
textbox(s, "Break-even net win on a six: +5 units, since (1/6)(5) + (5/6)(−1) = 0.", 1.2, 5.99, 10.9, .4, 17, WHITE, True, PP_ALIGN.CENTER)

# 9 — References and close
s = base("References and reproducibility", "Sources · questions", 9, "Team leader", "1:30")
card(s, .82, 1.48, 7.25, 4.95)
label(s, "References", 1.1, 1.76, 1.45, TEAL)
refs = [
    "Walpole, R. E., Myers, R. H., Myers, S. L., & Ye, K. (2012). Probability & statistics for engineers and scientists (9th ed.). Pearson.",
    "Montgomery, D. C., & Runger, G. C. (2013). Applied statistics and probability for engineers (6th ed.). Wiley.",
    "Python Software Foundation. (n.d.). random — Generate pseudo-random numbers. docs.python.org/3/library/random.html",
    "Sigmos (2026), version 0.4.0. Math 105 probability & statistics workbench. github.com/movdy2/Sigmos.",
    "Data: synthetic outcomes generated by docs/project/simulate.py; seed 20261230. No external dataset used.",
]
richbox(s, refs, 1.03, 2.2, 6.82, 3.98, 12.2, WHITE, True, 12)
card(s, 8.43, 1.48, 3.98, 4.95, "1B2A36")
label(s, "Reproduce", 8.75, 1.76, 1.45, GOLD)
textbox(s, "python3 docs/project/simulate.py", 8.75, 2.28, 3.25, .77, 16, WHITE, True)
textbox(s, "Optional 1,000-row import sample:", 8.75, 3.28, 3.1, .56, 12, MUTED)
textbox(s, "docs/project/data/\nsynthetic_one_die_game_1000.csv", 8.75, 3.85, 3.15, .78, 12, TEAL, True)
textbox(s, "Questions?", 8.75, 5.18, 2.8, .62, 24, GOLD, True)
textbox(s, "5-minute discussion follows the 15-minute presentation.", 8.75, 5.84, 3.15, .36, 11, MUTED)

# Metadata and output.
prs.core_properties.title = "Is this dice game fair? — Math 105 Monte Carlo Project"
prs.core_properties.subject = "One-die wager, exact expectation, seeded simulation and inference"
prs.core_properties.author = "Math 105 project group (edit with the confirmed names)"
prs.core_properties.keywords = "Math 105, Monte Carlo, expected value, t-test, Central Limit Theorem"
prs.save(OUT)
print(f"Wrote {OUT}")
