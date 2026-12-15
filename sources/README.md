# Included public dataset

## Iris flower measurements (`iris.csv`)

A small, static public dataset bundled so the Hypothesis page can demonstrate importing and analysing
real tabular data without relying on a network connection at runtime. It contains 150 measurements:
sepal length/width and petal length/width (centimetres), plus the Iris species label.

- **Original dataset:** R. A. Fisher, *Iris* (1936), UCI Machine Learning Repository, dataset 53.
- **Canonical record / description / citation:** https://archive.ics.uci.edu/dataset/53/iris
- **Dataset DOI:** https://doi.org/10.24432/C56C76
- **License:** UCI lists the dataset under Creative Commons Attribution 4.0 International (CC BY 4.0).
  License text: https://creativecommons.org/licenses/by/4.0/
- **Local file obtained from:** `mwaskom/seaborn-data/iris.csv`, a public GitHub mirror whose README
  identifies UCI as the Iris source and cautions that its example datasets may be modified from their
  canonical sources. This bundled CSV is the pinned mirror snapshot (not a fresh direct UCI download):
  https://github.com/mwaskom/seaborn-data/blob/8504c04d4b02ac56527949baafb416e5864698b6/iris.csv
- **Retrieved:** 2026-12-12.

The UI uses the first numeric column (`sepal_length`) by default; users can select any of the four
measurements in the column selector. Species names are categorical and are not included as numeric
observations. Cite Fisher/UCI and the DOI above when presenting results based on this dataset.
