# Sample datasets

`lab04_scores.csv` is the existing course sample. `../sources/iris.csv` and
`../sources/penguins.csv` are public offline examples; source details, licenses and citations are in
[`../sources/README.md`](../sources/README.md).

The `.sql` files here are SQLite scripts mirroring the CSV samples: `lab04_scores.sql` creates and
populates `lab04_scores`, and `penguins.sql` creates and populates `penguins`. For example, with the
SQLite command-line tool:

```sh
sqlite3 samples.db < data/penguins.sql
sqlite3 samples.db 'SELECT species, AVG(body_mass_g) FROM penguins GROUP BY species;'
```

The app's data-import panel currently imports CSV/TSV and `.xlsx` files; it does not execute `.sql`
scripts or import SQLite databases directly. To analyze Palmer Penguins in the app, choose **LOAD
PENGUINS** on the Hypothesis page; `body_mass_g` is selected automatically and other numeric columns
are available. You can also use Import Data to load `sources/penguins.csv`. Missing cells in the SQL
copy are `NULL`; the CSV uses `NA`.
