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

The UI starts with `sepal_length`; users can choose any of the four measurements in the numeric
column selector. Species names are categorical, not numeric observations. Cite Fisher/UCI and the DOI
above when presenting results based on this dataset.

## Palmer Penguins (`penguins.csv`)

A second offline example offers a larger observational dataset with numeric measurements and
categorical groups. The CSV contains 344 rows for penguins from the Palmer Archipelago, Antarctica,
observed from 2007–2009. Some numeric and sex cells are missing; the app skips non-numeric cells when
summarizing a selected measure.

- **Data collectors:** Kristen Gorman and Palmer Station Antarctica LTER.
- **Dataset citation:** Horst, A. M., Hill, A. P., & Gorman, K. B. (2020). *palmerpenguins: Palmer
  Archipelago (Antarctica) penguin data*. DOI: https://doi.org/10.5281/zenodo.3960218
- **Dataset documentation:** https://allisonhorst.github.io/palmerpenguins/articles/intro.html
- **License:** CC0 1.0 Universal for the data, as stated by its authors:
  https://creativecommons.org/publicdomain/zero/1.0/.
- **Bundled file:** `allisonhorst/palmerpenguins/inst/extdata/penguins.csv`, pinned at commit
  `156daa4301838d9fdcc5b018b29b9149bf975552`:
  https://github.com/allisonhorst/palmerpenguins/blob/156daa4301838d9fdcc5b018b29b9149bf975552/inst/extdata/penguins.csv
- **Retrieved:** 2026-12-12.

Use **LOAD PENGUINS** in the Hypothesis CSV panel to load this file; `body_mass_g` (grams) is
selected by default, and other numeric measurements are available in the column selector. Results
describe a specific archipelago and period; they are not a random worldwide sample and should not be
interpreted as causal or global claims. Species, island and sex are categorical labels, not numeric
measurements.
