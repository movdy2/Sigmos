# Course deliverables

See [SUBMISSION_CHECKLIST.md](SUBMISSION_CHECKLIST.md) for what the repository says to submit and
which assignment-specific details still need confirmation.

This folder is not part of the program. It holds what the Math 105 course asks the group to hand in:
the slide deck outline (`SLIDES.md`) and the simulation that one of the sections demonstrates
(`simulate.py`).

The relationship is worth stating because the two have different deadlines and different audiences:

| | `src/`, `tests/`, `docs/` | `docs/project/` |
| --- | --- | --- |
| What it is | the workbench a student runs | the material a group presents |
| Who reads it | a student at the keyboard, the reviewer of a change | the class, the marker |
| When it has to be right | every build, through ctest | the presentation date in the brief |
| What a change there means | a test moved with it | a slide rewritten |

The workbench is the *evidence* for the presentation, not the deliverable: the brief asks for one
`.pptx` uploaded by the group leader, and the sections argue their case with what the program does —
a histogram of the lab data, a confidence interval computed live, the seeded simulation in this
folder. Nothing in the repository depends on this folder, and deleting it would leave the program
building and every test passing.

For this course, groups have 6–8 members and lock on 17 December 2026. The presentation is 15 minutes
plus 5 minutes of Q&A, with eight required sections. The group leader uploads one `.pptx` to Moodle by
23:59 on 30 December 2026. The workbench and this experiment support the presentation but are not
substitutes for it. Confirm the current brief before submission.

Run the reproducible experiment from the repository root with `python3 docs/project/simulate.py`;
it prints its seeded results to standard output. To create a data file for the Sigmos CSV import demo,
run `python3 docs/project/simulate.py --csv-output /tmp/math105-rounds.csv`. The optional file has a
header plus one row per round; it is generated on demand and should not be committed as a large dataset.
