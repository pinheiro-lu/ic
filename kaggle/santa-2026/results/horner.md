# Fixed-base Horner experiment — 2026-12-03

Source commit: d095117af03eb03a57df5e09f43ff330e04206c1.
Base range 2–74; ascending target order; nonnegative digits; no variable factors or search. Unlike the positional-powers solver, Horner's method stores only the base, digit coefficients, and two work registers. It skips an explicit copy of the leading digit.

| Dataset | v0.2.0 | Horner portfolio | Best of both | Horner wins/ties/losses |
| --- | ---: | ---: | ---: | --- |
| Scored (1,000) | 397,208 | 366,512 | 366,487 | 973 / 10 / 17 |
| Practice (200) | 80,511 | 74,280 | 74,274 | 186 / 10 / 4 |

Best fixed base: 46, with 372,950 scored and 75,365 practice instructions. The maximum Horner and hybrid program lengths are 678 scored and 676 practice.

All 87,600 generated candidate programs were checked during construction for value bounds, coverage and instruction count. The original release portfolios and all selected Horner/hybrid programs were independently replayed; generated CSVs were read back and validated, including serialized size. No Kaggle submission was made.

## Reproduce

From kaggle/santa-2026, regenerate the release portfolio using src/santa2026_bases_2_74.py, then run:

```sh
python3 src/santa2026_horner.py data/puzzles.csv results/portfolio_scored_2_74.csv --output-dir results/horner --label scored
python3 src/santa2026_horner.py data/practice_puzzles.csv results/portfolio_practice_2_74.csv --output-dir results/horner --label practice
```

The command writes raw Horner and hybrid programs, per-puzzle comparisons and per-base totals. Input dataset checksums are those of v0.2.0. Generated submissions are not tracked.

Output SHA-256:

```
599c98c62df2f79c3cc9b9ece5d0ca7a50127a1132e3272a39bf0f4a6941a8aa  scored_horner.csv
f96f74f8ec34a202035883b8350d5cc3d0b78ef51d6fa629c8cffa34d5b611a4  scored_hybrid.csv
d0dca229788ab5b68349e9eff6607874fcfac90d243f285ecbb6ac0e0eb86f8d  practice_horner.csv
e2daaab71a3f6e8aedde74d626f6792d8cca307a6227a076749ff97193d813b9  practice_hybrid.csv
```

The comparison changes both the arithmetic construction and the coefficient cache capacity; it does not isolate their individual contributions. The v0.2.0 release and master remain untouched.
