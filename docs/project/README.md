# Course project material (not application source)

**Author: Omar Ali**

This directory contains a MATH 105 presentation and a reproducible Monte Carlo experiment:

- `SLIDES.md`: presentation script and delegation plan for a one-die wagering experiment.
- `simulate.py`: standalone Python standard-library simulation that produces the experiment's
  numerical inputs for cross-checking in Sigmos.

It lives here because the presentation demonstrates the statistical methods implemented by the
workbench. It is **not** part of the CMake graph, executable, installer, runtime data or release
artifacts. The application does not invoke Python, and changing this experiment does not change
the statistical engine. Its seed and results describe this experiment, not general-purpose test
fixtures for Sigmos.

Run the experiment from the repository root with:

```sh
python3 docs/project/simulate.py
```

The current script prints its results to standard output. If you archive those results or extend
it to write datasets, generated data is not application source and should not be committed. Team names, delegation, presentation timing and any instructor
requirements must be reviewed by the course team before submission. Lecture-note reconciliation
of the app remains a separate task until the actual lecture notes are supplied.
