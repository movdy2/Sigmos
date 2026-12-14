# Course deliverables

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
